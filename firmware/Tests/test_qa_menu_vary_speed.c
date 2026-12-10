/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the Vary Speed configuration screen at the menu seam (references/internal/training_spec.md sections
 * 24.5, 24.7, 24.9 and 24.11: AC-T72 (1) to (7), F13, F17 for the screen, F18, mutants M25 to M31; ui-ux.md 5.22.1 to
 * 5.22.4, 5.22.7 and 9.10: V-216, V-235 to V-246, V-252, V-254). The expected frames are drawn here from the layout of
 * ui-ux.md 5.22.2 and 5.22.3 with the golden font, and every pixel is compared. A model of the screen state (values,
 * focus, edit mode, message) runs beside a random walk of real events: after each event the frame equals the model
 * frame, the dirty pages equal the changed pages (UX-99), and a whole-screen draw gives the same frame. The cases of
 * the first opening after a power-on run in child processes, so each starts from the C start-up values.
 *
 * The default Length follows D-T155 (training_spec.md section 27: AC-T88 to AC-T90, F33 to F37, mutants M53 to M59;
 * ui-ux.md 5.22.2, V-243 and V-265): at a character level it comes from the last word level at or below it. The model
 * of D-T155 here is typed from the spec and calls no Koch function.
 */

#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "callsign/callsign.h"
#include "qa/qa_vary_nav.h"
#include "support/menu_frame.h"

#define RX_WPM 32U /* the default RX Speed */
#define TX_WPM 20U /* the default TX Speed */
#define F_START 7U
/* ui-ux.md 5.23.3: row 6 holds the Portable row, '-' with Random. 0 is Off, 1 is On (C-25). */
#define ROW_PORTABLE 6U
/* V-235 of ui-ux.md 9.13: row 6 holds the Portable row on every opening. */
#define OPEN_PAGES ((uint8_t)(PAGE(0) | PAGE(1) | PAGE(2) | PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6) | PAGE(7)))
#define LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))

/* ---------- Screen model ---------- */

typedef struct {
  uint8_t values[7]; /* by row: Mode, Chars, Content Type, Length (3..8), Vary Length (0 On, 1 Off), Portable */
  uint8_t focus;     /* a row 1..6, or F_START */
  bool is_edit;
  bool has_message;
  uint16_t levels[2]; /* RX at RX Speed, TX at TX Speed */
} screen_t;

static screen_t model_screen;

static const char* const row_labels[7] = {"", "Mode", "Chars", "Content Type", "Length", "Vary Length", "Portable"};
/* The marker field of each row: fw, and 8 for Content Type (UX-95, C-10). Portable has fw 3 (C-28). */
static const int marker_fields[7] = {0, 2, 14, 8, 1, 3, 3};

static bool is_callsign_content(const screen_t* screen) { return screen->values[QVN_ROW_TYPE] != 0U; }

