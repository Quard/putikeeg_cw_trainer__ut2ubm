/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA golden of Portable Off (references/internal/training_spec.md AC-T93, D-T166, D-T183 (2); ui-ux.md 9.13 V-281).
 * The real menu, buttons, modes, engine, keyboard and callsign generator run with a fake keyer, player and Koch item
 * source. For the Callsigns program and Vary Speed with Content Type Callsigns, RX and TX, Learned at index 33 and
 * 60 and Full, 50 start ticks each, a session runs to its end screen with right answers, wrong answers and skips.
 *
 * From the start press to the end screen, each pass that makes a page dirty or calls the player or the keyer adds a
 * record to a hash: the tick, the dirty mask, the whole frame, the item text, and each player_start() and
 * keyer_start() input. The start press itself also dirties page 3 (Callsigns) and page 6 (Vary Speed TX) with the
 * Portable row (D-T183 (2)); that one step leaves page 3 (Callsigns) or page 6 (Vary Speed) out of its mask in both
 * builds. The configuration screens are not in the hash.
 *
 * The file builds at commit c070856 too: without TRAINING_FREE_PORTABLE it uses the focus order of that commit. Both
 * builds must give the same hashes. QA_PORTABLE_DUMP=<file> writes the records for a byte compare.
 */

#include <stdlib.h>

#include "cw/morse.h"
#include "koch/keyboard.h"
#include "koch/koch.h"
#include "menu_internal.h"
#include "modes/training.h"
#include "support/training_harness.h"

#define G_SEEDS 50U
#define G_GUARD 30000U
#define G_RX_WPM 32U
#define G_TX_WPM 20U

static uint32_t g_hash;
static unsigned g_records;
static FILE* g_dump;
static size_t g_player_starts;
static size_t g_keyer_starts;
static uint8_t g_start_mask; /* pages that the start press may add (D-T183 (2)) */
static bool g_is_start_step;

static void g_add(uint8_t value) {
  g_hash ^= value;
  g_hash *= 16777619U;
}

static void g_add_text(const char* text) {
  for (; *text != '\0'; ++text) {
    g_add((uint8_t)*text);
  }
  g_add(0U);
}

static void g_record(void) {
  uint8_t dirty = lcd_fb_dirty_mask();
  const bool has_player = fake_player_start_count() != g_player_starts;
  const bool has_keyer = fake_keyer_start_count() != g_keyer_starts;
  uint8_t page;

  if (g_is_start_step) {
    dirty = (uint8_t)(dirty & (uint8_t)~g_start_mask);
    g_is_start_step = false;
  }
  if ((dirty == 0U) && !has_player && !has_keyer) {
    harness_clear_dirty();
    return;
  }
  g_add((uint8_t)harness_now);
  g_add((uint8_t)(harness_now >> 8));
  g_add(dirty);
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    size_t index;
    for (index = 0U; index < LCD_WIDTH; ++index) {
      g_add(lcd_fb_page(page)[index]);
    }
  }
  g_add_text((const char*)training_item_text());
  if (has_player) {
    g_player_starts = fake_player_start_count();
    g_add_text(fake_player_last_text());
    g_add(fake_player_last_wpm());
    g_add(fake_player_last_eff_wpm());
  }
  if (has_keyer) {
    g_keyer_starts = fake_keyer_start_count();
    g_add(fake_keyer_last_wpm());
    g_add(fake_keyer_last_eff_wpm());
    g_add(fake_keyer_last_key_type());
  }
  if (g_dump != NULL) {
    fprintf(g_dump, "t=%u dirty=%02X item=%s player=%s keyer=%u\n", (unsigned)harness_now, (unsigned)dirty,
            (const char*)training_item_text(), fake_player_last_text(), (unsigned)fake_keyer_last_wpm());
  }
  ++g_records;
  harness_clear_dirty();
}

static void g_pass(void) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_pass();
  g_record();
}

static void g_ev(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
  g_record();
}

static void step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static void steps(button_event_t event, unsigned count) {
  for (; count > 0U; --count) {
    step(event);
  }
}

static bool g_run_to(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (training_phase() != TRAINING_PHASE_END) && (guard < G_GUARD);
       ++guard) {
    g_pass();
  }
  return training_phase() == phase;
}

/* ---------- Answers ---------- */

static const button_event_t g_group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

static void g_pick(char character) {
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
    g_ev(g_group_taps[group]);
    if (keyboard_depth() == 0U) {
      return;
    }
  }
}

static void g_key(keyer_event_t event) {
  fake_keyer_push_event(event);
  g_pass();
}

static void g_key_char(char character) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    g_key((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
  }
  g_key(KEYER_EVENT_CHAR_GAP);
}

