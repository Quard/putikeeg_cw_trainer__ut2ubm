/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of Vary Speed sessions at the session seam (references/internal/training_spec.md sections 24.2, 24.3,
 * 24.9 and 24.11: AC-T68 (1) to (8), AC-T73 at the engine, F10, F12, F17, F18 and the mutants M18 to M20, M24, M32
 * and M33). The real engine, RNG, koch, callsign and progress modules run with a fake tick. The oracle is the model
 * of qa/qa_vary_model.h: it runs beside the engine from the same seed and predicts every item text and every item
 * speed (D-T123). The statistical checks use fixed seeds.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "callsign/callsign.h"
#include "cw/timing.h"
#include "eeprom/eeprom_map.h"
#include "fake_iap.h"
#include "fake_tick.h"
#include "koch/koch.h"
#include "modes/training.h"
#include "progress/progress.h"
#include "qa/qa_vary_model.h"
#include "support/progress_fixture.h"
#include "test_assert.h"
#include "util/rng.h"

#define RX TRAINING_MODE_RECEIVING
#define TX TRAINING_MODE_SENDING
#define STEP_MS 3000U
#define CMD_PROGRAM 2U
#define CMD_ERASE 3U
#define WRONG_CHAR '#' /* in no character set */
#define SPEEDS 46U     /* 5..50 */
#define SHAPE_RANDOM(length, is_vary) ((uint8_t)((length) | ((is_vary) ? QVM_SHAPE_VARY_LENGTH : 0U)))

/* ---------- Session driver ---------- */

static uint16_t now;
static qvm_session_t model;
static unsigned model_mismatches;

static training_event_t poll_at(uint16_t time) {
  now = time;
  fake_tick_set_now(now);
  return training_poll();
}

static void reset_tick(void) {
  fake_tick_reset(1000U);
  fake_tick_set_advance_per_read(0U);
  now = 1000U;
  fake_tick_set_now(now);
}

/* RX level 30 at 20 WPM and TX level 5 at 25 WPM, loaded; the IAP counters are cleared. */
static void load_levels(void) {
  fake_iap_reset();
  progress_fixture_write(RX, 20U, 30U);
  progress_fixture_add(TX, 25U, 5U);
  (void)progress_load();
  fake_iap_clear_counters();
  reset_tick();
}

/* Seeds the engine and the model, then starts a Vary Speed session (24.4: prepare, set_free, set_vary, start). */
static void start_vary(uint8_t mode, uint8_t top, uint8_t shape, uint8_t count, uint16_t seed, bool is_unlimited) {
  rng_seed(seed);
  qvm_seed(seed);
  training_prepare(mode, top, 5U, is_unlimited);
  training_set_free(count);
  training_set_vary_speed(shape);
  training_start();
  qvm_session_start(&model, shape, count, top);
}

static bool item_matches_model(void) {
  if ((strcmp((const char*)training_item_text(), model.text) != 0) ||
      (training_item_length() != (uint8_t)strlen(model.text)) || (training_item_wpm() != model.speed)) {
    if (model_mismatches < 5U) {
      fprintf(stderr, "shape 0x%02X count %u top %u item %u: got '%s' at %u, model '%s' at %u\n", model.shape,
              model.count, model.top, model.item_number, (const char*)training_item_text(),
              (unsigned)training_item_wpm(), model.text, model.speed);
    }
    ++model_mismatches;
    return false;
  }
  return true;
}

/*
 * Polls to the next ITEM event and compares the item with the model. Every poll before it must keep the speed of the
 * model, and a GAP event must bring the speed of the next item (D-T114, D-T120). Returns false at END.
 */
static bool next_item(void) {
  unsigned guard;
  for (guard = 0U; guard < 50U; ++guard) {
    const training_event_t event = poll_at((uint16_t)(now + STEP_MS));
    if (event == TRAINING_EVENT_GAP) {
      qvm_session_next(&model);
    }
    if (training_item_wpm() != model.speed) {
      ++model_mismatches;
      if (model_mismatches < 5U) {
        fprintf(stderr, "event %u item %u: speed %u, model %u\n", (unsigned)event, model.item_number,
                (unsigned)training_item_wpm(), model.speed);
      }
    }
    if (event == TRAINING_EVENT_ITEM) {
      qvm_session_item(&model);
      (void)item_matches_model();
      return true;
    }
    if (event == TRAINING_EVENT_END) {
      return false;
    }
  }
  return false;
}

static void answer_correct(void) {
  const char MEM_XDATA* item = training_item_text();
  uint8_t index;
  for (index = 0U; index < training_item_length(); ++index) {
    (void)training_add_char(item[index]);
  }
}

