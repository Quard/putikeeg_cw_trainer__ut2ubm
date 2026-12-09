/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of portable callsigns in the session engine (references/internal/training_spec.md sections 28.3, 28.4 and
 * 28.8: AC-T93 engine part, AC-T94 through the engine, AC-T97, AC-T100 engine part, F41 engine part, F42 engine part,
 * F44; mutants M61, M67). The oracles are qa/qa_vary_model.h (the 23.3 model, the reference of commit c070856 for
 * Portable Off) and qa/qa_portable_model.h (28.3). The real engine, callsign generator, Koch tables, progress and RNG
 * run with a fake tick.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "fake_iap.h"
#include "fake_tick.h"
#include "koch/koch.h"
#include "modes/training.h"
#include "progress/progress.h"
#include "qa/qa_portable_model.h"
#include "support/progress_fixture.h"
#include "test_assert.h"
#include "util/rng.h"

#define RX TRAINING_MODE_RECEIVING
#define TX TRAINING_MODE_SENDING
#define STEP_MS 3000U
#define WPM 20U
#define TOP_WPM 40U
#define FLAG 0x80U /* D-T168, typed from the spec */
#define SEEDS 50U
#define LEARNED_33_COUNT 24U /* koch_learned_count(33): Learned at index 33 (L34) */
#define FULL_COUNT 40U       /* Full, and Learned at index 60 (capped at 40) */

static uint16_t now;
static unsigned mismatches;
static unsigned compared;

static training_event_t poll_at(uint16_t time) {
  now = time;
  fake_tick_set_now(now);
  return training_poll();
}

/* Polls to the next ITEM or END. A GAP draws the next item speed in the Vary Speed model. */
static training_event_t next_event(qvm_session_t* vary) {
  unsigned guard;
  for (guard = 0U; guard < 50U; ++guard) {
    const training_event_t event = poll_at((uint16_t)(now + STEP_MS));
    if ((event == TRAINING_EVENT_GAP) && (vary != NULL)) {
      qvm_session_next(vary);
    }
    if ((event == TRAINING_EVENT_ITEM) || (event == TRAINING_EVENT_END)) {
      return event;
    }
  }
  return TRAINING_EVENT_NONE;
}

static void answer_correct(void) {
  const char MEM_XDATA* item = training_item_text();
  uint8_t index;
  for (index = 0U; index < training_item_length(); ++index) {
    (void)training_add_char(item[index]);
  }
}

static void load_empty_progress(void) {
  fake_iap_reset();
  (void)progress_load();
  fake_tick_reset(1000U);
  fake_tick_set_advance_per_read(0U);
  now = 1000U;
  fake_tick_set_now(now);
}

static void report(const char* what, unsigned item, const char* expected, unsigned wpm) {
  ++mismatches;
  if (mismatches <= 8U) {
    fprintf(stderr, "%s item %u: got '%s' at %u, model '%s' at %u\n", what, item, (const char*)training_item_text(),
            (unsigned)training_item_wpm(), expected, wpm);
  }
}

/*
 * One session of 20 items from @p seed. @p shape is TRAINING_VARY_OFF (the Callsigns program) or the Callsigns shape
 * of Vary Speed. Every item, item speed and the RNG state after the session equal the model: qpm_portable() with the
 * flag, qvm_callsign() without it.
 */
static void run_session(uint8_t mode, uint8_t count, bool is_portable, bool is_vary, uint16_t seed) {
  qvm_session_t vary;
  unsigned item = 0U;
  const uint8_t top = is_vary ? TOP_WPM : WPM;

  training_prepare(mode, top, 5U, false);
  training_set_free((uint8_t)(count | (is_portable ? FLAG : 0U)));
  if (is_vary) {
    training_set_vary_speed(QVM_SHAPE_CALLSIGNS);
  }
  rng_seed(seed);
  qvm_seed(seed);
  training_start();
  if (is_vary) {
    qvm_session_start(&vary, QVM_SHAPE_CALLSIGNS, count, top);
  }
  TEST_ASSERT_EQUAL(count, training_alphabet_count());
  while (next_event(is_vary ? &vary : NULL) == TRAINING_EVENT_ITEM) {
    char expected[QVM_TEXT_SIZE];
    unsigned length;
    ++item;
    if (is_portable) {
      qpm_item_t model;
      length = qpm_portable(count, &model);
      memcpy(expected, model.text, sizeof(expected));
    } else {
      length = qvm_callsign(count, expected);
    }
    ++compared;
    if ((strcmp((const char*)training_item_text(), expected) != 0) || (training_item_length() != length) ||
        (training_item_wpm() != (is_vary ? vary.speed : WPM))) {
      report(is_portable ? "portable" : "off", item, expected, is_vary ? vary.speed : WPM);
    }
    answer_correct();
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  }
  TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, item);
  TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
  if (rng_next() != qvm_next()) {
    ++mismatches;
  }
}

