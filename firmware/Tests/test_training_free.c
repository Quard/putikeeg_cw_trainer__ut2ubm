/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * Host tests of free sessions at the session seam (references/internal/training_spec.md sections 23.3, 23.4 and
 * 23.8, AC-T60 (5) and AC-T61). The items come from the real callsign.c and the real RNG.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "callsign/callsign.h"
#include "callsign/callsign_portable.h"
#include "eeprom/eeprom_map.h"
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
#define CMD_PROGRAM 2U
#define CMD_ERASE 3U
#define FULL KOCH_WORD_ALPHABET_MAX
#define FIRST_DIGIT_COUNT 18U /* '0' is Koch character 17 (section 23.2) */
#define SLASH_COUNT 24U       /* '/' is Koch character 23 (D-T165) */
#define STEP_MS 3000U

static uint16_t now;
static char items[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];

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

/* Prepares @p mode at 20 WPM, then makes the next sessions free sessions of @p count characters. */
static void prepare_free(uint8_t mode, uint8_t count, uint8_t max_word_len, bool has_unlimited_attempts) {
  training_prepare(mode, 20U, max_word_len, has_unlimited_attempts);
  training_set_free(count);
}

static bool is_digit(char character) { return (character >= '0') && (character <= '9'); }

static bool is_letter(char character) { return (character >= 'A') && (character <= 'Z'); }

/*
 * D-T78 to D-T82: 3 to 6 characters, a NUL after them, only letters and digits of the first @p count Koch characters,
 * a prefix part of 2 or 3 characters that ends with a digit, then 1 to 3 letters.
 */
static bool is_callsign(const char* text, uint8_t length, uint8_t count) {
  const uint8_t limit = (count > FULL) ? FULL : count;
  uint8_t index;
  uint8_t last_digit = 0U;
  bool has_digit = false;

  if ((length < CALLSIGN_LENGTH_MIN) || (length > CALLSIGN_LENGTH_MAX) || (text[length] != '\0')) {
    return false;
  }
  for (index = 0U; index < length; ++index) {
    if (!is_digit(text[index]) && !is_letter(text[index])) {
      return false;
    }
    if (koch_index_of(text[index]) >= limit) {
      return false;
    }
    if (is_digit(text[index])) {
      last_digit = index;
      has_digit = true;
    }
  }
  if (!has_digit || (last_digit < 1U) || (last_digit > 2U)) {
    return false;
  }
  index = (uint8_t)(length - last_digit - 1U);
  return (index >= 1U) && (index <= CALLSIGN_SUFFIX_MAX);
}

/* The keyed or picked answer of the current item: all correct, or a wrong first character. */
static training_check_t answer_item(bool is_correct) {
  const char* item = training_item_text();
  training_check_t check = TRAINING_CHECK_PARTIAL;
  uint8_t index;

  if (!is_correct) {
    check = training_add_char('*');
    if (check != TRAINING_CHECK_PARTIAL) {
      return check;
    }
    for (index = 1U; (index < training_item_length()) && (check == TRAINING_CHECK_PARTIAL); ++index) {
      check = training_add_char(item[index]);
    }
    return check;
  }
  for (index = 0U; index < training_item_length(); ++index) {
    check = training_add_char(item[index]);
  }
  return check;
}

/*
 * Runs a started free session to END: items 1..@p first_correct correct at once, later items wrong once, then
 * correct. Stores each item in items[]. Returns the count of ITEM events.
 */
static uint8_t run_free_session(uint8_t first_correct, uint8_t count) {
  uint8_t number = 0U;
  unsigned guard = 0U;
  training_event_t event;

  while ((training_phase() != TRAINING_PHASE_END) && (guard < 1000U)) {
    ++guard;
    event = poll_at((uint16_t)(now + STEP_MS));
    if (event == TRAINING_EVENT_ITEM) {
      TEST_ASSERT(number < TRAINING_FREE_ITEMS);
      if (number < TRAINING_FREE_ITEMS) {
        if (!TEST_ASSERT(is_callsign(training_item_text(), training_item_length(), count))) {
          fprintf(stderr, "item '%s' count %u\n", training_item_text(), (unsigned)count);
        }
        memcpy(items[number], training_item_text(), TRAINING_TEXT_SIZE);
      }
      ++number;
      (void)answer_item(number <= first_correct);
    } else if (event == TRAINING_EVENT_RETRY) {
      (void)answer_item(true);
    }
  }
  return number;
}