static training_check_t answer_wrong(void) {
  const char MEM_XDATA* item = training_item_text();
  training_check_t check = training_add_char(WRONG_CHAR);
  uint8_t index;
  for (index = 1U; (index < training_item_length()) && (check == TRAINING_CHECK_PARTIAL); ++index) {
    check = training_add_char(item[index]);
  }
  return check;
}

#define ANSWER_CORRECT 0U
#define ANSWER_WRONG_ONCE 1U
#define ANSWER_SKIP 2U
#define ANSWER_WRONG_SKIP 3U
#define ANSWER_ALL_WRONG 4U
#define ANSWER_KINDS 5U

/* A retry keeps the item and its speed (D-T114): the model draws nothing. */
static void expect_retry(void) {
  const uint8_t speed = training_item_wpm();
  TEST_ASSERT_EQUAL(TRAINING_EVENT_RETRY, poll_at((uint16_t)(now + STEP_MS)));
  TEST_ASSERT_EQUAL(speed, training_item_wpm());
  TEST_ASSERT(item_matches_model());
}

/* Answers the current item. Returns true when it scores a point. */
static bool answer_item(uint8_t kind) {
  unsigned attempt;
  if (kind == ANSWER_CORRECT) {
    answer_correct();
    return TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  }
  if (kind == ANSWER_SKIP) {
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
    TEST_ASSERT(item_matches_model());
    return false;
  }
  if (kind == ANSWER_ALL_WRONG) {
    for (attempt = 0U; attempt < 5U; ++attempt) {
      const training_check_t check = answer_wrong();
      if (check == TRAINING_CHECK_FAILED) {
        TEST_ASSERT(item_matches_model());
        return false;
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, check);
      expect_retry();
    }
    answer_correct();
    return false;
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_wrong());
  if (kind == ANSWER_WRONG_SKIP) {
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
    TEST_ASSERT(item_matches_model());
    return false;
  }
  expect_retry();
  answer_correct();
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  return false;
}

/*
 * Runs a started session to END with the answers of @p kinds (NULL: all correct). Checks 20 items, the score, the
 * free outcome, and that the RNG state at END is the model state: no speed draw after item 20 (D-T123).
 */
static unsigned run_session(const uint8_t* kinds) {
  unsigned item;
  unsigned score = 0U;
  TEST_ASSERT(training_is_vary_speed());
  TEST_ASSERT_EQUAL(model.speed, training_item_wpm());
  for (item = 0U; item < QVM_ITEMS; ++item) {
    if (!TEST_ASSERT(next_item())) {
      return score;
    }
    TEST_ASSERT_EQUAL(item + 1U, training_item_number());
    if (answer_item((kinds != NULL) ? kinds[item] : ANSWER_CORRECT)) {
      ++score;
    }
  }
  TEST_ASSERT(!next_item());
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT_EQUAL(score, training_score());
  TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
  TEST_ASSERT_EQUAL(model.speed, training_item_wpm());
  TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  return score;
}

/* ---------- Progress image (AC-T68 (8), AC-T73) ---------- */

typedef struct {
  uint8_t record[PROGRESS_RECORD_SIZE];
  uint16_t levels[2][PROGRESS_SPEED_COUNT];
} progress_image_t;

static void progress_image(progress_image_t* image) {
  uint8_t mode;
  uint8_t wpm;
  memcpy(image->record, &fake_iap_memory()[EEPROM_MAP_PROGRESS_ADDRESS], sizeof(image->record));
  for (mode = RX; mode <= TX; ++mode) {
    for (wpm = PROGRESS_WPM_MIN; wpm <= PROGRESS_WPM_MAX; ++wpm) {
      image->levels[mode][wpm - PROGRESS_WPM_MIN] = progress_level(mode, wpm);
    }
  }
}

static bool progress_is_unchanged(const progress_image_t* before) {
  progress_image_t after;
  progress_image(&after);
  return (memcmp(before, &after, sizeof(after)) == 0) && (fake_iap_command_count(CMD_PROGRAM) == 0U) &&
         (fake_iap_command_count(CMD_ERASE) == 0U);
}

/* ---------- Tests ---------- */

