/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "modes/free_training.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "buttons/buttons.h"
#include "callsign/callsign.h"
#include "callsign/callsign_portable.h"
#include "gfx/gfx.h"
#include "koch/koch.h"
#include "lcd/lcd_fb.h"
#include "mcu/compiler.h"
#include "modes/receiving.h"
#include "modes/sending.h"
#include "modes/training.h"
#include "progress/progress.h"
#include "settings/settings.h"
#include "training_screen_internal.h"

/* The Mode value goes to progress_level() as it is, with the speed of its own mode (FT-3). */
#if (TRAINING_MODE_RECEIVING != PROGRESS_MODE_RECEIVING) || (TRAINING_MODE_SENDING != PROGRESS_MODE_SENDING)
#error "The training modes must equal the progress modes"
#endif
#define FT_SPEED_ID(mode) ((settings_id_t)(SETTINGS_ID_RX_WPM + (uint8_t)(2U * (mode))))
_Static_assert((FT_SPEED_ID(TRAINING_MODE_RECEIVING) == SETTINGS_ID_RX_WPM) &&
                   (FT_SPEED_ID(TRAINING_MODE_SENDING) == SETTINGS_ID_TX_WPM),
               "each mode must read its own speed");
/* PROGRESS_WPM_MIN is the settings minimum of RX Speed and TX Speed, so every top speed has an item speed (24.2). */
_Static_assert(TRAINING_VARY_WPM_MIN == PROGRESS_WPM_MIN, "the lowest item speed must be the lowest speed setting");

/*
 * Configuration screens of ui-ux.md sections 5.21.2, 5.22.2 and 5.23. The focus is the row number of a value row, or
 * FT_FOCUS_START. Callsigns has the rows Mode, Chars and Portable, Vary Speed all six.
 */
#define FT_MODE_ROW 1U
#define FT_CHARS_ROW 2U
#define FT_TYPE_ROW 3U
#define FT_LENGTH_ROW 4U
#define FT_VARY_ROW 5U
#define FT_PORTABLE_ROW 6U           /* the Portable row of Vary Speed (D-T172) */
#define FT_CALLSIGNS_PORTABLE_ROW 3U /* the Portable row of Callsigns */
#define FT_FOCUS_START TRAINING_SCREEN_LAST_ROW
#define FT_FLAG_EDIT 0x01U
#define FT_FLAG_MESSAGE 0x02U
#define FT_TITLE_ROW 0U
#define FT_MESSAGE_ROW 4U
#define FT_MESSAGE_LAST_ROW 5U
/* Section 4.3: a value ends in column 22, and '>' is in column 24. */
#define FT_VALUE_END_COLUMN 23U
#define FT_LAST_COLUMN 24U
#define FT_GRID_X 2U
#define FT_ROW_HEIGHT GFX_FONT_5X8_HEIGHT
#define FT_BAND_HEIGHT 7

static const MEM_CODE char ft_text_callsigns[] = "Callsigns";
static const MEM_CODE char ft_text_vary_speed[] = "Vary Speed";
static const MEM_CODE char ft_text_mode[] = "Mode";
static const MEM_CODE char ft_text_chars[] = "Chars";
static const MEM_CODE char ft_text_type[] = "Content Type";
static const MEM_CODE char ft_text_length[] = "Length";
static const MEM_CODE char ft_text_vary[] = "Vary Length";
static const MEM_CODE char ft_text_portable[] = "Portable";
static const MEM_CODE char ft_text_rx[] = "RX";
static const MEM_CODE char ft_text_tx[] = "TX";
static const MEM_CODE char ft_text_learned[] = "Learned L";
static const MEM_CODE char ft_text_full[] = "Full";
static const MEM_CODE char ft_text_random[] = "Random";
static const MEM_CODE char ft_text_on[] = "On";
static const MEM_CODE char ft_text_off[] = "Off";
/* A row that the content type does not use (UX-94). */
static const MEM_CODE char ft_text_dash[] = "-";
static const MEM_CODE char ft_text_start[] = "Start";

