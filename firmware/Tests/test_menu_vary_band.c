/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * The speed band of Vary Speed sessions at the menu seam (references/internal/training_spec.md section 26, AC-T82 to
 * AC-T85; ui-ux.md sections 5.22.9 and 9.11, V-255 and V-258 to V-264). The real menu, buttons, modes, engine,
 * progress, RNG and callsign generator run with a fake keyer, a fake player and fake Koch items.
 *
 * V-262 compares Koch and Callsigns sessions with goldens: a hash of every frame and dirty mask of a fixed script. The
 * hashes come from the same script on the code of commit 5c62558, before the speed band.
 */

#include "cw/morse.h"
#include "koch/keyboard.h"
#include "koch/koch.h"
#include "menu_internal.h"
#include "modes/training.h"
#include "support/training_harness.h"
#include "training_screen_internal.h"
#include "util/rng.h"

#define F_MODE 1
#define F_CHARS 2
#define F_TYPE 3
#define F_LENGTH 4
#define F_VARY 5
#define ITEMS TRAINING_FREE_ITEMS
#define RX_BAND_ROW 5
#define TX_BAND_ROW 6
#define ALL_PAGES 0xFFU
#define FB_SIZE (LCD_PAGE_COUNT * LCD_WIDTH)
#define SEARCH_LIMIT 400U

/* ---------- Steps and navigation ---------- */

static void step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static void steps(button_event_t event, unsigned count) {
  for (; count > 0U; --count) {
    step(event);
  }
}

/* Passes from the next ms until the engine is in @p phase. */
static void run_to_phase(training_phase_t phase) {
  unsigned guard = 0U;
  while ((training_phase() != phase) && (guard < 20000U)) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  }
}

/* FTL: main menu row 3, then enter. The cursor of the list is on Callsigns. */
static void open_list(void) {
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
}

/* VCFG: FTL, next, enter. The focus is on Start. */
static void open_vary(void) {
  open_list();
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
}

/* From the focus on Start: the value of @p row goes to @p value, and the focus goes back to Start. */
static void set_value(int row, unsigned value) {
  const unsigned first = (row == F_LENGTH) ? TRAINING_VARY_LENGTH_MIN : 0U;

  steps(BUTTON_EVENT_NEXT, (unsigned)row);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, KOCH_WORD_LEN_MAX);
  steps(BUTTON_EVENT_NEXT, value - first);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, (unsigned)row);
}

/* CHARS FULL of the Callsigns screen (ui-ux.md 9.13), from the focus on Start back to it. */
static void select_callsigns_full(void) {
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
}

/* CFG of the Callsigns program, then MODE TX (ui-ux.md 9.13) when @p is_tx, then Chars Full. The focus ends on Start.
 */
static void open_callsigns(bool is_tx) {
  open_list();
  step(BUTTON_EVENT_ENTER);
  if (is_tx) {
    step(BUTTON_EVENT_NEXT);
    step(BUTTON_EVENT_ENTER);
    step(BUTTON_EVENT_NEXT);
    step(BUTTON_EVENT_ENTER);
    step(BUTTON_EVENT_PREV);
  }
  select_callsigns_full();
}

/*
 * Callsigns RX, Learned and Portable Off; Vary Speed RX, Learned, Random, the RX default Length, Vary Length On and
 * Portable Off.
 */
static void reset_programs(void) {
  static const button_event_t events[] = {
      BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT,  BUTTON_EVENT_ENTER, BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
  };
  static const button_event_t vary_portable_off[] = {
      BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
  };
  size_t index;

  for (index = 0U; index < sizeof(events) / sizeof(events[0]); ++index) {
    step(events[index]);
  }
  harness_power_on();
  open_vary();
  set_value(F_TYPE, 1U);
  for (index = 0U; index < sizeof(vary_portable_off) / sizeof(vary_portable_off[0]); ++index) {
    step(vary_portable_off[index]);
  }
  set_value(F_TYPE, 0U);
  set_value(F_MODE, 1U);
  set_value(F_MODE, 0U);
  set_value(F_CHARS, 0U);
  set_value(F_VARY, 0U);
}

/* Power-on with an empty EEPROM and the default values of both programs. */
static void power_on(void) {
  fake_iap_reset();
  harness_power_on();
  reset_programs();
  harness_power_on();
  fake_koch_item_reset();
}

/*
 * VRX(s, f) or VTX(s, f) of ui-ux.md 9.11 up to the focus on Start, with Length @p length and Vary Length Off when
 * @p length is not 0. The session is not started.
 */
static void configure_vary(bool is_tx, unsigned speed, unsigned eff, unsigned length) {
  power_on();
  (void)settings_set(is_tx ? SETTINGS_ID_TX_WPM : SETTINGS_ID_RX_WPM, speed);
  (void)settings_set(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM, eff);
  open_vary();
  if (is_tx) {
    set_value(F_MODE, 1U);
  }
  set_value(F_CHARS, 1U);
  if (length != 0U) {
    set_value(F_LENGTH, length);
    set_value(F_VARY, 1U);
  }
}