static uint8_t value_min(uint8_t row) { return (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MIN : 0U; }

static uint8_t value_max(uint8_t row) { return (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MAX : 1U; }

/* ---------- Default Length model (D-T155, section 6 of training_spec.md) ---------- */

#define MODEL_FINAL_LEVEL 63U /* KOCH_FINAL_LEVEL for 43 characters (D-T3) */

static bool model_is_char_level(uint16_t level) { return (level < MODEL_FINAL_LEVEL) && ((level % 3U) != 2U); }

/* Section 6: the word length of a word level, 0 at a character level. Max Word Length clamps to 2..8. */
static unsigned model_word_length(uint16_t level, unsigned max_word_len) {
  const unsigned max = (max_word_len < 2U) ? 2U : ((max_word_len > 8U) ? 8U : max_word_len);
  unsigned length;
  if (model_is_char_level(level)) {
    return 0U;
  }
  if (level >= MODEL_FINAL_LEVEL) {
    return max;
  }
  length = 2U + (level / 3U) / 2U;
  return (length < max) ? length : max;
}

/* D-T155: the length level is L at a word level, 3g - 1 at a character level 3g or 3g + 1 (g >= 1), none at 0, 1. */
static unsigned model_default(uint16_t level, unsigned max_word_len) {
  unsigned length = 0U;
  if (!model_is_char_level(level)) {
    length = model_word_length(level, max_word_len);
  } else if (level >= 3U) {
    length = model_word_length((uint16_t)(3U * (level / 3U) - 1U), max_word_len);
  }
  return (length < QVM_LENGTH_MIN) ? QVM_LENGTH_MIN : length;
}

/* D-T108, for AC-T90 only: the word length of L itself, at least 3. */
static unsigned model_old_default(uint16_t level, unsigned max_word_len) {
  const unsigned length = model_word_length(level, max_word_len);
  return (length < QVM_LENGTH_MIN) ? QVM_LENGTH_MIN : length;
}

/* FT-14 with D-T155: the default of the level of @p mode at its speed. */
static uint8_t default_length(const screen_t* screen, uint8_t mode) {
  return (uint8_t)model_default(screen->levels[mode], settings_get(SETTINGS_ID_MAX_WORD_LEN));
}

/* FT-3: Full 40; Learned the learned count of the Mode level, capped at 40. */
static uint8_t char_count(const screen_t* screen) {
  const uint8_t count = koch_learned_count(screen->levels[screen->values[QVN_ROW_MODE]]);
  if (screen->values[QVN_ROW_CHARS] != 0U) {
    return QVM_WORD_CHARS;
  }
  return (count > QVM_WORD_CHARS) ? QVM_WORD_CHARS : count;
}

/* 23.2, 23.3: a digit of the set and an allowed prefix (the model of qa_vary_model.h). */
static bool is_callsign_possible(uint8_t count) {
  char digits[10];
  unsigned index;
  if (qvm_set_chars(count, '0', '9', digits) == 0U) {
    return false;
  }
  for (index = 0U; index < QVM_PREFIX_COUNT; ++index) {
    if (qvm_prefix_allowed(qvm_prefixes[index], count)) {
      return true;
    }
  }
  return false;
}

/* D-T170, 28.6: with Portable On, the set also needs '/'. */
static bool is_start_possible(const screen_t* screen, uint8_t count) {
  if (screen->values[ROW_PORTABLE] == 0U) {
    return is_callsign_possible(count);
  }
  return is_callsign_possible(count) && qvm_in_set('/', count);
}

static void value_text(const screen_t* screen, uint8_t row, char* text, size_t size) {
  const uint8_t value = screen->values[row];
  if (row == ROW_PORTABLE) {
    (void)snprintf(text, size, "%s", !is_callsign_content(screen) ? "-" : ((value == 0U) ? "Off" : "On"));
  } else if ((row >= QVN_ROW_LENGTH) && is_callsign_content(screen)) {
    (void)snprintf(text, size, "-");
  } else if (row == QVN_ROW_MODE) {
    (void)snprintf(text, size, "%s", (value == 0U) ? "RX" : "TX");
  } else if (row == QVN_ROW_CHARS) {
    if (value == 0U) {
      (void)snprintf(text, size, "Learned L%u",
                     (unsigned)koch_shown_level(screen->levels[screen->values[QVN_ROW_MODE]]));
    } else {
      (void)snprintf(text, size, "Full");
    }
  } else if (row == QVN_ROW_TYPE) {
    (void)snprintf(text, size, "%s", (value == 0U) ? "Random" : "Callsigns");
  } else if (row == QVN_ROW_LENGTH) {
    (void)snprintf(text, size, "%u", (unsigned)value);
  } else {
    (void)snprintf(text, size, "%s", (value == 0U) ? "On" : "Off");
  }
}

/* EDIT(r, fw) of 9 and CTEDIT of 9.10: the band from x 106 - 5 fw, the markers that a step can use (UX-4). */
static void expect_edit_row(int r, const char* label, const char* value, int field, bool has_prev, bool has_next) {
  const int band_x = 106 - 5 * field;
  frame_fill(band_x, 8 * r + 1, FRAME_WIDTH - band_x, 7, true);
  frame_text5(FRAME_CELL_X(0), 8 * r, label, false);
  frame_text5(FRAME_CELL_X(23 - (int)strlen(value)), 8 * r, value, true);
  if (has_prev) {
    frame_text5(FRAME_CELL_X(21 - field), 8 * r, "<", true);
  }
  if (has_next) {
    frame_text5(FRAME_CELL_X(24), 8 * r, ">", true);
  }
  frame_fill(band_x, 8 * r, FRAME_WIDTH - band_x, 1, false);
}

/* VCFGP, DASH, VNODIGIT, VNOSLASH, CTEDIT, STARTBTN and STARTTXT of 9.10 and 9.13. */
static void expect_screen(const screen_t* screen) {
  uint8_t row;
  frame_clear();
  frame_title("Vary Speed");
  for (row = QVN_ROW_MODE; row <= ROW_PORTABLE; ++row) {
    char text[20];
    if (screen->has_message && ((row == QVN_ROW_LENGTH) || (row == QVN_ROW_VARY))) {
      continue;
    }
    value_text(screen, row, text, sizeof(text));
    if ((screen->focus == row) && screen->is_edit) {
      expect_edit_row(row, row_labels[row], text, marker_fields[row], screen->values[row] > value_min(row),
                      screen->values[row] < value_max(row));
    } else {
      frame_list_row(row, row_labels[row], text, false, screen->focus == row);
    }
  }
  if (screen->has_message && (screen->values[ROW_PORTABLE] == 0U)) {
    frame_text5(FRAME_CELL_X(2), 32, "No digit learned yet", false);
    frame_text5(FRAME_CELL_X(2), 40, "Use Full or reach L25", false);
  } else if (screen->has_message) {
    frame_text5(FRAME_CELL_X(2), 32, "No slash learned yet", false);
    frame_text5(FRAME_CELL_X(2), 40, "Use Full or reach L34", false);
  }
  if (screen->focus == F_START) {
    frame_fill(47, 57, 35, 7, true);
    frame_text5(FRAME_CELL_X(10), 56, "Start", true);
    frame_fill(47, 56, 35, 1, false);
  } else {
    frame_text5(FRAME_CELL_X(10), 56, "Start", false);
  }
}

static bool screen_is(const screen_t* screen) {
  expect_screen(screen);
  return frame_matches("VCFG") && (menu_screen() == MENU_SCREEN_FREE_TRAINING) &&
         (training_phase() == TRAINING_PHASE_IDLE);
}

/* The frame equals a whole-screen draw of the same state (UX-99): menu_render() over a cleared framebuffer. */
static bool is_whole_draw_equal(void) {
  static uint8_t before[LCD_PAGE_COUNT * LCD_WIDTH];
  uint8_t page;
  bool is_equal = true;
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    memcpy(&before[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
  }
  lcd_fb_clear();
  menu_render();
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    is_equal = is_equal && (memcmp(&before[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH) == 0);
  }
  return is_equal;
}

/* FTLIST and FTLIST2 of 9.9 and 9.10 as full frames. */
static bool list_frame_is(uint8_t cursor) {
  frame_clear();
  frame_title("Free Training");
  frame_list_row(1, "Callsigns", NULL, false, cursor == 0U);
  frame_list_row(2, "Vary Speed", NULL, false, cursor == 1U);
  return frame_matches("FTLIST") && qvn_is_list_at(cursor);
}

/* ---------- Model transitions ---------- */

/* UX-93, UX-108: Length and Vary Length with Random, Portable with Callsigns. */
static bool is_focus_place(const screen_t* screen, uint8_t place) {
  if (place == F_START) {
    return true;
  }
  if (place == ROW_PORTABLE) {
    return is_callsign_content(screen);
  }
  return (place <= QVN_ROW_TYPE) || !is_callsign_content(screen);
}

/* UX-93, UX-108: a press wraps, a repeat stops at Mode or Start; the rows of a '-' are skipped. */
static void model_focus(screen_t* screen, bool is_next, bool is_repeat) {
  uint8_t place = screen->focus;
  do {
    if (is_next) {
      if (place == F_START) {
        if (is_repeat) {
          return;
        }
        place = QVN_ROW_MODE;
      } else {
        place = (place == ROW_PORTABLE) ? F_START : (uint8_t)(place + 1U);
      }
    } else if (place == QVN_ROW_MODE) {
      if (is_repeat) {
        return;
      }
      place = F_START;
    } else {
      place = (place == F_START) ? ROW_PORTABLE : (uint8_t)(place - 1U);
    }
  } while (!is_focus_place(screen, place));
  screen->focus = place;
}

/* UX-96, FT-14 (2), FT-16: no wrap; a Mode step sets the Length default of the new mode; a step clears the message. */
static void model_step(screen_t* screen, bool is_next) {
  const uint8_t row = screen->focus;
  const uint8_t value = screen->values[row];
  if (is_next ? (value >= value_max(row)) : (value <= value_min(row))) {
    return;
  }
  screen->values[row] = (uint8_t)(is_next ? value + 1U : value - 1U);
  if (row == QVN_ROW_MODE) {
    screen->values[QVN_ROW_LENGTH] = default_length(screen, screen->values[QVN_ROW_MODE]);
  }
  screen->has_message = false;
}

static void model_open(screen_t* screen) {
  screen->focus = F_START;
  screen->is_edit = false;
  screen->has_message = false;
}

/* ---------- Drivers ---------- */

/* Power-on with RX level @p rx at RX Speed and TX level @p tx at TX Speed; the model gets the levels. */
static void power_on_levels(uint16_t rx, uint16_t tx) {
  fake_iap_reset();
  progress_fixture_write(PROGRESS_MODE_RECEIVING, RX_WPM, rx);
  progress_fixture_add(PROGRESS_MODE_SENDING, TX_WPM, tx);
  harness_power_on();
  fake_koch_item_reset();
  model_screen.levels[0] = rx;
  model_screen.levels[1] = tx;
}

/* Opens the screen and sets every value; the model follows. */
static void open_with(bool is_tx, bool is_full, bool is_callsigns, uint8_t length, bool is_vary_off) {
  qvn_open_vary();
  qvn_configure(is_tx, is_full, is_callsigns, length, is_vary_off);
  model_screen.values[QVN_ROW_MODE] = is_tx ? 1U : 0U;
  model_screen.values[QVN_ROW_CHARS] = is_full ? 1U : 0U;
  model_screen.values[QVN_ROW_TYPE] = is_callsigns ? 1U : 0U;
  model_screen.values[QVN_ROW_LENGTH] = length;
  model_screen.values[QVN_ROW_VARY] = is_vary_off ? 1U : 0U;
  model_open(&model_screen);
}

/* One event with the frame, dirty and whole-draw checks. */
static bool step_checked(button_event_t event, const char* what) {
  bool is_ok;
  harness_mark_frame();
  qvn_step(event);
  is_ok = TEST_ASSERT(screen_is(&model_screen));
  is_ok = TEST_ASSERT(dirty_matches_change()) && is_ok;
  is_ok = TEST_ASSERT(is_whole_draw_equal()) && is_ok;
  if (!is_ok) {
    fprintf(stderr, "after %s (event 0x%02X): focus %u edit %d message %d values %u %u %u %u %u %u\n", what,
            (unsigned)event, model_screen.focus, (int)model_screen.is_edit, (int)model_screen.has_message,
            model_screen.values[1], model_screen.values[2], model_screen.values[3], model_screen.values[4],
            model_screen.values[5], model_screen.values[6]);
  }
  return is_ok;
}

/* step_checked() with the exact dirty pages @p mask of UX-99, checked before the whole-draw check. */
static bool step_dirty(button_event_t event, const char* what, uint8_t mask) {
  bool is_ok;
  harness_mark_frame();
  qvn_step(event);
  is_ok = TEST_ASSERT(dirty_is(mask));
  is_ok = TEST_ASSERT(dirty_matches_change()) && is_ok;
  is_ok = TEST_ASSERT(screen_is(&model_screen)) && is_ok;
  is_ok = TEST_ASSERT(is_whole_draw_equal()) && is_ok;
  if (!is_ok) {
    fprintf(stderr, "after %s\n", what);
  }
  return is_ok;
}

/* Runs @p scenario in a child process with the C start-up values of this process; a failure there fails here. */
static void run_fresh(void (*scenario)(void), const char* name) {
  const unsigned long failures = test_failure_count;
  pid_t pid;
  int status = 0;
  (void)fflush(stdout);
  (void)fflush(stderr);
  pid = fork();
  if (pid == 0) {
    scenario();
    (void)fflush(stdout);
    (void)fflush(stderr);
    _exit((test_failure_count == failures) ? 0 : 1);
  }
  if (!TEST_ASSERT(pid > 0)) {
    return;
  }
  (void)waitpid(pid, &status, 0);
  if (!TEST_ASSERT(WIFEXITED(status) && (WEXITSTATUS(status) == 0))) {
    fprintf(stderr, "fresh run %s failed\n", name);
  }
}

/* ---------- Power-on cases (child processes) ---------- */

/*
 * V-235, AC-T72 (1), (2): the first entry after a power-on: the list with two items, the screen with RX, Learned L1,
 * Random, Length 3, Vary Length On and the focus on Start, the pages of an opening, nothing running, no EEPROM access.
 * Then menu/back, and the Callsigns screen keeps its own start-up values.
 */
static void fresh_first_entry(void) {
  power_on_levels(0U, 0U);
  qvn_steps(BUTTON_EVENT_NEXT, 2U);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(list_frame_is(0U));
  qvn_step(BUTTON_EVENT_NEXT);
  TEST_ASSERT(list_frame_is(1U));
  harness_mark_frame();
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(dirty_is(OPEN_PAGES));
  TEST_ASSERT(dirty_matches_change());
  model_screen.values[QVN_ROW_MODE] = 0U;
  model_screen.values[QVN_ROW_CHARS] = 0U;
  model_screen.values[QVN_ROW_TYPE] = 0U;
  model_screen.values[QVN_ROW_LENGTH] = 3U;
  model_screen.values[QVN_ROW_VARY] = 0U;
  model_open(&model_screen);
  TEST_ASSERT(screen_is(&model_screen));
  TEST_ASSERT_EQUAL(0U, fake_player_call_count());
  TEST_ASSERT_EQUAL(0U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(0U, fake_sidetone_call_count());
  TEST_ASSERT_EQUAL(0U, fake_iap_access_count());
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(list_frame_is(1U));
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(menu_row_is(1, "Mode", "RX", false) && menu_row_is(2, "Chars", "Learned L1", false) &&
              menu_row_is(3, "Portable", "Off", false) && body_off(4, 6));
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(list_frame_is(0U));
}

/* V-243 cases: the level, the Max Word Length, the expected Length and Chars text at the first entry. */
static uint16_t fresh_level;
static uint16_t fresh_max_word;
static unsigned fresh_length;
static const char* fresh_chars;

static void fresh_default_length(void) {
  char text[4];
  power_on_levels(fresh_level, 0U);
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, fresh_max_word);
  qvn_open_vary();
  (void)snprintf(text, sizeof(text), "%u", fresh_length);
  if (!TEST_ASSERT(menu_row_is(4, "Length", text, false) && menu_row_is(2, "Chars", fresh_chars, false))) {
    fprintf(stderr, "V-243: level %u, Max Word Length %u\n", fresh_level, fresh_max_word);
  }
}

/* V-243 last run, M26: EARN(TX, 20), RX index 0: Length 3 at the opening, 5 after the Mode step to TX. */
static void fresh_mode_step_default(void) {
  power_on_levels(0U, 20U);
  qvn_open_vary();
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
  qvn_set(QVN_ROW_MODE, 1U);
  TEST_ASSERT(menu_row_is(4, "Length", "5", false));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L21", false));
}

/*
 * AC-T72 (3), M27, AC-T90 (first opening), F33, F34: levels 0 to 70, 100, 1000, 65534 and 65535 with every Max Word
 * Length of the settings range give the default of D-T155 at the first opening.
 */
static void fresh_default_sweep(void) {
  static uint16_t levels[75];
  unsigned index;
  for (index = 0U; index <= 70U; ++index) {
    levels[index] = (uint16_t)index;
  }
  levels[71] = 100U;
  levels[72] = 1000U;
  levels[73] = 65534U;
  levels[74] = 65535U;
  for (index = 0U; index < sizeof(levels) / sizeof(levels[0]); ++index) {
    uint16_t max_word;
    for (max_word = settings_min(SETTINGS_ID_MAX_WORD_LEN); max_word <= settings_max(SETTINGS_ID_MAX_WORD_LEN);
         ++max_word) {
      pid_t pid;
      int status = 0;
      (void)fflush(stdout);
      (void)fflush(stderr);
      pid = fork();
      if (pid == 0) {
        char text[4];
        const unsigned failures = (unsigned)test_failure_count;
        uint8_t expected;
        power_on_levels(levels[index], 0U);
        (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, max_word);
        expected = default_length(&model_screen, 0U);
        TEST_ASSERT((expected >= 3U) && (expected <= 8U));
        TEST_ASSERT(expected <= ((max_word < 3U) ? 3U : max_word));
        qvn_open_vary();
        (void)snprintf(text, sizeof(text), "%u", (unsigned)expected);
        if (!TEST_ASSERT(menu_row_is(4, "Length", text, false))) {
          fprintf(stderr, "level %u, Max Word Length %u: expected %s\n", levels[index], max_word, text);
        }
        (void)fflush(stderr);
        _exit((test_failure_count == failures) ? 0 : 1);
      }
      (void)waitpid(pid, &status, 0);
      TEST_ASSERT(WIFEXITED(status) && (WEXITSTATUS(status) == 0));
    }
  }
}

static void test_power_on_cases(void) {
  static const struct {
    uint16_t level;
    uint16_t max_word;
    unsigned length;
    const char* chars;
  } cases[] = {
      {0U, 5U, 3U, "Learned L1"},         {2U, 5U, 3U, "Learned L3"},         {14U, 5U, 4U, "Learned L15"},
      {29U, 5U, 5U, "Learned L30"},       {29U, 8U, 6U, "Learned L30"},       {30U, 8U, 6U, "Learned L31"},
      {30U, 4U, 4U, "Learned L31"},       {31U, 8U, 6U, "Learned L32"},       {61U, 8U, 8U, "Learned L62"},
      {65534U, 8U, 8U, "Learned L65535"}, {65534U, 4U, 4U, "Learned L65535"},
  };
  unsigned index;
  run_fresh(fresh_first_entry, "V-235");
  for (index = 0U; index < sizeof(cases) / sizeof(cases[0]); ++index) {
    fresh_level = cases[index].level;
    fresh_max_word = cases[index].max_word;
    fresh_length = cases[index].length;
    fresh_chars = cases[index].chars;
    run_fresh(fresh_default_length, "V-243");
  }
  run_fresh(fresh_mode_step_default, "V-243 Mode step");
  fresh_default_sweep();
}

/* ---------- Default Length at a character level (training_spec.md section 27) ---------- */

#define MAIN_SETTINGS_CURSOR 4U /* training_spec.md D-T74 */
#define SETTINGS_TRAINING_CURSOR 1U
#define TRAINING_MAX_WORD_CURSOR 2U /* ui-ux.md 5.19 */
#define MAIN_FREE_TRAINING_CURSOR 2U

typedef struct {
  uint16_t level;
  uint8_t max_word;
  uint8_t length;     /* Default (new), D-T155 */
  uint8_t old_length; /* Old, D-T108 */
} length_vector_t;

/* AC-T88: the table of 27.5, typed from the spec. */
static const length_vector_t length_vectors[] = {
    {0U, 8U, 3U, 3U},  {1U, 8U, 3U, 3U},  {2U, 8U, 3U, 3U},     {3U, 8U, 3U, 3U},  {12U, 8U, 3U, 3U}, {14U, 8U, 4U, 4U},
    {15U, 8U, 4U, 3U}, {16U, 4U, 4U, 3U}, {29U, 8U, 6U, 6U},    {30U, 8U, 6U, 3U}, {31U, 8U, 6U, 3U}, {30U, 4U, 4U, 3U},
    {30U, 5U, 5U, 3U}, {31U, 7U, 6U, 3U}, {32U, 8U, 7U, 7U},    {61U, 8U, 8U, 3U}, {61U, 5U, 5U, 3U}, {62U, 8U, 8U, 8U},
    {63U, 8U, 8U, 8U}, {63U, 4U, 4U, 4U}, {65535U, 8U, 8U, 8U},
};
#define LENGTH_VECTOR_COUNT (sizeof(length_vectors) / sizeof(length_vectors[0]))

static bool length_is(unsigned length) {
  char text[4];
  (void)snprintf(text, sizeof(text), "%u", length);
  return menu_row_is(4, "Length", text, false);
}

/* Chars `Learned L<shown>`: the shown level is the index + 1, and 65535 for the indexes 65534 and 65535. */
static bool learned_is(uint16_t level) {
  char text[20];
  (void)snprintf(text, sizeof(text), "Learned L%u", (level >= 65534U) ? 65535U : (unsigned)level + 1U);
  return menu_row_is(2, "Chars", text, false);
}

/* The first opening after a power-on with the levels and Max Word Length @p max_word; the model gets the default. */
static void open_first(uint16_t rx, uint16_t tx, uint16_t max_word) {
  power_on_levels(rx, tx);
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, max_word);
  qvn_open_vary();
  model_screen.values[QVN_ROW_MODE] = 0U;
  model_screen.values[QVN_ROW_CHARS] = 0U;
  model_screen.values[QVN_ROW_TYPE] = 0U;
  model_screen.values[QVN_ROW_LENGTH] = default_length(&model_screen, 0U);
  model_screen.values[QVN_ROW_VARY] = 0U;
  model_open(&model_screen);
}

/* One press on the screen (not enter on Start); the model follows. @p mask 0 checks only the changed pages. */
static bool model_press(button_event_t event, uint8_t mask, const char* what) {
  const uint8_t code = BUTTON_EVENT_CODE(event);
  if (model_screen.is_edit) {
    if ((code == BUTTON_EVENT_ENTER) || (code == BUTTON_EVENT_MENU)) {
      model_screen.is_edit = false;
    } else {
      model_step(&model_screen, code == BUTTON_EVENT_NEXT);
    }
  } else if (code == BUTTON_EVENT_ENTER) {
    model_screen.is_edit = true;
  } else {
    model_focus(&model_screen, code == BUTTON_EVENT_NEXT, false);
  }
  return (mask != 0U) ? step_dirty(event, what, mask) : step_checked(event, what);
}

/* qvn_set() of the Mode row; the model gets the Mode and the default of the new mode. */
static void set_mode(uint8_t mode) {
  qvn_set(QVN_ROW_MODE, mode);
  model_screen.values[QVN_ROW_MODE] = mode;
  model_screen.values[QVN_ROW_LENGTH] = default_length(&model_screen, mode);
}

/* The oracle check: the model of D-T155 and of D-T108 gives both columns of the 27.5 table. */
static void test_length_model(void) {
  size_t index;
  for (index = 0U; index < LENGTH_VECTOR_COUNT; ++index) {
    const length_vector_t* const vector = &length_vectors[index];
    TEST_ASSERT_EQUAL(vector->length, model_default(vector->level, vector->max_word));
    TEST_ASSERT_EQUAL(vector->old_length, model_old_default(vector->level, vector->max_word));
  }
}

static const length_vector_t* fresh_vector;

/* AC-T88 RX: the first opening shows the table value and `Learned L<shown>`. */
static void fresh_t88_rx(void) {
  open_first(fresh_vector->level, 0U, fresh_vector->max_word);
  if (!TEST_ASSERT(length_is(fresh_vector->length) && learned_is(fresh_vector->level) && screen_is(&model_screen))) {
    fprintf(stderr, "AC-T88 RX: level %u, Max Word Length %u\n", fresh_vector->level, fresh_vector->max_word);
  }
}

/* AC-T88 TX: the TX level at TX Speed, the first opening on RX level 0, then one Mode step to TX. */
static void fresh_t88_tx(void) {
  open_first(0U, fresh_vector->level, fresh_vector->max_word);
  TEST_ASSERT(length_is(3U));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, 0U, "focus Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_ENTER, 0U, "edit Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, 0U, "Mode TX"));
  if (!TEST_ASSERT(length_is(fresh_vector->length) && learned_is(fresh_vector->level))) {
    fprintf(stderr, "AC-T88 TX: level %u, Max Word Length %u\n", fresh_vector->level, fresh_vector->max_word);
  }
}