/*
 * Per field, the rows of Vary Speed from Mode: the label, and the column of '<'. That is 21 - fw, and 13 for Content
 * Type (UX-95). The Portable row of Callsigns uses the Portable field (ft_field()).
 */
static const char MEM_CODE* const MEM_CODE ft_labels[] = {ft_text_mode,   ft_text_chars, ft_text_type,
                                                          ft_text_length, ft_text_vary,  ft_text_portable};
static const MEM_CODE uint8_t ft_marker_columns[] = {19U, 7U, 13U, 20U, 18U, 18U};
/* The texts of the values 0 and 1 of each field. Learned gets its level, and Length is a number. */
static const char MEM_CODE* const MEM_CODE ft_value_texts[] = {
    ft_text_rx, ft_text_tx, ft_text_learned, ft_text_full, ft_text_random, ft_text_callsigns,
    NULL,       NULL,       ft_text_on,      ft_text_off,  ft_text_off,    ft_text_on,
};
/*
 * Centered rows of 25 cells: column (25 - n) / 2 (ui-ux.md 5.21.2, 5.21.3). Every cell is written, so a redraw
 * changes no byte. UX-87: L25 is the first shown level whose learned characters hold the digit 0 (D-T77).
 */
static const MEM_CODE char ft_row_start[] = "          Start          ";
static const MEM_CODE char ft_row_no_digit[] = "  No digit learned yet   ";
static const MEM_CODE char ft_row_way_out[] = "  Use Full or reach L25  ";
/*
 * UX-109: the slash message is the digit message with these cells. L34 is the first shown level whose learned
 * characters hold '/' (D-T170).
 */
#define FT_SLASH_COLUMN 5U
#define FT_SLASH_LEVEL_COLUMN 21U
static const MEM_CODE char ft_text_slash[] = "slash";
static const MEM_CODE char ft_text_slash_level[] = "34";

/*
 * The values of both programs stay until a power-off (D-T75, FT-13). Callsigns uses the slots 0-2, Vary Speed the
 * slots 3-8, one per row from Mode. The start-up value 0 gives RX, Learned, Random, Length not set, Vary Length On
 * and Portable Off. Length holds 3..8 once set.
 */
_Static_assert((TRAINING_MODE_RECEIVING == 0U) && (TRAINING_MODE_SENDING == 1U), "the Mode value is its value index");
_Static_assert((FREE_TRAINING_PROGRAM_CALLSIGNS == 0U) && (FREE_TRAINING_PROGRAM_VARY_SPEED == 1U),
               "the program picks its first value slot");
#define FT_VARY_FIRST_SLOT 3U
#define FT_SLOT(row) ((uint8_t)((uint8_t)(ft_program * FT_VARY_FIRST_SLOT) + (uint8_t)((row) - 1U)))
#define FT_VARY_SLOT(row) ((uint8_t)(FT_VARY_FIRST_SLOT + (row) - 1U))
#define FT_VALUE_SLOTS (FT_VARY_FIRST_SLOT + FT_PORTABLE_ROW)
_Static_assert(FT_VARY_FIRST_SLOT == FT_CALLSIGNS_PORTABLE_ROW, "the Callsigns rows end at the Vary Speed slots");
#define FT_LENGTH_MIN TRAINING_VARY_LENGTH_MIN
#define FT_LENGTH_MAX KOCH_WORD_LEN_MAX
_Static_assert(FT_LENGTH_MAX <= TRAINING_VARY_LENGTH_MASK, "Length goes to the shape as it is");
static MEM_XDATA uint8_t ft_values[FT_VALUE_SLOTS];
/* The program of the last free_training_enter() (FT-12). */
static MEM_XDATA uint8_t ft_program;
/* Screen state (FT-1, FT-15): the focus and the FT_FLAG_* bits. */
static MEM_XDATA uint8_t ft_focus;
static MEM_XDATA uint8_t ft_flags;
/* Work values in xdata, so the calls below need no internal RAM to keep them. */
/* The row that a draw helper draws, the new focus of a focus step, or the character count of a start action. */
static MEM_XDATA uint8_t ft_row;
/*
 * The shape of a start action, a value, the last focus row, the band column of ft_draw_row(), the column of
 * ft_put_label(), or the Content Type value of a '-' row in ft_compose_value().
 */
