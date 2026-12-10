/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA scenarios of the speed band of Vary Speed sessions (references/internal/training_spec.md section 26: AC-T82 to
 * AC-T85, F24 to F32; ui-ux.md 5.22.9 and 9.11: V-255 to V-264). The real menu, buttons, modes, engine, RNG, keyboard
 * and callsign generator run with a fake keyer and player.
 *
 * The oracle is independent of the screen code:
 * - the pair comes from the tracker of qa/qa_vary_nav.h: w is the item speed of the QA RNG model, e = min(the
 *   effective speed setting, w);
 * - the band pixels come from the SPEEDBAND formula of ui-ux.md 9.11 and the font goldens of fixtures/font_golden.h.
 *
 * After every pass and every input of a session, the band checker reads the step: the band row equals SPEEDBAND of
 * the model pair, the header equals VHDR, the band page is dirty only at the session start, the GAP step and END, and
 * the band bytes change only at the GAP step. test_qa_menu_vary_band_golden.c compares every other page with the code
 * before the band.
 */

#include "modes/free_training.h"
#include "qa/qa_vary_nav.h"
#include "training_screen_internal.h"
#include "util/rng.h"

#define QB_LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))
#define QB_FB_SIZE (LCD_PAGE_COUNT * LCD_WIDTH)
#define QB_RX_ROW 5
#define QB_TX_ROW 6
#define QB_ALL_PAGES 0xFFU
#define QB_GUARD 30000U

/* ---------- SPEEDBAND model (ui-ux.md 9.11) ---------- */

typedef struct {
  char text[16];
  int length;
  int column;
  int x0;
  int x1;
} qb_band_t;

/* t = "<w>/<e> WPM", n = len(t), c = floor((25 - n) / 2), x0 = 5c - 3, x1 = 5c + 5n + 6. */
static qb_band_t qb_band(unsigned w, unsigned e) {
  qb_band_t band;
  (void)snprintf(band.text, sizeof(band.text), "%u/%u WPM", w, e);
  band.length = (int)strlen(band.text);
  band.column = (25 - band.length) / 2;
  band.x0 = 5 * band.column - 3;
  band.x1 = 5 * band.column + 5 * band.length + 6;
  return band;
}

/* The expected pixel of SPEEDBAND(r, w, e) at (x, y) of row r. */
static bool qb_band_pixel(const qb_band_t* band, int r, int x, int y) {
  const int cell_row = y - 8 * r;
  const int text_x = 2 + 5 * band->column;
  if ((x < band->x0) || (x > band->x1) || (cell_row == 0)) {
    return false;
  }
  if ((x >= text_x) && (x < text_x + 5 * band->length)) {
    return !golden_ink(band->text[(x - text_x) / 5], (x - text_x) % 5, cell_row);
  }
  return true;
}

/* SPEEDBAND(r, w, e): every pixel of row r. */
static bool qb_band_is(int r, unsigned w, unsigned e) {
  const qb_band_t band = qb_band(w, e);
  int x;
  int y;
  for (y = 8 * r; y < 8 * r + 8; ++y) {
    for (x = 0; x < 128; ++x) {
      if (pixel(x, y) != qb_band_pixel(&band, r, x, y)) {
        fprintf(stderr, "SPEEDBAND(%d, %u, %u) '%s': pixel (%d, %d) is %d\n", r, w, e, band.text, x, y,
                (int)pixel(x, y));
        return false;
      }
    }
  }
  return true;
}

static unsigned qb_min(unsigned a, unsigned b) { return (a < b) ? a : b; }

/* ---------- Band checker ---------- */

typedef struct {
  bool is_active;
  bool is_rx;
  int row;
  training_phase_t phase;
  uint8_t band[LCD_WIDTH];
  unsigned w;
  unsigned e;
  uint8_t last_dirty;
  unsigned violations;
  unsigned band_checks;
  unsigned gaps;
  unsigned same_pairs;
  unsigned narrower;
  unsigned wider;
} qb_checker_t;

static qb_checker_t qb;

static void qb_fail(const char* what) {
  if (qb.violations < 10U) {
    fprintf(stderr, "band checker: %s at item %u (phase %u, t %u, dirty 0x%02X)\n", what, qvn.model.item_number,
            (unsigned)training_phase(), (unsigned)harness_now, (unsigned)lcd_fb_dirty_mask());
  }
  ++qb.violations;
}

static bool qb_is_session_phase(training_phase_t phase) {
  return (phase == TRAINING_PHASE_GAP) || (phase == TRAINING_PHASE_ITEM) || (phase == TRAINING_PHASE_RESULT);
}

/* The checks of the file comment for the step that just ran, then the dirty flags are cleared. */
static void qb_check(void) {
  const training_phase_t phase = training_phase();
  const uint8_t dirty = lcd_fb_dirty_mask();
  qb.last_dirty = dirty;
  if (qb.is_active) {
    const uint8_t band_bit = PAGE(qb.row);
    const bool is_gap_step = (phase == TRAINING_PHASE_GAP) && (qb.phase == TRAINING_PHASE_RESULT);
    const bool is_end_step = (phase == TRAINING_PHASE_END) && (qb.phase != TRAINING_PHASE_END);
    const uint8_t* page = lcd_fb_page((uint8_t)qb.row);
    if (((dirty & band_bit) != 0U) && !is_gap_step && !is_end_step) {
      qb_fail("band page dirty outside the GAP step and END");
    }
    if ((is_gap_step || is_end_step) && ((dirty & band_bit) == 0U)) {
      qb_fail("band page clean at the GAP step or END");
    }
    if (qb_is_session_phase(phase)) {
      const unsigned w = qvn.model.speed;
      const unsigned e = qb_min(qvn.eff_setting, w);
      if (is_gap_step) {
        const int old_length = qb_band(qb.w, qb.e).length;
        const int new_length = qb_band(w, e).length;
        ++qb.gaps;
        if ((w == qb.w) && (e == qb.e)) {
          ++qb.same_pairs;
          if (memcmp(qb.band, page, LCD_WIDTH) != 0) {
            qb_fail("same pair, other band bytes");
          }
        }
        qb.narrower += ((old_length == 9) && (new_length == 7)) ? 1U : 0U;
        qb.wider += ((old_length == 7) && (new_length == 9)) ? 1U : 0U;
      } else if (memcmp(qb.band, page, LCD_WIDTH) != 0) {
        qb_fail("band bytes changed outside the GAP step");
      }
      if ((dirty != 0U) || is_gap_step) {
        ++qb.band_checks;
        if (!qb_band_is(qb.row, w, e)) {
          qb_fail("SPEEDBAND");
        }
        if (!qvn_header_is_model()) {
          qb_fail("header");
        }
        if (qb.is_rx && !key_bars()) {
          qb_fail("key bars");
        }
      }
      memcpy(qb.band, page, LCD_WIDTH);
      qb.w = w;
      qb.e = e;
    } else if ((phase == TRAINING_PHASE_END) && !body_off(qb.row, qb.row)) {
      qb_fail("band row on at END");
    }
    qb.phase = phase;
  }
  harness_clear_dirty();
}

