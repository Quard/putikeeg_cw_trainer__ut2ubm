/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * Host tests of Vary Speed sessions at the session seam (references/internal/training_spec.md sections 24.2, 24.3 and
 * 24.9, AC-T68 (1) to (3) and (7), D-T123). Real RNG, real koch and callsign, fake tick, progress fixture.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "callsign/callsign.h"
#include "fake_iap.h"
#include "fake_tick.h"
#include "koch/koch.h"
#include "modes/training.h"
#include "progress/progress.h"
#include "support/progress_fixture.h"
#include "test_assert.h"
#include "util/rng.h"

#define RX TRAINING_MODE_RECEIVING
#define TX TRAINING_MODE_SENDING
#define FULL KOCH_WORD_ALPHABET_MAX
#define STEP_MS 3000U /* above every delay of a session */
#define TOP_MAX 50U
#define SPEED_COUNT (TOP_MAX + 1U - TRAINING_VARY_WPM_MIN)
#define DISTRIBUTION_SESSIONS 1000U
#define RNG_PERIOD 65535UL
#define ITEMS_MAX KOCH_FINAL_ITEMS_MAX /* the longest Koch session */

typedef struct {
  char text[TRAINING_TEXT_SIZE];
  uint8_t wpm;
} item_record_t;

static uint16_t now;
static item_record_t items[ITEMS_MAX];
static item_record_t model[TRAINING_FREE_ITEMS];

static void at(uint16_t time) {
  now = time;
  fake_tick_set_now(now);
}

static training_event_t poll_at(uint16_t time) {
  at(time);
  return training_poll();
}

/* A progress record with RX level 30 at 20 WPM and TX level 5 at 25 WPM, loaded; the counters are cleared. */
static void load_progress(void) {
  fake_iap_reset();
  progress_fixture_write(RX, 20U, 30U);
  progress_fixture_add(TX, 25U, 5U);
  (void)progress_load();
  fake_iap_clear_counters();
  fake_tick_reset(1000U);
  fake_tick_set_advance_per_read(0U);
  at(1000U);
}

/* Seeds the RNG, then prepares a free session of @p mode at the top speed @p top with the Vary Speed @p shape. */
static void start_vary(uint16_t seed, uint8_t mode, uint8_t top, uint8_t count, uint8_t shape) {
  rng_seed(seed);
  training_prepare(mode, top, 5U, false);
  training_set_free(count);
  training_set_vary_speed(shape);
  training_start();
}

/* All correct, or a wrong first character and then the rest of the item (a WRONG check). */
static training_check_t answer_item(bool is_correct) {
  const char* item = training_item_text();
  training_check_t check = TRAINING_CHECK_PARTIAL;
  uint8_t index = 0U;

  if (!is_correct) {
    check = training_add_char('*');
    index = 1U;
  }
  for (; (index < training_item_length()) && (check == TRAINING_CHECK_PARTIAL); ++index) {
    check = training_add_char(item[index]);
  }
  return check;
}

/* Item k answers by k % 4: correct; wrong, then correct at the retry; skipped; wrong, then skipped. */
static void answer_first(uint8_t number) {
  switch (number % 4U) {
    case 0U:
      (void)answer_item(true);
      break;
    case 1U:
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_item(false));
      break;
    case 2U:
      TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
      break;
    default:
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_item(false));
      TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
      break;
  }
}

/*
 * Runs a started session to END and stores each item with its speed in items[]. The item speed must stay the same
 * from the GAP that drew it to the next GAP, retries and skips included (AC-T68 (2), D-T114). A free session must end
 * with the free outcome. Returns the count of ITEM events.
 */
static uint8_t run_session(void) {
  uint8_t number = 0U;
  uint8_t speed = training_item_wpm();
  unsigned guard;
  training_event_t event;

  for (guard = 0U; (guard < 2000U) && (training_phase() != TRAINING_PHASE_END); ++guard) {
    event = poll_at((uint16_t)(now + STEP_MS));
    if (event == TRAINING_EVENT_GAP) {
      speed = training_item_wpm();
    } else if (event == TRAINING_EVENT_ITEM) {
      if (!TEST_ASSERT(number < ITEMS_MAX)) {
        return number;
      }
      memcpy(items[number].text, training_item_text(), TRAINING_TEXT_SIZE);
      items[number].wpm = training_item_wpm();
      ++number;
      answer_first(number);
    } else if (event == TRAINING_EVENT_RETRY) {
      (void)answer_item(true);
    }
    TEST_ASSERT_EQUAL(speed, training_item_wpm());
  }
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  if (training_is_free()) {
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
  }
  return number;
}