static MEM_XDATA uint8_t ft_work;
#define FT_NO_BAND 0xFFU

static bool ft_is_receiving(void) { return ft_values[FT_SLOT(FT_MODE_ROW)] == TRAINING_MODE_RECEIVING; }

/* With Content Type Callsigns, Length and Vary Length show '-' and are not focus places (D-T109). */
static bool ft_has_callsign_content(void) {
  if (ft_values[FT_VARY_SLOT(FT_TYPE_ROW)] == 0U) {
    return false;
  }
  return true;
}

/* The Portable value of the program: 0 is Off, 1 is On (C-25). */
static uint8_t ft_portable(void) {
  if (ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED) {
    return ft_values[FT_VARY_SLOT(FT_PORTABLE_ROW)];
  }
  return ft_values[FT_CALLSIGNS_PORTABLE_ROW - 1U];
}

/* The table index of the row ft_row: the row of Vary Speed from Mode. */
static uint8_t ft_field(void) {
  if ((ft_program != FREE_TRAINING_PROGRAM_VARY_SPEED) && (ft_row == FT_CALLSIGNS_PORTABLE_ROW)) {
    return FT_PORTABLE_ROW - 1U;
  }
  return (uint8_t)(ft_row - 1U);
}

/* The value of the row ft_row: a value index, or the Length. */
static uint8_t ft_value(void) { return ft_values[FT_SLOT(ft_row)]; }

static uint8_t ft_value_min(void) { return (ft_row == FT_LENGTH_ROW) ? FT_LENGTH_MIN : 0U; }

static uint8_t ft_value_max(void) { return (ft_row == FT_LENGTH_ROW) ? FT_LENGTH_MAX : 1U; }

/* The earned level of the Mode at the speed of that mode, from the progress image in RAM (UX-86). */
static uint16_t ft_level(void) {
  return progress_level(ft_values[FT_SLOT(FT_MODE_ROW)],
                        (uint8_t)settings_get(FT_SPEED_ID(ft_values[FT_SLOT(FT_MODE_ROW)])));
}

/* FT-14 (D-T155): the Koch word length of the last word level at or below the level of the Mode, at least 3. */
static void ft_set_default_length(void) {
  uint16_t level = ft_level();

  while ((level != 0U) && (koch_kind(level) == KOCH_KIND_CHAR)) {
    --level;
  }
  ft_work = koch_word_length(level, (uint8_t)settings_get(SETTINGS_ID_MAX_WORD_LEN));
  if (ft_work < FT_LENGTH_MIN) {
    ft_work = FT_LENGTH_MIN;
  }
  ft_values[FT_VARY_SLOT(FT_LENGTH_ROW)] = ft_work;
}

/* FT-3: Learned is capped at the 40 word characters, so no prosign is in the set. */
static uint8_t ft_char_count(void) {
  uint8_t count = KOCH_WORD_ALPHABET_MAX;

  if (ft_values[FT_SLOT(FT_CHARS_ROW)] == 0U) {
    count = koch_learned_count(ft_level());
    if (count > KOCH_WORD_ALPHABET_MAX) {
      count = KOCH_WORD_ALPHABET_MAX;
    }
  }
  return count;
}

/*
 * Moves the value in training_screen_text to the end at column 22 in a row of 25 cells and blanks the other cells.
 * Every cell of the row is then written, so a redraw of the same row changes no byte. The copy runs from the right,
 * because the value only moves right.
 */
static void ft_place_value(void) {
  uint8_t length = 0U;
  uint8_t column;
  uint8_t index = TRAINING_SCREEN_COLUMNS;
  char character;

  while (training_screen_text[length] != '\0') {
    ++length;
  }
  column = (uint8_t)(FT_VALUE_END_COLUMN - length);
  training_screen_text[TRAINING_SCREEN_COLUMNS] = '\0';
  do {
    --index;
    character = ' ';
    if ((index >= column) && ((uint8_t)(index - column) < length)) {
      character = training_screen_text[(uint8_t)(index - column)];
    }
    training_screen_text[index] = character;
  } while (index != 0U);
}