/*
 * The Start press at @p time with the shape and the count of the screen (qvn_start()), then the checks of the session
 * start: every page dirty (V-255, V-258 at 0), the band and the header of item 1.
 */
static void qb_start(uint16_t time, uint8_t shape, uint8_t count) {
  harness_clear_dirty();
  qvn_start(time, shape, count);
  memset(&qb, 0, sizeof(qb));
  qb.is_active = true;
  qb.is_rx = qvn.is_rx;
  qb.row = qb.is_rx ? QB_RX_ROW : QB_TX_ROW;
  qb.w = qvn.model.speed;
  qb.e = qb_min(qvn.eff_setting, qb.w);
  qb.phase = training_phase();
  TEST_ASSERT(dirty_is(QB_ALL_PAGES));
  TEST_ASSERT(qb_band_is(qb.row, qb.w, qb.e));
  TEST_ASSERT(qvn_header_is_model());
  TEST_ASSERT(status(NULL));
  if (qb.is_rx) {
    TEST_ASSERT(body_off(2, 4));
    TEST_ASSERT(key_bars());
  } else {
    TEST_ASSERT(body_off(1, 5));
    TEST_ASSERT(body_off(7, 7));
  }
  memcpy(qb.band, lcd_fb_page((uint8_t)qb.row), LCD_WIDTH);
  harness_clear_dirty();
}

/* ---------- Drivers: each step runs the tracker of qa_vary_nav.h, then the band checker ---------- */

static void qb_pass(void) {
  qvn_pass();
  qb_check();
}

static void qb_act(button_event_t event) {
  qvn_act(event);
  qb_check();
}

static void qb_input(button_event_t event) {
  qvn_input(event);
  qb_check();
}

static void qb_key(keyer_event_t event, bool does_mix) {
  qvn_key_event(event, does_mix);
  qb_check();
}

static bool qb_run_to(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (guard < QB_GUARD); ++guard) {
    qb_pass();
  }
  return TEST_ASSERT_EQUAL(phase, training_phase());
}

static void qb_run_to_gap_or_end(void) {
  unsigned guard;
  for (guard = 0U;
       (training_phase() != TRAINING_PHASE_GAP) && (training_phase() != TRAINING_PHASE_END) && (guard < QB_GUARD);
       ++guard) {
    qb_pass();
  }
}

/* RX: the taps from the current group state down to @p character; returns false when it is not in the set. */
static bool qb_pick(char character) {
  uint8_t target = 0xFFU;
  uint8_t index;
  unsigned guard;
  for (index = 0U; index < keyboard_count(); ++index) {
    if (keyboard_char(index) == character) {
      target = index;
    }
  }
  if (!TEST_ASSERT(target != 0xFFU)) {
    return false;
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
      return false;
    }
    qb_act(qvn_group_taps[group]);
    if (keyboard_depth() == 0U) {
      return true;
    }
  }
  return false;
}

/* RX: the item, with a wrong first character when @p is_wrong. */
static void qb_rx_text(bool is_wrong) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; (item[index] != '\0') && (training_phase() == TRAINING_PHASE_ITEM); ++index) {
    (void)qb_pick(((index == 0U) && is_wrong) ? qvn_other_char(item[0]) : item[index]);
  }
}

/* TX: the elements of @p character, without the CHAR_GAP when @p is_half (one element only). */
static void qb_key_char(char character, bool is_half) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    qb_key((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT, true);
    if (is_half) {
      return;
    }
  }
  qb_key(KEYER_EVENT_CHAR_GAP, false);
}

static char qb_tx_wrong(char character) { return (character == 'E') ? 'T' : 'E'; }

/* TX: the item, with a wrong character at position @p wrong (none when it is past the end). */
static void qb_tx_text(size_t wrong) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    if (index == wrong) {
      qb_key_char(qb_tx_wrong(item[index]), false);
      return;
    }
    qb_key_char(item[index], false);
  }
}

/* CODE(p) of the character @p character: '.' and '-'. */
static const char* qb_code_of(char character) {
  static char text[16];
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  size_t length = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    text[length] = (((pattern >> shift) & 1U) != 0U) ? '-' : '.';
    ++length;
  }
  text[length] = '\0';
  return text;
}

/* ---------- Answer kinds ---------- */

#define RX_RIGHT 0U
#define RX_WRONG_REPLAY 1U /* a narrowing tap, a long prev, a wrong answer, a long enter in the retry, then right */
#define RX_FAILED 2U       /* the answer state (or four wrong and a skip with unlimited), a long enter, enter */
#define RX_SKIP 3U         /* a long next in Item, a long enter, enter */
#define RX_SKIP_WRONG 4U   /* a long next in the Wrong result, enter */
#define RX_KINDS 5U