/* The reference model of sections 23.3, 24.2 and 24.3 with its own RNG state. */
static uint16_t model_state;

static uint16_t model_step(uint16_t state) {
  state ^= (uint16_t)(state << 7);
  state ^= (uint16_t)(state >> 9);
  state ^= (uint16_t)(state << 8);
  return state;
}

static uint8_t model_fair(uint8_t n) {
  uint8_t high;

  if (n == 0U) {
    return 0U;
  }
  do {
    model_state = model_step(model_state);
    high = (uint8_t)(model_state >> 8);
  } while (high >= (uint8_t)(n * (255U / n)));
  return (uint8_t)(high % n);
}

static uint8_t model_speed(uint8_t top) {
  if (top < TRAINING_VARY_WPM_MIN) {
    return TRAINING_VARY_WPM_MIN;
  }
  return (uint8_t)(TRAINING_VARY_WPM_MIN + model_fair((uint8_t)(top + 1U - TRAINING_VARY_WPM_MIN)));
}

static void model_random_word(uint8_t shape, uint8_t count, char* text) {
  uint8_t length = (uint8_t)(shape & TRAINING_VARY_LENGTH_MASK);
  uint8_t index;

  if (length < TRAINING_VARY_LENGTH_MIN) {
    length = TRAINING_VARY_LENGTH_MIN;
  }
  if (length > KOCH_WORD_LEN_MAX) {
    length = KOCH_WORD_LEN_MAX;
  }
  if ((shape & TRAINING_VARY_LENGTH_FLAG) != 0U) {
    length = (uint8_t)(TRAINING_VARY_LENGTH_MIN + model_fair((uint8_t)(length + 1U - TRAINING_VARY_LENGTH_MIN)));
  }
  for (index = 0U; index < length; ++index) {
    text[index] = koch_char(model_fair(count));
  }
  text[length] = '\0';
}

/*
 * The callsign content comes from the real callsign_make() run from the model state; its own model is in the QA
 * tests of section 23. The model then moves to the state after its last step: the one whose next step the RNG gives.
 */
static void model_callsign(uint8_t count, char* text) {
  uint16_t probe;
  unsigned long steps;

  rng_seed(model_state);
  (void)callsign_make(count, text);
  probe = rng_next();
  for (steps = 0UL; (steps < RNG_PERIOD) && (model_step(model_state) != probe); ++steps) {
    model_state = model_step(model_state);
  }
}

/* D-T123: the speed of item 1, then for each item its content and the speed of the next item (not after item 20). */
static void model_session(uint16_t seed, uint8_t top, uint8_t count, uint8_t shape) {
  uint8_t number;

  model_state = seed;
  model[0].wpm = model_speed(top);
  for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
    if (shape == TRAINING_VARY_CALLSIGNS) {
      model_callsign(count, model[number].text);
    } else {
      model_random_word(shape, count, model[number].text);
    }
    if ((number + 1U) < TRAINING_FREE_ITEMS) {
      model[number + 1U].wpm = model_speed(top);
    }
  }
}

/* AC-T68 (1): the shape from training_set_vary_speed() to the next training_prepare(). */
static void test_vary_state(void) {
  static const uint8_t shapes[] = {TRAINING_VARY_CALLSIGNS, 3U, 8U | TRAINING_VARY_LENGTH_FLAG,
                                   TRAINING_VARY_LENGTH_FLAG};
  uint8_t mode;
  uint8_t index;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    for (index = 0U; index < (uint8_t)sizeof(shapes); ++index) {
      training_prepare(mode, 20U, 5U, false);
      TEST_ASSERT(!training_is_vary_speed());
      TEST_ASSERT_EQUAL(training_wpm(), training_item_wpm());
      training_set_free(FULL);
      training_set_vary_speed(shapes[index]);
      TEST_ASSERT(training_is_vary_speed());
      TEST_ASSERT_EQUAL(TRAINING_PHASE_SELECT, training_phase());
      training_start();
      TEST_ASSERT(training_is_vary_speed());
      training_stop();
      TEST_ASSERT(training_is_vary_speed());
      training_set_vary_speed(TRAINING_VARY_OFF);
      TEST_ASSERT(!training_is_vary_speed());
      TEST_ASSERT_EQUAL(training_wpm(), training_item_wpm());
      training_set_vary_speed(shapes[index]);
      training_prepare(mode, 20U, 5U, false);
      TEST_ASSERT(!training_is_vary_speed());
      TEST_ASSERT(!training_is_free());
    }
  }
}