static void test_t88_vectors(void) {
  size_t index;
  for (index = 0U; index < LENGTH_VECTOR_COUNT; ++index) {
    fresh_vector = &length_vectors[index];
    run_fresh(fresh_t88_rx, "AC-T88 RX");
    run_fresh(fresh_t88_tx, "AC-T88 TX");
  }
}

/* V-265 steps after the opening: next (focus Mode), enter, next, prev, enter, prev; @p mask for both Mode steps. */
static void v265_steps(uint16_t rx, uint8_t mask) {
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, 0U, "focus Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_ENTER, 0U, "edit Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, mask, "Mode TX"));
  TEST_ASSERT(length_is(6U) && learned_is(30U));
  TEST_ASSERT(model_press(BUTTON_EVENT_PREV, mask, "Mode RX"));
  TEST_ASSERT(length_is((rx == 29U) ? 6U : 3U) && learned_is(rx));
  TEST_ASSERT(model_press(BUTTON_EVENT_ENTER, PAGE(1), "edit end"));
  TEST_ASSERT(model_press(BUTTON_EVENT_PREV, 0U, "focus Start"));
}

/* AC-T89 (1), V-265 run 1, the user report: RX 29 and TX 30 both give 6, so page 4 stays clean. */
static void fresh_t89_user_report(void) {
  open_first(29U, 30U, 8U);
  TEST_ASSERT(length_is(6U) && learned_is(29U) && screen_is(&model_screen));
  v265_steps(29U, (uint8_t)(PAGE(1) | PAGE(2)));
}