static void qb_rx_item(uint8_t kind) {
  unsigned attempt;
  if (!qb_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  if (kind == RX_SKIP) {
    qb_act(LONG_EVENT(R_TAP));
    qb_act(LONG_EVENT(ENTER_EVENT));
    qb_act(ENTER_EVENT);
    return;
  }
  if (kind == RX_SKIP_WRONG) {
    qb_rx_text(true);
    qb_act(LONG_EVENT(R_TAP));
    qb_act(ENTER_EVENT);
    return;
  }
  if (kind == RX_FAILED) {
    attempt = 0U;
    do {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      qb_rx_text(true);
      ++attempt;
    } while ((attempt < 4U) && (training_last_check() != TRAINING_CHECK_FAILED));
    if (training_last_check() != TRAINING_CHECK_FAILED) {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      qb_act(LONG_EVENT(R_TAP));
    }
    qb_act(LONG_EVENT(ENTER_EVENT));
    qb_act(ENTER_EVENT);
    return;
  }
  if (kind == RX_WRONG_REPLAY) {
    qb_act(L_TAP);
    qb_act(LONG_EVENT(M_TAP));
    qb_rx_text(true);
    (void)qb_run_to(TRAINING_PHASE_ITEM);
    qb_act(LONG_EVENT(ENTER_EVENT));
  }
  qb_rx_text(false);
}

#define TX_RIGHT 0U
#define TX_WRONG_ONCE 1U
#define TX_PAUSE 2U
#define TX_FAILED 3U
#define TX_SKIP_HALF 4U
#define TX_SKIP_WRONG 5U
#define TX_KINDS 6U

static void qb_tx_item(uint8_t kind) {
  unsigned attempt;
  /* An element in the pause is dropped up to its CHAR_GAP (D-T15), and never writes row 6. */
  qb_key(KEYER_EVENT_DIT, false);
  qb_key(KEYER_EVENT_CHAR_GAP, false);
  if (!qb_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  if (kind == TX_SKIP_HALF) {
    if (training_item_length() > 1U) {
      qb_key_char(training_item_text()[0], false);
    }
    qb_key(KEYER_EVENT_DAH, true);
    qb_input(LONG_EVENT(R_TAP));
    return;
  }
  if (kind == TX_SKIP_WRONG) {
    qb_tx_text(0U);
    qb_input(LONG_EVENT(R_TAP));
    return;
  }
  if (kind == TX_FAILED) {
    attempt = 0U;
    do {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      qb_tx_text(training_item_length() - 1U);
      ++attempt;
    } while ((attempt < 5U) && (training_last_check() != TRAINING_CHECK_FAILED));
    if (training_last_check() != TRAINING_CHECK_FAILED) {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      qb_tx_text(99U);
    }
    return;
  }
  if ((kind == TX_PAUSE) && (training_item_length() > 1U)) {
    qb_key_char(training_item_text()[0], false);
    qb_key(KEYER_EVENT_WORD_GAP, false);
    TEST_ASSERT(status("Wrong: pause too long"));
    (void)qb_run_to(TRAINING_PHASE_ITEM);
  } else if (kind != TX_RIGHT) {
    qb_tx_text(0U);
    (void)qb_run_to(TRAINING_PHASE_ITEM);
  }
  qb_tx_text(99U);
}

/* Items with the kinds from @p first_kind on, up to the end screen. Returns the score of the engine. */
static unsigned qb_session(unsigned first_kind) {
  unsigned item = 0U;
  while ((training_phase() != TRAINING_PHASE_END) && (item < 40U)) {
    if (qb.is_rx) {
      qb_rx_item((uint8_t)((item + first_kind) % RX_KINDS));
    } else {
      qb_tx_item((uint8_t)((item + first_kind) % TX_KINDS));
    }
    qb_run_to_gap_or_end();
    ++item;
  }
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  return training_score();
}

/* F32, V-250, UX-100: the free end screen with no band and the header pair of item 20. */
static bool qb_is_end_screen(unsigned score) {
  char text[16];
  (void)snprintf(text, sizeof(text), "Score %u/20", score);
  return (training_phase() == TRAINING_PHASE_END) && status(NULL) && text_at(2, 7, text) && body_off(3, 6) &&
         ok_button() && qvn_header_is_model() && margins_off();
}

/* Power-on, the settings, the Vary Speed screen with Full and the values; the session starts at @p time. */
static void qb_open(bool is_tx, unsigned speed, unsigned eff, bool is_callsigns, uint8_t length, bool is_vary_off) {
  qvn_power_on(0U, 0U);
  (void)settings_set(is_tx ? SETTINGS_ID_TX_WPM : SETTINGS_ID_RX_WPM, speed);
  (void)settings_set(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM, eff);
  qvn_open_vary();
  qvn_configure(is_tx, true, is_callsigns, length, is_vary_off);
}

static void qb_go(bool is_callsigns, uint8_t length, bool is_vary_off, uint16_t time) {
  qb_start(time, qvn_shape(is_callsigns, length, is_vary_off), KOCH_WORD_ALPHABET_MAX);
}

static bool qb_clean(void) {
  if (qb.violations != 0U) {
    fprintf(stderr, "band checker: %u violations\n", qb.violations);
  }
  return (qb.violations == 0U) && (qvn.mismatches == 0U);
}

/* ---------- Scenarios ---------- */

/* The model itself against the literal values of ui-ux.md 5.22.9.2 and 9.11 (V-260). */
static void test_model_values(void) {
  static const struct {
    unsigned w;
    unsigned e;
    const char* text;
    int column;
    int x0;
    int x1;
  } cases[] = {
      {5U, 5U, "5/5 WPM", 9, 42, 86},     {9U, 9U, "9/9 WPM", 9, 42, 86},     {10U, 5U, "10/5 WPM", 8, 37, 86},
      {23U, 5U, "23/5 WPM", 8, 37, 86},   {50U, 9U, "50/9 WPM", 8, 37, 86},   {10U, 10U, "10/10 WPM", 8, 37, 91},
      {23U, 23U, "23/23 WPM", 8, 37, 91}, {50U, 10U, "50/10 WPM", 8, 37, 91}, {50U, 50U, "50/50 WPM", 8, 37, 91},
  };
  size_t index;
  for (index = 0U; index < sizeof(cases) / sizeof(cases[0]); ++index) {
    const qb_band_t band = qb_band(cases[index].w, cases[index].e);
    TEST_ASSERT(strcmp(band.text, cases[index].text) == 0);
    TEST_ASSERT_EQUAL(cases[index].column, band.column);
    TEST_ASSERT_EQUAL(cases[index].x0, band.x0);
    TEST_ASSERT_EQUAL(cases[index].x1, band.x1);
  }
}

/*
 * V-255, AC-T82, AC-T85: VRX(50, 10), RX Attempts 3, Length 4, Vary Length Off. Every step and its exact dirty pages:
 * the start, ITEM, a narrowing tap, a pick, a wrong answer, the retry, a replay, the answer state, a replay there, the
 * enter tap at the end of the result, and the GAP with the band of item 2.
 */
static void test_v255_rx_steps(void) {
  char item[TRAINING_TEXT_SIZE];
  unsigned index;
  qb_open(false, 50U, 10U, false, 4U, true);
  qb_go(false, 4U, true, HARNESS_T0);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT_EQUAL(PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  /* The first character: the narrowing taps give page 7 only, the pick pages 3, 4 and 7. */
  for (index = 0U; index < KEYBOARD_DEPTH_MAX; ++index) {
    uint8_t group;
    uint8_t target = 0U;
    uint8_t probe;
    for (probe = 0U; probe < keyboard_count(); ++probe) {
      if (keyboard_char(probe) == item[0]) {
        target = probe;
      }
    }
    for (group = 0U; group < KEYBOARD_GROUP_COUNT; ++group) {
      const uint8_t first = keyboard_group_first(group);
      if ((target >= first) && (target < (uint8_t)(first + keyboard_group_size(group)))) {
        break;
      }
    }
    qb_act(qvn_group_taps[group]);
    if (keyboard_depth() == 0U) {
      TEST_ASSERT_EQUAL(PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
      break;
    }
    TEST_ASSERT_EQUAL(PAGE(7), qb.last_dirty);
  }
  for (index = 1U; index < 4U; ++index) {
    (void)qb_pick((index == 3U) ? qvn_other_char(item[3]) : item[index]);
  }
  TEST_ASSERT(status("Wrong"));
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 2 of 3"));
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
  qb_act(LONG_EVENT(ENTER_EVENT));
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  qb_rx_text(true);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  qb_rx_text(true);
  TEST_ASSERT(status("Wrong. The answer is:"));
  TEST_ASSERT(keys("", "", "", "Next"));
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
  qb_act(LONG_EVENT(ENTER_EVENT));
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  qb_act(ENTER_EVENT);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT_EQUAL(PAGE(0) | PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5) | PAGE(7), qb.last_dirty);
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(1, 4));
  TEST_ASSERT(qb_band_is(QB_RX_ROW, qvn.model.speed, qb_min(10U, qvn.model.speed)));
  TEST_ASSERT(qb_clean());
}

/*
 * V-258 run 1, AC-T85: VTX(40, 10), TX Attempts 3, Show CW Code On, TX Char Marker On, Length 4, Vary Length Off.
 * The exact dirty pages of each step, the answer code in row 5 with page 6 clean, then the GAP.
 */
static void test_v258_tx_steps(void) {
  char item[TRAINING_TEXT_SIZE];
  size_t keyer_starts;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
  (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, 0U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 40U);
  (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 10U);
  qvn_open_vary();
  qvn_configure(true, true, false, 4U, true);
  qb_go(false, 4U, true, HARNESS_T0);
  /* A DIT in the start pause and the CHAR_GAP that the keyer sends after it: dropped, no page. */
  qb_key(KEYER_EVENT_DIT, false);
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  qb_key(KEYER_EVENT_CHAR_GAP, false);
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT_EQUAL(PAGE(3) | PAGE(4), qb.last_dirty);
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  /* Attempt 1: the first element, the correct first character, then a wrong second character. */
  qb_key_char(item[0], true);
  TEST_ASSERT_EQUAL(PAGE(7), qb.last_dirty);
  {
    const uint8_t pattern = morse_encode(item[0]);
    uint8_t shift = 0U;
    while ((uint8_t)(pattern >> shift) > 1U) {
      ++shift;
    }
    /* The rest of the elements after the first one, then the CHAR_GAP. */
    --shift;
    while (shift != 0U) {
      --shift;
      qb_key((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT, true);
      TEST_ASSERT_EQUAL(PAGE(7), qb.last_dirty);
    }
    qb_key(KEYER_EVENT_CHAR_GAP, false);
  }
  TEST_ASSERT_EQUAL(PAGE(3) | PAGE(4), qb.last_dirty);
  qb_key_char(qb_tx_wrong(item[1]), false);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4), qb.last_dirty);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 2 of 3"));
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7), qb.last_dirty);
  TEST_ASSERT(body_off(7, 7));
  /* Attempt 2: one correct character, then a pause too long. */
  qb_key_char(item[0], false);
  qb_key(KEYER_EVENT_WORD_GAP, false);
  TEST_ASSERT(status("Wrong: pause too long"));
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4), qb.last_dirty);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 3 of 3"));
  /* Attempt 3: a wrong character at the first position: the code of the expected character in row 5. */
  qb_key_char(qb_tx_wrong(item[0]), false);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
  TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5), qb.last_dirty);
  TEST_ASSERT(code_is(qb_code_of(item[0])));
  keyer_starts = fake_keyer_start_count();
  (void)qb_run_to(TRAINING_PHASE_GAP);
  TEST_ASSERT_EQUAL(keyer_starts + 1U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(PAGE(0) | PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6) | PAGE(7), qb.last_dirty);
  TEST_ASSERT(body_off(1, 5));
  TEST_ASSERT(body_off(7, 7));
  TEST_ASSERT(qb_clean());
}