/* AC-T68 (1): without a shape, every item of a Koch and of a Callsigns session is at training_wpm(). */
static void test_item_wpm_without_vary(void) {
  uint8_t mode;
  uint8_t number;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    rng_seed(0x0BADU);
    training_prepare(mode, 25U, 5U, false);
    training_start();
    TEST_ASSERT_EQUAL(25U, training_item_wpm());
    number = run_session();
    TEST_ASSERT_EQUAL(training_item_count(), number);
    for (; number > 0U; --number) {
      TEST_ASSERT_EQUAL(25U, items[number - 1U].wpm);
    }
    rng_seed(0x0BADU);
    training_prepare(mode, 25U, 5U, false);
    training_set_free(FULL);
    training_start();
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
      TEST_ASSERT_EQUAL(25U, items[number].wpm);
    }
  }
}

/*
 * AC-T68 (2): for tops 5, 6, 20 and 50 and 5 seeds, each item speed is in 5..top and stays from its GAP to the next
 * GAP (run_session() checks it in every poll). Tops 6 and 20 reach both ends of the range.
 */
static void test_item_speed_range_and_kept(void) {
  static const uint8_t tops[] = {5U, 6U, 20U, TOP_MAX};
  static const uint8_t shapes[] = {8U | TRAINING_VARY_LENGTH_FLAG, TRAINING_VARY_CALLSIGNS, 3U};
  uint8_t top_index;
  uint8_t seed;
  uint8_t number;
  uint8_t lowest;
  uint8_t highest;
  uint8_t wpm;

  load_progress();
  for (top_index = 0U; top_index < (uint8_t)sizeof(tops); ++top_index) {
    lowest = 255U;
    highest = 0U;
    for (seed = 1U; seed <= 5U; ++seed) {
      start_vary((uint16_t)(seed * 0x1111U), (uint8_t)(seed & 1U), tops[top_index], FULL,
                 shapes[seed % (uint8_t)sizeof(shapes)]);
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
      for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
        wpm = items[number].wpm;
        if (!TEST_ASSERT((wpm >= TRAINING_VARY_WPM_MIN) && (wpm <= tops[top_index]))) {
          fprintf(stderr, "top %u item %u wpm %u\n", (unsigned)tops[top_index], (unsigned)number, (unsigned)wpm);
        }
        lowest = (wpm < lowest) ? wpm : lowest;
        highest = (wpm > highest) ? wpm : highest;
      }
    }
    TEST_ASSERT_EQUAL(TRAINING_VARY_WPM_MIN, lowest);
    if (tops[top_index] <= 20U) {
      TEST_ASSERT_EQUAL(tops[top_index], highest);
    }
  }
}

/* A top below TRAINING_VARY_WPM_MIN cannot come from the settings: the speed is the minimum and the RNG keeps still. */
static void test_top_below_minimum(void) {
  uint16_t expected;

  load_progress();
  rng_seed(0x4321U);
  expected = rng_next();
  start_vary(0x4321U, RX, 4U, FULL, 5U);
  TEST_ASSERT_EQUAL(TRAINING_VARY_WPM_MIN, training_item_wpm());
  TEST_ASSERT_EQUAL(expected, rng_next());
}

/*
 * AC-T68 (3): 20 000 items at top 50, each speed at 0.8 to 1.2 times 1/46. rng_below(46) gives 6 of 256 high bytes
 * to 26 speeds and 5 to the other 20: the shares 1.078 and 0.898 also pass that bound. So the mean share at the 26
 * positions, divided by the mean share at the 20, must be 0.95 to 1.05; the same ratio of an rng_below() model is
 * 1.2 and fails it (mutant M18).
 */