/*
 * From the focus on Start: starts sessions until item 1 has the item speed @p wpm. Each try leaves with a long
 * menu/back and opens the screen again, so the next press seeds the RNG with another tick.
 */
static bool start_with_wpm(unsigned wpm) {
  unsigned attempt;

  for (attempt = 0U; attempt < SEARCH_LIMIT; ++attempt) {
    step(BUTTON_EVENT_ENTER);
    if (training_item_wpm() == wpm) {
      return true;
    }
    step(LONG_EVENT(BUTTON_EVENT_MENU));
    step(BUTTON_EVENT_ENTER);
  }
  return false;
}

/* ---------- RX answers through the group keyboard ---------- */

static const button_event_t group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

static button_event_t group_tap_of(char character) {
  uint8_t target = 0xFFU;
  uint8_t index;
  uint8_t group;

  for (index = 0U; index < keyboard_count(); ++index) {
    if (keyboard_char(index) == character) {
      target = index;
    }
  }
  for (group = 0U; group < KEYBOARD_GROUP_COUNT; ++group) {
    const uint8_t first = keyboard_group_first(group);
    if ((target >= first) && (target < (uint8_t)(first + keyboard_group_size(group)))) {
      return group_taps[group];
    }
  }
  TEST_ASSERT(false);
  return BUTTON_EVENT_NONE;
}

/*
 * Taps the groups that lead to @p character. Each narrowing tap must dirty page 7 only and keep the band row of the
 * frame before. The frame is marked before the last tap, so the caller checks the pick step.
 */
static void pick(char character, int band_row) {
  unsigned guard;

  for (guard = 0U; guard < KEYBOARD_DEPTH_MAX; ++guard) {
    const button_event_t tap = group_tap_of(character);
    harness_mark_frame();
    step(tap);
    if (keyboard_depth() == 0U) {
      return;
    }
    TEST_ASSERT(dirty_is(PAGE(7)));
    if (band_row >= 0) {
      TEST_ASSERT_EQUAL(0,
                        memcmp(&harness_frame_before[band_row * LCD_WIDTH], lcd_fb_page((uint8_t)band_row), LCD_WIDTH));
    }
  }
}

static char other_char(char character) { return (character == 'K') ? 'M' : 'K'; }

/*
 * Picks the characters of @p item from @p first on, with a wrong character at @p wrong_index. Receiving checks the
 * answer only when it is complete, so the last pick is the check; the frame is marked before its last tap.
 */
static void rx_pick_rest(const char* item, size_t first, size_t wrong_index, int band_row) {
  size_t index;

  for (index = first; item[index] != '\0'; ++index) {
    pick((index == wrong_index) ? other_char(item[index]) : item[index], band_row);
  }
}

/* A complete wrong answer to @p item: the first character is wrong. */
static void rx_wrong(const char* item, int band_row) { rx_pick_rest(item, 0U, 0U, band_row); }

/* The current RX item, right at once. */
static void rx_answer(void) {
  char item[TRAINING_TEXT_SIZE];
  uint8_t index;

  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    pick(item[index], -1);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
}

/* ---------- TX answers through the fake keyer ---------- */

static void drain(void) {
  unsigned guard = 0U;
  do {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  } while ((fake_keyer_pending_count() != 0U) && (guard < 100U));
}

static void push(keyer_event_t event) {
  fake_keyer_push_event(event);
  drain();
}

/* The elements of @p character from element @p first on, without the CHAR_GAP. */
static void key_elements_from(char character, unsigned first) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  unsigned element = 0U;

  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    if (element >= first) {
      push((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
    }
    ++element;
  }
}

static void key_elements(char character) { key_elements_from(character, 0U); }

static void key_char(char character) {
  key_elements(character);
  push(KEYER_EVENT_CHAR_GAP);
}

static void tx_answer(void) {
  char item[TRAINING_TEXT_SIZE];
  uint8_t index;

  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    key_char(item[index]);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
}

/* ---------- Probes ---------- */