/*
 * AC-T82, AC-T85, F24, F25, F32 for RX: sessions with every answer kind, both content types, 3 attempts and
 * unlimited, to the end screen. Then RX Speed 10 and Eff. Speed 10 over seeds until the sessions show a same pair at
 * a GAP, a 9 to 7 cell change and a 7 to 9 cell change.
 */
static void test_rx_sessions(void) {
  unsigned run;
  unsigned same = 0U;
  unsigned narrower = 0U;
  unsigned wider = 0U;
  for (run = 0U; run < 4U; ++run) {
    unsigned score;
    qb_open(false, (run == 1U) ? 40U : 50U, (run == 0U) ? 10U : 50U, run == 3U, (uint8_t)(3U + run), run == 2U);
    (void)settings_set(SETTINGS_ID_RX_UNLIMITED, run & 1U);
    qb_go(run == 3U, (uint8_t)(3U + run), run == 2U, (uint16_t)(HARNESS_T0 + 7U * run));
    score = qb_session(run);
    TEST_ASSERT(qb_is_end_screen(score));
    TEST_ASSERT(qb_clean());
    TEST_ASSERT(qb.gaps == 19U);
  }
  for (run = 0U; (run < 40U) && ((same == 0U) || (narrower == 0U) || (wider == 0U)); ++run) {
    unsigned score;
    qb_open(false, 10U, 10U, false, 3U, false);
    qb_go(false, 3U, false, (uint16_t)(HARNESS_T0 + 13U * run));
    score = qb_session(0U);
    TEST_ASSERT(qb_is_end_screen(score));
    TEST_ASSERT(qb_clean());
    same += qb.same_pairs;
    narrower += qb.narrower;
    wider += qb.wider;
  }
  printf("F24/F25 RX: %u same pairs, %u 9-to-7 and %u 7-to-9 changes at a GAP\n", same, narrower, wider);
  TEST_ASSERT((same != 0U) && (narrower != 0U) && (wider != 0U));
}

/*
 * AC-T82, AC-T85, F24, F25, F32 for TX: sessions with every answer kind, both content types, the 4 combinations of
 * Show CW Code and TX Char Marker, 3 attempts and unlimited, to the end screen; then TX Speed 10 for the same pair and
 * the width changes.
 */
static void test_tx_sessions(void) {
  unsigned run;
  unsigned same = 0U;
  unsigned narrower = 0U;
  unsigned wider = 0U;
  for (run = 0U; run < 4U; ++run) {
    unsigned score;
    qb_open(true, 40U, (run == 0U) ? 10U : 40U, run == 3U, (uint8_t)(3U + run), run == 2U);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, run & 1U);
    (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, (run >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, ((run + 1U) >> 1U) & 1U);
    qb_go(run == 3U, (uint8_t)(3U + run), run == 2U, (uint16_t)(HARNESS_T0 + 5U * run));
    score = qb_session(run);
    TEST_ASSERT(qb_is_end_screen(score));
    TEST_ASSERT(qb_clean());
    TEST_ASSERT(qb.gaps == 19U);
  }
  for (run = 0U; (run < 40U) && ((same == 0U) || (narrower == 0U) || (wider == 0U)); ++run) {
    unsigned score;
    qb_open(true, 10U, 10U, false, 3U, false);
    qb_go(false, 3U, false, (uint16_t)(HARNESS_T0 + 13U * run));
    score = qb_session(0U);
    TEST_ASSERT(qb_is_end_screen(score));
    TEST_ASSERT(qb_clean());
    same += qb.same_pairs;
    narrower += qb.narrower;
    wider += qb.wider;
  }
  printf("F24/F25 TX: %u same pairs, %u 9-to-7 and %u 7-to-9 changes at a GAP\n", same, narrower, wider);
  TEST_ASSERT((same != 0U) && (narrower != 0U) && (wider != 0U));
}