/* Writes @p label over the cells of the row in training_screen_text from the column ft_work. */
static void ft_put_label(const char MEM_CODE* label) {
  uint8_t index;

  for (index = 0U; label[index] != '\0'; ++index) {
    training_screen_text[(uint8_t)(ft_work + index)] = label[index];
  }
}

/*
 * The band of the row ft_row from the band column ft_work to x 127: LCD_PIXEL_INVERT on y 8r+1 to 8r+7 turns the
 * normal text into inverted text on the band, and LCD_PIXEL_OFF clears the gap line y 8r (ui-ux.md UX-2). Column 0
 * gives x 0; an edit band starts one pixel before the cell of '<'.
 */
static void ft_fill_band(uint8_t color) {
  uint8_t x = 0U;
  uint8_t y = (uint8_t)(ft_row * FT_ROW_HEIGHT);
  uint8_t height = 1U;

  if (ft_work != 0U) {
    x = (uint8_t)((uint8_t)(ft_work * GFX_FONT_5X8_WIDTH) + (FT_GRID_X - 1U));
  }
  if (color == LCD_PIXEL_INVERT) {
    ++y;
    height = FT_BAND_HEIGHT;
  }
  gfx_fill_rect((int16_t)x, (int16_t)y, (int16_t)(uint8_t)(LCD_WIDTH - x), (int16_t)height, color);
}

/* The value text of the row ft_row in training_screen_text (ui-ux.md 5.21.2, 5.22.2, 5.23.2, 5.23.3). */
static void ft_compose_value(void) {
  training_screen_compose();
  /*
   * Only Vary Speed has rows from FT_LENGTH_ROW. A row that the content type does not use shows '-' (UX-94, D-T172):
   * Length and Vary Length with Callsigns (value 1), Portable with Random (value 0).
   */
  ft_work = (ft_row == FT_PORTABLE_ROW) ? 0U : 1U;
  if ((ft_row >= FT_LENGTH_ROW) && (ft_values[FT_VARY_SLOT(FT_TYPE_ROW)] == ft_work)) {
    training_screen_append(ft_text_dash);
  } else if (ft_row == FT_LENGTH_ROW) {
    training_screen_append_u16(ft_value());
  } else {
    training_screen_append(ft_value_texts[(uint8_t)((uint8_t)(ft_field() * 2U) + ft_value())]);
    if ((ft_row == FT_CHARS_ROW) && (ft_value() == 0U)) {
      training_screen_append_u16(koch_shown_level(ft_level()));
    }
  }
}

/*
 * D-T102: the row ft_row as a list row of ui-ux.md 5.2, or with a value in edit mode of 5.4. A row without the focus
 * writes each cell once with its final pixels, so its redraw changes no byte; ft_move_focus() clears the margins of
 * a row that loses the focus. A row with the focus gets the band: x 0-127 in browse mode, from the cell before '<' in
 * edit mode.
 */
static void ft_draw_row(void) {
  ft_compose_value();
  ft_place_value();
  ft_work = 0U;
  ft_put_label(ft_labels[ft_field()]);
  ft_work = FT_NO_BAND;
  if (ft_focus == ft_row) {
    ft_work = 0U;
    if ((ft_flags & FT_FLAG_EDIT) != 0U) {
      ft_work = ft_marker_columns[ft_field()];
      /* A marker shows where a step can change the value (UX-4). */
      if (ft_value() > ft_value_min()) {
        training_screen_text[ft_work] = '<';
      }
      if (ft_value() < ft_value_max()) {
        training_screen_text[FT_LAST_COLUMN] = '>';
      }
    }
    /* A row with the focus changes at each redraw, so a clear costs no extra dirty page. */
    training_screen_clear_rows(ft_row, ft_row);
  }
  training_screen_draw_text(ft_row, 0U, training_screen_text);
  if (ft_work != FT_NO_BAND) {
    ft_fill_band(LCD_PIXEL_INVERT);
    ft_fill_band(LCD_PIXEL_OFF);
  }
}

