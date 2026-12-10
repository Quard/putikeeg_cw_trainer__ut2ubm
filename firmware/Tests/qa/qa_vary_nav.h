/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QA_VARY_NAV_H
#define QA_VARY_NAV_H

/*
 * QA drivers of the Vary Speed screen and its sessions through the real menu (references/internal/ui-ux.md 5.22 and
 * 9.10, training_spec.md 24.4 to 24.6). A tracker runs the model of qa/qa_vary_model.h beside the session. The modes
 * mix the RNG with the tick at each input that acts (receiving.c, sending.c), so every input of these drivers that
 * acts also mixes the model. After every main-loop pass, the tracker checks:
 * - a new item: its text and speed equal the model, and the header VHDR of 9.10;
 * - a GAP: the speed of the next item equals the model, the header, and in TX one keyer_start() at that speed in the
 *   same pass (D-T116);
 * - a retry: the same speed, no keyer_start();
 * - every player_start(): the item text, the item speed and the RX Eff. Speed setting (D-T114, D-T115).
 * Include it once per executable, instead of support/training_harness.h.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "cw/morse.h"
#include "koch/keyboard.h"
#include "koch/koch.h"
#include "menu_internal.h"
#include "modes/training.h"
#include "qa/qa_vary_model.h"
#include "support/training_harness.h"

#define QVN_CMD_PROGRAM 2U
#define QVN_CMD_ERASE 3U
#define QVN_PROBE_MS 40U
#define QVN_ROW_MODE 1U
#define QVN_ROW_CHARS 2U
#define QVN_ROW_TYPE 3U
#define QVN_ROW_LENGTH 4U
#define QVN_ROW_VARY 5U

/* ---------- Navigation ---------- */

static inline void qvn_step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static inline void qvn_steps(button_event_t event, unsigned count) {
  unsigned index;
  for (index = 0U; index < count; ++index) {
    qvn_step(event);
  }
}

/* Power-on with RX level @p rx_level at RX Speed and TX level @p tx_level at TX Speed (both 0: an empty EEPROM). */
static inline void qvn_power_on(uint16_t rx_level, uint16_t tx_level) {
  fake_iap_reset();
  if ((rx_level != 0U) || (tx_level != 0U)) {
    progress_fixture_write(PROGRESS_MODE_RECEIVING, 32U, rx_level);
    progress_fixture_add(PROGRESS_MODE_SENDING, 20U, tx_level);
  }
  harness_power_on();
  fake_koch_item_reset();
}

/* FTL, then VSL and VCFG of ui-ux.md 9.10: the main menu row 3, enter, next, enter. */
static inline void qvn_open_vary(void) {
  qvn_steps(BUTTON_EVENT_NEXT, 2U);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
}

static inline bool qvn_is_list_at(uint8_t cursor) {
  const row_text_t title = {0, "Free Training", true};
  return (menu_screen() == MENU_SCREEN_LIST) && (menu_node() == MENU_NODE_FREE_TRAINING) && (menu_cursor() == cursor) &&
         row_matches(0, 0, 127, &title, 1U) && menu_row_is(1, "Callsigns", NULL, cursor == 0U) &&
         menu_row_is(2, "Vary Speed", NULL, cursor == 1U) && body_off(3, 7);
}

/*
 * From the focus on Start: the edit mode of row @p row, the value index @p value (Length: the Length), and the focus
 * back on Start. Mode, Chars and Content Type are reached with next, Length and Vary Length with prev (the rows
 * exist only with Random).
 */