/*
 * V-258 run 2: 14 elements of one character give 12 marks, an OVERFLOW drops the character; no keyer event writes
 * row 6 (the checker sees each event as a step).
 */
static void test_v258_marks_and_overflow(void) {
  unsigned index;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 20U);
  (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 20U);
  qvn_open_vary();
  qvn_configure(true, true, false, 3U, false);
  qb_go(false, 3U, false, HARNESS_T0);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  for (index = 0U; index < 14U; ++index) {
    qb_key(((index & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT, true);
  }
  TEST_ASSERT(marks_are(7, 2, ".-.-.-.-.-.-"));
  qb_key(KEYER_EVENT_OVERFLOW, false);
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  qb_key(KEYER_EVENT_CHAR_GAP, false);
  TEST_ASSERT_EQUAL(0U, qb.last_dirty);
  qb_tx_text(99U);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  (void)qb_run_to(TRAINING_PHASE_GAP);
  TEST_ASSERT(qb_clean());
}

/*
 * AC-T83, F27, V-259: VTX(30, 30), Length 4, Vary Length Off, in the 8 combinations of Show CW Code, TX Char Marker
 * and TX Attempts. Cases (a) to (f): the result step has the code of the reference character in row 5, DIRTY(1,3,4,5)
 * with page 6 clean and the band bytes unchanged; row 7 is off with Show CW Code Off. After 2500 ms the GAP: row 5
 * off, page 6 dirty, the band of the next item. A half-keyed character at the skips (c) and (d).
 */
static void test_v259_answer_state(void) {
  unsigned combination;
  unsigned cases = 0U;
  for (combination = 0U; combination < 8U; ++combination) {
    const bool is_code_shown = (combination & 1U) != 0U;
    const bool is_unlimited = (combination & 4U) != 0U;
    unsigned kind;
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, is_code_shown ? 1U : 0U);
    (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, (combination >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, is_unlimited ? 1U : 0U);
    (void)settings_set(SETTINGS_ID_TX_WPM, 30U);
    (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 30U);
    qvn_open_vary();
    qvn_configure(true, true, false, 4U, true);
    qb_go(false, 4U, true, (uint16_t)(HARNESS_T0 + combination));
    for (kind = is_unlimited ? 2U : 0U; kind < 6U; ++kind) {
      char item[TRAINING_TEXT_SIZE];
      char expected = '\0';
      unsigned attempt;
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      memcpy(item, (const char*)training_item_text(), sizeof(item));
      if (kind == 0U) {
        for (attempt = 0U; attempt < 3U; ++attempt) {
          (void)qb_run_to(TRAINING_PHASE_ITEM);
          qb_tx_text(2U);
        }
        expected = item[2];
      } else if (kind == 1U) {
        for (attempt = 0U; attempt < 3U; ++attempt) {
          (void)qb_run_to(TRAINING_PHASE_ITEM);
          qb_key_char(item[0], false);
          qb_key_char(item[1], false);
          qb_key(KEYER_EVENT_WORD_GAP, false);
        }
        expected = item[2];
      } else if (kind == 2U) {
        qb_key_char(item[0], true);
        qb_input(LONG_EVENT(R_TAP));
        expected = item[0];
      } else if (kind == 3U) {
        qb_key_char(item[0], false);
        qb_key_char(item[1], false);
        qb_key_char(item[2], true);
        qb_input(LONG_EVENT(R_TAP));
        expected = item[2];
      } else if (kind == 4U) {
        qb_key_char(item[0], false);
        qb_key_char(qb_tx_wrong(item[1]), false);
        TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
        qb_input(LONG_EVENT(R_TAP));
        expected = item[1];
      } else {
        qb_key_char(item[0], false);
        qb_key(KEYER_EVENT_WORD_GAP, false);
        TEST_ASSERT(status("Wrong: pause too long"));
        qb_input(LONG_EVENT(R_TAP));
        expected = item[1];
      }
      ++cases;
      if (!TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check()) ||
          !TEST_ASSERT_EQUAL(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5), qb.last_dirty) ||
          !TEST_ASSERT(code_is(qb_code_of(expected)))) {
        fprintf(stderr, "V-259 combination %u case %c, item %s\n", combination, (char)('a' + kind), item);
      }
      if (!is_code_shown) {
        TEST_ASSERT(body_off(7, 7));
      }
      (void)qb_run_to(TRAINING_PHASE_GAP);
      TEST_ASSERT(body_off(5, 5));
      TEST_ASSERT((qb.last_dirty & PAGE(6)) != 0U);
    }
    TEST_ASSERT(qb_clean());
  }
  TEST_ASSERT_EQUAL(4U * 6U + 4U * 4U, cases);
}