/* AC-T60 (5): the set holds a digit only from count 18 on. */
static void test_is_possible(void) {
  unsigned count;

  for (count = 0U; count < FIRST_DIGIT_COUNT; ++count) {
    if (!TEST_ASSERT(!callsign_is_possible((uint8_t)count))) {
      fprintf(stderr, "count %u\n", count);
    }
  }
  for (count = FIRST_DIGIT_COUNT; count <= FULL; ++count) {
    if (!TEST_ASSERT(callsign_is_possible((uint8_t)count))) {
      fprintf(stderr, "count %u\n", count);
    }
  }
  TEST_ASSERT(callsign_is_possible(41U));
  TEST_ASSERT(callsign_is_possible(KOCH_CHAR_COUNT));
  TEST_ASSERT(callsign_is_possible(255U));
}

/* callsign_is_possible() uses no RNG. */
static void test_is_possible_keeps_rng(void) {
  uint16_t expected;

  rng_seed(0x5A5AU);
  expected = rng_next();
  rng_seed(0x5A5AU);
  (void)callsign_is_possible(FULL);
  (void)callsign_is_possible(10U);
  TEST_ASSERT_EQUAL(expected, rng_next());
}

/* AC-T61 (1): the free state from training_set_free() to the next training_prepare(). */
static void test_free_state(void) {
  uint8_t mode;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    training_prepare(mode, 20U, 5U, false);
    TEST_ASSERT(!training_is_free());
    training_set_free(23U);
    TEST_ASSERT(training_is_free());
    TEST_ASSERT_EQUAL(23U, training_alphabet_count());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_SELECT, training_phase());
    training_start();
    TEST_ASSERT(training_is_free());
    TEST_ASSERT_EQUAL(23U, training_alphabet_count());
    training_stop();
    TEST_ASSERT(training_is_free());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    training_start();
    TEST_ASSERT(training_is_free());
    training_prepare(mode, 20U, 5U, false);
    TEST_ASSERT(!training_is_free());
    TEST_ASSERT_EQUAL(koch_alphabet_count(training_selected_level()), training_alphabet_count());
  }
}

/* AC-T61 (2): 20 items, 20 ITEM events, then END; each item is a callsign of the count. */
static void test_twenty_callsigns(void) {
  /* 127 is the largest count without the TRAINING_FREE_PORTABLE flag (D-T168). */
  static const uint8_t counts[] = {18U, 25U, 33U, FULL, KOCH_CHAR_COUNT, 127U};
  uint8_t mode;
  uint8_t index;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    for (index = 0U; index < (uint8_t)sizeof(counts); ++index) {
      rng_seed((uint16_t)(0x1000U + index));
      prepare_free(mode, counts[index], 5U, false);
      training_start();
      TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, training_item_count());
      TEST_ASSERT_EQUAL(1U, training_shown_item_number());
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_free_session(TRAINING_FREE_ITEMS, counts[index]));
      TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, training_item_number());
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, training_score());
    }
  }
}

/* AC-T61 (2): Max Word Length does not apply (D-T83). The same seed gives the same items. */
static void test_word_length_ignored(void) {
  char first[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];
  uint8_t mode;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    rng_seed(0x2468U);
    prepare_free(mode, FULL, 2U, false);
    training_start();
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_free_session(TRAINING_FREE_ITEMS, FULL));
    memcpy(first, items, sizeof(first));
    rng_seed(0x2468U);
    prepare_free(mode, FULL, 8U, false);
    training_start();
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_free_session(TRAINING_FREE_ITEMS, FULL));
    TEST_ASSERT(memcmp(first, items, sizeof(first)) == 0);
  }
}