static inline void qvn_set(uint8_t row, uint8_t value) {
  const bool is_up = row <= QVN_ROW_TYPE;
  const unsigned moves = is_up ? row : (unsigned)(QVN_ROW_VARY + 1U - row);
  const uint8_t low = (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MIN : 0U;
  const uint8_t high = (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MAX : 1U;
  qvn_steps(is_up ? BUTTON_EVENT_NEXT : BUTTON_EVENT_PREV, moves);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_steps(BUTTON_EVENT_PREV, (unsigned)(high - low));
  qvn_steps(BUTTON_EVENT_NEXT, (unsigned)(value - low));
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_steps(is_up ? BUTTON_EVENT_PREV : BUTTON_EVENT_NEXT, moves);
}

/* All values of the screen, in an order where a Mode step does not undo the Length. */
static inline void qvn_configure(bool is_tx, bool is_full, bool is_callsigns, uint8_t length, bool is_vary_off) {
  qvn_set(QVN_ROW_MODE, is_tx ? 1U : 0U);
  qvn_set(QVN_ROW_CHARS, is_full ? 1U : 0U);
  qvn_set(QVN_ROW_TYPE, 0U);
  qvn_set(QVN_ROW_LENGTH, length);
  qvn_set(QVN_ROW_VARY, is_vary_off ? 1U : 0U);
  if (is_callsigns) {
    qvn_set(QVN_ROW_TYPE, 1U);
  }
}

/* The shape that FT-17 gives for these values (typed from the rule, not from the code). */
static inline uint8_t qvn_shape(bool is_callsigns, uint8_t length, bool is_vary_off) {
  if (is_callsigns) {
    return QVM_SHAPE_CALLSIGNS;
  }
  return (uint8_t)(length | (is_vary_off ? 0U : QVM_SHAPE_VARY_LENGTH));
}

/* ---------- Header ---------- */

/* VHDR of 9.10: "<m> <w>/<e>", blanks to column 9, "Vary Speed", blanks, "<i>/20" ending in column 24. */
static inline void qvn_header_text(char* out, const char* mode, unsigned w, unsigned e, unsigned item) {
  char speed[12];
  char number[12];
  const int speed_length = snprintf(speed, sizeof(speed), "%u/%u", w, e);
  const int number_length = snprintf(number, sizeof(number), "%u/20", item);
  memset(out, ' ', 25U);
  out[25] = '\0';
  memcpy(out, mode, 2U);
  memcpy(&out[3], speed, (size_t)speed_length);
  memcpy(&out[9], "Vary Speed", 10U);
  memcpy(&out[25 - number_length], number, (size_t)number_length);
}

/* ---------- Session tracker ---------- */

typedef struct {
  qvm_session_t model;
  bool is_rx;
  uint8_t eff_setting;
  training_phase_t phase;
  uint8_t item_number;
  size_t player_starts;
  size_t keyer_starts;
  unsigned mismatches;
  unsigned header_checks;
  unsigned gap_restarts;
  unsigned player_checks;
} qvn_tracker_t;

static qvn_tracker_t qvn;

static inline void qvn_fail(const char* what) {
  if (qvn.mismatches < 8U) {
    fprintf(stderr, "tracker: %s at item %u (phase %u, t %u): engine '%s' %u, model '%s' %u\n", what,
            qvn.model.item_number, (unsigned)training_phase(), (unsigned)harness_now, (const char*)training_item_text(),
            (unsigned)training_item_wpm(), qvn.model.text, qvn.model.speed);
  }
  ++qvn.mismatches;
}

/* The shown item number of the model: the next item in GAP, item 20 at END. */
static inline unsigned qvn_shown_item(void) {
  return (training_phase() == TRAINING_PHASE_GAP) ? qvn.model.item_number + 1U : qvn.model.item_number;
}

static inline bool qvn_header_is_model(void) {
  char text[26];
  const unsigned w = qvn.model.speed;
  const unsigned e = (qvn.eff_setting < w) ? qvn.eff_setting : w;
  qvn_header_text(text, qvn.is_rx ? "RX" : "TX", w, e, qvn_shown_item());
  ++qvn.header_checks;
  if (!hdr(text)) {
    fprintf(stderr, "expected header '%s'\n", text);
    return false;
  }
  return true;
}

static inline void qvn_check_player(void) {
  if (fake_player_start_count() == qvn.player_starts) {
    return;
  }
  qvn.player_starts = fake_player_start_count();
  ++qvn.player_checks;
  if ((fake_player_last_wpm() != qvn.model.speed) || (fake_player_last_eff_wpm() != qvn.eff_setting) ||
      (strcmp(fake_player_last_text(), qvn.model.text) != 0)) {
    qvn_fail("player_start");
  }
}

/* The checks of the file comment, after one pass or one input. */
static inline void qvn_observe(void) {
  const training_phase_t phase = training_phase();
  if (!training_is_vary_speed()) {
    return;
  }
  const uint8_t number = training_item_number();
  const bool is_new_item = (phase == TRAINING_PHASE_ITEM) && (number != qvn.item_number);
  const bool is_gap = (phase == TRAINING_PHASE_GAP) && (qvn.phase == TRAINING_PHASE_RESULT);
  const bool is_retry = (phase == TRAINING_PHASE_ITEM) && (qvn.phase == TRAINING_PHASE_RESULT) && !is_new_item;

  if (is_gap) {
    qvm_session_next(&qvn.model);
  }
  if (is_new_item) {
    qvm_session_item(&qvn.model);
    if ((strcmp((const char*)training_item_text(), qvn.model.text) != 0) || (number != qvn.model.item_number)) {
      qvn_fail("item text");
    }
  }
  if ((phase >= TRAINING_PHASE_GAP) && (phase <= TRAINING_PHASE_END) && (training_item_wpm() != qvn.model.speed)) {
    qvn_fail("item speed");
  }
  if (!qvn.is_rx) {
    if (fake_keyer_start_count() != qvn.keyer_starts) {
      if (!is_gap || (fake_keyer_start_count() != qvn.keyer_starts + 1U) ||
          (fake_keyer_last_wpm() != qvn.model.speed) || (fake_keyer_last_eff_wpm() != qvn.eff_setting)) {
        qvn_fail("keyer_start");
      }
      ++qvn.gap_restarts;
      qvn.keyer_starts = fake_keyer_start_count();
    } else if (is_gap) {
      qvn_fail("no keyer_start at the GAP");
    }
  }
  if (is_retry && !qvn_header_is_model()) {
    qvn_fail("header at a retry");
  }
  if ((is_gap || is_new_item || ((phase == TRAINING_PHASE_END) && (qvn.phase != TRAINING_PHASE_END))) &&
      !qvn_header_is_model()) {
    qvn_fail("header");
  }
  qvn_check_player();
  qvn.phase = phase;
  qvn.item_number = number;
}

static inline void qvn_pass(void) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_pass();
  qvn_observe();
}

static inline bool qvn_run_to(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (guard < 30000U); ++guard) {
    qvn_pass();
  }
  return TEST_ASSERT_EQUAL(phase, training_phase());
}