/* The CODE(p) pattern of @p character: '.' and '-'. */
static const char* code_of(char character) {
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

/* The band of ui-ux.md 5.22.9.2 in row @p r: @p text inverted from column @p column, band x @p x0 to @p x1. */
static bool literal_band_is(int r, const char* text, int column, int x0, int x1) {
  const row_text_t row_text = {column, text, true};
  const int y = (8 * r) + 4;
  return row_matches(r, x0, x1, &row_text, 1U) && pixel(x0, y) && pixel(x1, y) && !pixel(x0 - 1, y) &&
         !pixel(x1 + 1, y);
}

/* SPEEDBAND(r, w, e) of ui-ux.md 9.11. */
static bool speed_band_is(int r, unsigned wpm, unsigned eff) {
  char text[16];
  int length;
  int column;

  (void)snprintf(text, sizeof(text), "%u/%u WPM", wpm, eff);
  length = (int)strlen(text);
  column = (25 - length) / 2;
  if (!literal_band_is(r, text, column, (5 * column) - 3, (5 * column) + (5 * length) + 6)) {
    fprintf(stderr, "band '%s' in row %d\n", text, r);
    return false;
  }
  return true;
}

static int band_row_of(bool is_tx) { return is_tx ? TX_BAND_ROW : RX_BAND_ROW; }

static unsigned eff_setting(bool is_tx) {
  return settings_get(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM);
}

/* VBAND(m): the band of the mode with the pair of the engine, min(effective setting, item speed). */
static bool vband(bool is_tx) {
  const unsigned wpm = training_item_wpm();
  const unsigned eff = (eff_setting(is_tx) < wpm) ? eff_setting(is_tx) : wpm;
  return speed_band_is(band_row_of(is_tx), wpm, eff);
}

/* NOBAND(m) */
static bool noband(bool is_tx) {
  const int r = band_row_of(is_tx);
  return body_off(r, r);
}

/* VHDR(m, i) with the effective setting of the mode. */
static bool vary_header_is(bool is_tx, unsigned item) {
  const unsigned wpm = training_item_wpm();
  const unsigned eff = (eff_setting(is_tx) < wpm) ? eff_setting(is_tx) : wpm;
  char speeds[32];
  char number[16];
  char text[80];

  (void)snprintf(speeds, sizeof(speeds), "%s %u/%u", is_tx ? "TX" : "RX", wpm, eff);
  (void)snprintf(number, sizeof(number), "%u/20", item);
  (void)snprintf(text, sizeof(text), "%-9sVary Speed%*s", speeds, (int)(25U - 19U), number);
  if (!hdr(text)) {
    fprintf(stderr, "header '%s'\n", text);
    return false;
  }
  return true;
}

/* The band and the header show the same pair (D-T139). */
static bool pair_shown(bool is_tx) { return vary_header_is(is_tx, training_shown_item_number()) && vband(is_tx); }

static uint8_t band_bytes[LCD_WIDTH];

static void band_save(bool is_tx) { memcpy(band_bytes, lcd_fb_page((uint8_t)band_row_of(is_tx)), LCD_WIDTH); }

/* BANDSAME */
static bool band_same(bool is_tx) {
  return memcmp(band_bytes, lcd_fb_page((uint8_t)band_row_of(is_tx)), LCD_WIDTH) == 0;
}

static bool is_band_page_dirty(bool is_tx) { return (lcd_fb_dirty_mask() & PAGE(band_row_of(is_tx))) != 0U; }

/* V-263: a whole-screen render from a clear framebuffer gives the frame of the step in the pages of @p mask. */
static bool render_matches_in(uint8_t mask) {
  static uint8_t before[FB_SIZE];
  uint8_t page;
  bool is_same = true;

  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    memcpy(&before[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
  }
  lcd_fb_clear();
  menu_render();
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    if (((mask & PAGE(page)) != 0U) && (memcmp(&before[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH) != 0)) {
      fprintf(stderr, "render: page %u differs\n", (unsigned)page);
      is_same = false;
    }
  }
  return is_same;
}

static bool render_matches(void) { return render_matches_in(ALL_PAGES); }

/* ---------- V-255: Receiving ---------- */

/* V-255, AC-T82, AC-T85: the band of item 1 from the session start to the GAP, then the band of item 2. */
static void test_v255_rx_states(void) {
  char item[TRAINING_TEXT_SIZE];
  size_t plays;

  configure_vary(false, 50U, 10U, 4U);
  harness_set_time(HARNESS_T0);
  harness_mark_frame();
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT(pair_shown(false));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(2, 4));
  TEST_ASSERT(key_bars());
  TEST_ASSERT_EQUAL(KOCH_WORD_ALPHABET_MAX, keyboard_count());
  TEST_ASSERT(dirty_is(ALL_PAGES));
  TEST_ASSERT(margins_off());
  band_save(false);

  harness_mark_frame();
  harness_run_to(HARNESS_T0 + TRAINING_START_MS);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
  TEST_ASSERT(band_same(false));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(3) | PAGE(4) | PAGE(7))));
  memcpy(item, training_item_text(), sizeof(item));
  TEST_ASSERT_EQUAL(4U, strlen(item));

  /* A narrowing tap (checked in pick()) and a pick. */
  pick(item[0], RX_BAND_ROW);
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(3) | PAGE(4) | PAGE(7))));
  TEST_ASSERT(band_same(false));

  rx_pick_rest(item, 1U, 1U, RX_BAND_ROW);
  TEST_ASSERT(status("Wrong"));
  TEST_ASSERT(band_same(false));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7))));

  harness_mark_frame();
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 2 of 3"));
  TEST_ASSERT(band_same(false));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7))));

  plays = fake_player_start_count();
  harness_mark_frame();
  step(LONG_EVENT(BUTTON_EVENT_ENTER));
  TEST_ASSERT_EQUAL(plays + 1U, fake_player_start_count());
  TEST_ASSERT(dirty_is(0U));

  rx_wrong(item, RX_BAND_ROW);
  TEST_ASSERT(band_same(false));
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 3 of 3"));
  rx_wrong(item, RX_BAND_ROW);
  TEST_ASSERT(status("Wrong. The answer is:"));
  TEST_ASSERT(keys("", "", "", "Next"));
  TEST_ASSERT(band_same(false));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7))));
  TEST_ASSERT(pair_shown(false));

  harness_mark_frame();
  step(LONG_EVENT(BUTTON_EVENT_ENTER));
  TEST_ASSERT(dirty_is(0U));

  harness_mark_frame();
  step(ENTER_EVENT);
  run_to_phase(TRAINING_PHASE_GAP);
  TEST_ASSERT_EQUAL(2U, training_shown_item_number());
  TEST_ASSERT(pair_shown(false));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(1, 4));
  TEST_ASSERT(key_bars());
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(0) | PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5) | PAGE(7))));
  TEST_ASSERT(margins_off());
}

