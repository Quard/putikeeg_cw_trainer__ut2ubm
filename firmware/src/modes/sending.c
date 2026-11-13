/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "modes/sending.h"

#include <stdbool.h>
#include <stdint.h>

#include "buttons/buttons.h"
#include "cw/keyer.h"
#include "cw/keyer_shared.h"
#include "cw/morse.h"
#include "mcu/compiler.h"
#include "modes/training.h"
#include "modes/training_screen.h"
#include "settings/settings.h"
#include "sidetone/sidetone.h"
#include "tick/tick.h"
#include "training_screen_internal.h"
#include "util/rng.h"

/* Code rows of ui-ux.md section 5.13.3. */
#define TX_CODE_MAX_MARKS 12U
#define TX_CODE_ROW 7U
#define TX_ANSWER_ROW TRAINING_SCREEN_CODE_GROUP_ROW
#define TX_CODE_X 2U
/* The queue holds KEYER_QUEUE_SIZE events, and an overflow adds one. */
#define TX_EVENTS_PER_POLL (KEYER_QUEUE_SIZE + 1U)

/* Settings read once at the mode start (UX-49). */
static MEM_XDATA uint8_t tx_key_type;
static MEM_XDATA bool tx_is_swapped;
static MEM_XDATA uint8_t tx_wpm;
static MEM_XDATA uint8_t tx_eff_wpm;
static MEM_XDATA uint8_t tx_max_word_len;
static MEM_XDATA bool tx_is_code_shown;
static MEM_XDATA bool tx_is_marker_shown;
static MEM_XDATA uint8_t tx_prosign_style;
static MEM_XDATA bool tx_is_unlimited;

static MEM_XDATA uint8_t tx_pattern;
/* D-T15: drop every keyer event up to and including the next CHAR_GAP. */
static MEM_XDATA bool sending_is_dropping;
/* D-T31: the last event was a CHAR_GAP that gave PARTIAL, so a WORD_GAP now is a word space inside the word. */
static MEM_XDATA bool tx_is_word_gap_armed;
/* The code marks of the character in row 7, or the character count of sending_start_free(). */
static MEM_XDATA uint8_t tx_mark_count;
static MEM_XDATA uint8_t tx_code_x;
static MEM_XDATA bool tx_is_dah;

/* The keyer start resets the keyer queue, so the character state of the mode starts empty too (D-T116). */
static void tx_start_keyer(void) {
  keyer_start(tx_key_type, tx_is_swapped, training_item_wpm(), tx_eff_wpm);
  sending_is_dropping = false;
  tx_is_word_gap_armed = false;
  tx_pattern = MORSE_PATTERN_EMPTY;
}

/* training_start() draws the speed of item 1, so the keyer starts after it. */
static void tx_start_session(void) {
  buttons_set_enter_enabled(false);
  training_start();
  tx_start_keyer();
}

/* The slot of the expected character in RESULT. A skip already removed the rejected character (D-T54 (6)). */
static uint8_t tx_result_slot(void) {
  uint8_t slot = training_answer_length();

  if (!training_is_skipped()) {
    --slot;
  }
  return slot;
}

/*
 * The item in the 8 x 16 font. A word item has the bar under the next character or under the failed one. With
 * marker Off, ITEM shows the bar only before the first accepted character of an attempt.
 */
static void tx_draw_item_line(void) {
  const training_phase_t phase = training_phase();
  const uint8_t length = training_item_length();
  uint8_t bar_slot;

  if ((phase != TRAINING_PHASE_ITEM) && (phase != TRAINING_PHASE_RESULT)) {
    training_screen_clear_rows(TRAINING_SCREEN_ITEM_FIRST_ROW, TRAINING_SCREEN_ITEM_LAST_ROW);
    return;
  }
  training_screen_draw_item_text(training_item_text(), tx_prosign_style);
  bar_slot = training_answer_length();
  if (phase == TRAINING_PHASE_RESULT) {
    if (training_last_check() == TRAINING_CHECK_CORRECT) {
      return;
    }
    /* After an error, the bar stays under the failed character, also with TX Char Marker Off. */
    bar_slot = tx_result_slot();
  } else if (!tx_is_marker_shown && (bar_slot != 0U)) {
    return;
  }
  if (length > 1U) {
    training_screen_draw_mark(bar_slot, length, false);
  }
}