/* Many callsigns at every count from 18 to 40: the shape, the set, and all three suffix lengths. */
static void test_callsign_shapes(void) {
  unsigned length_seen[CALLSIGN_LENGTH_MAX + 1U] = {0U};
  bool is_suffix_seen[CALLSIGN_SUFFIX_MAX + 1U] = {false};
  uint8_t count;
  unsigned round;
  uint8_t length;
  uint8_t last;

  load_progress();
  rng_seed(0x7777U);
  for (count = FIRST_DIGIT_COUNT; count <= FULL; ++count) {
    prepare_free(RX, count, 5U, false);
    for (round = 0U; round < 20U; ++round) {
      training_start();
      (void)run_free_session(TRAINING_FREE_ITEMS, count);
      for (length = 0U; length < TRAINING_FREE_ITEMS; ++length) {
        const uint8_t size = (uint8_t)strlen(items[length]);

        ++length_seen[size];
        for (last = size; (last > 0U) && is_letter(items[length][last - 1U]); --last) {
        }
        if ((uint8_t)(size - last) <= CALLSIGN_SUFFIX_MAX) {
          is_suffix_seen[size - last] = true;
        }
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, length_seen[0] + length_seen[1] + length_seen[2]);
  TEST_ASSERT(length_seen[CALLSIGN_LENGTH_MIN] != 0U);
  TEST_ASSERT(length_seen[CALLSIGN_LENGTH_MAX] != 0U);
  TEST_ASSERT(is_suffix_seen[1] && is_suffix_seen[2] && is_suffix_seen[3]);
}

/* With count 18 the only digit is '0', and K is in the set: the first item of some session is K0 + a suffix. */
static void test_learned_set_digit(void) {
  uint8_t index;
  unsigned round;
  bool has_k0 = false;

  load_progress();
  rng_seed(0x0101U);
  prepare_free(TX, FIRST_DIGIT_COUNT, 5U, false);
  for (round = 0U; round < 30U; ++round) {
    training_start();
    (void)run_free_session(TRAINING_FREE_ITEMS, FIRST_DIGIT_COUNT);
    for (index = 0U; index < TRAINING_FREE_ITEMS; ++index) {
      const char* digit = strpbrk(items[index], "0123456789");

      TEST_ASSERT((digit != NULL) && (*digit == '0'));
      if ((items[index][0] == 'K') && (items[index][1] == '0')) {
        has_k0 = true;
      }
    }
  }
  TEST_ASSERT(has_k0);
}

/* Starts a free session of @p mode and polls to the first item. */
static void start_to_first_item(uint8_t mode, bool has_unlimited_attempts) {
  load_progress();
  rng_seed(0x3141U);
  prepare_free(mode, FULL, 5U, has_unlimited_attempts);
  training_start();
  TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, poll_at((uint16_t)(now + TRAINING_START_MS)));
}

/* AC-T61 (3): three attempts, unlimited attempts and the skip act as in a Koch word session. */
static void test_checks_attempts_and_skip(void) {
  uint8_t mode;
  uint16_t answer;

  for (mode = RX; mode <= TX; ++mode) {
    start_to_first_item(mode, false);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_item(false));
    TEST_ASSERT_EQUAL(TRAINING_EVENT_RETRY, poll_at((uint16_t)(now + TRAINING_WRONG_MS)));
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_item(false));
    TEST_ASSERT_EQUAL(TRAINING_EVENT_RETRY, poll_at((uint16_t)(now + TRAINING_WRONG_MS)));
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, answer_item(false));
    TEST_ASSERT(!training_is_skipped());
    TEST_ASSERT_EQUAL(0U, training_score());

    start_to_first_item(mode, false);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, answer_item(true));
    TEST_ASSERT_EQUAL(1U, training_score());
    TEST_ASSERT_EQUAL(TRAINING_EVENT_GAP, poll_at((uint16_t)(now + TRAINING_CORRECT_MS)));
    TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, poll_at((uint16_t)(now + STEP_MS)));
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
    TEST_ASSERT(training_is_skipped());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_RESULT, training_phase());
    TEST_ASSERT_EQUAL(1U, training_score());

    start_to_first_item(mode, true);
    for (answer = 1U; answer <= 300U; ++answer) {
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, answer_item(false));
      TEST_ASSERT_EQUAL(TRAINING_EVENT_RETRY, poll_at((uint16_t)(now + TRAINING_WRONG_MS)));
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, answer_item(true));
    TEST_ASSERT_EQUAL(0U, training_score());
    TEST_ASSERT_EQUAL(1U, training_item_number());
    TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, training_item_count());
  }
}

