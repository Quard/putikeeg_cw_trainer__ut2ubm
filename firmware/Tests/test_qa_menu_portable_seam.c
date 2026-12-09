/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the item line for 1 to 14 characters (references/internal/training_spec.md D-T171, D-T181, D-T190,
 * AC-T98; ui-ux.md 5.23.1 and 9.13: V-266, V-267; mutants M65, M66). The real menu, buttons, modes, engine and
 * screen code run with a fake keyer, player and Koch item source. The item comes from the session seam: this file
 * defines the two functions of callsign/callsign_portable.h, so a Callsigns session with Portable On takes the items
 * of item_script[] (D-T190: no real item of 14 characters ends in T). The slot x comes from qpm_slot_x() of
 * qa/qa_portable_model.h: the formula of D-T171 with the pitch rule of D-T181.
 */

#include "callsign/callsign.h"
#include "callsign/callsign_portable.h"
#include "koch/keyboard.h"
#include "menu_internal.h"
#include "modes/training.h"
#include "qa/qa_portable_model.h"
#include "support/training_harness.h"

static const char* item_script = "K";

/* The session seam: the next item is item_script. */
uint8_t callsign_portable_make(uint8_t char_count, char MEM_XDATA* MEM_XDATA text) {
  (void)char_count;
  (void)strcpy(text, item_script);
  return (uint8_t)strlen(item_script);
}

bool callsign_portable_is_possible(uint8_t char_count) {
  return (char_count > QPM_SLASH_INDEX) && callsign_is_possible(char_count);
}

static void step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static void play(const button_event_t* events, size_t count) {
  size_t index;
  for (index = 0U; index < count; ++index) {
    step(events[index]);
  }
}

#define PLAY(events) play((events), sizeof(events) / sizeof((events)[0]))

static void run_to_phase(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (guard < 20000U); ++guard) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
  }
}

/* CFG, CHARS FULL, PORT ON (and MODE TX) of ui-ux.md 9.13, then enter on Start: a session with item @p item. */
static void start_with(const char* item, bool is_tx) {
  static const button_event_t cfg[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_ENTER};
  static const button_event_t chars_full[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
                                              BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
                                              BUTTON_EVENT_NEXT};
  static const button_event_t port_on[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
                                           BUTTON_EVENT_NEXT};
  static const button_event_t mode_tx[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
                                           BUTTON_EVENT_PREV};
  static const button_event_t mode_rx[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
                                           BUTTON_EVENT_PREV};
  fake_iap_reset();
  harness_power_on();
  fake_koch_item_reset();
  harness_set_time(HARNESS_T0);
  PLAY(cfg);
  PLAY(chars_full);
  PLAY(port_on);
  /* The values stay in RAM over a host power-on, so each run sets the Mode. */
  if (is_tx) {
    PLAY(mode_tx);
  } else {
    PLAY(mode_rx);
  }
  item_script = item;
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(training_is_free());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
  TEST_ASSERT_EQUAL(strlen(item), training_item_length());
}

static const char* glyph(char character) {
  static char glyphs[QPM_LENGTH_MAX + 1U][2];
  static unsigned next;
  char* text = glyphs[next];
  next = (next + 1U) % (QPM_LENGTH_MAX + 1U);
  text[0] = character;
  text[1] = '\0';
  return text;
}

/* ITEMLINE with the first @p shown glyphs of @p item, the block on slot @p block (-1: none), bars on the others. */
static void dump_line(void) {
  int y;
  for (y = 24; y <= 39; ++y) {
    int x;
    for (x = 0; x < 128; ++x) {
      fputc(pixel(x, y) ? '#' : '.', stderr);
    }
    fputc('\n', stderr);
  }
}

static bool line_is(const char* item, unsigned shown, int block, bool has_bars_after_block, int bar_only) {
  const unsigned n = (unsigned)strlen(item);
  unsigned k;
  item_expect_reset();
  for (k = 0U; k < shown; ++k) {
    item_expect(ITEM_PART_BIG, qpm_slot_x(n, k), glyph(item[k]));
  }
  if (block >= 0) {
    item_expect(ITEM_PART_BLOCK, qpm_slot_x(n, (unsigned)block), NULL);
  }
  if (has_bars_after_block) {
    for (k = (unsigned)block + 1U; k < n; ++k) {
      item_expect(ITEM_PART_BAR, qpm_slot_x(n, k), NULL);
    }
  }
  if (bar_only >= 0) {
    item_expect(ITEM_PART_BAR, qpm_slot_x(n, (unsigned)bar_only), NULL);
  }
  if (!item_line_is()) {
    dump_line();
    return false;
  }
  return true;
}

/* The pixels x 0, 1 and 127 are off in y 24-39. */
static bool edges_off(void) {
  int y;
  for (y = 24; y <= 39; ++y) {
    if (pixel(0, y) || pixel(1, y) || pixel(127, y)) {
      return false;
    }
  }
  return true;
}