/* AC-T89 (2), V-265 run 2: RX 0 gives 3, TX 30 gives 6, and each Mode step rewrites row 4. */
static void fresh_t89_mode_steps(void) {
  open_first(0U, 30U, 8U);
  TEST_ASSERT(length_is(3U) && learned_is(0U) && screen_is(&model_screen));
  v265_steps(0U, (uint8_t)(PAGE(1) | PAGE(2) | PAGE(4)));
}

/* AC-T89 (3): the user value 8 is lost at the Mode step to TX. */
static void fresh_t89_user_value_lost(void) {
  open_first(0U, 30U, 8U);
  qvn_set(QVN_ROW_LENGTH, 8U);
  model_screen.values[QVN_ROW_LENGTH] = 8U;
  TEST_ASSERT(length_is(8U) && screen_is(&model_screen));
  set_mode(1U);
  TEST_ASSERT(length_is(6U) && screen_is(&model_screen));
}

/* AC-T89 (4), F35: with Callsigns, each Mode step sets the hidden Length; Random then shows the TX default. */
static void fresh_t89_callsigns(void) {
  open_first(0U, 30U, 8U);
  qvn_set(QVN_ROW_TYPE, 1U);
  model_screen.values[QVN_ROW_TYPE] = 1U;
  TEST_ASSERT(screen_is(&model_screen));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, 0U, "focus Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_ENTER, 0U, "edit Mode"));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2)), "Mode TX, Callsigns"));
  TEST_ASSERT(model_press(BUTTON_EVENT_PREV, (uint8_t)(PAGE(1) | PAGE(2)), "Mode RX, Callsigns"));
  TEST_ASSERT(model_press(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2)), "Mode TX, Callsigns"));
  TEST_ASSERT(model_press(BUTTON_EVENT_ENTER, PAGE(1), "edit end"));
  TEST_ASSERT(model_press(BUTTON_EVENT_PREV, 0U, "focus Start"));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false) && menu_row_is(5, "Vary Length", "-", false));
  qvn_set(QVN_ROW_TYPE, 0U);
  model_screen.values[QVN_ROW_TYPE] = 0U;
  TEST_ASSERT(length_is(6U) && learned_is(30U) && screen_is(&model_screen));
}

