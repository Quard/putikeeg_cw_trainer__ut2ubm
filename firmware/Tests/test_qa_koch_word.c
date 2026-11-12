/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the shared word builder koch_make_word() (references/internal/training_spec.md section 25: D-T130,
 * AC-T76 (1) to (3), F20 and the mutants M36 and M37). The oracle is the model of qa/qa_koch_model.h. It runs beside
 * the builder from the same seed. Equal next rng_next() values prove equal RNG states, because the xorshift is a
 * bijection.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "koch/koch.h"
#include "qa/qa_koch_model.h"
#include "test_assert.h"
#include "util/rng.h"

#define GUARD 'g'
#define SEEDS 600U
#define STAT_WORDS 50000UL /* 400 000 characters of length 8 */

static uint16_t seed_of(unsigned index) { return (uint16_t)(index * 109U); } /* index 0 tests seed 0 */

/* Runs the builder and the model from @p seed; returns false on the first difference. */
static bool word_matches_model(uint8_t count, uint8_t length, uint16_t seed) {
  char buffer[KOCH_WORD_LEN_MAX + 4U];
  char* const text = &buffer[1];
  char expected[KOCH_WORD_LEN_MAX + 2U];
  uint16_t code_next;
  bool is_equal;

  memset(buffer, GUARD, sizeof(buffer));
  rng_seed(seed);
  koch_make_word(count, length, text);
  code_next = rng_next();

  qkm_seed(seed);
  qkm_word(count, length, expected);
  is_equal = (memcmp(text, expected, (size_t)length + 1U) == 0) && (buffer[0] == GUARD) &&
             (text[length + 1U] == GUARD) && (code_next == qkm_next());
  if (!is_equal) {
    fprintf(stderr, "count %u length %u seed 0x%04X: got '%.*s', model '%s'\n", count, length, seed, (int)length, text,
            expected);
  }
  return is_equal;
}