/* ---------- V-258 and V-259: Sending ---------- */

/* V-258 run 1, AC-T82, AC-T85: TX steps of item 1 keep the band; the GAP draws the band of item 2. */
static void test_v258_tx_states(void) {
  char item[TRAINING_TEXT_SIZE];
  char wrong_text[16];
  size_t starts;

  configure_vary(true, 40U, 10U, 4U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
  (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, 0U);
  harness_set_time(HARNESS_T0);
  harness_mark_frame();
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT(pair_shown(true));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(1, 5));
  TEST_ASSERT(body_off(7, 7));
  TEST_ASSERT(dirty_is(ALL_PAGES));
  TEST_ASSERT(margins_off());
  band_save(true);

  /* A DIT and its CHAR_GAP in the start pause are dropped. */
  harness_mark_frame();
  push(KEYER_EVENT_DIT);
  push(KEYER_EVENT_CHAR_GAP);
  TEST_ASSERT(dirty_is(0U));

  harness_mark_frame();
  harness_run_to(HARNESS_T0 + TRAINING_START_MS);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(3) | PAGE(4))));
  memcpy(item, training_item_text(), sizeof(item));
  TEST_ASSERT_EQUAL(4U, strlen(item));
  starts = fake_keyer_start_count();

  harness_mark_frame();
  push((code_of(item[0])[0] == '-') ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
  TEST_ASSERT(dirty_is(PAGE(7)));
  key_elements_from(item[0], 1U);
  harness_mark_frame();
  push(KEYER_EVENT_CHAR_GAP);
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(3) | PAGE(4))));
  TEST_ASSERT_EQUAL(1U, training_answer_length());

  key_elements(other_char(item[1]));
  harness_mark_frame();
  push(KEYER_EVENT_CHAR_GAP);
  (void)snprintf(wrong_text, sizeof(wrong_text), "Wrong: %c", other_char(item[1]));
  TEST_ASSERT(status(wrong_text));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4))));
  TEST_ASSERT(band_same(true));

  harness_mark_frame();
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 2 of 3"));
  TEST_ASSERT(body_off(7, 7));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7))));
  TEST_ASSERT(band_same(true));

  key_char(item[0]);
  harness_mark_frame();
  push(KEYER_EVENT_WORD_GAP);
  TEST_ASSERT(status("Wrong: pause too long"));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4))));
  TEST_ASSERT(band_same(true));

  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(status("Try 3 of 3"));
  key_elements(other_char(item[0]));
  harness_mark_frame();
  push(KEYER_EVENT_CHAR_GAP);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
  TEST_ASSERT(code_is(code_of(item[0])));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5))));
  TEST_ASSERT(band_same(true));
  TEST_ASSERT(pair_shown(true));
  TEST_ASSERT_EQUAL(starts, fake_keyer_start_count());

  harness_mark_frame();
  run_to_phase(TRAINING_PHASE_GAP);
  TEST_ASSERT_EQUAL(2U, training_shown_item_number());
  TEST_ASSERT(pair_shown(true));
  TEST_ASSERT(body_off(1, 5));
  TEST_ASSERT(body_off(7, 7));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(0) | PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6) | PAGE(7))));
  TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(training_item_wpm(), fake_keyer_last_wpm());
  TEST_ASSERT(margins_off());
}