/* The title bar of ui-ux.md 5.1: the program name. It never changes, so only an opening draws it, after a clear. */
static void ft_draw_title(void) {
  gfx_fill_rect(0, 0, (int16_t)LCD_WIDTH, (int16_t)FT_ROW_HEIGHT, LCD_PIXEL_ON);
  (void)gfx_draw_text((int16_t)FT_GRID_X, 0,
                      (ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED) ? ft_text_vary_speed : ft_text_callsigns,
                      GFX_TEXT_INVERTED);
}

/*
 * ui-ux.md 5.21.3 and 5.23.4; Vary Speed shows it in place of the '-' rows (UX-97). The text follows the Portable
 * value: a Portable step clears the message, so the value is the one of the blocked start (C-26).
 */
static void ft_draw_message(void) {
  training_screen_compose();
  training_screen_append(ft_row_no_digit);
  if (ft_portable() != 0U) {
    ft_work = FT_SLASH_COLUMN;
    ft_put_label(ft_text_slash);
  }
  training_screen_draw_text(FT_MESSAGE_ROW, 0U, training_screen_text);
  training_screen_compose();
  training_screen_append(ft_row_way_out);
  if (ft_portable() != 0U) {
    ft_work = FT_SLASH_LEVEL_COLUMN;
    ft_put_label(ft_text_slash_level);
  }
  training_screen_draw_text(FT_MESSAGE_LAST_ROW, 0U, training_screen_text);
}

/* The Start band of the training start screen with the focus (D-T101), else plain text. */
static void ft_draw_start(void) {
  if (ft_focus == FT_FOCUS_START) {
    training_screen_draw_band(ft_text_start);
  } else {
    training_screen_draw_text(TRAINING_SCREEN_LAST_ROW, 0U, ft_row_start);
  }
}

/*
 * UX-91, UX-99, UX-111: rows 1-7 of the configuration screen. Only the pages whose bytes change get dirty: every part
 * without the focus writes its final pixels once, and the part with the focus changes at each step that redraws it.
 * Rows 4 and 5 are full rows of 25 cells, so a row of Vary Speed also overwrites the message.
 */
static void ft_draw_screen(void) {
  for (ft_row = FT_MODE_ROW;
       ft_row <=
       (uint8_t)((ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED) ? FT_PORTABLE_ROW : FT_CALLSIGNS_PORTABLE_ROW);
       ++ft_row) {
    if (((uint8_t)(ft_row - FT_MESSAGE_ROW) > (FT_MESSAGE_LAST_ROW - FT_MESSAGE_ROW)) ||
        ((ft_flags & FT_FLAG_MESSAGE) == 0U)) {
      ft_draw_row();
    }
  }
  if ((ft_flags & FT_FLAG_MESSAGE) != 0U) {
    ft_draw_message();
  } else if (ft_program != FREE_TRAINING_PROGRAM_VARY_SPEED) {
    training_screen_clear_rows(FT_MESSAGE_ROW, FT_MESSAGE_LAST_ROW);
  }
  ft_draw_start();
}

/* FT-1, C-7, FT-14 (1): each opening has the focus on Start, no edit mode and no message, and a Length. */
static void ft_open(void) {
  ft_focus = FT_FOCUS_START;
  ft_flags = 0U;
  if ((ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED) && (ft_values[FT_VARY_SLOT(FT_LENGTH_ROW)] == 0U)) {
    ft_set_default_length();
  }
}

/* FT-17: TRAINING_VARY_OFF for Callsigns; for Vary Speed the content type, or Length with the Vary Length flag. */
static uint8_t ft_shape(void) {
  if (ft_program != FREE_TRAINING_PROGRAM_VARY_SPEED) {
    return TRAINING_VARY_OFF;
  }
  if (ft_has_callsign_content()) {
    return TRAINING_VARY_CALLSIGNS;
  }
  ft_work = ft_values[FT_VARY_SLOT(FT_LENGTH_ROW)];
  if (ft_values[FT_VARY_SLOT(FT_VARY_ROW)] == 0U) {
    ft_work |= TRAINING_VARY_LENGTH_FLAG;
  }
  return ft_work;
}