/* An input that acts in the session: the mode mixes the RNG with the tick of the event, so the model does too. */
static inline void qvn_act(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  qvm_mix(harness_now);
  harness_event(event);
  qvn_observe();
}

/* An input that does not mix (the TX skip, inputs outside the session). */
static inline void qvn_input(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
  qvn_observe();
}

/*
 * The enter press on Start at the time @p time: the entry seeds the RNG with that tick (24.5, FT-17). Starts the
 * model with the shape, the count and the top speed, and checks the start: phase GAP, the speed of item 1, the
 * header 1/20, and in TX one keyer_start() at that speed.
 */
static inline void qvn_start(uint16_t time, uint8_t shape, uint8_t count) {
  const size_t keyer_before = fake_keyer_start_count();
  memset(&qvn, 0, sizeof(qvn));
  harness_set_time(time);
  qvm_seed(time);
  harness_event(BUTTON_EVENT_ENTER);
  qvn.is_rx = training_mode() == TRAINING_MODE_RECEIVING;
  qvn.eff_setting = (uint8_t)settings_get(qvn.is_rx ? SETTINGS_ID_RX_EFF_WPM : SETTINGS_ID_TX_EFF_WPM);
  qvm_session_start(&qvn.model, shape, count, settings_get(qvn.is_rx ? SETTINGS_ID_RX_WPM : SETTINGS_ID_TX_WPM));
  qvn.phase = training_phase();
  qvn.item_number = training_item_number();
  qvn.player_starts = fake_player_start_count();
  qvn.keyer_starts = fake_keyer_start_count();
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT(training_is_vary_speed());
  TEST_ASSERT_EQUAL(qvn.model.speed, training_item_wpm());
  TEST_ASSERT(qvn_header_is_model());
  if (!qvn.is_rx) {
    TEST_ASSERT_EQUAL(keyer_before + 1U, fake_keyer_start_count());
    TEST_ASSERT_EQUAL(qvn.model.speed, fake_keyer_last_wpm());
    TEST_ASSERT_EQUAL(qvn.eff_setting, fake_keyer_last_eff_wpm());
  }
}