/* V-258 run 2: 14 elements give 12 marks, an OVERFLOW drops the character, and no keyer event writes row 6. */
static void test_v258_tx_marks(void) {
  unsigned count;

  configure_vary(true, 20U, 20U, 0U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
  step(BUTTON_EVENT_ENTER);
  run_to_phase(TRAINING_PHASE_ITEM);
  harness_mark_frame();
  for (count = 0U; count < 14U; ++count) {
    push(KEYER_EVENT_DIT);
  }
  TEST_ASSERT(marks_are(7, 2, "............"));
  push(KEYER_EVENT_OVERFLOW);
  push(KEYER_EVENT_CHAR_GAP);
  TEST_ASSERT_EQUAL(0U, training_answer_length());
  TEST_ASSERT(!is_band_page_dirty(true));
  TEST_ASSERT(vband(true));
}

/*
 * V-259 cases (a), (c) and (e) with Show CW Code Off, TX Char Marker On and TX Attempts 3, AC-T83: row 5 shows the
 * code of the reference character, row 6 keeps the band, page 6 stays clean; the GAP clears row 5 and draws the band of
 * the next item.
 */
static void check_answer_state(char expected) {
  TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
  TEST_ASSERT(code_is(code_of(expected)));
  TEST_ASSERT(band_same(true));
  TEST_ASSERT(vband(true));
  TEST_ASSERT(body_off(7, 7));
  TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(5))));
  harness_mark_frame();
  run_to_phase(TRAINING_PHASE_GAP);
  TEST_ASSERT(body_off(5, 5));
  TEST_ASSERT(is_band_page_dirty(true));
  TEST_ASSERT(pair_shown(true));
}

static void test_v259_answer_code(void) {
  char item[TRAINING_TEXT_SIZE];

  configure_vary(true, 30U, 30U, 4U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 0U);
  (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, 0U);
  (void)settings_set(SETTINGS_ID_TX_UNLIMITED, 0U);
  step(BUTTON_EVENT_ENTER);

  /* Case (a): the third wrong attempt is a wrong character at the third position. */
  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  key_char(other_char(item[0]));
  run_to_phase(TRAINING_PHASE_ITEM);
  key_char(other_char(item[0]));
  run_to_phase(TRAINING_PHASE_ITEM);
  key_char(item[0]);
  key_char(item[1]);
  band_save(true);
  key_elements(other_char(item[2]));
  harness_mark_frame();
  push(KEYER_EVENT_CHAR_GAP);
  check_answer_state(item[2]);

  /* Case (c): a long next in Item before a correct character. */
  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  band_save(true);
  harness_mark_frame();
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  TEST_ASSERT(status("Skipped"));
  check_answer_state(item[0]);

  /* Case (e): a long next in a "Wrong: <character>" result. */
  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  key_char(other_char(item[0]));
  TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
  band_save(true);
  harness_mark_frame();
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  TEST_ASSERT(status("Skipped"));
  check_answer_state(item[0]);
}

/* ---------- V-260 and V-261: pairs and widths ---------- */

typedef struct {
  unsigned speed;
  unsigned eff;
  unsigned wpm; /* the item speed of item 1 */
  const char* text;
  int column;
  int x1;
} band_case_t;

/* V-260, AC-T82: the text and the width of the band for the pairs of the vector, in RX and TX. */
static void test_v260_pairs(void) {
  static const band_case_t cases[] = {
      {5U, 5U, 5U, "5/5 WPM", 9, 86},      {23U, 23U, 23U, "23/23 WPM", 8, 91}, {50U, 10U, 50U, "50/10 WPM", 8, 91},
      {50U, 50U, 50U, "50/50 WPM", 8, 91}, {23U, 5U, 23U, "23/5 WPM", 8, 86},
  };
  size_t index;
  unsigned mode;
  unsigned item;

  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    const int r = band_row_of(is_tx);
    for (index = 0U; index < sizeof(cases) / sizeof(cases[0]); ++index) {
      const band_case_t* const c = &cases[index];
      const int x0 = (c->column == 9) ? 42 : 37;
      configure_vary(is_tx, c->speed, c->eff, 0U);
      if (!TEST_ASSERT(start_with_wpm(c->wpm))) {
        continue;
      }
      if (!TEST_ASSERT(literal_band_is(r, c->text, c->column, x0, c->x1))) {
        fprintf(stderr, "case %u mode %u\n", (unsigned)index, mode);
      }
      TEST_ASSERT(pair_shown(is_tx));
      if (c->speed != 5U) {
        continue;
      }
      /* Speed 5: every item shows 5/5. */
      for (item = 1U; item < ITEMS; ++item) {
        if (is_tx) {
          tx_answer();
        } else {
          rx_answer();
        }
        run_to_phase(TRAINING_PHASE_GAP);
        TEST_ASSERT(literal_band_is(r, c->text, c->column, x0, c->x1));
        TEST_ASSERT(pair_shown(is_tx));
      }
    }
  }
}

/*
 * V-261, AC-T85: speed 10. The GAP from item speed 10 to a lower one narrows the band to 7 cells with no pixel left.
 * The GAP between two items with the same pair keeps the band bytes and makes the band page dirty.
 */