/* AC-T89 (5): Max Word Length 4 clamps both character levels. */
static void fresh_t89_max_word_4(void) {
  open_first(30U, 31U, 4U);
  TEST_ASSERT(length_is(4U) && learned_is(30U) && screen_is(&model_screen));
  set_mode(1U);
  TEST_ASSERT(length_is(4U) && learned_is(31U) && screen_is(&model_screen));
}

/* Max Word Length @p value through Settings > Training, from the Vary Speed screen, and back to a new opening. */
static void max_word_by_menu(uint8_t value) {
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(qvn_is_list_at(1U));
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT_EQUAL(MENU_NODE_MAIN, menu_node());
  qvn_steps(BUTTON_EVENT_NEXT, MAIN_SETTINGS_CURSOR - menu_cursor());
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_NODE_SETTINGS, menu_node());
  qvn_steps(BUTTON_EVENT_NEXT, SETTINGS_TRAINING_CURSOR);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_NODE_TRAINING, menu_node());
  qvn_steps(BUTTON_EVENT_NEXT, TRAINING_MAX_WORD_CURSOR);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_steps(BUTTON_EVENT_PREV, 8U);
  qvn_steps(BUTTON_EVENT_NEXT, (unsigned)(value - settings_min(SETTINGS_ID_MAX_WORD_LEN)));
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(value, settings_get(SETTINGS_ID_MAX_WORD_LEN));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT_EQUAL(MENU_NODE_MAIN, menu_node());
  qvn_steps(BUTTON_EVENT_PREV, menu_cursor() - MAIN_FREE_TRAINING_CURSOR);
  qvn_step(BUTTON_EVENT_ENTER);
  if (menu_cursor() == 0U) {
    qvn_step(BUTTON_EVENT_NEXT);
  }
  TEST_ASSERT(qvn_is_list_at(1U));
  model_open(&model_screen);
  TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "new opening"));
}

/* AC-T89 (6), F36, R-T27: a Max Word Length change between openings waits for the next Mode step. */
static void fresh_t89_max_word_later(void) {
  open_first(30U, 0U, 8U);
  TEST_ASSERT(length_is(6U) && screen_is(&model_screen));
  max_word_by_menu(4U);
  TEST_ASSERT(length_is(6U) && learned_is(30U));
  set_mode(1U);
  TEST_ASSERT(length_is(3U) && screen_is(&model_screen));
  set_mode(0U);
  TEST_ASSERT(length_is(4U) && learned_is(30U) && screen_is(&model_screen));
}

/* AC-T89 (7), FT-18: a session with the default 6 (the tracker checks every item), then enter on the end screen. */
static void fresh_t89_end_enter(void) {
  unsigned item;
  open_first(30U, 0U, 8U);
  qvn_set(QVN_ROW_CHARS, 1U);
  model_screen.values[QVN_ROW_CHARS] = 1U;
  TEST_ASSERT(length_is(6U) && screen_is(&model_screen));
  qvn_start(HARNESS_T0, qvn_shape(false, 6U, false), QVM_WORD_CHARS);
  for (item = 0U; item < QVM_ITEMS; ++item) {
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT((training_item_length() >= 3U) && (training_item_length() <= 6U));
    qvn_rx_pick_text(false);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  }
  TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, 4U);
  model_open(&model_screen);
  TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "end screen enter"));
  TEST_ASSERT(length_is(6U));
  TEST_ASSERT(qvn_has_no_iap_write());
}

/* F37, M59: each Mode reads its own level at its own speed setting, with other levels stored at other speeds. */
static void fresh_f37_speeds(void) {
  fake_iap_reset();
  progress_fixture_write(PROGRESS_MODE_RECEIVING, RX_WPM, 29U);
  progress_fixture_add(PROGRESS_MODE_RECEIVING, TX_WPM, 61U);
  progress_fixture_add(PROGRESS_MODE_SENDING, TX_WPM, 0U);
  progress_fixture_add(PROGRESS_MODE_SENDING, RX_WPM, 30U);
  harness_power_on();
  fake_koch_item_reset();
  model_screen.levels[0] = 29U;
  model_screen.levels[1] = 0U;
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, 8U);
  qvn_open_vary();
  model_screen.values[QVN_ROW_MODE] = 0U;
  model_screen.values[QVN_ROW_CHARS] = 0U;
  model_screen.values[QVN_ROW_TYPE] = 0U;
  model_screen.values[QVN_ROW_LENGTH] = 6U;
  model_screen.values[QVN_ROW_VARY] = 0U;
  model_open(&model_screen);
  TEST_ASSERT(length_is(6U) && learned_is(29U) && screen_is(&model_screen));
  set_mode(1U);
  TEST_ASSERT(length_is(3U) && learned_is(0U) && screen_is(&model_screen));
  set_mode(0U);
  TEST_ASSERT(length_is(6U) && screen_is(&model_screen));
  /* The speeds swap: RX now reads level 61 at 20 WPM, TX level 30 at 32 WPM. */
  (void)settings_set(SETTINGS_ID_RX_WPM, TX_WPM);
  (void)settings_set(SETTINGS_ID_TX_WPM, RX_WPM);
  model_screen.levels[0] = 61U;
  model_screen.levels[1] = 30U;
  set_mode(1U);
  TEST_ASSERT(length_is(6U) && learned_is(30U) && screen_is(&model_screen));
  set_mode(0U);
  TEST_ASSERT(length_is(8U) && learned_is(61U) && screen_is(&model_screen));
}

static void test_t89_cases(void) {
  run_fresh(fresh_t89_user_report, "AC-T89 (1)");
  run_fresh(fresh_t89_mode_steps, "AC-T89 (2)");
  run_fresh(fresh_t89_user_value_lost, "AC-T89 (3)");
  run_fresh(fresh_t89_callsigns, "AC-T89 (4)");
  run_fresh(fresh_t89_max_word_4, "AC-T89 (5)");
  run_fresh(fresh_t89_max_word_later, "AC-T89 (6)");
  run_fresh(fresh_t89_end_enter, "AC-T89 (7)");
  run_fresh(fresh_f37_speeds, "F37");
}

/* Page 4 of the frame for each Length 3 to 8, each checked pixel by pixel once: the sweep compares bytes only. */
static uint8_t length_pages[QVM_LENGTH_MAX + 1U][LCD_WIDTH];

static void capture_length_pages(void) {
  uint8_t length;
  for (length = QVM_LENGTH_MIN; length <= QVM_LENGTH_MAX; ++length) {
    qvn_set(QVN_ROW_LENGTH, length);
    TEST_ASSERT(length_is(length));
    memcpy(length_pages[length], lcd_fb_page(4U), LCD_WIDTH);
  }
}