/*
 * AC-T93 (engine), V-281, M61: Portable Off, both programs, both modes, Learned at index 33 and 60 and Full, 50
 * seeds each: the 20 items, the item speeds and the RNG state equal the 23.3 model of commit c070856.
 */
static void test_off_equals_baseline_model(void) {
  static const uint8_t counts[] = {LEARNED_33_COUNT, FULL_COUNT, FULL_COUNT};
  unsigned combination;
  load_empty_progress();
  mismatches = 0U;
  compared = 0U;
  for (combination = 0U; combination < 12U; ++combination) {
    unsigned seed;
    for (seed = 0U; seed < SEEDS; ++seed) {
      run_session((uint8_t)(combination & 1U), counts[(combination >> 1U) % 3U], false, combination >= 6U,
                  (uint16_t)(0x1000U + 97U * seed + combination));
    }
  }
  TEST_ASSERT_EQUAL(0U, mismatches);
  TEST_ASSERT_EQUAL(12U * SEEDS * TRAINING_FREE_ITEMS, compared);
}

/* AC-T94 through the engine, AC-T100: portable sessions of both programs and modes, counts 24, 25, 33, 40 and 127. */
static void test_portable_sessions_equal_model(void) {
  static const uint8_t counts[] = {24U, 25U, 33U, 40U, 127U};
  unsigned index;
  unsigned long_items = 0U;
  load_empty_progress();
  mismatches = 0U;
  for (index = 0U; index < sizeof(counts) / sizeof(counts[0]); ++index) {
    unsigned combination;
    for (combination = 0U; combination < 4U; ++combination) {
      unsigned seed;
      for (seed = 0U; seed < SEEDS; ++seed) {
        run_session((uint8_t)(combination & 1U), counts[index], true, combination >= 2U,
                    (uint16_t)(0x5000U + 131U * seed + 7U * combination + index));
        long_items += (training_item_length() >= 9U) ? 1U : 0U;
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, mismatches);
  TEST_ASSERT(long_items > 0U);
}

/*
 * AC-T97, M67: with the flag, training_alphabet_count() gives the count without it, for every count 0 to 127, and
 * training_is_free() is true. training_prepare() clears the flag (F44, M61): the next free session without the flag
 * gives home callsigns, and a Koch session has no free state.
 */
static void test_flag_and_count(void) {
  unsigned count;
  load_empty_progress();
  for (count = 0U; count < FLAG; ++count) {
    training_prepare(RX, WPM, 5U, false);
    training_set_free((uint8_t)(count | FLAG));
    TEST_ASSERT(training_is_free());
    if (!TEST_ASSERT_EQUAL(count, training_alphabet_count())) {
      fprintf(stderr, "count %u\n", count);
    }
    training_prepare(RX, WPM, 5U, false);
    TEST_ASSERT(!training_is_free());
    TEST_ASSERT_EQUAL(koch_alphabet_count(training_level()), training_alphabet_count());
  }
  /* A portable session, then the same count without the flag: home callsigns of the 23.3 model. */
  mismatches = 0U;
  run_session(TX, FULL_COUNT, true, false, 0x7777U);
  run_session(TX, FULL_COUNT, false, false, 0x7778U);
  run_session(RX, LEARNED_33_COUNT, true, true, 0x7779U);
  run_session(RX, LEARNED_33_COUNT, false, true, 0x777AU);
  TEST_ASSERT_EQUAL(0U, mismatches);
  /* F44: a Koch session after a portable session. */
  training_prepare(TX, WPM, 5U, false);
  TEST_ASSERT(!training_is_free());
  TEST_ASSERT(!training_is_vary_speed());
  training_start();
  TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, next_event(NULL));
  TEST_ASSERT((training_item_text()[0] == 'K') || (training_item_text()[0] == 'M'));
  TEST_ASSERT_EQUAL(koch_item_count(0U), training_item_count());
}

/* AC-T97, F42 engine part, M67: a Random shape with the flag gives the Random words of the count, never a callsign. */
static void test_random_shape_with_flag(void) {
  static const uint8_t shapes[] = {0x03U, 0x08U, 0x85U, 0x88U};
  unsigned index;
  load_empty_progress();
  mismatches = 0U;
  for (index = 0U; index < sizeof(shapes) / sizeof(shapes[0]); ++index) {
    unsigned seed;
    for (seed = 0U; seed < 20U; ++seed) {
      qvm_session_t vary;
      const uint8_t count = (uint8_t)((seed & 1U) ? 40U : 12U);
      unsigned item = 0U;
      training_prepare((uint8_t)(seed & 1U), TOP_WPM, 5U, false);
      training_set_free((uint8_t)(count | FLAG));
      training_set_vary_speed(shapes[index]);
      rng_seed((uint16_t)(0x2200U + seed * 3U + index));
      qvm_seed((uint16_t)(0x2200U + seed * 3U + index));
      training_start();
      qvm_session_start(&vary, shapes[index], count, TOP_WPM);
      while (next_event(&vary) == TRAINING_EVENT_ITEM) {
        ++item;
        qvm_session_item(&vary);
        if ((strcmp((const char*)training_item_text(), vary.text) != 0) || (training_item_wpm() != vary.speed) ||
            ((strchr((const char*)training_item_text(), '/') != NULL) && !qvm_in_set('/', count))) {
          report("random", item, vary.text, vary.speed);
        }
        answer_correct();
      }
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, item);
    }
  }
  TEST_ASSERT_EQUAL(0U, mismatches);
}