/* ---------- RX answers through the group keyboard ---------- */

static const button_event_t qvn_group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

/* The taps from the whole set down to the pick of @p character; each tap acts, so each mixes. */
static inline void qvn_pick(char character) {
  uint8_t target = 0xFFU;
  uint8_t index;
  unsigned guard;
  for (index = 0U; index < keyboard_count(); ++index) {
    if (keyboard_char(index) == character) {
      target = index;
    }
  }
  if (!TEST_ASSERT(target != 0xFFU)) {
    return;
  }
  for (guard = 0U; guard < KEYBOARD_DEPTH_MAX; ++guard) {
    uint8_t group;
    for (group = 0U; group < KEYBOARD_GROUP_COUNT; ++group) {
      const uint8_t first = keyboard_group_first(group);
      if ((target >= first) && (target < (uint8_t)(first + keyboard_group_size(group)))) {
        break;
      }
    }
    if (!TEST_ASSERT(group < KEYBOARD_GROUP_COUNT)) {
      return;
    }
    qvn_act(qvn_group_taps[group]);
    if (keyboard_depth() == 0U) {
      return;
    }
  }
}

/* A character of the set that is not @p character. */
static inline char qvn_other_char(char character) {
  return (keyboard_char(0U) == character) ? keyboard_char(1U) : keyboard_char(0U);
}

static inline void qvn_rx_pick_text(bool is_wrong_first) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    qvn_pick(((index == 0U) && is_wrong_first) ? qvn_other_char(item[0]) : item[index]);
  }
}

/* ---------- TX keying through the fake keyer ---------- */

/* One keyer event, read in the next pass. An element in ITEM mixes the RNG with the tick of that pass. */
static inline void qvn_key_event(keyer_event_t event, bool does_mix) {
  fake_keyer_push_event(event);
  harness_set_time((uint16_t)(harness_now + 1U));
  if (does_mix) {
    qvm_mix(harness_now);
  }
  harness_pass();
  qvn_observe();
}

static inline void qvn_key_char(char character) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    qvn_key_event((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT, true);
  }
  qvn_key_event(KEYER_EVENT_CHAR_GAP, false);
}

static inline void qvn_tx_key_text(bool is_wrong_first) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    if ((index == 0U) && is_wrong_first) {
      qvn_key_char((item[0] == 'E') ? 'T' : 'E');
      return;
    }
    qvn_key_char(item[index]);
  }
}

/* ---------- Leave checks ---------- */

static inline bool qvn_has_no_iap_write(void) {
  return (fake_iap_command_count(QVN_CMD_PROGRAM) == 0U) && (fake_iap_command_count(QVN_CMD_ERASE) == 0U);
}

/*
 * After a leave to the Free Training list (cursor on Vary Speed): tap mode off (a menu/back press acts while it is
 * held) and enter enabled (a P3.2 closure opens the list item again). Ends on the Vary Speed screen.
 */
static inline bool qvn_is_leave_clean(void) {
  bool is_ok = qvn_is_list_at(1U) && (training_phase() == TRAINING_PHASE_IDLE) && !fake_player_is_running() &&
               !fake_keyer_is_running();
  harness_pins_for(BUTTON_BIT_MENU, QVN_PROBE_MS);
  is_ok = is_ok && (menu_screen() == MENU_SCREEN_LIST) && (menu_node() == MENU_NODE_MAIN) && (menu_cursor() == 2U);
  harness_pins_for(0U, QVN_PROBE_MS);
  qvn_step(BUTTON_EVENT_ENTER);
  is_ok = is_ok && qvn_is_list_at(0U);
  qvn_step(BUTTON_EVENT_NEXT);
  harness_pins_for(BUTTON_BIT_ENTER, QVN_PROBE_MS);
  is_ok = is_ok && (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE);
  harness_pins_for(0U, QVN_PROBE_MS);
  if (!is_ok) {
    fprintf(stderr, "leave: the list, tap mode or enter state is wrong\n");
  }
  return is_ok;
}

#endif /* QA_VARY_NAV_H */