/* A whole-screen render of the state equals the frame of the step in the pages of @p mask; the frame is put back. */
static bool qb_render_matches(uint8_t mask, uint8_t* differing) {
  static uint8_t saved[QB_FB_SIZE];
  uint8_t page;
  bool is_same = true;
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    memcpy(&saved[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
  }
  menu_render();
  *differing = 0U;
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    if (memcmp(&saved[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH) != 0) {
      *differing = (uint8_t)(*differing | PAGE(page));
      if ((mask & PAGE(page)) != 0U) {
        is_same = false;
      }
    }
    memcpy(lcd_fb_page(page), &saved[page * LCD_WIDTH], LCD_WIDTH);
  }
  harness_clear_dirty();
  return is_same;
}

/*
 * F26, V-263 for RX and TX: a render in the start pause, Item, a Wrong result, the retry, the answer state (RX) or
 * the failed result (TX), the skip result and the blank moment. The band page always equals the step. The other pages
 * equal it too, except the two exceptions of the code before the band (finding of the T23 report): the RX blank
 * moment after an answer (pages 3, 4) and the TX keyed marks of row 7. Both are reported, not accepted as band
 * behavior.
 */
static void test_v263_render(void) {
  unsigned mode;
  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    const uint8_t band_bit = PAGE(is_tx ? QB_TX_ROW : QB_RX_ROW);
    uint8_t differing;
    unsigned state;
    unsigned rx_gap_exceptions = 0U;
    unsigned tx_mark_exceptions = 0U;
    qb_open(is_tx, 30U, 30U, false, 4U, true);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
    qb_go(false, 4U, true, HARNESS_T0);
    TEST_ASSERT(qb_render_matches(QB_ALL_PAGES, &differing));
    for (state = 0U; state < 4U; ++state) {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
      TEST_ASSERT(qb_render_matches(is_tx ? (uint8_t)~PAGE(7) : QB_ALL_PAGES, &differing));
      if (state == 0U) {
        if (is_tx) {
          qb_tx_text(0U);
        } else {
          qb_rx_text(true);
        }
        TEST_ASSERT(qb_render_matches(is_tx ? (uint8_t)~PAGE(7) : QB_ALL_PAGES, &differing));
        tx_mark_exceptions += ((differing & PAGE(7)) != 0U) ? 1U : 0U;
        (void)qb_run_to(TRAINING_PHASE_ITEM);
        TEST_ASSERT(qb_render_matches(QB_ALL_PAGES, &differing));
        while (training_last_check() != TRAINING_CHECK_FAILED) {
          (void)qb_run_to(TRAINING_PHASE_ITEM);
          if (is_tx) {
            qb_tx_text(0U);
          } else {
            qb_rx_text(true);
          }
        }
      } else if (state == 1U) {
        /* The RX skip acts and mixes the RNG; the TX skip does not mix. */
        if (is_tx) {
          qb_input(LONG_EVENT(R_TAP));
        } else {
          qb_act(LONG_EVENT(R_TAP));
        }
      } else {
        if (is_tx) {
          qb_tx_text(99U);
        } else {
          qb_rx_text(false);
        }
      }
      TEST_ASSERT(training_phase() == TRAINING_PHASE_RESULT);
      TEST_ASSERT(qb_render_matches(is_tx ? (uint8_t)~PAGE(7) : QB_ALL_PAGES, &differing));
      tx_mark_exceptions += ((differing & PAGE(7)) != 0U) ? 1U : 0U;
      if (!is_tx && (training_last_check() == TRAINING_CHECK_FAILED)) {
        qb_act(ENTER_EVENT);
      }
      qb_run_to_gap_or_end();
      TEST_ASSERT(qb_render_matches(is_tx ? (uint8_t)~PAGE(7) : (uint8_t)~(PAGE(3) | PAGE(4)), &differing));
      TEST_ASSERT((differing & band_bit) == 0U);
      rx_gap_exceptions += ((differing & (PAGE(3) | PAGE(4))) != 0U) ? 1U : 0U;
    }
    printf("V-263 %s: render exceptions of the code before the band: RX GAP item line %u, TX row 7 marks %u\n",
           is_tx ? "TX" : "RX", rx_gap_exceptions, tx_mark_exceptions);
    TEST_ASSERT(qb_clean());
  }
}

/* RX row 5 and TX row 6 are off in every step of a Koch or Callsigns session; returns the steps seen. */
static unsigned qb_noband_steps;
static unsigned qb_noband_failures;

static void qb_noband_check(bool is_tx) {
  const int r = is_tx ? QB_TX_ROW : QB_RX_ROW;
  if ((lcd_fb_dirty_mask() != 0U) && qb_is_session_phase(training_phase())) {
    ++qb_noband_steps;
    if (training_is_vary_speed() || !body_off(r, r)) {
      ++qb_noband_failures;
    }
  }
  harness_clear_dirty();
}

static void qb_noband_run(bool is_tx, unsigned duration) {
  for (; duration > 0U; --duration) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    qb_noband_check(is_tx);
  }
}

static void qb_noband_event(bool is_tx, button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
  qb_noband_check(is_tx);
}

/* RX without the tracker: the item through the group keyboard, wrong first when @p is_wrong. */
static void qb_noband_rx(bool is_wrong) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; (item[index] != '\0') && (training_phase() == TRAINING_PHASE_ITEM); ++index) {
    const char character = ((index == 0U) && is_wrong) ? qvn_other_char(item[0]) : item[index];
    uint8_t target = 0U;
    uint8_t probe;
    unsigned guard;
    for (probe = 0U; probe < keyboard_count(); ++probe) {
      if (keyboard_char(probe) == character) {
        target = probe;
      }
    }
    for (guard = 0U; guard < KEYBOARD_DEPTH_MAX; ++guard) {
      uint8_t group;
      for (group = 0U; group < KEYBOARD_GROUP_COUNT; ++group) {
        const uint8_t first = keyboard_group_first(group);
        if ((target >= first) && (target < (uint8_t)(first + keyboard_group_size(group)))) {
          break;
        }
      }
      qb_noband_event(false, qvn_group_taps[group]);
      if (keyboard_depth() == 0U) {
        break;
      }
    }
  }
}

static void qb_noband_key(char character) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    fake_keyer_push_event((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
    qb_noband_run(true, 1U);
  }
  fake_keyer_push_event(KEYER_EVENT_CHAR_GAP);
  qb_noband_run(true, 1U);
}

/* Three items: wrong then right, three wrong (answer state or failed result), a skip; each to its next pause. */
static void qb_noband_items(bool is_tx) {
  unsigned item;
  for (item = 0U; item < 3U; ++item) {
    unsigned attempt;
    unsigned guard;
    for (guard = 0U; (training_phase() != TRAINING_PHASE_ITEM) && (guard < QB_GUARD); ++guard) {
      qb_noband_run(is_tx, 1U);
    }
    for (attempt = 0U; attempt < ((item == 2U) ? 0U : ((item == 1U) ? 3U : 1U)); ++attempt) {
      for (guard = 0U; (training_phase() != TRAINING_PHASE_ITEM) && (guard < QB_GUARD); ++guard) {
        qb_noband_run(is_tx, 1U);
      }
      if (is_tx) {
        qb_noband_key(qb_tx_wrong(training_item_text()[0]));
      } else {
        qb_noband_rx(true);
      }
    }
    if (item == 2U) {
      qb_noband_event(is_tx, LONG_EVENT(R_TAP));
    } else if (item == 0U) {
      for (guard = 0U; (training_phase() != TRAINING_PHASE_ITEM) && (guard < QB_GUARD); ++guard) {
        qb_noband_run(is_tx, 1U);
      }
      if (is_tx) {
        size_t index;
        char text[TRAINING_TEXT_SIZE];
        memcpy(text, (const char*)training_item_text(), sizeof(text));
        for (index = 0U; text[index] != '\0'; ++index) {
          qb_noband_key(text[index]);
        }
      } else {
        qb_noband_rx(false);
      }
    }
    if (!is_tx && (training_last_check() == TRAINING_CHECK_FAILED)) {
      qb_noband_event(false, ENTER_EVENT);
    }
    for (guard = 0U; (training_phase() != TRAINING_PHASE_GAP) && (guard < QB_GUARD); ++guard) {
      qb_noband_run(is_tx, 1U);
    }
  }
}