static bool length_page_is(unsigned length) { return memcmp(length_pages[length], lcd_fb_page(4U), LCD_WIDTH) == 0; }

/*
 * The RX levels @p first to @p last with Max Word Length @p max_word on the Mode step path. The RX level grows by one
 * in RAM with progress_advance(); each RX level gets a step to TX (level 0: 3) and back. Returns the count of levels
 * where the default differs from the D-T108 default, and checks that these are the character levels 15 to 61.
 */
static unsigned sweep_levels(uint16_t first, uint16_t last, uint16_t max_word) {
  uint32_t level;
  unsigned changed = 0U;
  unsigned failures = 0U;
  power_on_levels(first, 0U);
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, max_word);
  qvn_open_vary();
  qvn_set(QVN_ROW_TYPE, 0U);
  qvn_set(QVN_ROW_MODE, 0U);
  capture_length_pages();
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  for (level = first; level <= last; ++level) {
    const unsigned expected = model_default((uint16_t)level, max_word);
    const bool is_changed = model_is_char_level((uint16_t)level) && (level >= 15U) && (level <= 61U);
    bool is_ok;
    qvn_step(BUTTON_EVENT_NEXT);
    is_ok = length_page_is(3U);
    qvn_step(BUTTON_EVENT_PREV);
    is_ok = is_ok && length_page_is(expected);
    is_ok = is_ok && ((expected != model_old_default((uint16_t)level, max_word)) == is_changed);
    changed += (expected != model_old_default((uint16_t)level, max_word)) ? 1U : 0U;
    if (level < last) {
      is_ok = progress_advance(PROGRESS_MODE_RECEIVING, RX_WPM) && is_ok;
    }
    if (!is_ok && (failures++ < 8U)) {
      fprintf(stderr, "sweep: level %lu, Max Word Length %u: expected %u\n", (unsigned long)level, max_word, expected);
    }
  }
  TEST_ASSERT(learned_is(last));
  TEST_ASSERT_EQUAL(0U, failures);
  return changed;
}

/*
 * AC-T90, D-T157, F33, F34: the levels 0 to 767 and 64768 to 65535 with every Max Word Length 4 to 8. The new default
 * differs from the D-T108 default at exactly the 32 character levels 15 to 61. QA_LENGTH_SWEEP=full sweeps every level
 * 0 to 65535 (about one minute).
 */
static void test_level_sweep(void) {
  const char* text = getenv("QA_LENGTH_SWEEP");
  const bool is_full = (text != NULL) && (strcmp(text, "full") == 0);
  uint16_t max_word;
  for (max_word = settings_min(SETTINGS_ID_MAX_WORD_LEN); max_word <= settings_max(SETTINGS_ID_MAX_WORD_LEN);
       ++max_word) {
    unsigned changed;
    if (is_full) {
      changed = sweep_levels(0U, 0xFFFFU, max_word);
    } else {
      changed = sweep_levels(0U, 767U, max_word) + sweep_levels(64768U, 0xFFFFU, max_word);
    }
    TEST_ASSERT_EQUAL(32U, changed);
  }
  printf("level sweep: %s\n", is_full ? "0 to 65535" : "0 to 767 and 64768 to 65535");
  TEST_ASSERT(qvn_has_no_iap_write());
}

/* ---------- Scenarios ---------- */

/* V-236, V-237, V-239, UX-99, M30: every focus step with Random and with Callsigns, presses and repeats. */
static void test_focus_steps(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    unsigned index;
    power_on_levels(0U, 0U);
    open_with(false, false, run == 1U, 3U, false);
    TEST_ASSERT(screen_is(&model_screen));
    for (index = 0U; index < 7U; ++index) {
      model_focus(&model_screen, true, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_NEXT, "next"));
    }
    for (index = 0U; index < 7U; ++index) {
      model_focus(&model_screen, false, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_PREV, "prev"));
    }
    /* A hold from Mode: repeats run down to Start and stop there; a hold of prev runs up to Mode and stops. */
    model_focus(&model_screen, true, false);
    TEST_ASSERT(step_checked(BUTTON_EVENT_NEXT, "next"));
    for (index = 0U; index < 8U; ++index) {
      model_focus(&model_screen, true, true);
      TEST_ASSERT(step_checked(REPEAT_EVENT(BUTTON_EVENT_NEXT), "repeat next"));
      TEST_ASSERT((model_screen.focus != QVN_ROW_LENGTH) || (run == 0U));
    }
    TEST_ASSERT_EQUAL(F_START, model_screen.focus);
    for (index = 0U; index < 8U; ++index) {
      model_focus(&model_screen, false, true);
      TEST_ASSERT(step_checked(REPEAT_EVENT(BUTTON_EVENT_PREV), "repeat prev"));
    }
    TEST_ASSERT_EQUAL(QVN_ROW_MODE, model_screen.focus);
  }
  /* V-237 with real button holds: next from Mode, then prev from Start. */
  power_on_levels(0U, 0U);
  open_with(false, false, false, 3U, false);
  qvn_step(BUTTON_EVENT_NEXT);
  harness_pins_for(BUTTON_BIT_NEXT, 1000U);
  harness_pins_for(0U, 100U);
  model_screen.focus = F_START;
  TEST_ASSERT(screen_is(&model_screen));
  harness_pins_for(BUTTON_BIT_PREV, 1000U);
  harness_pins_for(0U, 100U);
  model_screen.focus = QVN_ROW_MODE;
  TEST_ASSERT(screen_is(&model_screen));
}

/* V-238, V-240, V-241, V-242, V-254, CTEDIT, UX-95, UX-96: each edit field, every value, the markers and limits. */
static void test_edit_fields(void) {
  uint8_t row;
  power_on_levels(65534U, 0U);
  open_with(false, false, false, 5U, false);
  TEST_ASSERT(screen_is(&model_screen));
  for (row = QVN_ROW_MODE; row <= QVN_ROW_VARY; ++row) {
    unsigned index;
    while (model_screen.focus != row) {
      model_focus(&model_screen, true, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_NEXT, "next"));
    }
    model_screen.is_edit = true;
    TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "edit"));
    for (index = 0U; index < 7U; ++index) {
      model_step(&model_screen, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_PREV, "value prev"));
    }
    for (index = 0U; index < 7U; ++index) {
      model_step(&model_screen, true);
      TEST_ASSERT(step_checked(REPEAT_EVENT(BUTTON_EVENT_NEXT), "value repeat"));
    }
    for (index = 0U; index < 2U; ++index) {
      model_step(&model_screen, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_PREV, "value prev"));
    }
    model_screen.is_edit = false;
    TEST_ASSERT(step_checked((row & 1U) ? BUTTON_EVENT_ENTER : BUTTON_EVENT_MENU, "edit end"));
    TEST_ASSERT_EQUAL(MENU_SCREEN_FREE_TRAINING, menu_screen());
    if (row == QVN_ROW_TYPE) {
      /* Back to Random: the Length and Vary Length rows have focus places again. */
      TEST_ASSERT_EQUAL(0U, model_screen.values[QVN_ROW_TYPE]);
    }
  }
  /* Chars edit with Learned L65535 (V-254). */
  while (model_screen.focus != QVN_ROW_CHARS) {
    model_focus(&model_screen, true, false);
    TEST_ASSERT(step_checked(BUTTON_EVENT_NEXT, "next"));
  }
  model_screen.is_edit = true;
  TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "edit"));
  model_step(&model_screen, false);
  TEST_ASSERT(step_checked(BUTTON_EVENT_PREV, "Learned"));
}