/* An opening draws on blank rows: the clear of menu_render() or of the end screen enter (FT-11). */
static void ft_draw_opening(void) {
  ft_draw_title();
  ft_draw_screen();
}

/*
 * D-T170, 28.6: callsign items with Portable Off need a digit, with On also '/'. ft_row holds the character count;
 * with On it also gets the TRAINING_FREE_PORTABLE flag for the session start.
 */
static bool ft_is_callsign_possible(void) {
  if (ft_portable() == 0U) {
    return callsign_is_possible(ft_row);
  }
  ft_row |= TRAINING_FREE_PORTABLE;
  return callsign_portable_is_possible((uint8_t)(ft_row & (uint8_t)~TRAINING_FREE_PORTABLE));
}

/*
 * FT-4, FT-17: a session starts, or the message of UX-87 or UX-109 shows. Only callsign items can block: a Random
 * shape has its Length bits set. A blocked start with the message shown redraws nothing.
 */
static void ft_start(void) {
  ft_work = ft_shape();
  ft_row = ft_char_count();
  if (((ft_work & (uint8_t)~TRAINING_VARY_CALLSIGNS) == 0U) && !ft_is_callsign_possible()) {
    if ((ft_flags & FT_FLAG_MESSAGE) == 0U) {
      ft_flags |= FT_FLAG_MESSAGE;
      ft_draw_message();
    }
    return;
  }
  /* The entry seeds the RNG with the tick of this press, so no rng_mix() follows. */
  if (ft_is_receiving()) {
    receiving_start_free(ft_row, ft_work);
  } else {
    sending_start_free(ft_row, ft_work);
  }
  training_screen_clear_rows(FT_TITLE_ROW, TRAINING_SCREEN_LAST_ROW);
  free_training_render();
}

/*
 * A press wraps; a repeat stops at Mode or Start (UX-84, UX-93, UX-13). The focus places are the rows up to the last
 * place of FT-15, then Start. The row that loses the focus changes anyway, so its clear takes the band and its margins
 * away with no extra dirty page.
 */
static void ft_move_focus(button_event_t event) {
  ft_work = FT_CALLSIGNS_PORTABLE_ROW;
  if (ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED) {
    ft_work = ft_has_callsign_content() ? FT_PORTABLE_ROW : FT_VARY_ROW;
  }
  ft_row = ft_focus;
  if (BUTTON_EVENT_CODE(event) == BUTTON_EVENT_NEXT) {
    if (ft_row == FT_FOCUS_START) {
      if ((event & BUTTON_EVENT_REPEAT_FLAG) != 0U) {
        return;
      }
      ft_row = FT_MODE_ROW;
    } else if (ft_row == ft_work) {
      ft_row = FT_FOCUS_START;
    } else {
      ++ft_row;
      /* Only Vary Speed has rows from FT_LENGTH_ROW: with Callsigns, Content Type is next to Portable (UX-108). */
      if ((ft_row == FT_LENGTH_ROW) && ft_has_callsign_content()) {
        ft_row = FT_PORTABLE_ROW;
      }
    }
  } else if (ft_row == FT_MODE_ROW) {
    if ((event & BUTTON_EVENT_REPEAT_FLAG) != 0U) {
      return;
    }
    ft_row = FT_FOCUS_START;
  } else if (ft_row == FT_FOCUS_START) {
    ft_row = ft_work;
  } else {
    --ft_row;
    if ((ft_row == FT_VARY_ROW) && ft_has_callsign_content()) {
      ft_row = FT_TYPE_ROW;
    }
  }
  if (ft_focus != FT_FOCUS_START) {
    training_screen_clear_rows(ft_focus, ft_focus);
  }
  ft_focus = ft_row;
  ft_draw_screen();
}