/* The x lists of ui-ux.md 5.23.1, typed from the document: the model must give them. */
static void test_slot_table(void) {
  static const int lists[6][14] = {
      {4, 18, 32, 46, 60, 74, 88, 102, 116},
      {2, 15, 28, 41, 54, 67, 80, 93, 106, 119},
      {5, 16, 27, 38, 49, 60, 71, 82, 93, 104, 115},
      {5, 15, 25, 35, 45, 55, 65, 75, 85, 95, 105, 115},
      {6, 15, 24, 33, 42, 51, 60, 69, 78, 87, 96, 105, 114},
      {2, 11, 20, 29, 38, 47, 56, 65, 74, 83, 92, 101, 110, 119},
  };
  static const int pitches[6] = {14, 13, 11, 10, 9, 9};
  unsigned n;
  for (n = 9U; n <= 14U; ++n) {
    unsigned k;
    TEST_ASSERT_EQUAL(pitches[n - 9U], qpm_pitch(n));
    for (k = 0U; k < n; ++k) {
      TEST_ASSERT_EQUAL(lists[n - 9U][k], qpm_slot_x(n, k));
    }
  }
  for (n = 1U; n <= 8U; ++n) {
    unsigned k;
    for (k = 0U; k < n; ++k) {
      TEST_ASSERT_EQUAL(68 - 8 * (int)n + 16 * (int)k, qpm_slot_x(n, k));
    }
  }
}

/* V-266, AC-T98, M65, M66: RX Item with no pick and TX Item for every length 1 to 14. */
static void test_v266_every_length(void) {
  static const char* const items[14] = {"K",           "KM",           "KMR",           "UT2U",          "UT2UB",
                                        "UT2UBM",      "DL/UT2U",      "UT2UBM/P",      "DL/UT2UBM",     "KH6/UT2UBM",
                                        "DL/UT2UBM/P", "DL/UT2UBM/MM", "KH6/UT2UBM/AM", "KH6/KL7ABC/QRP"};
  unsigned index;
  for (index = 0U; index < 14U; ++index) {
    const char* item = items[index];
    if (!TEST_ASSERT_EQUAL(index + 1U, strlen(item))) {
      continue;
    }
    start_with(item, false);
    if (!TEST_ASSERT(line_is(item, 0U, 0, true, -1) && edges_off())) {
      fprintf(stderr, "RX n %u\n", index + 1U);
    }
    TEST_ASSERT_EQUAL(index + 1U, strlen(fake_player_last_text()));
    /* ui-ux.md 5.13: a character item has no bar. */
    start_with(item, true);
    if (!TEST_ASSERT(line_is(item, (unsigned)strlen(item), -1, false, (index == 0U) ? -1 : 0) && edges_off())) {
      fprintf(stderr, "TX n %u\n", index + 1U);
    }
  }
}

/* The answer through the group keyboard: the taps from the whole set down to @p character. */
static void pick(char character) {
  static const button_event_t taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};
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
    step(taps[group]);
    if (keyboard_depth() == 0U) {
      return;
    }
  }
}

/* Two neighbor bars of an item of @p n characters have p - 7 blank px; x 126 holds the ink of a last T. */
static bool gaps_are_blank(unsigned n) {
  unsigned k;
  for (k = 0U; k + 1U < n; ++k) {
    int x;
    for (x = qpm_slot_x(n, k) + 7; x < qpm_slot_x(n, k + 1U); ++x) {
      if (pixel(x, 38) || pixel(x, 39)) {
        return false;
      }
    }
  }
  return true;
}

static bool has_ink_at_x(int x) {
  int y;
  for (y = 24; y <= 39; ++y) {
    if (pixel(x, y)) {
      return true;
    }
  }
  return false;
}

/*
 * V-267, D-T190: n = 10 and 14 with T in the last slot and / next to T. RX before the first pick: the bars with p - 7
 * blank px between them (2 px at n = 14, 6 px at n = 10). The RX answer state of the same item after three wrong
 * answers: LINE(s), no block, no bar, the status and the keys; the last T has ink at x 126, x 127 stays off.
 */
static void test_v267_marks_and_edge_glyphs(void) {
  static const char* const items[2] = {"DL/T/UT2BT", "KH6/T/KL7ABQRT"};
  unsigned index;
  for (index = 0U; index < 2U; ++index) {
    const char* item = items[index];
    const unsigned n = (unsigned)strlen(item);
    unsigned attempt;
    start_with(item, false);
    TEST_ASSERT(line_is(item, 0U, 0, true, -1));
    TEST_ASSERT(gaps_are_blank(n));
    TEST_ASSERT_EQUAL((n == 14U) ? 2 : 6, qpm_slot_x(n, 1U) - qpm_slot_x(n, 0U) - 7);
    TEST_ASSERT(edges_off());
    for (attempt = 0U; attempt < 3U; ++attempt) {
      unsigned k;
      run_to_phase(TRAINING_PHASE_ITEM);
      for (k = 0U; k < n; ++k) {
        pick((k == 0U) ? '.' : item[k]);
      }
    }
    run_to_phase(TRAINING_PHASE_RESULT);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
    if (!TEST_ASSERT(line_is(item, n, -1, false, -1))) {
      fprintf(stderr, "answer state n %u\n", n);
    }
    TEST_ASSERT(status("Wrong. The answer is:"));
    TEST_ASSERT(keys("", "", "", "Next"));
    TEST_ASSERT(has_ink_at_x(126));
    TEST_ASSERT(edges_off());
    start_with(item, true);
    TEST_ASSERT(line_is(item, n, -1, false, 0));
    TEST_ASSERT(has_ink_at_x(126));
    TEST_ASSERT(edges_off());
  }
}

int main(void) {
  TEST_RUN(test_slot_table);
  TEST_RUN(test_v266_every_length);
  TEST_RUN(test_v267_marks_and_edge_glyphs);
  return TEST_FINISH();
}