/* The status, and row 5: the expected code after the third wrong attempt (ui-ux.md section 5.14). */
static void tx_draw_input(void) {
  training_screen_draw_status(tx_prosign_style);
  training_screen_clear_rows(TX_ANSWER_ROW, TX_ANSWER_ROW);
  if ((training_phase() == TRAINING_PHASE_RESULT) && (training_last_check() == TRAINING_CHECK_FAILED)) {
    training_screen_draw_code_group(morse_encode(training_item_text()[tx_result_slot()]), MORSE_PATTERN_EMPTY);
  }
  tx_draw_item_line();
}

/* DIT or DAH (tx_is_dah) in phase ITEM: the first element of a character clears row 7. */
static void tx_add_element(void) {
  rng_mix(tick_now());
  if (tx_pattern == MORSE_PATTERN_EMPTY) {
    training_screen_clear_rows(TX_CODE_ROW, TX_CODE_ROW);
    tx_mark_count = 0U;
    tx_code_x = TX_CODE_X;
  }
  tx_pattern = morse_add_element(tx_pattern, tx_is_dah);
  if (tx_is_code_shown && (tx_mark_count < TX_CODE_MAX_MARKS)) {
    tx_code_x = training_screen_draw_code_mark(tx_code_x, TX_CODE_ROW, tx_is_dah);
    ++tx_mark_count;
  }
}

/*
 * Section 12.3: the drop flag first, then the phase. Every event clears the armed flag. A WORD_GAP right after a
 * PARTIAL CHAR_GAP is a word space inside the word (D-T31). One check path keeps the call chain as deep as before.
 */
static void tx_handle_keyer_event(keyer_event_t event) {
  char character;

  if ((event == KEYER_EVENT_WORD_GAP) && tx_is_word_gap_armed && (training_phase() == TRAINING_PHASE_ITEM)) {
    character = TRAINING_CHAR_WORD_SPACE;
  } else {
    tx_is_word_gap_armed = false;
    if (sending_is_dropping) {
      if (event == KEYER_EVENT_CHAR_GAP) {
        sending_is_dropping = false;
      }
      return;
    }
    if ((event == KEYER_EVENT_DIT) || (event == KEYER_EVENT_DAH)) {
      if (training_phase() != TRAINING_PHASE_ITEM) {
        sending_is_dropping = true;
        return;
      }
      tx_is_dah = false;
      if (event == KEYER_EVENT_DAH) {
        tx_is_dah = true;
      }
      tx_add_element();
      return;
    }
    if (training_phase() != TRAINING_PHASE_ITEM) {
      return;
    }
    if (event == KEYER_EVENT_OVERFLOW) {
      /* D-T16: a lost event uses no attempt. */
      tx_pattern = MORSE_PATTERN_EMPTY;
      sending_is_dropping = true;
      return;
    }
    if ((event != KEYER_EVENT_CHAR_GAP) || (tx_pattern == MORSE_PATTERN_EMPTY)) {
      return;
    }
    character = morse_decode(tx_pattern);
    tx_pattern = MORSE_PATTERN_EMPTY;
  }
  tx_is_word_gap_armed = false;
  if (training_add_char(character) == TRAINING_CHECK_PARTIAL) {
    tx_is_word_gap_armed = true;
    tx_draw_item_line();
  } else {
    tx_draw_input();
  }
}

void sending_enter(void) {
  rng_seed(tick_now());
  tx_key_type = (uint8_t)settings_get(SETTINGS_ID_KEY_TYPE);
  /* Plain stores: a bool from a compare needs a bit of internal RAM in SDCC. */
  tx_is_swapped = false;
  if (settings_get(SETTINGS_ID_PADDLE_SWAP) != 0U) {
    tx_is_swapped = true;
  }
  tx_wpm = (uint8_t)settings_get(SETTINGS_ID_TX_WPM);
  tx_eff_wpm = (uint8_t)settings_get(SETTINGS_ID_TX_EFF_WPM);
  tx_max_word_len = (uint8_t)settings_get(SETTINGS_ID_MAX_WORD_LEN);
  tx_is_code_shown = false;
  if (settings_get(SETTINGS_ID_SHOW_CW_CODE) != 0U) {
    tx_is_code_shown = true;
  }
  tx_is_marker_shown = false;
  if (settings_get(SETTINGS_ID_TX_MARKER_HIDDEN) == 0U) {
    tx_is_marker_shown = true;
  }
  tx_prosign_style = (uint8_t)settings_get(SETTINGS_ID_PROSIGN_STYLE);
  tx_is_unlimited = false;
  if (settings_get(SETTINGS_ID_TX_UNLIMITED) != 0U) {
    tx_is_unlimited = true;
  }
  sidetone_set_tone_hz(settings_get(SETTINGS_ID_TONE_HZ));
  /* The keyer starts with the session, so P3.2 stays enter on the start screen (D-T40). */
  training_prepare(TRAINING_MODE_SENDING, tx_wpm, tx_max_word_len, tx_is_unlimited);
}