/* Item @p item of a session: 0 right, 1 wrong then right, 2 a skip. */
static void g_answer(bool is_tx, unsigned kind) {
  char text[TRAINING_TEXT_SIZE];
  size_t index;
  if (!g_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  memcpy(text, (const char*)training_item_text(), sizeof(text));
  if (kind == 2U) {
    g_ev(LONG_EVENT(R_TAP));
    if (!is_tx) {
      g_ev(ENTER_EVENT);
    }
    return;
  }
  if (kind == 1U) {
    if (is_tx) {
      g_key_char((text[0] == 'E') ? 'T' : 'E');
    } else {
      g_pick((text[0] == '.') ? ',' : '.');
      for (index = 1U; text[index] != '\0'; ++index) {
        g_pick(text[index]);
      }
    }
    if (!g_run_to(TRAINING_PHASE_ITEM)) {
      return;
    }
  }
  for (index = 0U; text[index] != '\0'; ++index) {
    if (is_tx) {
      g_key_char(text[index]);
    } else {
      g_pick(text[index]);
    }
  }
}

/* ---------- Configuration ---------- */

#if defined(TRAINING_FREE_PORTABLE)
#define G_CS_PLACES 4U /* Mode, Chars, Portable, Start (ui-ux.md 5.23.2) */
#else
#define G_CS_PLACES 3U
#endif

/* Callsigns: from the focus on Start, row @p row (1 Mode, 2 Chars) to value index @p value; back on Start. */
static void cs_set(unsigned row, unsigned value) {
  steps(BUTTON_EVENT_NEXT, row);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_PREV);
  steps(BUTTON_EVENT_NEXT, value);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_NEXT, G_CS_PLACES - row);
}

/* Vary Speed: rows 1 to 3 from Start with next, back with prev (the same in both builds). */
static void vary_set(unsigned row, unsigned value) {
  steps(BUTTON_EVENT_NEXT, row);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_PREV);
  steps(BUTTON_EVENT_NEXT, value);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, row);
}

static void power_on(uint16_t level) {
  fake_iap_reset();
  if (level != 0U) {
    progress_fixture_write(PROGRESS_MODE_RECEIVING, G_RX_WPM, level);
    progress_fixture_add(PROGRESS_MODE_SENDING, G_TX_WPM, level);
  }
  harness_power_on();
  fake_koch_item_reset();
  harness_set_time(HARNESS_T0);
}

/* One session: program, mode, Chars (0 Learned, 1 Full), start tick. */
static void g_session(bool is_vary, bool is_tx, unsigned chars, uint16_t start) {
  unsigned item = 0U;
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  if (is_vary) {
    step(BUTTON_EVENT_NEXT);
    step(BUTTON_EVENT_ENTER);
    vary_set(1U, is_tx ? 1U : 0U);
    vary_set(2U, chars);
    vary_set(3U, 1U);
  } else {
    step(BUTTON_EVENT_ENTER);
    cs_set(1U, is_tx ? 1U : 0U);
    cs_set(2U, chars);
  }
  harness_clear_dirty();
  g_player_starts = fake_player_start_count();
  g_keyer_starts = fake_keyer_start_count();
  /* Both builds leave the same page out, so only the Portable row of the screen before can differ (D-T183 (2)). */
  g_start_mask = is_vary ? PAGE(6) : PAGE(3);
  g_is_start_step = true;
  harness_set_time((uint16_t)(start - 1U));
  g_ev(BUTTON_EVENT_ENTER);
  TEST_ASSERT(training_is_free());
  TEST_ASSERT_EQUAL(is_vary, training_is_vary_speed());
  while ((training_phase() != TRAINING_PHASE_END) && (item < 40U)) {
    g_answer(is_tx, (item + start) % 3U);
    ++item;
  }
  (void)g_run_to(TRAINING_PHASE_END);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_MENU);
}

/* AC-T93, V-281: the 12 combinations with 50 start ticks each. The hashes come from the build at commit c070856. */
static void test_off_sessions(void) {
  static const uint32_t expected[12] = {0x94F3F132U, 0x21B625F1U, 0x2BACFD06U, 0x36C703E6U, 0x2BACFD06U, 0x36C703E6U,
                                        0x6A131E49U, 0x766F2DD3U, 0xCCFF5514U, 0x76BCDDBAU, 0xCCFF5514U, 0x76BCDDBAU};
  unsigned combination;
  for (combination = 0U; combination < 12U; ++combination) {
    const bool is_vary = combination >= 6U;
    const bool is_tx = (combination & 1U) != 0U;
    const unsigned chars_case = (combination >> 1U) % 3U; /* 0 Learned index 33, 1 Learned index 60, 2 Full */
    unsigned seed;
    g_hash = 2166136261U;
    g_records = 0U;
    if (g_dump != NULL) {
      fprintf(g_dump, "#section %u\n", combination);
    }
    for (seed = 0U; seed < G_SEEDS; ++seed) {
      power_on((chars_case == 0U) ? 33U : 60U);
      g_session(is_vary, is_tx, (chars_case == 2U) ? 1U : 0U, (uint16_t)(HARNESS_T0 + 1000U + 613U * seed));
    }
    printf("golden %u: 0x%08lXU, %u records\n", combination, (unsigned long)g_hash, g_records);
    TEST_ASSERT_EQUAL(expected[combination], g_hash);
  }
}

int main(void) {
  const char* path = getenv("QA_PORTABLE_DUMP");
  if (path != NULL) {
    g_dump = fopen(path, "w");
  }
  TEST_RUN(test_off_sessions);
  if (g_dump != NULL) {
    (void)fclose(g_dump);
  }
  return TEST_FINISH();
}