/*
 * F13, V-245, AC-T72 (5), M25: Learned below L25 with Callsigns content blocks with the message; a second press keeps
 * it with no dirty page; focus and edit steps keep it; a Content Type, Mode or Chars step clears it; Random starts.
 */
static void test_no_digit_message(void) {
  unsigned run;
  for (run = 0U; run < 3U; ++run) {
    /* TX index 24 (L25): a Mode step to TX makes Callsigns content possible. */
    power_on_levels(23U, 24U);
    open_with(false, false, true, 4U, false);
    TEST_ASSERT(!is_callsign_possible(char_count(&model_screen)));
    model_screen.has_message = true;
    TEST_ASSERT(step_dirty(BUTTON_EVENT_ENTER, "blocked start", PAGE(4) | PAGE(5)));
    TEST_ASSERT_EQUAL(0U, fake_player_call_count());
    TEST_ASSERT_EQUAL(0U, fake_keyer_start_count());
    TEST_ASSERT(step_dirty(BUTTON_EVENT_ENTER, "blocked again", 0U));
    {
      const uint8_t row = (run == 0U) ? QVN_ROW_TYPE : ((run == 1U) ? QVN_ROW_MODE : QVN_ROW_CHARS);
      while (model_screen.focus != row) {
        model_focus(&model_screen, false, false);
        TEST_ASSERT(step_checked(BUTTON_EVENT_PREV, "focus with message"));
      }
      model_screen.is_edit = true;
      TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "edit with message"));
      TEST_ASSERT(model_screen.has_message);
      model_step(&model_screen, row != QVN_ROW_TYPE);
      TEST_ASSERT(step_checked((row != QVN_ROW_TYPE) ? BUTTON_EVENT_NEXT : BUTTON_EVENT_PREV, "clearing step"));
      TEST_ASSERT(!model_screen.has_message);
      model_screen.is_edit = false;
      TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "edit end"));
    }
    while (model_screen.focus != F_START) {
      model_focus(&model_screen, true, false);
      TEST_ASSERT(step_checked(BUTTON_EVENT_NEXT, "to Start"));
    }
    qvn_step(BUTTON_EVENT_ENTER);
    TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
    TEST_ASSERT(training_is_vary_speed());
    TEST_ASSERT_EQUAL(char_count(&model_screen), training_alphabet_count());
  }
}

/* V-246, M25: index 23 (L24) blocks Callsigns content, index 24 (L25) starts, index 23 with Random starts. */
static void test_learned_edge(void) {
  uint8_t mode;
  for (mode = 0U; mode < 2U; ++mode) {
    unsigned run;
    for (run = 0U; run < 3U; ++run) {
      const uint16_t level = (run == 1U) ? 24U : 23U;
      char chars[16];
      power_on_levels((mode == 0U) ? level : 0U, (mode == 1U) ? level : 0U);
      open_with(mode == 1U, false, run != 2U, 4U, false);
      (void)snprintf(chars, sizeof(chars), "Learned L%u", (unsigned)level + 1U);
      TEST_ASSERT(menu_row_is(2, "Chars", chars, false));
      qvn_step(BUTTON_EVENT_ENTER);
      if (run == 0U) {
        TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
        TEST_ASSERT(text_at(4, 2, "No digit learned yet") && text_at(5, 2, "Use Full or reach L25"));
      } else {
        TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
        TEST_ASSERT_EQUAL(mode, training_mode());
        TEST_ASSERT_EQUAL((run == 1U) ? 18U : koch_learned_count(23U), training_alphabet_count());
      }
    }
  }
}

/* The Callsigns screen (ui-ux.md 5.21.2): from the focus on Start, row @p row (1 Mode, 2 Chars) to @p value. */
static void callsigns_set(unsigned row, bool is_second) {
  qvn_steps(BUTTON_EVENT_NEXT, row);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_PREV);
  if (is_second) {
    qvn_step(BUTTON_EVENT_NEXT);
  }
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_steps(BUTTON_EVENT_PREV, row);
}

/*
 * V-244, AC-T72 (2), M29, M28: the values of Vary Speed and of Callsigns are separate in both directions, and the
 * Callsigns program starts sessions without a shape.
 */
static void test_values_are_separate(void) {
  power_on_levels(0U, 0U);
  open_with(true, true, false, 6U, true);
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(qvn_is_list_at(1U));
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(screen_is(&model_screen));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  callsigns_set(1U, false);
  callsigns_set(2U, false);
  TEST_ASSERT(menu_row_is(1, "Mode", "RX", false) && menu_row_is(2, "Chars", "Learned L1", false));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(screen_is(&model_screen));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  callsigns_set(1U, true);
  callsigns_set(2U, true);
  TEST_ASSERT(menu_row_is(1, "Mode", "TX", false) && menu_row_is(2, "Chars", "Full", false));
  /* A session of the Callsigns program: no shape (M28). */
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT(training_is_free());
  TEST_ASSERT(!training_is_vary_speed());
  TEST_ASSERT_EQUAL(TX_WPM, training_item_wpm());
  TEST_ASSERT(hdr("TX 20/20 Callsigns   1/20"));
  qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
  TEST_ASSERT(qvn_is_list_at(0U));
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(screen_is(&model_screen));
  /* A Vary Speed change does not move the Callsigns values. */
  qvn_set(QVN_ROW_MODE, 0U);
  qvn_set(QVN_ROW_CHARS, 0U);
  model_screen.values[QVN_ROW_MODE] = 0U;
  model_screen.values[QVN_ROW_CHARS] = 0U;
  model_screen.values[QVN_ROW_LENGTH] = 3U;
  TEST_ASSERT(screen_is(&model_screen));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(menu_row_is(1, "Mode", "TX", false) && menu_row_is(2, "Chars", "Full", false));
  TEST_ASSERT(qvn_has_no_iap_write());
}

/* F18: a Mode step between a level with the default 8 and one with 3, both ways, also with Callsigns content. */
static void test_mode_step_8_and_3(void) {
  unsigned run;
  power_on_levels(65534U, 0U);
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, 8U);
  open_with(false, false, false, 5U, false);
  for (run = 0U; run < 4U; ++run) {
    if (run == 2U) {
      qvn_set(QVN_ROW_TYPE, 1U);
      model_screen.values[QVN_ROW_TYPE] = 1U;
    }
    qvn_set(QVN_ROW_MODE, (uint8_t)((run + 1U) & 1U));
    model_screen.values[QVN_ROW_MODE] = (uint8_t)((run + 1U) & 1U);
    model_screen.values[QVN_ROW_LENGTH] = (model_screen.values[QVN_ROW_MODE] == 0U) ? 8U : 3U;
    TEST_ASSERT(screen_is(&model_screen));
  }
  qvn_set(QVN_ROW_TYPE, 0U);
  model_screen.values[QVN_ROW_TYPE] = 0U;
  TEST_ASSERT(screen_is(&model_screen));
  TEST_ASSERT(menu_row_is(4, "Length", "8", false));
}

/* M31: the Learned count comes from the level of the Mode at its speed setting, for the whole session. */
static void test_learned_count_at_the_mode_speed(void) {
  unsigned item;
  power_on_levels(40U, 0U);
  progress_fixture_add(PROGRESS_MODE_RECEIVING, 10U, 2U);
  progress_fixture_add(PROGRESS_MODE_RECEIVING, 50U, 60U);
  (void)progress_load();
  open_with(false, false, false, 5U, false);
  qvn_start(HARNESS_T0, qvn_shape(false, 5U, false), char_count(&model_screen));
  TEST_ASSERT_EQUAL(koch_learned_count(40U), training_alphabet_count());
  TEST_ASSERT_EQUAL(koch_learned_count(40U), keyboard_count());
  for (item = 0U; item < 4U; ++item) {
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(koch_learned_count(40U), training_alphabet_count());
    qvn_rx_pick_text(false);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    (void)qvn_run_to(TRAINING_PHASE_GAP);
  }
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
}