static void test_item_speed_distribution(void) {
  unsigned long counts[SPEED_COUNT] = {0UL};
  unsigned long below_counts[SPEED_COUNT] = {0UL};
  unsigned bytes_per_speed[SPEED_COUNT] = {0U};
  unsigned long total = 0UL;
  unsigned session;
  unsigned speed;
  unsigned high;
  uint8_t number;
  double expected;
  double heavy;
  double light;

  load_progress();
  for (session = 0U; session < DISTRIBUTION_SESSIONS; ++session) {
    start_vary((uint16_t)(0x2000U + session), (uint8_t)(session & 1U), TOP_MAX, FULL, 3U);
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
      ++counts[items[number].wpm - TRAINING_VARY_WPM_MIN];
      ++total;
    }
  }
  expected = (double)total / SPEED_COUNT;
  for (speed = 0U; speed < SPEED_COUNT; ++speed) {
    if (!TEST_ASSERT((counts[speed] >= (0.8 * expected)) && (counts[speed] <= (1.2 * expected)))) {
      fprintf(stderr, "speed %u count %lu expected %.1f\n", speed + TRAINING_VARY_WPM_MIN, counts[speed], expected);
    }
  }
  for (high = 0U; high < 256U; ++high) {
    ++bytes_per_speed[(high * SPEED_COUNT) >> 8];
  }
  rng_seed(0x2000U);
  for (session = 0U; session < total; ++session) {
    ++below_counts[rng_below(SPEED_COUNT)];
  }
  heavy = 0.0;
  light = 0.0;
  for (speed = 0U; speed < SPEED_COUNT; ++speed) {
    if (bytes_per_speed[speed] == 6U) {
      heavy += (double)counts[speed] / 26.0;
    } else {
      light += (double)counts[speed] / 20.0;
    }
  }
  if (!TEST_ASSERT(((heavy / light) >= 0.95) && ((heavy / light) <= 1.05))) {
    fprintf(stderr, "fair group ratio %.3f\n", heavy / light);
  }
  heavy = 0.0;
  light = 0.0;
  for (speed = 0U; speed < SPEED_COUNT; ++speed) {
    if (bytes_per_speed[speed] == 6U) {
      heavy += (double)below_counts[speed] / 26.0;
    } else {
      light += (double)below_counts[speed] / 20.0;
    }
  }
  if (!TEST_ASSERT((heavy / light) > 1.1)) {
    fprintf(stderr, "rng_below group ratio %.3f\n", heavy / light);
  }
}

/* D-T111: a Random word of @p shape has the length rule and only characters of the first @p count. */
static bool is_random_word(const char* text, uint8_t shape, uint8_t count) {
  const size_t length = strlen(text);
  uint8_t limit = (uint8_t)(shape & TRAINING_VARY_LENGTH_MASK);
  size_t index;

  limit = (limit < TRAINING_VARY_LENGTH_MIN) ? TRAINING_VARY_LENGTH_MIN : limit;
  limit = (limit > KOCH_WORD_LEN_MAX) ? KOCH_WORD_LEN_MAX : limit;
  if ((shape & TRAINING_VARY_LENGTH_FLAG) != 0U) {
    if ((length < TRAINING_VARY_LENGTH_MIN) || (length > limit)) {
      return false;
    }
  } else if (length != limit) {
    return false;
  }
  for (index = 0U; index < length; ++index) {
    if (koch_index_of(text[index]) >= count) {
      return false;
    }
  }
  return true;
}

/*
 * D-T123: the reference model predicts each item text and each item speed, for both content types, both Vary
 * Length values, Lengths 3 and 8, and the clamped Lengths 0 and 15. Retries and skips use no RNG.
 */