void sending_start_free(uint8_t char_count, MEM_XDATA uint8_t vary_shape) {
  tx_mark_count = char_count;
  sending_enter();
  training_set_free(tx_mark_count);
  training_set_vary_speed(vary_shape);
  tx_start_session();
}

void sending_render(void) {
  training_phase_t phase;

  /* The header first: the call of each branch is then a tail jump, which keeps the stack chain short. */
  training_screen_draw_header();
  phase = training_phase();
  if (phase == TRAINING_PHASE_SELECT) {
    training_screen_draw_start();
  } else if (phase == TRAINING_PHASE_END) {
    training_screen_draw_end();
  } else {
    tx_draw_input();
    training_screen_draw_speed_band();
  }
}

void sending_poll(void) {
  uint8_t count;
  keyer_event_t keyer_event;
  training_event_t event;

  for (count = 0U; count < TX_EVENTS_PER_POLL; ++count) {
    keyer_event = keyer_read_event();
    if (keyer_event == KEYER_EVENT_NONE) {
      break;
    }
    tx_handle_keyer_event(keyer_event);
  }
  event = training_poll();
  if ((event == TRAINING_EVENT_ITEM) || (event == TRAINING_EVENT_RETRY)) {
    /* D-T30: a retry looks like a new item. tx_draw_input() clears row 5, and row 6 keeps the speed band (D-T149). */
    training_screen_clear_rows(TX_CODE_ROW, TX_CODE_ROW);
    tx_draw_input();
  } else if (event == TRAINING_EVENT_GAP) {
    /* The GAP drew the speed of the next item, so the keyer runs at it before the user can key the item. */
    if (training_is_vary_speed()) {
      tx_start_keyer();
    }
    training_screen_clear_rows(TRAINING_SCREEN_STATUS_ROW, TRAINING_SCREEN_LAST_ROW);
    training_screen_draw_header();
    training_screen_draw_speed_band();
  } else if (event == TRAINING_EVENT_END) {
    keyer_stop();
    buttons_set_enter_enabled(true);
    /* Drops a press held across END, so its repeats cannot step the selector (D-T43). */
    buttons_set_tap_mode(false);
    training_screen_draw_header();
    training_screen_draw_end();
  }
}

/*
 * A long next ends the item (D-T57). A half-keyed character is dropped up to its CHAR_GAP. With an empty pattern the
 * drop flag stays off, or it would drop the first character of the next item.
 */
static void tx_skip_item(void) {
  if (training_skip() != TRAINING_CHECK_FAILED) {
    return;
  }
  if (tx_pattern != MORSE_PATTERN_EMPTY) {
    sending_is_dropping = true;
  }
  tx_pattern = MORSE_PATTERN_EMPTY;
  tx_is_word_gap_armed = false;
  tx_draw_input();
}

/* The start screen and the end screen act; in a session only the skip acts (ui-ux.md sections 5.16.4, 5.20, 6.9). */
bool sending_handle(button_event_t event) {
  const training_phase_t phase = training_phase();
  training_select_action_t action;

  if ((phase != TRAINING_PHASE_SELECT) && (phase != TRAINING_PHASE_END)) {
    if (event == (BUTTON_EVENT_NEXT | BUTTON_EVENT_LONG_FLAG)) {
      tx_skip_item();
    }
    return false;
  }
  action = training_screen_select_input(event);
  if (action == TRAINING_SELECT_LEAVE) {
    return true;
  }
  if (action == TRAINING_SELECT_START) {
    rng_mix(tick_now());
    tx_start_session();
    training_screen_clear_rows(TRAINING_SCREEN_STATUS_ROW, TRAINING_SCREEN_LAST_ROW);
    /* The start screen header already shows the start pause of the selected level (D-T42 (4)). */
    tx_draw_input();
  }
  return false;
}

_Static_assert((TRAINING_PHASE_ITEM == (TRAINING_PHASE_GAP + 1U)) &&
                   (TRAINING_PHASE_RESULT == (TRAINING_PHASE_GAP + 2U)),
               "GAP, ITEM and RESULT must be one range");

void sending_leave(void) {
  /* The keyer runs only in GAP, ITEM and RESULT (D-T40). */
  if ((uint8_t)(training_phase() - TRAINING_PHASE_GAP) <= (uint8_t)(TRAINING_PHASE_RESULT - TRAINING_PHASE_GAP)) {
    keyer_stop();
    buttons_set_enter_enabled(true);
  }
  training_stop();
}