/* AC-T72 (6), V-252: menu/back and a long menu/back in browse and in edit mode open the list on Vary Speed. */
static void test_leave_from_the_screen(void) {
  power_on_levels(0U, 0U);
  open_with(false, true, false, 4U, false);
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(list_frame_is(1U));
  qvn_step(BUTTON_EVENT_ENTER);
  harness_pins_for(BUTTON_BIT_MENU, LONG_HOLD_MS);
  TEST_ASSERT(qvn_is_list_at(1U));
  harness_pins_for(0U, QVN_PROBE_MS);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_steps(BUTTON_EVENT_NEXT, 3U);
  qvn_step(BUTTON_EVENT_ENTER);
  harness_pins_for(BUTTON_BIT_MENU, QVN_PROBE_MS);
  model_screen.focus = QVN_ROW_TYPE;
  TEST_ASSERT(screen_is(&model_screen));
  harness_pins_for(BUTTON_BIT_MENU, LONG_HOLD_MS);
  TEST_ASSERT(qvn_is_list_at(1U));
  harness_pins_for(0U, QVN_PROBE_MS);
  TEST_ASSERT(qvn_is_list_at(1U));
  TEST_ASSERT(qvn_has_no_iap_write());
}

/*
 * F17 for the screen, AC-T72 (2) to (5), (7), UX-99, M26, M29, M30, D-T155: a random walk of real events over many
 * level pairs and Max Word Length values. The model gives the expected frame after each event. Starts check the shape
 * of the session (vary flag, alphabet count) and then leave with a long menu/back; leaves come back with enter.
 */
static void test_random_walk(void) {
  static const uint16_t levels[] = {0U, 2U, 14U, 23U, 24U, 29U, 65534U, 30U, 61U};
  const uint32_t level_count = sizeof(levels) / sizeof(levels[0]);
  static const button_event_t events[] = {
      BUTTON_EVENT_NEXT,
      BUTTON_EVENT_PREV,
      BUTTON_EVENT_NEXT,
      BUTTON_EVENT_PREV,
      REPEAT_EVENT(BUTTON_EVENT_NEXT),
      REPEAT_EVENT(BUTTON_EVENT_PREV),
      BUTTON_EVENT_ENTER,
      BUTTON_EVENT_ENTER,
      BUTTON_EVENT_MENU,
      LONG_EVENT(BUTTON_EVENT_MENU),
      LONG_EVENT(BUTTON_EVENT_PREV),
      LONG_EVENT(BUTTON_EVENT_NEXT),
  };
  uint32_t state = 0xC0FFEEU;
  unsigned walk;
  unsigned starts = 0U;
  unsigned blocked = 0U;
  unsigned leaves = 0U;
  unsigned mode_steps = 0U;
  unsigned portable_starts = 0U;
  unsigned slash_blocks = 0U;

  for (walk = 0U; walk < 60U; ++walk) {
    unsigned step;
    state = state * 1664525U + 1013904223U;
    power_on_levels(levels[(state >> 8) % level_count], levels[(state >> 12) % level_count]);
    (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, (uint16_t)(2U + ((state >> 16) % 7U)));
    open_with(((state >> 20) & 1U) != 0U, ((state >> 21) & 1U) != 0U, ((state >> 22) & 1U) != 0U,
              (uint8_t)(3U + ((state >> 23) % 6U)), ((state >> 26) & 1U) != 0U);
    if (!TEST_ASSERT(screen_is(&model_screen))) {
      continue;
    }
    for (step = 0U; step < 150U; ++step) {
      button_event_t event;
      uint8_t code;
      bool is_repeat;
      bool is_long;
      state = state * 1664525U + 1013904223U;
      event = events[(state >> 16) % (sizeof(events) / sizeof(events[0]))];
      code = BUTTON_EVENT_CODE(event);
      is_repeat = (event & BUTTON_EVENT_REPEAT_FLAG) != 0U;
      is_long = (event & BUTTON_EVENT_LONG_FLAG) != 0U;
      if (is_long && (code == BUTTON_EVENT_MENU)) {
        qvn_step(event);
        TEST_ASSERT(qvn_is_list_at(1U));
        ++leaves;
        model_open(&model_screen);
        TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "reopen"));
        continue;
      }
      if (!model_screen.is_edit && (code == BUTTON_EVENT_MENU) && !is_long) {
        qvn_step(event);
        TEST_ASSERT(list_frame_is(1U));
        ++leaves;
        model_open(&model_screen);
        TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "reopen"));
        continue;
      }
      if (!model_screen.is_edit && (code == BUTTON_EVENT_ENTER) && (model_screen.focus == F_START)) {
        const uint8_t count = char_count(&model_screen);
        if (is_callsign_content(&model_screen) && !is_start_possible(&model_screen, count)) {
          ++blocked;
          slash_blocks += (model_screen.values[ROW_PORTABLE] != 0U) ? 1U : 0U;
          model_screen.has_message = true;
          TEST_ASSERT(step_checked(event, "blocked start"));
          continue;
        }
        ++starts;
        portable_starts += (is_callsign_content(&model_screen) && (model_screen.values[ROW_PORTABLE] != 0U)) ? 1U : 0U;
        qvn_step(event);
        TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
        TEST_ASSERT(training_is_vary_speed());
        TEST_ASSERT_EQUAL(model_screen.values[QVN_ROW_MODE], training_mode());
        TEST_ASSERT_EQUAL(count, training_alphabet_count());
        TEST_ASSERT(qvn_has_no_iap_write());
        qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
        TEST_ASSERT(qvn_is_list_at(1U));
        model_open(&model_screen);
        TEST_ASSERT(step_checked(BUTTON_EVENT_ENTER, "reopen"));
        continue;
      }
      if (is_long) {
        /* Long prev and long next do nothing on the screen. */
      } else if (model_screen.is_edit) {
        if ((code == BUTTON_EVENT_ENTER) || (code == BUTTON_EVENT_MENU)) {
          model_screen.is_edit = false;
        } else {
          if (model_screen.focus == QVN_ROW_MODE) {
            ++mode_steps;
          }
          model_step(&model_screen, code == BUTTON_EVENT_NEXT);
        }
      } else if (code == BUTTON_EVENT_ENTER) {
        model_screen.is_edit = true;
      } else {
        model_focus(&model_screen, code == BUTTON_EVENT_NEXT, is_repeat);
      }
      if (!step_checked(event, "walk")) {
        break;
      }
    }
  }
  printf("screen walk: %u starts, %u blocked, %u leaves, %u Mode steps, %u Portable On starts, %u slash blocks\n",
         starts, blocked, leaves, mode_steps, portable_starts, slash_blocks);
  TEST_ASSERT(portable_starts >= 5U);
  TEST_ASSERT(slash_blocks >= 5U);
  TEST_ASSERT(starts >= 20U);
  TEST_ASSERT(blocked >= 10U);
  TEST_ASSERT(leaves >= 50U);
  TEST_ASSERT(mode_steps >= 50U);
  TEST_ASSERT(qvn_has_no_iap_write());
}

int main(void) {
  TEST_RUN(test_power_on_cases);
  TEST_RUN(test_length_model);
  TEST_RUN(test_t88_vectors);
  TEST_RUN(test_t89_cases);
  TEST_RUN(test_level_sweep);
  TEST_RUN(test_focus_steps);
  TEST_RUN(test_edit_fields);
  TEST_RUN(test_no_digit_message);
  TEST_RUN(test_learned_edge);
  TEST_RUN(test_values_are_separate);
  TEST_RUN(test_mode_step_8_and_3);
  TEST_RUN(test_learned_count_at_the_mode_speed);
  TEST_RUN(test_leave_from_the_screen);
  TEST_RUN(test_random_walk);
  return TEST_FINISH();
}