/* AC-T61 (4): every score gives the free outcome; no IAP access and no level change. */
static void test_free_outcome_keeps_progress(void) {
  static const uint8_t scores[] = {0U, 10U, TRAINING_FREE_ITEMS};
  uint8_t record[PROGRESS_RECORD_SIZE];
  uint16_t levels[2][PROGRESS_SPEED_COUNT];
  uint8_t mode;
  uint8_t index;
  uint8_t wpm;
  uint16_t selected;

  load_progress();
  memcpy(record, &fake_iap_memory()[EEPROM_MAP_PROGRESS_ADDRESS], sizeof(record));
  for (mode = RX; mode <= TX; ++mode) {
    for (wpm = PROGRESS_WPM_MIN; wpm <= PROGRESS_WPM_MAX; ++wpm) {
      levels[mode][wpm - PROGRESS_WPM_MIN] = progress_level(mode, wpm);
    }
  }
  for (mode = RX; mode <= TX; ++mode) {
    for (index = 0U; index < (uint8_t)sizeof(scores); ++index) {
      rng_seed((uint16_t)(0x4000U + index));
      prepare_free(mode, FULL, 5U, false);
      selected = training_selected_level();
      training_start();
      TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, run_free_session(scores[index], FULL));
      TEST_ASSERT_EQUAL(scores[index], training_score());
      TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
      TEST_ASSERT_EQUAL(selected, training_selected_level());
    }
    prepare_free(mode, FULL, 5U, false);
    training_start();
    while (training_phase() != TRAINING_PHASE_END) {
      if (poll_at((uint16_t)(now + STEP_MS)) == TRAINING_EVENT_ITEM) {
        TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
      }
    }
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
  }
  TEST_ASSERT_EQUAL(0U, fake_iap_command_count(CMD_ERASE));
  TEST_ASSERT_EQUAL(0U, fake_iap_command_count(CMD_PROGRAM));
  TEST_ASSERT(memcmp(record, &fake_iap_memory()[EEPROM_MAP_PROGRESS_ADDRESS], sizeof(record)) == 0);
  for (mode = RX; mode <= TX; ++mode) {
    for (wpm = PROGRESS_WPM_MIN; wpm <= PROGRESS_WPM_MAX; ++wpm) {
      TEST_ASSERT_EQUAL(levels[mode][wpm - PROGRESS_WPM_MIN], progress_level(mode, wpm));
    }
  }
}

/* AC-T61 (5): a Koch session after a free session gets Koch items and the Koch item count. */
static void test_koch_after_free(void) {
  uint8_t mode;

  for (mode = RX; mode <= TX; ++mode) {
    load_progress();
    rng_seed(0x5151U);
    prepare_free(mode, FULL, 5U, false);
    training_start();
    (void)run_free_session(TRAINING_FREE_ITEMS, FULL);
    training_prepare(mode, 20U, 5U, false);
    training_start();
    TEST_ASSERT_EQUAL(koch_item_count(training_level()), training_item_count());
    TEST_ASSERT_EQUAL(koch_alphabet_count(training_level()), training_alphabet_count());
    TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, poll_at((uint16_t)(now + TRAINING_START_MS)));
    /* RX level 30 is a character level: one character; TX at 20 WPM is level 0: K or M. */
    if (mode == RX) {
      TEST_ASSERT_EQUAL(KOCH_KIND_CHAR, koch_kind(30U));
      TEST_ASSERT_EQUAL(1U, training_item_length());
    } else {
      TEST_ASSERT((training_item_text()[0] == 'K') || (training_item_text()[0] == 'M'));
    }
  }
}

/* ---------- Portable callsigns (training_spec.md section 28, AC-T97) ---------- */

#define PORTABLE TRAINING_FREE_PORTABLE