/*
 * F28, AC-T84: a Vary Speed session, then a Callsigns session, then Koch Receiving and Koch Sending from the main
 * menu, in both orders of the modes. No band in any step: RX row 5 and TX row 6 off, training_is_vary_speed() false.
 */
static void test_no_band_after_vary(void) {
  unsigned mode;
  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    qb_open(is_tx, 30U, 30U, false, 4U, false);
    qb_go(false, 4U, false, HARNESS_T0);
    if (is_tx) {
      qb_tx_item(TX_RIGHT);
    } else {
      qb_rx_item(RX_RIGHT);
    }
    qb_run_to_gap_or_end();
    TEST_ASSERT(qb_clean());
    qb.is_active = false;
    qb_noband_steps = 0U;
    qb_noband_failures = 0U;
    qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
    TEST_ASSERT(qvn_is_list_at(1U));
    qvn_step(BUTTON_EVENT_PREV);
    qvn_step(BUTTON_EVENT_ENTER);
    /* Callsigns: Mode, then Chars Full, from the focus on Start. */
    qvn_step(BUTTON_EVENT_NEXT);
    qvn_step(BUTTON_EVENT_ENTER);
    qvn_step(BUTTON_EVENT_PREV);
    qvn_steps(BUTTON_EVENT_NEXT, is_tx ? 1U : 0U);
    qvn_step(BUTTON_EVENT_ENTER);
    qvn_step(BUTTON_EVENT_NEXT);
    qvn_step(BUTTON_EVENT_ENTER);
    qvn_step(BUTTON_EVENT_PREV);
    qvn_step(BUTTON_EVENT_NEXT);
    qvn_step(BUTTON_EVENT_ENTER);
    qvn_step(BUTTON_EVENT_PREV);
    qvn_step(BUTTON_EVENT_PREV);
    harness_clear_dirty();
    qb_noband_event(is_tx, BUTTON_EVENT_ENTER);
    TEST_ASSERT(training_is_free() && !training_is_vary_speed());
    TEST_ASSERT_EQUAL(is_tx ? TRAINING_MODE_SENDING : TRAINING_MODE_RECEIVING, training_mode());
    TEST_ASSERT(body_off(is_tx ? QB_TX_ROW : QB_RX_ROW, is_tx ? QB_TX_ROW : QB_RX_ROW));
    qb_noband_items(is_tx);
    qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
    qvn_step(BUTTON_EVENT_MENU);
    qvn_steps(BUTTON_EVENT_PREV, 2U);
    fake_koch_item_push("KM");
    fake_koch_item_push("MK");
    qvn_step(BUTTON_EVENT_ENTER);
    qb_noband_event(false, BUTTON_EVENT_ENTER);
    TEST_ASSERT(!training_is_vary_speed() && !training_is_free());
    qb_noband_items(false);
    qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
    qvn_step(BUTTON_EVENT_NEXT);
    qvn_step(BUTTON_EVENT_ENTER);
    TEST_ASSERT(blank(6));
    qb_noband_event(true, BUTTON_EVENT_ENTER);
    TEST_ASSERT(!training_is_vary_speed() && !training_is_free());
    qb_noband_items(true);
    printf("F28 %s first: %u steps, %u with a band\n", is_tx ? "TX" : "RX", qb_noband_steps, qb_noband_failures);
    TEST_ASSERT(qb_noband_steps > 30U);
    TEST_ASSERT_EQUAL(0U, qb_noband_failures);
  }
}

/*
 * F29, V-252, D-T148: a long menu/back in the start pause, Item, a Wrong result, the answer state (RX) or the failed
 * result (TX), the blank moment and the end screen, and menu/back on the end screen, both modes. FTLIST2 with no band
 * pixel (rows 3-7 off). The band page is dirty at the leave when the band was on. A new entry and session draw the
 * band at the session start (qb_start()).
 */
static void test_leave_each_state(void) {
  unsigned run;
  for (run = 0U; run < 14U; ++run) {
    const bool is_tx = run >= 7U;
    const unsigned state = run % 7U;
    const int r = is_tx ? QB_TX_ROW : QB_RX_ROW;
    unsigned attempt;
    qb_open(is_tx, 35U, 20U, false, 4U, false);
    qb_go(false, 4U, false, (uint16_t)(HARNESS_T0 + run));
    if ((state >= 1U) && (state <= 4U)) {
      (void)qb_run_to(TRAINING_PHASE_ITEM);
    }
    if (state == 2U) {
      if (is_tx) {
        qb_tx_text(0U);
      } else {
        qb_rx_text(true);
      }
    } else if (state == 3U) {
      for (attempt = 0U; attempt < 3U; ++attempt) {
        (void)qb_run_to(TRAINING_PHASE_ITEM);
        if (is_tx) {
          qb_tx_text(0U);
        } else {
          qb_rx_text(true);
        }
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
    } else if (state == 4U) {
      if (is_tx) {
        qb_tx_text(99U);
      } else {
        qb_rx_text(false);
      }
      (void)qb_run_to(TRAINING_PHASE_GAP);
    } else if (state >= 5U) {
      (void)qb_session(0U);
    }
    TEST_ASSERT(qb_clean());
    qb.is_active = false;
    harness_clear_dirty();
    if (state == 6U) {
      qvn_step(BUTTON_EVENT_MENU);
    } else {
      harness_pins_for(BUTTON_BIT_MENU, QB_LONG_HOLD_MS);
      harness_pins_for(0U, QVN_PROBE_MS);
    }
    TEST_ASSERT(qvn_is_list_at(1U));
    TEST_ASSERT(body_off(r, r));
    if (state <= 4U) {
      TEST_ASSERT((lcd_fb_dirty_mask() & PAGE(r)) != 0U);
    }
    qvn_step(BUTTON_EVENT_ENTER);
    TEST_ASSERT_EQUAL(MENU_SCREEN_FREE_TRAINING, menu_screen());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    qb_go(false, 4U, false, (uint16_t)(harness_now + 3U));
    (void)qb_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT(qb_clean());
  }
}

/*
 * F30, V-264: the band for every pair w 5-50, e 5-w, in RX row 5 and TX row 6, drawn by the band function on a clear
 * framebuffer: SPEEDBAND, only x 37-91, only its own row, never y 55 in RX, 7 to 9 cells, the whole text inside the
 * band. Outside a Vary Speed session: no pixel and no dirty page.
 */
static void test_v264_all_pairs(void) {
  unsigned mode;
  unsigned pairs = 0U;
  qvn_power_on(0U, 0U);
  /* An effective speed setting stays at most the speed setting, so both tops go to 50 first. */
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 50U);
  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    const int r = is_tx ? QB_TX_ROW : QB_RX_ROW;
    unsigned w;
    for (w = 5U; w <= 50U; ++w) {
      uint16_t seed;
      unsigned e;
      bool is_found = false;
      for (seed = 1U; (seed < 5000U) && !is_found; ++seed) {
        training_prepare(is_tx ? TRAINING_MODE_SENDING : TRAINING_MODE_RECEIVING, (uint8_t)w, KOCH_WORD_LEN_MAX, false);
        training_set_free(KOCH_WORD_ALPHABET_MAX);
        training_set_vary_speed(QVM_LENGTH_MIN);
        rng_seed(seed);
        training_start();
        is_found = training_item_wpm() == w;
      }
      if (!TEST_ASSERT(is_found)) {
        continue;
      }
      for (e = 5U; e <= w; ++e) {
        const qb_band_t band = qb_band(w, e);
        bool is_inside = true;
        int x;
        int y;
        (void)settings_set(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM, e);
        TEST_ASSERT_EQUAL(e, settings_get(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM));
        lcd_fb_clear();
        training_screen_draw_speed_band();
        for (y = 0; y < 64; ++y) {
          for (x = 0; x < 128; ++x) {
            if (pixel(x, y) && ((y / 8 != r) || (x < 37) || (x > 91) || ((y == 55) && !is_tx))) {
              is_inside = false;
            }
          }
        }
        ++pairs;
        if (!TEST_ASSERT(qb_band_is(r, w, e) && is_inside && (band.length >= 7) && (band.length <= 9) &&
                         (2 + 5 * band.column >= band.x0) && (2 + 5 * (band.column + band.length) - 1 <= band.x1))) {
          fprintf(stderr, "V-264: pair %u/%u in row %d\n", w, e, r);
        }
      }
    }
  }
  TEST_ASSERT_EQUAL(2U * 1081U, pairs);
  training_set_vary_speed(QVM_SHAPE_OFF);
  lcd_fb_clear();
  harness_clear_dirty();
  training_screen_draw_speed_band();
  TEST_ASSERT(body_off(0, 7));
  TEST_ASSERT(dirty_is(0U));
  training_stop();
}