static void test_v261_width_and_same_pair(void) {
  unsigned mode;

  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    const int r = band_row_of(is_tx);
    bool has_narrowed = false;
    bool has_same_pair = false;
    unsigned attempt;

    configure_vary(is_tx, 10U, 10U, 3U);
    for (attempt = 0U; (attempt < 60U) && !(has_narrowed && has_same_pair); ++attempt) {
      unsigned item;
      if (!TEST_ASSERT(start_with_wpm(10U))) {
        break;
      }
      for (item = 1U; item < ITEMS; ++item) {
        const unsigned old_wpm = training_item_wpm();
        if (is_tx) {
          tx_answer();
        } else {
          rx_answer();
        }
        band_save(is_tx);
        harness_mark_frame();
        run_to_phase(TRAINING_PHASE_GAP);
        TEST_ASSERT(is_band_page_dirty(is_tx));
        TEST_ASSERT(pair_shown(is_tx));
        if (training_item_wpm() == old_wpm) {
          TEST_ASSERT(band_same(is_tx));
          has_same_pair = true;
        }
        if ((item == 1U) && (training_item_wpm() < 10U)) {
          int x;
          int y;
          for (y = 8 * r; y < (8 * r) + 8; ++y) {
            for (x = 37; x <= 41; ++x) {
              TEST_ASSERT(!pixel(x, y) && !pixel(x + 50, y));
            }
          }
          has_narrowed = true;
        }
        if (!has_narrowed) {
          break;
        }
      }
      step(LONG_EVENT(BUTTON_EVENT_MENU));
      step(BUTTON_EVENT_ENTER);
    }
    TEST_ASSERT(has_narrowed);
    TEST_ASSERT(has_same_pair);
  }
}

/* ---------- V-263: whole-screen render ---------- */

/* V-263 for RX: the start pause, Item, Wrong, the retry, the answer state, the skip result, the blank moment. */
static void test_v263_rx_render(void) {
  char item[TRAINING_TEXT_SIZE];

  configure_vary(false, 50U, 10U, 4U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(render_matches());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(render_matches());
  memcpy(item, training_item_text(), sizeof(item));
  rx_wrong(item, -1);
  TEST_ASSERT(render_matches());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(render_matches());
  rx_wrong(item, -1);
  run_to_phase(TRAINING_PHASE_ITEM);
  rx_wrong(item, -1);
  TEST_ASSERT(status("Wrong. The answer is:"));
  TEST_ASSERT(render_matches());
  step(ENTER_EVENT);
  run_to_phase(TRAINING_PHASE_GAP);
  /*
   * The engine keeps the last answer until the next item, and a Receiving render draws it on the item line in GAP.
   * So the blank moment compares the pages outside the item line.
   */
  TEST_ASSERT(render_matches_in((uint8_t)~(PAGE(3) | PAGE(4))));
  TEST_ASSERT(pair_shown(false));
  run_to_phase(TRAINING_PHASE_ITEM);
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  TEST_ASSERT(status("Skipped. The answer is:"));
  TEST_ASSERT(render_matches());
  TEST_ASSERT(pair_shown(false));
}

/*
 * V-263 for TX with Show CW Code Off: the start pause, Item, Wrong, the retry, the failed result, the blank moment and
 * the skip result. A whole-screen render does not draw the keyed marks of row 7, so Show CW Code is Off here.
 */
static void test_v263_tx_render(void) {
  char item[TRAINING_TEXT_SIZE];

  configure_vary(true, 40U, 10U, 4U);
  (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 0U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(render_matches());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(render_matches());
  memcpy(item, training_item_text(), sizeof(item));
  key_char(other_char(item[0]));
  TEST_ASSERT(render_matches());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(render_matches());
  key_char(other_char(item[0]));
  run_to_phase(TRAINING_PHASE_ITEM);
  key_char(other_char(item[0]));
  TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
  TEST_ASSERT(render_matches());
  run_to_phase(TRAINING_PHASE_GAP);
  TEST_ASSERT(render_matches());
  TEST_ASSERT(pair_shown(true));
  run_to_phase(TRAINING_PHASE_ITEM);
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  TEST_ASSERT(status("Skipped"));
  TEST_ASSERT(render_matches());
  TEST_ASSERT(pair_shown(true));
}

/* ---------- V-264: ranges ---------- */

/* The band row @p r holds pixels only in x 37-91, and every other row is off. */
static bool band_stays_inside(int r) {
  int x;
  int y;
  for (y = 0; y < 64; ++y) {
    for (x = 0; x < 128; ++x) {
      if (pixel(x, y) && ((y / 8 != r) || (x < 37) || (x > 91))) {
        fprintf(stderr, "outside: pixel (%d, %d)\n", x, y);
        return false;
      }
    }
  }
  return true;
}

/* V-264: every pair w 5-50 and e 5-w in rows 5 and 6, drawn by the band function on a clear framebuffer. */
static void test_v264_ranges(void) {
  unsigned mode;
  unsigned wpm;
  unsigned eff;
  uint16_t seed;
  char text[16];

  power_on();
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 50U);
  for (mode = 0U; mode < 2U; ++mode) {
    const bool is_tx = mode == 1U;
    for (wpm = TRAINING_VARY_WPM_MIN; wpm <= 50U; ++wpm) {
      bool is_found = false;
      for (seed = 1U; (seed < 4000U) && !is_found; ++seed) {
        training_prepare(is_tx ? TRAINING_MODE_SENDING : TRAINING_MODE_RECEIVING, (uint8_t)wpm, KOCH_WORD_LEN_MAX,
                         false);
        training_set_free(KOCH_WORD_ALPHABET_MAX);
        training_set_vary_speed(TRAINING_VARY_LENGTH_MIN);
        rng_seed(seed);
        training_start();
        is_found = training_item_wpm() == wpm;
      }
      if (!TEST_ASSERT(is_found)) {
        continue;
      }
      for (eff = TRAINING_VARY_WPM_MIN; eff <= wpm; ++eff) {
        (void)settings_set(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM, eff);
        lcd_fb_clear();
        training_screen_draw_speed_band();
        (void)snprintf(text, sizeof(text), "%u/%u WPM", wpm, eff);
        TEST_ASSERT((strlen(text) >= 7U) && (strlen(text) <= 9U));
        if (!TEST_ASSERT(speed_band_is(band_row_of(is_tx), wpm, eff) && band_stays_inside(band_row_of(is_tx)))) {
          fprintf(stderr, "pair %u/%u mode %u\n", wpm, eff, mode);
        }
      }
    }
  }
  /* Outside a Vary Speed session the function draws nothing. */
  training_set_vary_speed(TRAINING_VARY_OFF);
  lcd_fb_clear();
  harness_clear_dirty();
  training_screen_draw_speed_band();
  TEST_ASSERT(body_off(0, 7));
  TEST_ASSERT(dirty_is(0U));
  training_stop();
}

/* ---------- V-262: Koch and Callsigns sessions ---------- */

static uint32_t golden_hash;
/* The opening of the Vary Speed screen with the Portable row in row 6 (ui-ux.md 5.23.3). */
#define VARY_CONFIG_GOLDEN 0x0AF65FBEU
/* The free end screen of a Vary Speed session: the value of commit c070856. */
#define VARY_END_GOLDEN 0xD00FF31BU

static void golden_reset(void) {
  golden_hash = 2166136261U;
  harness_clear_dirty();
}

static void golden_add(uint8_t value) {
  golden_hash ^= value;
  golden_hash *= 16777619U;
}

/* Adds the frame, and the dirty mask when @p has_dirty, to the hash, then clears the dirty flags. */
static void golden_frame(bool has_dirty) {
  uint8_t page;
  unsigned column;
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    for (column = 0U; column < LCD_WIDTH; ++column) {
      golden_add(lcd_fb_page(page)[column]);
    }
  }
  if (has_dirty) {
    golden_add(lcd_fb_dirty_mask());
  }
  harness_clear_dirty();
}

