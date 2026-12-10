/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the Koch items (references/internal/training_spec.md sections 6, 7 and 25: D-T131, AC-T77 (1), (3) and
 * (4), F21, F22 and the mutants M34, M35, M38 and M39). The oracle is the model of qa/qa_koch_model.h. It runs
 * beside koch_make_item() from the same seed and predicts the text, the length and the RNG state after the call.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "cw/morse.h"
#include "koch/koch.h"
#include "qa/qa_koch_model.h"
#include "test_assert.h"
#include "util/rng.h"

#define GUARD 'g'
#define SEEDS 600U
#define L61_ITEMS 240000UL

/* The literal values of the model are the values of koch.h and the Koch order of koch_char(). */
static void test_model_constants(void) {
  unsigned index;
  TEST_ASSERT_EQUAL(QKM_CHARS, KOCH_CHAR_COUNT);
  TEST_ASSERT_EQUAL(QKM_FINAL_LEVEL, KOCH_FINAL_LEVEL);
  TEST_ASSERT_EQUAL(QKM_WORD_ALPHABET, KOCH_WORD_ALPHABET_MAX);
  TEST_ASSERT_EQUAL(QKM_LEN_MIN, KOCH_WORD_LEN_MIN);
  TEST_ASSERT_EQUAL(QKM_LEN_MAX, KOCH_WORD_LEN_MAX);
  for (index = 0U; index <= QKM_CHARS; ++index) {
    TEST_ASSERT_EQUAL((uint8_t)qkm_char(index), (uint8_t)koch_char((uint8_t)index));
  }
}

/* Runs koch_make_item() and the model from @p seed; returns false on the first difference. */
static bool item_matches_model(uint16_t level, uint8_t max_word_len, uint16_t seed) {
  char buffer[KOCH_WORD_LEN_MAX + 4U];
  char* const text = &buffer[1];
  char expected[KOCH_WORD_LEN_MAX + 2U];
  uint8_t length;
  unsigned expected_length;
  uint16_t code_next;
  bool is_equal;

  memset(buffer, GUARD, sizeof(buffer));
  rng_seed(seed);
  length = koch_make_item(level, max_word_len, text);
  code_next = rng_next();

  qkm_seed(seed);
  expected_length = qkm_item(level, max_word_len, expected);
  is_equal = (length == expected_length) && (memcmp(text, expected, expected_length + 1U) == 0) &&
             (buffer[0] == GUARD) && (text[expected_length + 1U] == GUARD) && (code_next == qkm_next());
  if (!is_equal) {
    fprintf(stderr, "level %u max %u seed 0x%04X: got %u '%s', model %u '%s'\n", level, max_word_len, seed, length,
            text, expected_length, expected);
  }
  return is_equal;
}

/* Checks @p seeds seeds at @p level with every max_word_len of @p max_lens; returns the failed pairs. */
static unsigned check_level(uint16_t level, const uint8_t* max_lens, unsigned max_len_count, unsigned seeds) {
  unsigned failures = 0U;
  unsigned max_index;
  for (max_index = 0U; max_index < max_len_count; ++max_index) {
    unsigned seed_index;
    for (seed_index = 0U; seed_index < seeds; ++seed_index) {
      if (!item_matches_model(level, max_lens[max_index], (uint16_t)(seed_index * 109U + level))) {
        ++failures;
        break;
      }
    }
  }
  return failures;
}

/*
 * AC-T77 (1), M34, M35, M38, M39: CHAR levels 0, 1, 30, 61 and WORD levels 2, 17, 62, KOCH_FINAL_LEVEL, 65535, with
 * max_word_len 2 to 8, 600 seeds each. M35 changes no share, only the items of a seed: this model check kills it.
 */
static void test_listed_levels_match_model(void) {
  static const uint16_t levels[] = {0U, 1U, 30U, 61U, 2U, 17U, 62U, KOCH_FINAL_LEVEL, 65535U};
  static const uint8_t max_lens[] = {2U, 3U, 4U, 5U, 6U, 7U, 8U};
  unsigned level_index;
  unsigned failures = 0U;

  for (level_index = 0U; level_index < (sizeof(levels) / sizeof(levels[0])); ++level_index) {
    failures += check_level(levels[level_index], max_lens, sizeof(max_lens), SEEDS);
  }
  TEST_ASSERT_EQUAL(0U, failures);
}

/* Every level 0 to 200 and the top levels, with max_word_len values out of range too (section 6 clamps them). */
static void test_every_level_matches_model(void) {
  static const uint8_t max_lens[] = {0U, 1U, 2U, 5U, 8U, 9U, 255U};
  unsigned failures = 0U;
  unsigned level;

  for (level = 0U; level <= 200U; ++level) {
    failures += check_level((uint16_t)level, max_lens, sizeof(max_lens), 30U);
  }
  for (level = 65500U; level <= 65535U; ++level) {
    failures += check_level((uint16_t)level, max_lens, sizeof(max_lens), 10U);
  }
  TEST_ASSERT_EQUAL(0U, failures);
}

/*
 * F21: level 0 (m = 2). The new character is M and the older pick is a fair pick of 1, which always gives K. Over
 * one RNG period both characters come with exactly the model steps. A fair pick of 1 or 2 rejects the high byte
 * 0xFF (limit 255 or 254), so some items read more than the shortest step count (1 for M, 2 for K).
 */