/* D-T168: the flag is not a part of the count; training_prepare() clears it with the free state. */
static void test_portable_flag_state(void) {
  uint8_t mode;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    training_prepare(mode, 20U, 5U, false);
    training_set_free((uint8_t)(SLASH_COUNT | PORTABLE));
    TEST_ASSERT(training_is_free());
    TEST_ASSERT_EQUAL(SLASH_COUNT, training_alphabet_count());
    training_start();
    TEST_ASSERT_EQUAL(SLASH_COUNT, training_alphabet_count());
    training_prepare(mode, 20U, 5U, false);
    TEST_ASSERT(!training_is_free());
    TEST_ASSERT_EQUAL(koch_alphabet_count(training_selected_level()), training_alphabet_count());
  }
}

/* Runs the 20 items of a started session from @p seed, all correct, into @p out. */
static void collect_items(uint16_t seed, char out[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE]) {
  uint8_t number = 0U;
  unsigned guard = 0U;

  rng_seed(seed);
  while ((training_phase() != TRAINING_PHASE_END) && (guard < 1000U)) {
    ++guard;
    if (poll_at((uint16_t)(now + STEP_MS)) == TRAINING_EVENT_ITEM) {
      if (TEST_ASSERT(number < TRAINING_FREE_ITEMS)) {
        memcpy(out[number], training_item_text(), TRAINING_TEXT_SIZE);
        TEST_ASSERT_EQUAL(strlen(out[number]), training_item_length());
      }
      ++number;
      (void)answer_item(true);
    }
  }
  TEST_ASSERT_EQUAL(TRAINING_FREE_ITEMS, number);
}

/* D-T168: with the flag, each item is callsign_portable_make() of the count; without it, callsign_make(). */
static void test_portable_items(void) {
  char session[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];
  char direct[TRAINING_TEXT_SIZE];
  uint8_t mode;
  uint8_t index;
  bool has_portable = false;

  load_progress();
  for (mode = RX; mode <= TX; ++mode) {
    prepare_free(mode, (uint8_t)(FULL | PORTABLE), 5U, false);
    training_start();
    collect_items(0x2468U, session);
    rng_seed(0x2468U);
    for (index = 0U; index < TRAINING_FREE_ITEMS; ++index) {
      (void)callsign_portable_make(FULL, direct);
      TEST_ASSERT(strcmp(direct, session[index]) == 0);
      has_portable = has_portable || (strchr(session[index], '/') != NULL);
    }
    prepare_free(mode, FULL, 5U, false);
    training_start();
    collect_items(0x2468U, session);
    rng_seed(0x2468U);
    for (index = 0U; index < TRAINING_FREE_ITEMS; ++index) {
      (void)callsign_make(FULL, direct);
      TEST_ASSERT(strcmp(direct, session[index]) == 0);
    }
  }
  TEST_ASSERT(has_portable);
}

/* AC-T97: a Random shape with the flag still gives the Random words of the count. */
static void test_portable_flag_random_words(void) {
  char flagged[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];
  char plain[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];

  load_progress();
  prepare_free(RX, (uint8_t)(SLASH_COUNT | PORTABLE), 5U, false);
  training_set_vary_speed((uint8_t)(TRAINING_VARY_LENGTH_FLAG | 8U));
  training_start();
  collect_items(0x1357U, flagged);
  prepare_free(RX, SLASH_COUNT, 5U, false);
  training_set_vary_speed((uint8_t)(TRAINING_VARY_LENGTH_FLAG | 8U));
  training_start();
  collect_items(0x1357U, plain);
  TEST_ASSERT(memcmp(flagged, plain, sizeof(plain)) == 0);
}

/* A seed whose first portable callsign of Full has 14 characters. */
static uint16_t longest_seed(void) {
  char text[TRAINING_TEXT_SIZE];
  unsigned seed;

  for (seed = 1U; seed < 65536U; ++seed) {
    rng_seed((uint16_t)seed);
    if (callsign_portable_make(FULL, text) == TRAINING_ITEM_LEN_MAX) {
      return (uint16_t)seed;
    }
  }
  return 0U;
}