/* A seed whose first portable item of Full has @p length characters, from the model. */
static uint16_t seed_for_length(unsigned length) {
  unsigned seed;
  for (seed = 1U; seed < 65536U; ++seed) {
    qpm_item_t item;
    qvm_seed((uint16_t)seed);
    if (qpm_portable(FULL_COUNT, &item) == length) {
      return (uint16_t)seed;
    }
  }
  return 0U;
}

static void start_item(uint8_t mode, uint16_t seed, bool is_unlimited) {
  load_empty_progress();
  training_prepare(mode, WPM, 5U, is_unlimited);
  training_set_free((uint8_t)(FULL_COUNT | FLAG));
  rng_seed(seed);
  training_start();
  TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, next_event(NULL));
}

/*
 * AC-T97, F41 (engine): items of 9 to 14 characters. RX: a wrong pick at any position gives WRONG only at the last
 * pick. TX: a wrong letter or a word space at position k gives WRONG at once with k right characters kept after the
 * skip; a right item gives CORRECT and one point.
 */
static void test_long_item_checks(void) {
  unsigned length;
  for (length = 9U; length <= 14U; ++length) {
    const uint16_t seed = seed_for_length(length);
    char item[TRAINING_TEXT_SIZE];
    unsigned wrong;
    if (!TEST_ASSERT(seed != 0U)) {
      continue;
    }
    for (wrong = 0U; wrong < length; ++wrong) {
      unsigned index;
      start_item(RX, seed, false);
      TEST_ASSERT_EQUAL(length, training_item_length());
      memcpy(item, (const char*)training_item_text(), sizeof(item));
      for (index = 0U; index < length; ++index) {
        const training_check_t check = training_add_char((index == wrong) ? '.' : item[index]);
        TEST_ASSERT_EQUAL((index + 1U < length) ? TRAINING_CHECK_PARTIAL : TRAINING_CHECK_WRONG, check);
      }
      start_item(TX, seed, true);
      for (index = 0U; index < wrong; ++index) {
        TEST_ASSERT_EQUAL(TRAINING_CHECK_PARTIAL, training_add_char(item[index]));
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_add_char((item[wrong] == 'E') ? 'T' : 'E'));
      TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
      TEST_ASSERT_EQUAL(wrong, training_answer_length());
      start_item(TX, seed, false);
      for (index = 0U; index < wrong; ++index) {
        (void)training_add_char(item[index]);
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_add_char(TRAINING_CHAR_WORD_SPACE));
    }
    start_item(TX, seed, false);
    answer_correct();
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    TEST_ASSERT_EQUAL(1U, training_score());
    start_item(RX, seed, false);
    answer_correct();
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    TEST_ASSERT_EQUAL(length, training_answer_length());
  }
}

int main(void) {
  TEST_RUN(test_off_equals_baseline_model);
  TEST_RUN(test_portable_sessions_equal_model);
  TEST_RUN(test_flag_and_count);
  TEST_RUN(test_random_shape_with_flag);
  TEST_RUN(test_long_item_checks);
  return TEST_FINISH();
}