/*
 * F31: TX keyer events queued across the GAP redraw. The session runs once to find the tick of a GAP, then again with
 * the same inputs. Variant 0: DIT, DAH and CHAR_GAP read in the same poll as the GAP event. Variant 1: DIT and DAH with
 * no CHAR_GAP in that poll. Variant 2: DIT, DAH and CHAR_GAP in the pass after the GAP. In each, no event writes row 6
 * (the checker), row 7 is off after the GAP, and the next item keyed right gives Correct (the drop rules of 5.13.2 and
 * the keyer restart of D-T116).
 */
static uint16_t qb_f31_run(unsigned variant, uint16_t gap_tick) {
  uint16_t found = 0U;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 30U);
  (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 15U);
  qvn_open_vary();
  qvn_configure(true, true, false, 3U, false);
  qb_go(false, 3U, false, HARNESS_T0);
  (void)qb_run_to(TRAINING_PHASE_ITEM);
  qb_tx_text(99U);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  while ((training_phase() == TRAINING_PHASE_RESULT) && (harness_now < 60000U)) {
    if ((gap_tick != 0U) && ((uint16_t)(harness_now + 1U) == gap_tick) && (variant <= 1U)) {
      fake_keyer_push_event(KEYER_EVENT_DIT);
      fake_keyer_push_event(KEYER_EVENT_DAH);
      if (variant == 0U) {
        fake_keyer_push_event(KEYER_EVENT_CHAR_GAP);
      }
    }
    qb_pass();
  }
  found = harness_now;
  if (!TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase())) {
    return found;
  }
  if (gap_tick != 0U) {
    TEST_ASSERT_EQUAL(gap_tick, harness_now);
    TEST_ASSERT_EQUAL(0U, fake_keyer_pending_count());
    if (variant == 2U) {
      fake_keyer_push_event(KEYER_EVENT_DIT);
      fake_keyer_push_event(KEYER_EVENT_DAH);
      fake_keyer_push_event(KEYER_EVENT_CHAR_GAP);
      qb_pass();
    }
    TEST_ASSERT(body_off(7, 7));
    (void)qb_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT(body_off(7, 7));
    qb_tx_text(99U);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    (void)qb_run_to(TRAINING_PHASE_GAP);
    TEST_ASSERT(qb_clean());
  }
  return found;
}

static void test_f31_keyer_events_across_gap(void) {
  const uint16_t gap_tick = qb_f31_run(0U, 0U);
  unsigned variant;
  for (variant = 0U; variant < 3U; ++variant) {
    (void)qb_f31_run(variant, gap_tick);
  }
}

/*
 * F32, D-T148: the end of a session from each last-item state: RX Correct, RX answer state, TX Correct, TX failed
 * result, TX skip. The free end screen with the header pair of item 20 and no band; the band page is dirty at END.
 */
static void test_f32_end_from_each_state(void) {
  unsigned run;
  for (run = 0U; run < 5U; ++run) {
    const bool is_tx = run >= 2U;
    unsigned item;
    qb_open(is_tx, 45U, 45U, false, 3U, false);
    qb_go(false, 3U, false, (uint16_t)(HARNESS_T0 + run));
    for (item = 1U; item < QVM_ITEMS; ++item) {
      if (is_tx) {
        qb_tx_item(TX_RIGHT);
      } else {
        qb_rx_item(RX_RIGHT);
      }
      qb_run_to_gap_or_end();
    }
    if (run == 0U) {
      qb_rx_item(RX_RIGHT);
    } else if (run == 1U) {
      qb_rx_item(RX_FAILED);
    } else if (run == 2U) {
      qb_tx_item(TX_RIGHT);
    } else if (run == 3U) {
      qb_tx_item(TX_FAILED);
    } else {
      qb_tx_item(TX_SKIP_HALF);
    }
    TEST_ASSERT(qb_run_to(TRAINING_PHASE_END));
    TEST_ASSERT((qb.last_dirty & PAGE(qb.row)) != 0U);
    TEST_ASSERT(qb_is_end_screen((run == 0U) || (run == 2U) ? 20U : 19U));
    TEST_ASSERT(qb_clean());
  }
}

int main(void) {
  TEST_RUN(test_model_values);
  TEST_RUN(test_v255_rx_steps);
  TEST_RUN(test_v258_tx_steps);
  TEST_RUN(test_rx_sessions);
  TEST_RUN(test_tx_sessions);
  TEST_RUN(test_v258_marks_and_overflow);
  TEST_RUN(test_v259_answer_state);
  TEST_RUN(test_v263_render);
  TEST_RUN(test_no_band_after_vary);
  TEST_RUN(test_leave_each_state);
  TEST_RUN(test_v264_all_pairs);
  TEST_RUN(test_f31_keyer_events_across_gap);
  TEST_RUN(test_f32_end_from_each_state);
  return TEST_FINISH();
}