/* Starts a portable session of @p mode with a first item of 14 characters. */
static void start_longest(uint8_t mode, uint16_t seed) {
  load_progress();
  prepare_free(mode, (uint8_t)(FULL | PORTABLE), 5U, false);
  training_start();
  at((uint16_t)(now + TRAINING_START_MS));
  rng_seed(seed);
  TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, training_poll());
  TEST_ASSERT_EQUAL(TRAINING_ITEM_LEN_MAX, training_item_length());
}

/* AC-T97, F41: items of 14 characters; the checks of RX and TX and the skip work at every position. */
static void test_longest_items(void) {
  const uint16_t seed = longest_seed();
  char item[TRAINING_TEXT_SIZE];
  uint8_t wrong;
  uint8_t index;

  TEST_ASSERT(seed != 0U);
  for (wrong = 0U; wrong < TRAINING_ITEM_LEN_MAX; ++wrong) {
    /* RX checks the whole answer: only the last pick gives a result. */
    start_longest(RX, seed);
    memcpy(item, training_item_text(), sizeof(item));
    for (index = 0U; index < TRAINING_ITEM_LEN_MAX; ++index) {
      const training_check_t check = training_add_char((index == wrong) ? '*' : item[index]);
      TEST_ASSERT_EQUAL((index + 1U < TRAINING_ITEM_LEN_MAX) ? TRAINING_CHECK_PARTIAL : TRAINING_CHECK_WRONG, check);
    }
    TEST_ASSERT_EQUAL(TRAINING_ITEM_LEN_MAX, training_answer_length());
    /* TX checks each character at once, a word space included (D-T31). */
    start_longest(TX, seed);
    for (index = 0U; index < wrong; ++index) {
      TEST_ASSERT_EQUAL(TRAINING_CHECK_PARTIAL, training_add_char(item[index]));
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_add_char(TRAINING_CHAR_WORD_SPACE));
    /* The skip at this position: the rejected character goes, the answer keeps the right part (D-T54). */
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
    TEST_ASSERT_EQUAL(wrong, training_answer_length());
  }
  start_longest(TX, seed);
  for (index = 0U; index + 1U < TRAINING_ITEM_LEN_MAX; ++index) {
    TEST_ASSERT_EQUAL(TRAINING_CHECK_PARTIAL, training_add_char(item[index]));
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_skip());
  TEST_ASSERT(training_is_skipped());
  start_longest(RX, seed);
  for (index = 0U; index < TRAINING_ITEM_LEN_MAX; ++index) {
    (void)training_add_char(item[index]);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  TEST_ASSERT_EQUAL(1U, training_score());
}

/* F44: a Koch session after a portable session has no flag and Koch items. */
static void test_koch_after_portable(void) {
  char session[TRAINING_FREE_ITEMS][TRAINING_TEXT_SIZE];

  load_progress();
  prepare_free(TX, (uint8_t)(FULL | PORTABLE), 5U, false);
  training_start();
  collect_items(0x6161U, session);
  training_prepare(TX, 20U, 5U, false);
  training_start();
  TEST_ASSERT_EQUAL(TRAINING_EVENT_ITEM, poll_at((uint16_t)(now + TRAINING_START_MS)));
  TEST_ASSERT((training_item_text()[0] == 'K') || (training_item_text()[0] == 'M'));
  TEST_ASSERT_EQUAL(koch_alphabet_count(training_level()), training_alphabet_count());
}

int main(void) {
  TEST_RUN(test_is_possible);
  TEST_RUN(test_is_possible_keeps_rng);
  TEST_RUN(test_free_state);
  TEST_RUN(test_twenty_callsigns);
  TEST_RUN(test_word_length_ignored);
  TEST_RUN(test_callsign_shapes);
  TEST_RUN(test_learned_set_digit);
  TEST_RUN(test_checks_attempts_and_skip);
  TEST_RUN(test_free_outcome_keeps_progress);
  TEST_RUN(test_koch_after_free);
  TEST_RUN(test_portable_flag_state);
  TEST_RUN(test_portable_items);
  TEST_RUN(test_portable_flag_random_words);
  TEST_RUN(test_longest_items);
  TEST_RUN(test_koch_after_portable);
  return TEST_FINISH();
}