static void test_level_zero(void) {
  char text[KOCH_WORD_LEN_MAX + 1U];
  char expected[KOCH_WORD_LEN_MAX + 1U];
  unsigned long seed;
  unsigned long k_items = 0UL;
  unsigned long m_items = 0UL;
  unsigned long retry_items = 0UL;
  unsigned failures = 0U;

  for (seed = 1UL; seed <= 0xFFFFUL; ++seed) {
    rng_seed((uint16_t)seed);
    qkm_seed((uint16_t)seed);
    TEST_ASSERT_EQUAL(1U, koch_make_item(0U, 5U, text));
    (void)qkm_item(0U, 5U, expected);
    retry_items += (qkm_steps > ((text[0] == 'K') ? 2UL : 1UL)) ? 1UL : 0UL;
    if ((strcmp(text, expected) != 0) || (qkm_next() != rng_next())) {
      ++failures;
    }
    k_items += (text[0] == 'K') ? 1UL : 0UL;
    m_items += (text[0] == 'M') ? 1UL : 0UL;
  }
  TEST_ASSERT_EQUAL(0U, failures);
  TEST_ASSERT_EQUAL(0xFFFFUL, k_items + m_items);
  TEST_ASSERT(retry_items > 0UL);
  printf("level 0: K %lu, M %lu, %lu items with a rejected high byte\n", k_items, m_items, retry_items);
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

/*
 * AC-T77 (3), M34, M38: level 61 (m = 43) over 240 000 items. The new character AR at 49 to 51 %. The group ratio of
 * the 42 older characters 0.95 to 1.05. The same ratio of an rng_below() model of the older pick must be above 1.10.
 */
static void test_level_61_mix(void) {
  static unsigned long counts[QKM_CHARS];
  static unsigned long below_counts[QKM_CHARS];
  char text[KOCH_WORD_LEN_MAX + 1U];
  unsigned long item;
  unsigned heavy = 0U;
  unsigned index;
  double new_share;
  double ratio;
  double below_ratio;

  /* The rng_below(42) groups of AC-T77 (3): 4 indexes get 7 of 256 bytes, 38 get 6. */
  for (index = 0U; index < 42U; ++index) {
    heavy += (qkm_below_bytes(index, 42U) == 7U) ? 1U : 0U;
    TEST_ASSERT(qkm_below_bytes(index, 42U) >= 6U);
  }
  TEST_ASSERT_EQUAL(4U, heavy);
  TEST_ASSERT_EQUAL(MORSE_CHAR_AR, koch_char(42U));

  rng_seed(0x6161U);
  for (item = 0UL; item < L61_ITEMS; ++item) {
    const char* found;
    TEST_ASSERT_EQUAL(1U, koch_make_item(61U, 8U, text));
    found = memchr(qkm_order, text[0], QKM_CHARS);
    if (!TEST_ASSERT(found != NULL)) {
      return;
    }
    ++counts[found - qkm_order];
  }
  new_share = (double)counts[42] / (double)L61_ITEMS;
  TEST_ASSERT((new_share >= 0.49) && (new_share <= 0.51));
  for (index = 0U; index < 42U; ++index) {
    TEST_ASSERT(counts[index] > 0UL);
  }
  ratio = group_ratio(counts, 42U, 7U);
  TEST_ASSERT((ratio >= 0.95) && (ratio <= 1.05));

  qkm_seed(0x6161U);
  for (item = 0UL; item < L61_ITEMS; ++item) {
    if (qkm_fair(2U) != 0U) {
      ++below_counts[qkm_below(42U)];
    }
  }
  below_ratio = group_ratio(below_counts, 42U, 7U);
  TEST_ASSERT(below_ratio > 1.10);
  printf("level 61: AR %.4f, older group ratio %.4f, rng_below() model %.4f\n", new_share, ratio, below_ratio);
}

/*
 * AC-T77 (4), F22, M39: word items of the levels 62 to 200 and 65535 hold no prosign, only the first
 * min(m, 40) characters, and have the length of section 6.
 */
static void test_word_items_hold_no_prosign(void) {
  static const uint16_t extra_levels[] = {KOCH_FINAL_LEVEL, 65534U, 65535U};
  char text[KOCH_WORD_LEN_MAX + 1U];
  unsigned failures = 0U;
  unsigned level;
  unsigned long characters = 0UL;

  rng_seed(0x7777U);
  for (level = 2U; level <= 203U; ++level) {
    const uint16_t item_level = (level <= 200U) ? (uint16_t)level : extra_levels[level - 201U];
    uint8_t max_len;
    if (!qkm_is_word(item_level)) {
      continue;
    }
    for (max_len = KOCH_WORD_LEN_MIN; max_len <= KOCH_WORD_LEN_MAX; ++max_len) {
      unsigned item;
      for (item = 0U; item < 200U; ++item) {
        const uint8_t length = koch_make_item(item_level, max_len, text);
        uint8_t position;
        if ((length != qkm_word_length(item_level, max_len)) || (length != koch_word_length(item_level, max_len)) ||
            (text[length] != '\0')) {
          ++failures;
        }
        for (position = 0U; position < length; ++position) {
          const char* found = memchr(qkm_order, text[position], QKM_CHARS);
          if ((found == NULL) || ((unsigned)(found - qkm_order) >= qkm_alphabet(item_level)) ||
              (text[position] == MORSE_CHAR_BT) || (text[position] == MORSE_CHAR_SK) ||
              (text[position] == MORSE_CHAR_AR)) {
            ++failures;
          }
          ++characters;
        }
      }
    }
  }
  TEST_ASSERT_EQUAL(0U, failures);
  printf("word items: %lu characters checked\n", characters);
}

int main(void) {
  TEST_RUN(test_model_constants);
  TEST_RUN(test_listed_levels_match_model);
  TEST_RUN(test_every_level_matches_model);
  TEST_RUN(test_level_zero);
  TEST_RUN(test_level_61_mix);
  TEST_RUN(test_word_items_hold_no_prosign);
  return TEST_FINISH();
}