/* The literal values of the model are the values of 24.2, and the model Koch order is that of koch_char(). */
static void test_model_constants(void) {
  unsigned index;
  TEST_ASSERT_EQUAL(QVM_WPM_MIN, TRAINING_VARY_WPM_MIN);
  TEST_ASSERT_EQUAL(QVM_WPM_MIN, CW_TIMING_WPM_MIN);
  TEST_ASSERT_EQUAL(QVM_WPM_MIN, PROGRESS_WPM_MIN);
  TEST_ASSERT_EQUAL(QVM_LENGTH_MIN, TRAINING_VARY_LENGTH_MIN);
  TEST_ASSERT_EQUAL(QVM_LENGTH_MAX, KOCH_WORD_LEN_MAX);
  TEST_ASSERT_EQUAL(QVM_LENGTH_MASK, TRAINING_VARY_LENGTH_MASK);
  TEST_ASSERT_EQUAL(QVM_SHAPE_OFF, TRAINING_VARY_OFF);
  TEST_ASSERT_EQUAL(QVM_SHAPE_CALLSIGNS, TRAINING_VARY_CALLSIGNS);
  TEST_ASSERT_EQUAL(QVM_SHAPE_VARY_LENGTH, TRAINING_VARY_LENGTH_FLAG);
  TEST_ASSERT_EQUAL(QVM_ITEMS, TRAINING_FREE_ITEMS);
  TEST_ASSERT_EQUAL(QVM_WORD_CHARS, KOCH_WORD_ALPHABET_MAX);
  TEST_ASSERT(QVM_LENGTH_MAX < TRAINING_TEXT_SIZE);
  TEST_ASSERT_EQUAL(QVM_WORD_CHARS, strlen(qvm_koch_order));
  for (index = 0U; index < QVM_WORD_CHARS; ++index) {
    TEST_ASSERT_EQUAL((unsigned char)qvm_koch_order[index], (unsigned char)koch_char((uint8_t)index));
  }
}

/*
 * AC-T68 (1), M32: the shape from training_set_vary_speed() to the next training_prepare(). Without a shape, and
 * after a prepare, training_item_wpm() equals training_wpm() in every phase of Koch and Callsigns sessions.
 */
static void test_vary_flag_lifetime(void) {
  static const uint8_t shapes[] = {QVM_SHAPE_CALLSIGNS, 0x03U, 0x83U, 0x08U, 0x88U, 0x80U, 0x0FU, 0xFFU, 0x41U};
  unsigned index;
  uint8_t mode;

  load_levels();
  for (mode = RX; mode <= TX; ++mode) {
    for (index = 0U; index < sizeof(shapes); ++index) {
      training_prepare(mode, 30U, 5U, false);
      TEST_ASSERT(!training_is_vary_speed());
      TEST_ASSERT_EQUAL(30U, training_item_wpm());
      training_set_free(KOCH_WORD_ALPHABET_MAX);
      TEST_ASSERT(!training_is_vary_speed());
      TEST_ASSERT_EQUAL(30U, training_item_wpm());
      training_set_vary_speed(shapes[index]);
      TEST_ASSERT(training_is_vary_speed());
      training_set_vary_speed(TRAINING_VARY_OFF);
      TEST_ASSERT(!training_is_vary_speed());
      training_set_vary_speed(shapes[index]);
      training_prepare(mode, 30U, 5U, false);
      TEST_ASSERT(!training_is_vary_speed());
    }
    /* A Callsigns session (no shape) and a Koch session: every poll at training_wpm(). */
    rng_seed(0x5151U);
    training_prepare(mode, 17U, 5U, false);
    training_set_free(KOCH_WORD_ALPHABET_MAX);
    training_start();
    while (training_phase() != TRAINING_PHASE_END) {
      TEST_ASSERT_EQUAL(17U, training_item_wpm());
      if (poll_at((uint16_t)(now + STEP_MS)) == TRAINING_EVENT_ITEM) {
        answer_correct();
      }
    }
    training_prepare(mode, 23U, 5U, false);
    training_start();
    while (training_phase() != TRAINING_PHASE_END) {
      TEST_ASSERT_EQUAL(23U, training_item_wpm());
      if (poll_at((uint16_t)(now + STEP_MS)) == TRAINING_EVENT_ITEM) {
        answer_correct();
      }
    }
  }
}

/*
 * AC-T68 (2), (4) and (6), F10, F18, M19, M20, M24, M33: tops 5, 6, 20 and 50, 5 seeds, both content types, both
 * Vary Length values, Lengths 3, 5 and 8, both modes, and every answer kind. Every item text and speed equals the
 * model, retries and skips keep the speed, and the speeds stay in 5..top. Tops 6 and 20 reach both ends of the
 * range. Top 5 gives 5 for every item.
 */