/* AC-T76 (1), M36, M37: counts 1, 2, 18 and 40, lengths 0 to 8, 600 seeds each. */
static void test_listed_counts_match_model(void) {
  static const uint8_t counts[] = {1U, 2U, 18U, 40U};
  unsigned count_index;
  unsigned failures = 0U;

  for (count_index = 0U; count_index < (sizeof(counts) / sizeof(counts[0])); ++count_index) {
    uint8_t length;
    for (length = 0U; length <= KOCH_WORD_LEN_MAX; ++length) {
      unsigned seed_index;
      for (seed_index = 0U; seed_index < SEEDS; ++seed_index) {
        if (!word_matches_model(counts[count_index], length, seed_of(seed_index))) {
          ++failures;
          break;
        }
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, failures);
}

/* Every count 0 to 43 (the builder does not clamp, 25.2), length 1 to 8, 40 seeds each. */
static void test_every_count_matches_model(void) {
  unsigned failures = 0U;
  uint8_t count;

  for (count = 0U; count <= QKM_CHARS; ++count) {
    uint8_t length;
    for (length = 1U; length <= KOCH_WORD_LEN_MAX; ++length) {
      unsigned seed_index;
      for (seed_index = 0U; seed_index < 40U; ++seed_index) {
        if (!word_matches_model(count, length, (uint16_t)(seed_index * 1637U + count))) {
          ++failures;
          break;
        }
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, failures);
}

/* Two words in a row from one seed: no state stays in the builder between calls. */
static void test_consecutive_words(void) {
  char text[KOCH_WORD_LEN_MAX + 1U];
  char expected[KOCH_WORD_LEN_MAX + 1U];
  unsigned word;
  unsigned failures = 0U;

  rng_seed(0x1357U);
  qkm_seed(0x1357U);
  for (word = 0U; word < 2000U; ++word) {
    const uint8_t count = (uint8_t)((word % 2U == 0U) ? 40U : (2U + word % 39U));
    const uint8_t length = (uint8_t)(word % (KOCH_WORD_LEN_MAX + 1U));
    koch_make_word(count, length, text);
    qkm_word(count, length, expected);
    if (strcmp(text, expected) != 0) {
      ++failures;
    }
  }
  TEST_ASSERT_EQUAL(0U, failures);
  TEST_ASSERT_EQUAL(qkm_next(), rng_next());
}

/* F20, AC-T76 (1): length 0 writes only the NUL and does not step, for every count. */
static void test_length_zero(void) {
  char buffer[4];
  uint8_t count;

  for (count = 0U; count <= QKM_CHARS; ++count) {
    memset(buffer, GUARD, sizeof(buffer));
    rng_seed(0x4242U);
    qkm_seed(0x4242U);
    koch_make_word(count, 0U, &buffer[1]);
    TEST_ASSERT_EQUAL(GUARD, buffer[0]);
    TEST_ASSERT_EQUAL(0U, (uint8_t)buffer[1]);
    TEST_ASSERT_EQUAL(GUARD, buffer[2]);
    TEST_ASSERT_EQUAL(qkm_next(), rng_next());
  }
}

/* F20: count 0 gives K at every position and does not step. */
static void test_count_zero(void) {
  char buffer[KOCH_WORD_LEN_MAX + 3U];
  unsigned seed_index;

  for (seed_index = 0U; seed_index < 50U; ++seed_index) {
    const uint16_t seed = seed_of(seed_index);
    memset(buffer, GUARD, sizeof(buffer));
    rng_seed(seed);
    qkm_seed(seed);
    koch_make_word(0U, KOCH_WORD_LEN_MAX, &buffer[1]);
    TEST_ASSERT(memcmp(&buffer[1], "KKKKKKKK", KOCH_WORD_LEN_MAX + 1U) == 0);
    TEST_ASSERT_EQUAL(GUARD, buffer[KOCH_WORD_LEN_MAX + 2U]);
    TEST_ASSERT_EQUAL(qkm_next(), rng_next());
  }
}

/*
 * F20: count 1 gives K at every position. A fair pick of 1 steps once per character, and once more for each high
 * byte 0xFF (the limit 1 * 255 rejects it, D-T94). Over all start states of one period both cases occur.
 */
static void test_count_one(void) {
  char text[KOCH_WORD_LEN_MAX + 1U];
  char expected[KOCH_WORD_LEN_MAX + 1U];
  unsigned long seed;
  unsigned long words = 0UL;
  unsigned long extra_step_words = 0UL;
  unsigned failures = 0U;

  for (seed = 1UL; seed <= 0xFFFFUL; seed += 7UL) {
    rng_seed((uint16_t)seed);
    qkm_seed((uint16_t)seed);
    koch_make_word(1U, KOCH_WORD_LEN_MAX, text);
    qkm_word(1U, KOCH_WORD_LEN_MAX, expected);
    if (qkm_steps > KOCH_WORD_LEN_MAX) {
      ++extra_step_words;
    }
    if ((strcmp(text, "KKKKKKKK") != 0) || (strcmp(expected, "KKKKKKKK") != 0) || (qkm_next() != rng_next())) {
      ++failures;
    }
    ++words;
  }
  TEST_ASSERT_EQUAL(0U, failures);
  /* The retry path ran: some words needed more than one step for a character. */
  TEST_ASSERT(extra_step_words > 0UL);
  printf("count 1: %lu of %lu words read a high byte 0xFF\n", extra_step_words, words);
}

/* Mean share of the indexes that rng_below(@p n) gives @p heavy bytes, over the mean share of the others. */
static double group_ratio(const unsigned long* counts, unsigned n, unsigned heavy) {
  double heavy_sum = 0.0;
  double light_sum = 0.0;
  unsigned heavy_total = 0U;
  unsigned light_total = 0U;
  unsigned index;

  for (index = 0U; index < n; ++index) {
    if (qkm_below_bytes(index, n) == heavy) {
      heavy_sum += (double)counts[index];
      ++heavy_total;
    } else {
      light_sum += (double)counts[index];
      ++light_total;
    }
  }
  return (heavy_sum / heavy_total) / (light_sum / light_total);
}

static unsigned heavy_index_count(unsigned n, unsigned heavy) {
  unsigned index;
  unsigned total = 0U;
  for (index = 0U; index < n; ++index) {
    total += (qkm_below_bytes(index, n) == heavy) ? 1U : 0U;
  }
  return total;
}

/*
 * AC-T76 (2), M36: count 40 over 400 000 characters. Each character at 0.95 to 1.05 times 1/40, and the group ratio
 * 0.97 to 1.03. The same ratio of an rng_below() model must be above 1.10, so the check fails on M36.
 */
static void test_count_40_is_even(void) {
  static unsigned long counts[QKM_WORD_ALPHABET];
  static unsigned long below_counts[QKM_WORD_ALPHABET];
  char text[KOCH_WORD_LEN_MAX + 1U];
  unsigned long word;
  unsigned long total = 0UL;
  unsigned index;
  double ratio;
  double below_ratio;

  /* The rng_below(40) groups of AC-T76 (2): 16 indexes get 7 of 256 bytes, 24 get 6. */
  TEST_ASSERT_EQUAL(16U, heavy_index_count(40U, 7U));
  TEST_ASSERT_EQUAL(24U, heavy_index_count(40U, 6U));

  rng_seed(0x0BADU);
  for (word = 0UL; word < STAT_WORDS; ++word) {
    uint8_t position;
    koch_make_word(40U, KOCH_WORD_LEN_MAX, text);
    for (position = 0U; position < KOCH_WORD_LEN_MAX; ++position) {
      const char* found = memchr(qkm_order, text[position], QKM_WORD_ALPHABET);
      if (!TEST_ASSERT(found != NULL)) {
        return;
      }
      ++counts[found - qkm_order];
      ++total;
    }
  }
  TEST_ASSERT(total >= 400000UL);
  for (index = 0U; index < QKM_WORD_ALPHABET; ++index) {
    const double share = (double)counts[index] * QKM_WORD_ALPHABET / (double)total;
    TEST_ASSERT((share >= 0.95) && (share <= 1.05));
  }
  ratio = group_ratio(counts, 40U, 7U);
  TEST_ASSERT((ratio >= 0.97) && (ratio <= 1.03));

  qkm_seed(0x0BADU);
  for (word = 0UL; word < total; ++word) {
    ++below_counts[qkm_below(40U)];
  }
  below_ratio = group_ratio(below_counts, 40U, 7U);
  TEST_ASSERT(below_ratio > 1.10);
  printf("count 40: %lu characters, group ratio %.4f, rng_below() model %.4f\n", total, ratio, below_ratio);
}

/* Reads firmware/<path> into @p text. */
static bool read_source(const char* path, char* text, size_t size) {
  char full[512];
  const char* slash = strrchr(__FILE__, '/');
  FILE* file;
  size_t length;

  if (!TEST_ASSERT(slash != NULL)) {
    return false;
  }
  (void)snprintf(full, sizeof(full), "%.*s/../%s", (int)(slash - __FILE__), __FILE__, path);
  file = fopen(full, "r");
  if (!TEST_ASSERT(file != NULL)) {
    return false;
  }
  length = fread(text, 1U, size - 1U, file);
  text[length] = '\0';
  (void)fclose(file);
  return TEST_ASSERT(length < (size - 1U));
}

static unsigned occurrences(const char* text, const char* pattern) {
  unsigned total = 0U;
  for (text = strstr(text, pattern); text != NULL; text = strstr(text + 1, pattern)) {
    ++total;
  }
  return total;
}

/*
 * AC-T76 (3), AC-T78: the one per-character pick koch_char(rng_fair_below(...)) is in koch.c. The item generators of
 * 25.3 call no rng_below(), and callsign.c calls no rng_next().
 */
static void test_sources(void) {
  static const char* const files[] = {"src/koch/koch.c", "src/koch/koch_item.c", "src/callsign/callsign.c",
                                      "src/modes/training.c"};
  static char text[65536];
  unsigned file_index;
  unsigned picks = 0U;

  for (file_index = 0U; file_index < (sizeof(files) / sizeof(files[0])); ++file_index) {
    if (read_source(files[file_index], text, sizeof(text))) {
      const unsigned file_picks = occurrences(text, "koch_char(rng_");
      TEST_ASSERT_EQUAL((file_index == 0U) ? 1U : 0U, file_picks);
      picks += file_picks;
      TEST_ASSERT_EQUAL(0U, occurrences(text, "rng_below("));
      if (file_index == 2U) {
        TEST_ASSERT_EQUAL(0U, occurrences(text, "rng_next("));
        TEST_ASSERT_EQUAL(4U, occurrences(text, "rng_fair_below("));
      }
    }
  }
  TEST_ASSERT_EQUAL(1U, picks);
}

int main(void) {
  TEST_RUN(test_listed_counts_match_model);
  TEST_RUN(test_every_count_matches_model);
  TEST_RUN(test_consecutive_words);
  TEST_RUN(test_length_zero);
  TEST_RUN(test_count_zero);
  TEST_RUN(test_count_one);
  TEST_RUN(test_count_40_is_even);
  TEST_RUN(test_sources);
  return TEST_FINISH();
}