/* One step of a Koch or Callsigns session: no band, and the frame and the dirty pages go into the hash. */
static void golden_step(bool is_tx) {
  if (!TEST_ASSERT(noband(is_tx))) {
    fprintf(stderr, "band in phase %u\n", (unsigned)training_phase());
  }
  golden_frame(true);
}

static bool golden_is(uint32_t expected, const char* name) {
  if (golden_hash != expected) {
    fprintf(stderr, "golden %s: 0x%08lXU\n", name, (unsigned long)golden_hash);
    return false;
  }
  return true;
}

/* Passes from the next ms until the blank moment or the end screen. */
static void run_to_next_item(void) {
  unsigned guard = 0U;
  do {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  } while ((training_phase() != TRAINING_PHASE_GAP) && (training_phase() != TRAINING_PHASE_END) && (guard < 20000U));
}

/* Koch RX at L1 with item "K": Item, Wrong, the retry, the answer state, the blank moment, a skip, the end screen. */
static void run_koch_rx(void) {
  unsigned item;

  fake_iap_reset();
  harness_power_on();
  fake_koch_item_reset();
  fake_koch_item_push("K");
  harness_open_mode(0U);
  golden_reset();
  golden_step(false);
  run_to_phase(TRAINING_PHASE_ITEM);
  golden_step(false);
  for (item = 0U; item < 3U; ++item) {
    step(M_TAP);
    golden_step(false);
    run_to_phase((item < 2U) ? TRAINING_PHASE_ITEM : TRAINING_PHASE_RESULT);
    golden_step(false);
  }
  step(ENTER_EVENT);
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(false);
  run_to_phase(TRAINING_PHASE_ITEM);
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  golden_step(false);
  step(ENTER_EVENT);
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(false);
  while (training_phase() != TRAINING_PHASE_END) {
    run_to_phase(TRAINING_PHASE_ITEM);
    golden_step(false);
    step(L_TAP);
    golden_step(false);
    run_to_next_item();
    golden_step(false);
  }
  TEST_ASSERT(ok_button());
}