static void test_reference_model_sessions(void) {
  static const uint8_t shapes[] = {3U,
                                   3U | TRAINING_VARY_LENGTH_FLAG,
                                   8U,
                                   8U | TRAINING_VARY_LENGTH_FLAG,
                                   TRAINING_VARY_LENGTH_FLAG,
                                   TRAINING_VARY_LENGTH_MASK,
                                   TRAINING_VARY_CALLSIGNS};
  static const uint8_t counts[] = {2U, 18U, FULL};
  static const uint8_t tops[] = {5U, 20U, TOP_MAX};
  uint8_t shape_index;
  uint8_t count_index;
  uint8_t top_index;
  uint8_t number;
  uint16_t seed = 0x0100U;

  load_progress();
  for (shape_index = 0U; shape_index < (uint8_t)sizeof(shapes); ++shape_index) {
    for (count_index = 0U; count_index < (uint8_t)sizeof(counts); ++count_index) {
      if ((shapes[shape_index] == TRAINING_VARY_CALLSIGNS) && !callsign_is_possible(counts[count_index])) {
        continue;
      }
      for (top_index = 0U; top_index < (uint8_t)sizeof(tops); ++top_index) {
        ++seed;
        model_session(seed, tops[top_index], counts[count_index], shapes[shape_index]);
        start_vary(seed, (uint8_t)(seed & 1U), tops[top_index], counts[count_index], shapes[shape_index]);
        TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
        for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
          if (!TEST_ASSERT(strcmp(model[number].text, items[number].text) == 0) ||
              !TEST_ASSERT_EQUAL(model[number].wpm, items[number].wpm)) {
            fprintf(stderr, "shape 0x%02X count %u top %u item %u: '%s' %u, model '%s' %u\n",
                    (unsigned)shapes[shape_index], (unsigned)counts[count_index], (unsigned)tops[top_index],
                    (unsigned)number, items[number].text, (unsigned)items[number].wpm, model[number].text,
                    (unsigned)model[number].wpm);
          }
          if (shapes[shape_index] != TRAINING_VARY_CALLSIGNS) {
            TEST_ASSERT(is_random_word(items[number].text, shapes[shape_index], counts[count_index]));
          }
        }
      }
    }
  }
}

/*
 * AC-T68 (7): after a Vary Speed session, a Callsigns program session (shape OFF) gives the items and the RNG order of
 * section 23 at training_wpm(), and a Koch session gives the Koch items at training_wpm().
 */
static void test_sessions_after_vary(void) {
  item_record_t reference[ITEMS_MAX];
  uint8_t mode;
  uint8_t number;

  for (mode = RX; mode <= TX; ++mode) {
    load_progress();
    rng_seed(0x6006U);
    training_prepare(mode, 20U, 5U, false);
    training_set_free(FULL);
    training_start();
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    memcpy(reference, items, sizeof(reference));

    start_vary(0x7007U, mode, TOP_MAX, FULL, 8U | TRAINING_VARY_LENGTH_FLAG);
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    rng_seed(0x6006U);
    training_prepare(mode, 20U, 5U, false);
    training_set_free(FULL);
    TEST_ASSERT(!training_is_vary_speed());
    training_start();
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    for (number = 0U; number < TRAINING_FREE_ITEMS; ++number) {
      TEST_ASSERT(strcmp(reference[number].text, items[number].text) == 0);
      TEST_ASSERT_EQUAL(20U, items[number].wpm);
    }

    load_progress();
    rng_seed(0x8008U);
    training_prepare(mode, 20U, 5U, false);
    training_start();
    TEST_ASSERT_EQUAL(training_item_count(), run_session());
    memcpy(reference, items, sizeof(reference));
    start_vary(0x7007U, mode, TOP_MAX, FULL, TRAINING_VARY_CALLSIGNS);
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_session());
    rng_seed(0x8008U);
    training_prepare(mode, 20U, 5U, false);
    TEST_ASSERT(!training_is_vary_speed());
    TEST_ASSERT(!training_is_free());
    training_start();
    TEST_ASSERT_EQUAL(koch_item_count(training_level()), training_item_count());
    TEST_ASSERT_EQUAL(training_item_count(), run_session());
    for (number = 0U; number < training_item_count(); ++number) {
      TEST_ASSERT(strcmp(reference[number].text, items[number].text) == 0);
      TEST_ASSERT_EQUAL(20U, items[number].wpm);
    }
  }
}

int main(void) {
  TEST_RUN(test_vary_state);
  TEST_RUN(test_item_wpm_without_vary);
  TEST_RUN(test_item_speed_range_and_kept);
  TEST_RUN(test_top_below_minimum);
  TEST_RUN(test_item_speed_distribution);
  TEST_RUN(test_reference_model_sessions);
  TEST_RUN(test_sessions_after_vary);
  return TEST_FINISH();
}