/*
 * Edit mode (UX-85, UX-96, FT-16): prev gives the previous value, next the next one, with no wrap; a step at a limit
 * does nothing. A Mode step of Vary Speed sets the Length default of the new mode (FT-14 (2)).
 */
static void ft_step_value(uint8_t code) {
  ft_work = (code == BUTTON_EVENT_NEXT) ? 1U : 0xFFU;
  ft_row = ft_focus;
  ft_work = (uint8_t)(ft_value() + ft_work);
  if ((ft_work < ft_value_min()) || (ft_work > ft_value_max())) {
    return;
  }
  ft_values[FT_SLOT(ft_row)] = ft_work;
  if ((ft_row == FT_MODE_ROW) && (ft_program == FREE_TRAINING_PROGRAM_VARY_SPEED)) {
    ft_set_default_length();
  }
  /*
   * The reason of the message can change with Mode, Chars, Content Type or Portable (UX-87, UX-97, UX-109). The
   * message needs Content Type Callsigns, so no Length or Vary Length step happens while it shows.
   */
  ft_flags &= (uint8_t)~FT_FLAG_MESSAGE;
  ft_draw_screen();
}

/* The configuration screen (UX-84, UX-85). Every event acts at the press; long events do nothing. */
static bool ft_handle_config(button_event_t event) {
  const uint8_t code = BUTTON_EVENT_CODE(event);

  if ((event & BUTTON_EVENT_LONG_FLAG) != 0U) {
    return false;
  }
  if ((ft_flags & FT_FLAG_EDIT) != 0U) {
    if ((code == BUTTON_EVENT_PREV) || (code == BUTTON_EVENT_NEXT)) {
      ft_step_value(code);
    } else {
      ft_flags &= (uint8_t)~FT_FLAG_EDIT;
      ft_draw_screen();
    }
    return false;
  }
  if ((code == BUTTON_EVENT_PREV) || (code == BUTTON_EVENT_NEXT)) {
    ft_move_focus(event);
  } else if (code == BUTTON_EVENT_MENU) {
    return true;
  } else if (ft_focus == FT_FOCUS_START) {
    ft_start();
  } else {
    ft_flags |= FT_FLAG_EDIT;
    ft_draw_screen();
  }
  return false;
}

void free_training_enter(uint8_t program) {
  ft_program = (program == FREE_TRAINING_PROGRAM_VARY_SPEED) ? FREE_TRAINING_PROGRAM_VARY_SPEED
                                                             : FREE_TRAINING_PROGRAM_CALLSIGNS;
  training_stop();
  ft_open();
}

void free_training_render(void) {
  const training_phase_t phase = training_phase();

  if (phase == TRAINING_PHASE_IDLE) {
    ft_draw_opening();
  } else if (ft_is_receiving()) {
    receiving_render();
  } else {
    sending_render();
  }
}

void free_training_poll(void) {
  if (training_phase() == TRAINING_PHASE_IDLE) {
    return;
  }
  if (ft_is_receiving()) {
    receiving_poll();
  } else {
    sending_poll();
  }
}

/*
 * FT-5, FT-6. The end screen handles its events here and never passes them to the session code. A whole-event
 * compare also rejects a repeat.
 */
bool free_training_handle(button_event_t event) {
  const training_phase_t phase = training_phase();

  if (phase == TRAINING_PHASE_IDLE) {
    return ft_handle_config(event);
  }
  if (phase == TRAINING_PHASE_END) {
    if (event == BUTTON_EVENT_MENU) {
      return true;
    }
    if (event == BUTTON_EVENT_ENTER) {
      free_training_leave();
      ft_open();
      training_screen_clear_rows(FT_TITLE_ROW, TRAINING_SCREEN_LAST_ROW);
      ft_draw_opening();
    }
    return false;
  }
  if (ft_is_receiving()) {
    return receiving_handle(event);
  }
  return sending_handle(event);
}

void free_training_leave(void) {
  if (training_phase() == TRAINING_PHASE_IDLE) {
    return;
  }
  if (ft_is_receiving()) {
    receiving_leave();
  } else {
    sending_leave();
  }
}