/* Koch TX at L1 with item "K": Item, Wrong, the retry, the failed result, the blank moment, a skip, the end screen. */
static void run_koch_tx(void) {
  unsigned attempt;

  fake_iap_reset();
  harness_power_on();
  fake_koch_item_reset();
  fake_koch_item_push("K");
  harness_open_mode(1U);
  golden_reset();
  golden_step(true);
  run_to_phase(TRAINING_PHASE_ITEM);
  golden_step(true);
  for (attempt = 0U; attempt < 3U; ++attempt) {
    key_char('M');
    golden_step(true);
    if (attempt < 2U) {
      run_to_phase(TRAINING_PHASE_ITEM);
      golden_step(true);
    }
  }
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(true);
  run_to_phase(TRAINING_PHASE_ITEM);
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  golden_step(true);
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(true);
  while (training_phase() != TRAINING_PHASE_END) {
    run_to_phase(TRAINING_PHASE_ITEM);
    golden_step(true);
    key_char('K');
    golden_step(true);
    run_to_next_item();
    golden_step(true);
  }
  TEST_ASSERT(ok_button());
}

/* A Callsigns session: Item, Wrong, the retry, the answer state or failed result, the blank moment, a skip, END. */
static void run_callsigns(bool is_tx) {
  char item[TRAINING_TEXT_SIZE];
  unsigned attempt;

  power_on();
  open_callsigns(is_tx);
  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT(!training_is_vary_speed());
  golden_reset();
  golden_step(is_tx);
  run_to_phase(TRAINING_PHASE_ITEM);
  golden_step(is_tx);
  memcpy(item, training_item_text(), sizeof(item));
  for (attempt = 0U; attempt < 3U; ++attempt) {
    if (is_tx) {
      key_char(other_char(item[0]));
    } else {
      rx_wrong(item, -1);
    }
    golden_step(is_tx);
    if (attempt < 2U) {
      run_to_phase(TRAINING_PHASE_ITEM);
      golden_step(is_tx);
    }
  }
  if (!is_tx) {
    step(ENTER_EVENT);
  }
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(is_tx);
  run_to_phase(TRAINING_PHASE_ITEM);
  golden_step(is_tx);
  step(LONG_EVENT(BUTTON_EVENT_NEXT));
  golden_step(is_tx);
  if (!is_tx) {
    step(ENTER_EVENT);
  }
  run_to_phase(TRAINING_PHASE_GAP);
  golden_step(is_tx);
  for (attempt = 2U; attempt < ITEMS; ++attempt) {
    if (is_tx) {
      tx_answer();
    } else {
      rx_answer();
    }
    golden_step(is_tx);
    run_to_next_item();
    golden_step(is_tx);
  }
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT(ok_button());
}

/* The Vary Speed configuration screen at its opening, and the free end screen of a Vary Speed session (frame only). */
static void run_vary_screens(void) {
  unsigned item;

  power_on();
  golden_reset();
  harness_clear_dirty();
  open_vary();
  golden_frame(true);
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  set_value(F_CHARS, 1U);
  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  for (item = 0U; item < ITEMS; ++item) {
    rx_answer();
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(noband(false));
  TEST_ASSERT(body_off(3, 6));
  /* The end screen has its own golden: it stays bit-identical, the configuration screen does not (V-262 of 9.13). */
  TEST_ASSERT(golden_is(VARY_CONFIG_GOLDEN, "Vary Speed configuration screen"));
  golden_reset();
  golden_frame(false);
}

/* V-262, AC-T84: Koch and Callsigns sessions, the configuration screen and the free end screen equal the goldens. */
static void test_v262_no_band(void) {
  run_koch_rx();
  TEST_ASSERT(golden_is(0x263CC2E6U, "Koch RX"));
  run_koch_tx();
  TEST_ASSERT(golden_is(0x0F8C1483U, "Koch TX"));
  run_callsigns(false);
  TEST_ASSERT(golden_is(0x1FAE412EU, "Callsigns RX"));
  run_callsigns(true);
  TEST_ASSERT(golden_is(0xC5C98FE9U, "Callsigns TX"));
  run_vary_screens();
  TEST_ASSERT(golden_is(VARY_END_GOLDEN, "Vary Speed end screen"));
}

/* AC-T84: a Callsigns session and a Koch session after a Vary Speed session draw no band. */
static void test_no_band_after_vary(void) {
  configure_vary(false, 32U, 32U, 0U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(vband(false));
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  /* CHARS FULL of the Callsigns screen, then Start. */
  select_callsigns_full();
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(!training_is_vary_speed());
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT(noband(false));
  rx_answer();
  run_to_phase(TRAINING_PHASE_GAP);
  TEST_ASSERT(noband(false));
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_MENU);
  steps(BUTTON_EVENT_PREV, 2U);
  fake_koch_item_push("K");
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_SCREEN_RECEIVING, menu_screen());
  TEST_ASSERT(noband(false));
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(noband(false));
}

int main(void) {
  TEST_RUN(test_v255_rx_states);
  TEST_RUN(test_v258_tx_states);
  TEST_RUN(test_v258_tx_marks);
  TEST_RUN(test_v259_answer_code);
  TEST_RUN(test_v260_pairs);
  TEST_RUN(test_v261_width_and_same_pair);
  TEST_RUN(test_v263_rx_render);
  TEST_RUN(test_v263_tx_render);
  TEST_RUN(test_v262_no_band);
  TEST_RUN(test_no_band_after_vary);
  TEST_RUN(test_v264_ranges);
  return TEST_FINISH();
}