static void test_model_sessions(void) {
  static const uint8_t tops[] = {5U, 6U, 20U, 50U};
  static const uint16_t seeds[] = {0x0001U, 0x1234U, 0xACE1U, 0xBEEFU, 0xFFFFU};
  static const uint8_t shapes[] = {
      QVM_SHAPE_CALLSIGNS,     SHAPE_RANDOM(3U, false), SHAPE_RANDOM(3U, true),
      SHAPE_RANDOM(8U, false), SHAPE_RANDOM(8U, true),  SHAPE_RANDOM(5U, true),
  };
  uint8_t kinds[QVM_ITEMS];
  unsigned top_index;
  progress_image_t before;

  load_levels();
  progress_image(&before);
  model_mismatches = 0U;
  for (top_index = 0U; top_index < sizeof(tops); ++top_index) {
    unsigned seen_min = 0U;
    unsigned seen_max = 0U;
    unsigned seed_index;
    for (seed_index = 0U; seed_index < sizeof(seeds) / sizeof(seeds[0]); ++seed_index) {
      unsigned shape_index;
      for (shape_index = 0U; shape_index < sizeof(shapes); ++shape_index) {
        const uint8_t mode = (uint8_t)((seed_index + shape_index) & 1U);
        unsigned item;
        unsigned score = 0U;
        for (item = 0U; item < QVM_ITEMS; ++item) {
          kinds[item] = (uint8_t)((item + seed_index) % ANSWER_KINDS);
          score += (kinds[item] == ANSWER_CORRECT) ? 1U : 0U;
        }
        start_vary(mode, tops[top_index], shapes[shape_index], KOCH_WORD_ALPHABET_MAX, seeds[seed_index],
                   (shape_index % 3U) == 0U);
        for (item = 0U; item < QVM_ITEMS; ++item) {
          if (!TEST_ASSERT(next_item())) {
            break;
          }
          if (training_item_wpm() == QVM_WPM_MIN) {
            ++seen_min;
          }
          if (training_item_wpm() == tops[top_index]) {
            ++seen_max;
          }
          TEST_ASSERT((training_item_wpm() >= QVM_WPM_MIN) && (training_item_wpm() <= tops[top_index]));
          if ((shapes[shape_index] & QVM_SHAPE_VARY_LENGTH) == 0U && shapes[shape_index] != QVM_SHAPE_CALLSIGNS) {
            TEST_ASSERT_EQUAL(shapes[shape_index] & QVM_LENGTH_MASK, training_item_length());
          }
          (void)answer_item(kinds[item]);
        }
        TEST_ASSERT(!next_item());
        TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
        TEST_ASSERT_EQUAL(score, training_score());
        TEST_ASSERT_EQUAL(qvm_next(), rng_next());
      }
    }
    TEST_ASSERT(seen_min > 0U);
    TEST_ASSERT(seen_max > 0U);
    if (tops[top_index] == QVM_WPM_MIN) {
      TEST_ASSERT_EQUAL(seen_min, seen_max);
      TEST_ASSERT_EQUAL(QVM_ITEMS * 5U * sizeof(shapes), seen_min);
    }
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
  TEST_ASSERT(progress_is_unchanged(&before));
}

/*
 * AC-T68 (3), M18: 46 000 items at top 50. Each speed at 0.8 to 1.2 times 1/46. rng_below(46) gives 6 of 256 high
 * bytes to 26 speeds and 5 to the other 20, and those shares (1.078 and 0.898) pass the range. So the mean share of
 * the 26, divided by the mean share of the 20, must be 0.95 to 1.05 (D-T126 (3)).
 */
static void test_speed_distribution(void) {
  unsigned counts[SPEEDS] = {0U};
  unsigned sums[2] = {0U, 0U};
  unsigned members[2] = {0U, 0U};
  unsigned session;
  unsigned total = 0U;
  unsigned index;
  double ratio;

  load_levels();
  model_mismatches = 0U;
  for (session = 0U; session < 2300U; ++session) {
    start_vary((uint8_t)(session & 1U), 50U, SHAPE_RANDOM(3U, false), 2U, (uint16_t)(0x4000U + session * 7U), false);
    while (next_item()) {
      ++counts[training_item_wpm() - QVM_WPM_MIN];
      ++total;
      answer_correct();
    }
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
  TEST_ASSERT_EQUAL(46000U, total);
  for (index = 0U; index < SPEEDS; ++index) {
    const double share = ((double)counts[index] * SPEEDS) / (double)total;
    const unsigned group = (qvm_below_bytes(index, SPEEDS) == 6U) ? 1U : 0U;
    if (!TEST_ASSERT((share >= 0.8) && (share <= 1.2))) {
      fprintf(stderr, "speed %u: %.3f of 1/46\n", index + QVM_WPM_MIN, share);
    }
    sums[group] += counts[index];
    ++members[group];
  }
  TEST_ASSERT_EQUAL(20U, members[0]);
  TEST_ASSERT_EQUAL(26U, members[1]);
  ratio = ((double)sums[1] / (double)members[1]) / ((double)sums[0] / (double)members[0]);
  printf("speed group ratio (rng_below 6-byte / 5-byte): %.4f\n", ratio);
  TEST_ASSERT((ratio >= 0.95) && (ratio <= 1.05));
}

/*
 * AC-T68 (5), F12, M24, M33: Random words. Off: exactly Length characters. On: each length 3..Length at 0.85 to 1.15
 * of its share over 10 000 words or more. Each character at 0.85 to 1.15 of 1/count for counts 2, 18 and 40, no
 * character outside the set, no prosign. rng_below(40) gives 7 of 256 high bytes to 16 characters and 6 to 24; those
 * shares (1.094 and 0.938) pass the range, so a group ratio of 0.95 to 1.05 catches M33 at count 40.
 */
static void run_random_words(uint8_t shape, uint8_t count, unsigned sessions, unsigned* lengths, unsigned* chars,
                             unsigned* words) {
  unsigned session;
  for (session = 0U; session < sessions; ++session) {
    start_vary((uint8_t)(session & 1U), 20U, shape, count, (uint16_t)(0x6000U + session * 13U + count), false);
    while (next_item()) {
      uint8_t position;
      const char MEM_XDATA* text = training_item_text();
      ++lengths[training_item_length()];
      ++*words;
      for (position = 0U; position < training_item_length(); ++position) {
        const uint8_t index = koch_index_of(text[position]);
        if (!TEST_ASSERT((index < count) && (index < KOCH_WORD_ALPHABET_MAX))) {
          fprintf(stderr, "count %u: character 0x%02X\n", (unsigned)count, (unsigned)(unsigned char)text[position]);
        } else {
          ++chars[index];
        }
      }
      answer_correct();
    }
  }
}

static void test_random_words(void) {
  static const uint8_t counts[] = {2U, 18U, 40U};
  unsigned length_value;
  unsigned count_index;

  load_levels();
  model_mismatches = 0U;
  /* Off: exactly Length characters, for every Length 3..8 (F18). */
  for (length_value = QVM_LENGTH_MIN; length_value <= QVM_LENGTH_MAX; ++length_value) {
    unsigned lengths[TRAINING_TEXT_SIZE] = {0U};
    unsigned chars[KOCH_CHAR_COUNT] = {0U};
    unsigned words = 0U;
    run_random_words(SHAPE_RANDOM(length_value, false), 40U, 25U, lengths, chars, &words);
    TEST_ASSERT_EQUAL(words, lengths[length_value]);
  }
  /* On: each length 3..Length, nothing outside. Length 3 gives 3 as Off does (D-T111). */
  for (length_value = QVM_LENGTH_MIN; length_value <= QVM_LENGTH_MAX; ++length_value) {
    unsigned lengths[TRAINING_TEXT_SIZE] = {0U};
    unsigned chars[KOCH_CHAR_COUNT] = {0U};
    unsigned words = 0U;
    unsigned index;
    const unsigned choices = length_value + 1U - QVM_LENGTH_MIN;
    run_random_words(SHAPE_RANDOM(length_value, true), 40U, 600U, lengths, chars, &words);
    TEST_ASSERT(words >= 10000U);
    for (index = 0U; index < TRAINING_TEXT_SIZE; ++index) {
      if ((index < QVM_LENGTH_MIN) || (index > length_value)) {
        TEST_ASSERT_EQUAL(0U, lengths[index]);
      } else {
        const double share = ((double)lengths[index] * choices) / (double)words;
        if (!TEST_ASSERT((share >= 0.85) && (share <= 1.15))) {
          fprintf(stderr, "Length %u: length %u at %.3f of its share\n", length_value, index, share);
        }
      }
    }
  }
  /* Characters for the counts 2, 18 and 40. */
  for (count_index = 0U; count_index < sizeof(counts); ++count_index) {
    const uint8_t count = counts[count_index];
    unsigned lengths[TRAINING_TEXT_SIZE] = {0U};
    unsigned chars[KOCH_CHAR_COUNT] = {0U};
    unsigned words = 0U;
    unsigned total = 0U;
    unsigned index;
    run_random_words(SHAPE_RANDOM(8U, false), count, 600U, lengths, chars, &words);
    for (index = 0U; index < KOCH_CHAR_COUNT; ++index) {
      total += chars[index];
    }
    TEST_ASSERT(words >= 10000U);
    for (index = 0U; index < KOCH_CHAR_COUNT; ++index) {
      if (index >= count) {
        TEST_ASSERT_EQUAL(0U, chars[index]);
      } else {
        const double share = ((double)chars[index] * count) / (double)total;
        if (!TEST_ASSERT((share >= 0.85) && (share <= 1.15))) {
          fprintf(stderr, "count %u: '%c' at %.3f of 1/count\n", (unsigned)count, koch_char((uint8_t)index), share);
        }
      }
    }
    if (count == 40U) {
      unsigned sums[2] = {0U, 0U};
      unsigned members[2] = {0U, 0U};
      double ratio;
      for (index = 0U; index < count; ++index) {
        const unsigned group = (qvm_below_bytes(index, count) == 7U) ? 1U : 0U;
        sums[group] += chars[index];
        ++members[group];
      }
      TEST_ASSERT_EQUAL(24U, members[0]);
      TEST_ASSERT_EQUAL(16U, members[1]);
      ratio = ((double)sums[1] / (double)members[1]) / ((double)sums[0] / (double)members[0]);
      printf("character group ratio at count 40 (rng_below 7-byte / 6-byte): %.4f\n", ratio);
      TEST_ASSERT((ratio >= 0.95) && (ratio <= 1.05));
    }
    if (count == 2U) {
      TEST_ASSERT(chars[0] > 0U);
      TEST_ASSERT(chars[1] > 0U);
      TEST_ASSERT_EQUAL('K', koch_char(0U));
      TEST_ASSERT_EQUAL('M', koch_char(1U));
    }
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
}

/*
 * The Length guard of 24.2: shapes with the Length bits 0, 1, 2, 9 and 15 give the clamped length, with the model
 * order, and stay inside the item buffer (ASan). A count above 40 is outside the contract (FT-3 caps it), so it is
 * not tested here.
 */
static void test_length_guard(void) {
  static const uint8_t shapes[] = {0x80U, 0x81U, 0x82U, 0x09U, 0x0FU, 0x89U, 0x8FU, 0xC5U, 0x45U};
  unsigned index;
  load_levels();
  model_mismatches = 0U;
  for (index = 0U; index < sizeof(shapes); ++index) {
    start_vary(RX, 30U, shapes[index], 40U, (uint16_t)(0x7100U + index), false);
    (void)run_session(NULL);
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
}

/* 24.2: a top below 5 cannot come from the settings. It gives 5 and no RNG step, so the items follow the model. */
static void test_top_below_minimum(void) {
  uint8_t top;
  load_levels();
  model_mismatches = 0U;
  for (top = 0U; top < QVM_WPM_MIN; ++top) {
    start_vary(TX, top, QVM_SHAPE_CALLSIGNS, 40U, (uint16_t)(0x7200U + top), false);
    TEST_ASSERT_EQUAL(QVM_WPM_MIN, training_item_wpm());
    (void)run_session(NULL);
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
}

/* koch_learned_count() capped at 40, as FT-3 computes the Learned count. */
static uint8_t learned_count(uint16_t level) {
  const uint8_t count = koch_learned_count(level);
  return (count > KOCH_WORD_ALPHABET_MAX) ? KOCH_WORD_ALPHABET_MAX : count;
}

/*
 * F12 at the engine: level index 0 (count 2) gives only K and M; level 65535 (count 43, capped at 40) gives no
 * prosign. Both content types where they are legal.
 */
static void test_learned_extremes(void) {
  unsigned session;
  load_levels();
  model_mismatches = 0U;
  TEST_ASSERT_EQUAL(2U, learned_count(0U));
  TEST_ASSERT_EQUAL(KOCH_WORD_ALPHABET_MAX, learned_count(65535U));
  TEST_ASSERT(koch_learned_count(65535U) > KOCH_WORD_ALPHABET_MAX);
  for (session = 0U; session < 20U; ++session) {
    const bool is_low = session < 10U;
    const uint8_t count = learned_count(is_low ? 0U : 65535U);
    const uint8_t shape = (!is_low && ((session & 1U) != 0U)) ? QVM_SHAPE_CALLSIGNS : SHAPE_RANDOM(8U, true);
    start_vary((uint8_t)(session & 1U), 40U, shape, count, (uint16_t)(0x7300U + session), false);
    while (next_item()) {
      uint8_t position;
      for (position = 0U; position < training_item_length(); ++position) {
        const char character = training_item_text()[position];
        if (is_low) {
          TEST_ASSERT((character == 'K') || (character == 'M'));
        } else {
          TEST_ASSERT(koch_index_of(character) < KOCH_WORD_ALPHABET_MAX);
        }
      }
      answer_correct();
    }
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
}

/*
 * AC-T68 (7), M32: after a Vary Speed session, a Callsigns program session (shape OFF) gives the items of the 23.3
 * model with no speed draw between them, at training_wpm(). A Koch session after it gives the items of
 * koch_make_item() from the same seed, at training_wpm().
 */
static void test_sessions_after_vary(void) {
  uint8_t mode;
  load_levels();
  for (mode = RX; mode <= TX; ++mode) {
    char koch_items[100][TRAINING_TEXT_SIZE];
    unsigned koch_count = 0U;
    unsigned index;
    const uint8_t wpm = (mode == RX) ? 20U : 25U;

    model_mismatches = 0U;
    start_vary(mode, 50U, SHAPE_RANDOM(6U, true), 40U, 0x7401U, false);
    (void)run_session(NULL);
    TEST_ASSERT_EQUAL(0U, model_mismatches);

    rng_seed(0x7402U);
    qvm_seed(0x7402U);
    training_prepare(mode, wpm, 5U, false);
    training_set_free(40U);
    training_start();
    TEST_ASSERT(!training_is_vary_speed());
    for (index = 0U; index < QVM_ITEMS; ++index) {
      char expected[QVM_TEXT_SIZE];
      training_event_t event;
      (void)qvm_callsign(40U, expected);
      do {
        TEST_ASSERT_EQUAL(wpm, training_item_wpm());
        event = poll_at((uint16_t)(now + STEP_MS));
      } while ((event != TRAINING_EVENT_ITEM) && (event != TRAINING_EVENT_END));
      if (!TEST_ASSERT_EQUAL(0, strcmp(expected, (const char*)training_item_text()))) {
        fprintf(stderr, "Callsigns item %u: got '%s', model '%s'\n", index + 1U, (const char*)training_item_text(),
                expected);
      }
      answer_correct();
    }
    while (poll_at((uint16_t)(now + STEP_MS)) != TRAINING_EVENT_END) {
    }
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
    TEST_ASSERT_EQUAL(qvm_next(), rng_next());

    rng_seed(0x7403U);
    training_prepare(mode, wpm, 5U, false);
    training_start();
    TEST_ASSERT(!training_is_vary_speed());
    TEST_ASSERT(!training_is_free());
    while (training_phase() != TRAINING_PHASE_END) {
      TEST_ASSERT_EQUAL(wpm, training_item_wpm());
      if (poll_at((uint16_t)(now + STEP_MS)) == TRAINING_EVENT_ITEM) {
        memcpy(koch_items[koch_count], (const char*)training_item_text(), TRAINING_TEXT_SIZE);
        ++koch_count;
        answer_correct();
      }
    }
    TEST_ASSERT_EQUAL(koch_item_count(training_level()), koch_count);
    rng_seed(0x7403U);
    for (index = 0U; index < koch_count; ++index) {
      char MEM_XDATA expected[TRAINING_TEXT_SIZE];
      (void)koch_make_item(training_level(), 5U, expected);
      TEST_ASSERT_EQUAL(0, strcmp((const char*)expected, koch_items[index]));
    }
  }
}

/*
 * AC-T68 (8), AC-T73 at the engine: every answer pattern, both modes, both content types, 3 attempts and unlimited:
 * outcome FREE, 20 items, no IAP erase or write, the same record and levels, the same selected level.
 */
static void test_free_outcomes_keep_progress(void) {
  uint8_t kinds[QVM_ITEMS];
  progress_image_t before;
  uint8_t mode;
  uint8_t pattern;
  uint8_t content;

  load_levels();
  progress_image(&before);
  model_mismatches = 0U;
  for (mode = RX; mode <= TX; ++mode) {
    for (content = 0U; content < 2U; ++content) {
      for (pattern = 0U; pattern <= ANSWER_KINDS; ++pattern) {
        uint16_t selected;
        unsigned score;
        uint8_t item;
        for (item = 0U; item < QVM_ITEMS; ++item) {
          kinds[item] = (pattern < ANSWER_KINDS) ? pattern : (uint8_t)(item % ANSWER_KINDS);
        }
        start_vary(mode, (mode == RX) ? 20U : 25U, (content == 0U) ? QVM_SHAPE_CALLSIGNS : SHAPE_RANDOM(7U, true), 40U,
                   (uint16_t)(0x7500U + pattern), (pattern & 1U) != 0U);
        selected = training_selected_level();
        score = run_session(kinds);
        TEST_ASSERT_EQUAL((pattern == ANSWER_CORRECT) ? 20U : ((pattern < ANSWER_KINDS) ? 0U : 4U), score);
        TEST_ASSERT_EQUAL(selected, training_selected_level());
        TEST_ASSERT(progress_is_unchanged(&before));
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, model_mismatches);
  TEST_ASSERT_EQUAL(30U, progress_level(RX, 20U));
  TEST_ASSERT_EQUAL(5U, progress_level(TX, 25U));
}

/*
 * F17 at the engine: 520 sessions or more over the mode, the content type, the Length, Vary Length, the Learned
 * level or Full, the top speed, attempts, seeds and answers. Each has 20 items equal to the model, each item valid
 * for its shape and count, each speed in 5..top, outcome FREE, and no IAP write.
 */
static void test_random_walk(void) {
  uint8_t kinds[QVM_ITEMS];
  progress_image_t before;
  uint32_t state = 0x2545F491U;
  unsigned sessions = 0U;
  unsigned blocked = 0U;
  unsigned shapes_seen[2] = {0U, 0U};

  load_levels();
  progress_image(&before);
  model_mismatches = 0U;
  while (sessions < 520U) {
    uint8_t mode;
    uint8_t count;
    uint8_t shape;
    uint8_t top;
    uint16_t seed;
    uint8_t item;
    unsigned expected_score = 0U;
    unsigned score;
    state = state * 1664525U + 1013904223U;
    mode = (uint8_t)((state >> 8) & 1U);
    count = ((state >> 9) & 1U) ? 40U : learned_count((uint16_t)((state >> 10) % 70U));
    if ((state & 0x0F000000U) == 0U) {
      count = learned_count(65535U);
    }
    top = (uint8_t)(QVM_WPM_MIN + ((state >> 17) % SPEEDS));
    seed = (uint16_t)(state >> 16);
    state = state * 1664525U + 1013904223U;
    if (((state >> 12) % 3U) == 0U) {
      shape = QVM_SHAPE_CALLSIGNS;
    } else {
      shape = SHAPE_RANDOM(QVM_LENGTH_MIN + ((state >> 14) % 6U), ((state >> 20) & 1U) != 0U);
    }
    if ((shape == QVM_SHAPE_CALLSIGNS) && !callsign_is_possible(count)) {
      ++blocked;
      continue;
    }
    ++shapes_seen[(shape == QVM_SHAPE_CALLSIGNS) ? 0U : 1U];
    for (item = 0U; item < QVM_ITEMS; ++item) {
      state = state * 1664525U + 1013904223U;
      kinds[item] = (uint8_t)((state >> 16) % ANSWER_KINDS);
      expected_score += (kinds[item] == ANSWER_CORRECT) ? 1U : 0U;
    }
    start_vary(mode, top, shape, count, seed, ((state >> 24) & 1U) != 0U);
    score = 0U;
    for (item = 0U; item < QVM_ITEMS; ++item) {
      uint8_t position;
      if (!TEST_ASSERT(next_item())) {
        break;
      }
      TEST_ASSERT((training_item_wpm() >= QVM_WPM_MIN) && (training_item_wpm() <= top));
      for (position = 0U; position < training_item_length(); ++position) {
        TEST_ASSERT(qvm_in_set(training_item_text()[position], count));
      }
      if (shape == QVM_SHAPE_CALLSIGNS) {
        TEST_ASSERT((training_item_length() >= CALLSIGN_LENGTH_MIN) && (training_item_length() <= CALLSIGN_LENGTH_MAX));
      } else if ((shape & QVM_SHAPE_VARY_LENGTH) != 0U) {
        TEST_ASSERT((training_item_length() >= QVM_LENGTH_MIN) &&
                    (training_item_length() <= (shape & QVM_LENGTH_MASK)));
      } else {
        TEST_ASSERT_EQUAL(shape & QVM_LENGTH_MASK, training_item_length());
      }
      if (answer_item(kinds[item])) {
        ++score;
      }
    }
    TEST_ASSERT(!next_item());
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
    TEST_ASSERT_EQUAL(expected_score, score);
    TEST_ASSERT_EQUAL(expected_score, training_score());
    TEST_ASSERT_EQUAL(qvm_next(), rng_next());
    ++sessions;
  }
  printf("vary walk: %u sessions (%u callsigns, %u random), %u blocked counts\n", sessions, shapes_seen[0],
         shapes_seen[1], blocked);
  TEST_ASSERT(shapes_seen[0] >= 100U);
  TEST_ASSERT(shapes_seen[1] >= 200U);
  TEST_ASSERT_EQUAL(0U, model_mismatches);
  TEST_ASSERT(progress_is_unchanged(&before));
}

int main(void) {
  TEST_RUN(test_model_constants);
  TEST_RUN(test_vary_flag_lifetime);
  TEST_RUN(test_model_sessions);
  TEST_RUN(test_speed_distribution);
  TEST_RUN(test_random_words);
  TEST_RUN(test_length_guard);
  TEST_RUN(test_top_below_minimum);
  TEST_RUN(test_learned_extremes);
  TEST_RUN(test_sessions_after_vary);
  TEST_RUN(test_free_outcomes_keep_progress);
  TEST_RUN(test_random_walk);
  return TEST_FINISH();
}
