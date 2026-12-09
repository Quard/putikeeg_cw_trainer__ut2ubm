/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the portable callsign generator (references/internal/training_spec.md sections 28.3, 28.4 and 28.12:
 * AC-T94, AC-T95, AC-T96, F38, F40, D-T179, D-T185, D-T186; mutants M60 to M64, M71, M72, M74, M75). The oracle is
 * qa/qa_portable_model.h: its own RNG, Koch order, prefix table and the general suffix rule of D-T165. The generator
 * runs with the real callsign.c, koch.c and rng.c.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "callsign/callsign.h"
#include "callsign/callsign_portable.h"
#include "koch/koch.h"
#include "qa/qa_portable_model.h"
#include "test_assert.h"
#include "util/rng.h"

#define FULL 40U
#define SLASH_COUNT 24U /* '/' is Koch character 23 (section 2.1) */
#define Q_COUNT 25U     /* 'Q' is Koch character 24 */
#define TEXT_SIZE (QPM_LENGTH_MAX + 1U)
#define SHARE_CALLS 80000U
#define SIGMAS 4.0 /* AC-T95: binomial 4-sigma bounds */

static unsigned mismatches;
static uint32_t mix_state;

/*
 * The modes mix the tick of each input into the RNG between items. The share tests do the same in both RNGs, so the
 * 16-bit RNG period does not repeat the same draws (the samples of a binomial bound must be independent).
 */
static void mix_both(void) {
  mix_state = (mix_state * 1664525U) + 1013904223U;
  rng_mix((uint16_t)(mix_state >> 16));
  qvm_mix((uint16_t)(mix_state >> 16));
}

/* The generator into an exact-size heap buffer, so ASan reports any write past byte 15. */
static uint8_t make(unsigned count, char* out) {
  char* text = malloc(TEXT_SIZE);
  uint8_t length;
  memset(text, 0x55, TEXT_SIZE);
  length = callsign_portable_make((uint8_t)count, text);
  memcpy(out, text, TEXT_SIZE);
  free(text);
  return length;
}

static bool is_in_bounds(double count, double total, double share) {
  const double offset = count - (total * share);
  return (offset * offset) <= (SIGMAS * SIGMAS * total * share * (1.0 - share));
}

/* The typed facts that the model uses agree with the production constants and Koch order. */
static void test_model_facts(void) {
  unsigned index;
  TEST_ASSERT_EQUAL(14U, CALLSIGN_PORTABLE_LENGTH_MAX);
  TEST_ASSERT_EQUAL(3U, CALLSIGN_PORTABLE_SUFFIX_MAX);
  for (index = 0U; index < FULL; ++index) {
    TEST_ASSERT_EQUAL((unsigned)qvm_koch_order[index], (unsigned)koch_char((uint8_t)index));
  }
  TEST_ASSERT_EQUAL(SLASH_COUNT - 1U, koch_index_of('/'));
  TEST_ASSERT_EQUAL(Q_COUNT - 1U, koch_index_of('Q'));
  for (index = 0U; index < 256U; ++index) {
    TEST_ASSERT_EQUAL(index >= SLASH_COUNT, qpm_is_possible(index));
  }
}

/*
 * D-T185 with the general rule: for every count 0 to 255 where a portable callsign is possible, the allowed suffixes
 * are the first four rows, and QRP only when Q is in the set. Below the precondition the general rule gives other
 * lists, so the check is not empty.
 */
static void test_suffix_facts(void) {
  unsigned count;
  unsigned outside = 0U;
  for (count = 0U; count < 256U; ++count) {
    unsigned list[QPM_SUFFIX_COUNT];
    const unsigned total = qpm_suffix_list(count, list);
    const bool has_q = qvm_in_set('Q', count);
    if (qpm_is_possible(count)) {
      unsigned index;
      if (!TEST_ASSERT_EQUAL(has_q ? 5U : 4U, total)) {
        fprintf(stderr, "count %u\n", count);
      }
      for (index = 0U; index < total; ++index) {
        TEST_ASSERT_EQUAL(index, list[index]);
      }
      TEST_ASSERT(qvm_in_set('P', count) && qvm_in_set('M', count) && qvm_in_set('A', count) && qvm_in_set('R', count));
    } else if (total != 4U) {
      ++outside;
    }
  }
  TEST_ASSERT(outside > 0U);
}

/* D-T170, 28.3: false for 0 to 23, true from 24; no RNG step. */
static void test_is_possible(void) {
  unsigned count;
  for (count = 0U; count < 256U; ++count) {
    rng_seed(0x4321U);
    if (!TEST_ASSERT_EQUAL(qpm_is_possible(count), callsign_portable_is_possible((uint8_t)count))) {
      fprintf(stderr, "count %u\n", count);
    }
    qvm_seed(0x4321U);
    TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  }
}

/* One chained run of @p calls calls from @p seed: every item and the RNG state after it equal the model. */
static void compare_chain(unsigned count, uint16_t seed, unsigned calls) {
  unsigned call;
  rng_seed(seed);
  qvm_seed(seed);
  for (call = 0U; call < calls; ++call) {
    char text[TEXT_SIZE];
    qpm_item_t expected;
    const uint8_t length = make(count, text);
    (void)qpm_portable(count, &expected);
    if ((length != expected.length) || (strcmp(text, expected.text) != 0)) {
      if (mismatches < 8U) {
        fprintf(stderr, "count %u seed 0x%04X call %u: got '%s' (%u), model '%s' (%u)\n", count, (unsigned)seed, call,
                text, (unsigned)length, expected.text, expected.length);
      }
      ++mismatches;
      return;
    }
    /* One extra step in both: equal values mean equal states. */
    if (rng_next() != qvm_next()) {
      ++mismatches;
      return;
    }
  }
}

/* AC-T94, M60, M61, M64, M71, M72, M74: 1000 seeds for 24, 25, 33 and 40, 5 calls each; 40 seeds for 26 to 255. */
static void test_model_order(void) {
  static const unsigned counts[] = {24U, 25U, 33U, 40U};
  unsigned index;
  unsigned seed;
  unsigned count;
  mismatches = 0U;
  for (index = 0U; index < sizeof(counts) / sizeof(counts[0]); ++index) {
    for (seed = 0U; seed < 1000U; ++seed) {
      compare_chain(counts[index], (uint16_t)(seed * 65U + counts[index]), 5U);
    }
  }
  for (count = SLASH_COUNT; count < 256U; ++count) {
    for (seed = 0U; seed < 40U; ++seed) {
      compare_chain(count, (uint16_t)(seed * 1637U + count), 3U);
    }
  }
  TEST_ASSERT_EQUAL(0U, mismatches);
}

/* AC-T96: [P/]H[/S] with an allowed prefix, a home callsign and an allowed suffix; every character in the set. */
static bool is_well_formed(const char* text, unsigned count, const qpm_item_t* item) {
  char home[QVM_TEXT_SIZE];
  const char* rest = text;
  size_t index;
  for (index = 0U; text[index] != '\0'; ++index) {
    if (!qvm_in_set(text[index], count)) {
      return false;
    }
  }
  if (item->prefix_entry != QPM_NONE) {
    const char* prefix = qvm_prefixes[item->prefix_entry];
    if ((strncmp(rest, prefix, strlen(prefix)) != 0) || (rest[strlen(prefix)] != '/') ||
        (item->prefix_entry == item->home_entry)) {
      return false;
    }
    rest += strlen(prefix) + 1U;
  }
  memset(home, 0, sizeof(home));
  for (index = 0U; (rest[index] != '\0') && (rest[index] != '/'); ++index) {
    home[index] = rest[index];
  }
  if ((index < 3U) || (index > 6U) ||
      (strncmp(home, qvm_prefixes[item->home_entry], strlen(qvm_prefixes[item->home_entry])) != 0)) {
    return false;
  }
  rest += index;
  if (item->suffix != QPM_NONE) {
    return (rest[0] == '/') && (strcmp(&rest[1], qpm_suffixes[item->suffix]) == 0);
  }
  return rest[0] == '\0';
}

/*
 * AC-T95, AC-T96 with Full: the portable share, the form shares 1:2:1, the five suffixes, the portable prefix never
 * the home entry and equal over the other 99 (M60, M62 to M64, M71, M72).
 */
static void test_full_shares(void) {
  static unsigned prefix_by_position[QVM_PREFIX_COUNT];
  unsigned forms[4] = {0U, 0U, 0U, 0U};
  unsigned suffixes[QPM_SUFFIX_COUNT] = {0U, 0U, 0U, 0U, 0U};
  unsigned portable = 0U;
  unsigned with_prefix = 0U;
  unsigned with_suffix = 0U;
  unsigned bad = 0U;
  unsigned longest = 0U;
  unsigned call;
  double group3 = 0.0;
  double group2 = 0.0;
  unsigned group3_count = 0U;
  unsigned group2_count = 0U;
  unsigned position;

  memset(prefix_by_position, 0, sizeof(prefix_by_position));
  rng_seed(0x2468U);
  qvm_seed(0x2468U);
  for (call = 0U; call < SHARE_CALLS; ++call) {
    char text[TEXT_SIZE];
    qpm_item_t item;
    uint8_t length;
    mix_both();
    length = make(FULL, text);
    (void)qpm_portable(FULL, &item);
    if ((strcmp(text, item.text) != 0) || !is_well_formed(text, FULL, &item) || (length < 3U) || (length > 14U)) {
      ++bad;
      continue;
    }
    longest = (length > longest) ? length : longest;
    if (item.form == QPM_NONE) {
      continue;
    }
    ++portable;
    ++forms[item.form];
    if (item.prefix_entry != QPM_NONE) {
      /* The position of the pick in the list of the other 99 entries. */
      ++with_prefix;
      ++prefix_by_position[(item.prefix_entry < item.home_entry) ? item.prefix_entry : item.prefix_entry - 1U];
    }
    if (item.suffix != QPM_NONE) {
      ++with_suffix;
      ++suffixes[item.suffix];
    }
  }
  TEST_ASSERT_EQUAL(0U, bad);
  TEST_ASSERT_EQUAL(14U, longest);
  printf("Full: %u portable of %u, forms %u %u %u %u, suffixes %u %u %u %u %u\n", portable, SHARE_CALLS, forms[0],
         forms[1], forms[2], forms[3], suffixes[0], suffixes[1], suffixes[2], suffixes[3], suffixes[4]);
  TEST_ASSERT(is_in_bounds(portable, SHARE_CALLS, 0.25));
  TEST_ASSERT(is_in_bounds(forms[0], portable, 0.25));
  TEST_ASSERT(is_in_bounds(forms[1] + forms[2], portable, 0.5));
  TEST_ASSERT(is_in_bounds(forms[3], portable, 0.25));
  for (position = 0U; position < QPM_SUFFIX_COUNT; ++position) {
    TEST_ASSERT(is_in_bounds(suffixes[position], with_suffix, 0.2));
  }
  /* D-T104 (1) groups: rng_below(99) gives 3 byte values to some positions and 2 to the rest. */
  for (position = 0U; position < QVM_PREFIX_COUNT - 1U; ++position) {
    TEST_ASSERT(prefix_by_position[position] > 0U);
    if (qvm_below_bytes(position, QVM_PREFIX_COUNT - 1U) == 3U) {
      group3 += prefix_by_position[position];
      ++group3_count;
    } else {
      group2 += prefix_by_position[position];
      ++group2_count;
    }
  }
  TEST_ASSERT(prefix_by_position[QVM_PREFIX_COUNT - 1U] == 0U);
  TEST_ASSERT((group3_count > 0U) && (group2_count > 0U));
  {
    const double ratio = (group3 / group3_count) / (group2 / group2_count);
    printf("prefix group ratio (rng_below 3-byte / 2-byte positions): %.3f, %u prefixes\n", ratio, with_prefix);
    TEST_ASSERT((ratio > 0.9) && (ratio < 1.1));
  }
}

/* F38, AC-T95 count 24: QRP never, Q never, the four other suffixes at 1/4 each (M62, M74). */
static void test_count_24(void) {
  unsigned suffixes[QPM_SUFFIX_COUNT] = {0U, 0U, 0U, 0U, 0U};
  unsigned with_suffix = 0U;
  unsigned has_q = 0U;
  unsigned call;
  unsigned index;
  rng_seed(0x1357U);
  qvm_seed(0x1357U);
  for (call = 0U; call < SHARE_CALLS; ++call) {
    char text[TEXT_SIZE];
    qpm_item_t item;
    mix_both();
    (void)make(SLASH_COUNT, text);
    (void)qpm_portable(SLASH_COUNT, &item);
    has_q += (strchr(text, 'Q') != NULL) ? 1U : 0U;
    if (!is_well_formed(text, SLASH_COUNT, &item) || (strcmp(text, item.text) != 0)) {
      ++mismatches;
    }
    if (item.suffix != QPM_NONE) {
      ++with_suffix;
      ++suffixes[item.suffix];
    }
  }
  TEST_ASSERT_EQUAL(0U, has_q);
  TEST_ASSERT_EQUAL(0U, suffixes[4]);
  for (index = 0U; index < 4U; ++index) {
    TEST_ASSERT(is_in_bounds(suffixes[index], with_suffix, 0.25));
  }
  /* Count 25: QRP comes, at 1/5. */
  memset(suffixes, 0, sizeof(suffixes));
  with_suffix = 0U;
  rng_seed(0x9753U);
  qvm_seed(0x9753U);
  for (call = 0U; call < SHARE_CALLS; ++call) {
    char text[TEXT_SIZE];
    qpm_item_t item;
    mix_both();
    (void)make(Q_COUNT, text);
    (void)qpm_portable(Q_COUNT, &item);
    if (item.suffix != QPM_NONE) {
      ++with_suffix;
      ++suffixes[item.suffix];
    }
  }
  TEST_ASSERT(is_in_bounds(suffixes[4], with_suffix, 0.2));
}

/*
 * D-T179, M71, M72: after callsign_make(), callsign_make_other_prefix() picks the k-th allowed entry with the home
 * entry left out, k = rng_fair_below(allowed - 1), for every count 24 to 40 and many seeds.
 */
static void test_other_prefix(void) {
  unsigned count;
  unsigned seed;
  unsigned bad = 0U;
  for (count = SLASH_COUNT; count <= FULL; ++count) {
    for (seed = 1U; seed <= 300U; ++seed) {
      char home[TEXT_SIZE];
      char model_home[QVM_TEXT_SIZE];
      char* prefix = malloc(CALLSIGN_PREFIX_SIZE + 1U);
      unsigned entry;
      unsigned list[QVM_PREFIX_COUNT];
      unsigned total;
      uint8_t length;
      rng_seed((uint16_t)(seed * 211U + count));
      qvm_seed((uint16_t)(seed * 211U + count));
      (void)callsign_make((uint8_t)count, home);
      (void)qpm_home(count, model_home, &entry);
      length = callsign_make_other_prefix((uint8_t)count, prefix);
      total = qpm_prefix_list(count, entry, list);
      {
        const char* expected = qvm_prefixes[list[qvm_fair(total)]];
        if ((strcmp(home, model_home) != 0) || (strcmp(prefix, expected) != 0) || (length != strlen(expected)) ||
            (rng_next() != qvm_next())) {
          ++bad;
        }
      }
      free(prefix);
    }
  }
  TEST_ASSERT_EQUAL(0U, bad);
}

/*
 * D-T186, M75: callsign_is_possible() after a callsign_make() of any other count still gives the answer of D-T77, and
 * callsign_make() and callsign_make_other_prefix() after a call of another count equal the model.
 */
static void test_home_entry_with_other_counts(void) {
  unsigned first;
  unsigned bad = 0U;
  unsigned least_prefixes = 255U;
  for (first = 0U; first <= 41U; ++first) {
    unsigned second;
    for (second = 0U; second < 256U; ++second) {
      char text[TEXT_SIZE];
      rng_seed((uint16_t)(first * 977U + 13U));
      if (qpm_home_possible(first)) {
        (void)callsign_make((uint8_t)first, text);
      }
      if (callsign_is_possible((uint8_t)second) != qpm_home_possible(second)) {
        ++bad;
        fprintf(stderr, "after count %u: callsign_is_possible(%u) is wrong\n", first, second);
      }
      if (qpm_is_possible(second) && (second <= 41U)) {
        char model_text[QVM_TEXT_SIZE];
        char prefix[CALLSIGN_PREFIX_SIZE + 1U];
        unsigned entry;
        unsigned list[QVM_PREFIX_COUNT];
        unsigned total;
        const uint16_t seed = (uint16_t)(second * 31U + first);
        rng_seed(seed);
        qvm_seed(seed);
        (void)callsign_make((uint8_t)second, text);
        (void)qpm_home(second, model_text, &entry);
        (void)callsign_make_other_prefix((uint8_t)second, prefix);
        total = qpm_prefix_list(second, entry, list);
        if ((strcmp(text, model_text) != 0) || (strcmp(prefix, qvm_prefixes[list[qvm_fair(total)]]) != 0)) {
          ++bad;
        }
      }
    }
  }
  for (first = 0U; first < 256U; ++first) {
    unsigned list[QVM_PREFIX_COUNT];
    if (qpm_home_possible(first)) {
      const unsigned total = qpm_prefix_list(first, QPM_NONE, list);
      least_prefixes = (total < least_prefixes) ? total : least_prefixes;
    }
  }
  /* The margin of D-T186: a set with a digit has many allowed prefixes, so leaving one out keeps the answer. */
  printf("D-T186: the fewest allowed prefixes of a possible count: %u\n", least_prefixes);
  TEST_ASSERT(least_prefixes >= 2U);
  TEST_ASSERT_EQUAL(0U, bad);
}

/* F40, AC-T96: calls against the precondition stay in an exact buffer and end with a NUL. */
static void test_out_of_contract(void) {
  unsigned count;
  unsigned round;
  for (count = 0U; count < SLASH_COUNT; ++count) {
    rng_seed((uint16_t)(0x0300U + count));
    for (round = 0U; round < 3000U; ++round) {
      char* text = malloc(TEXT_SIZE);
      char* prefix = malloc(CALLSIGN_PREFIX_SIZE + 1U);
      uint8_t length;
      memset(text, 0x55, TEXT_SIZE);
      memset(prefix, 0x55, CALLSIGN_PREFIX_SIZE + 1U);
      length = callsign_portable_make((uint8_t)count, text);
      TEST_ASSERT(length <= CALLSIGN_PORTABLE_LENGTH_MAX);
      /* Below a digit, callsign_make() can write a NUL inside the text (23.3, Q-C4): only the bounds count. */
      TEST_ASSERT(memchr(text, '\0', TEXT_SIZE) != NULL);
      /* No callsign_make() before: the home entry is that of an earlier call, or none. */
      length = callsign_make_other_prefix((uint8_t)count, prefix);
      TEST_ASSERT(length <= CALLSIGN_PREFIX_SIZE);
      TEST_ASSERT(memchr(prefix, '\0', CALLSIGN_PREFIX_SIZE + 1U) != NULL);
      free(text);
      free(prefix);
    }
  }
}

int main(void) {
  TEST_RUN(test_out_of_contract);
  TEST_RUN(test_model_facts);
  TEST_RUN(test_suffix_facts);
  TEST_RUN(test_is_possible);
  TEST_RUN(test_model_order);
  TEST_RUN(test_full_shares);
  TEST_RUN(test_count_24);
  TEST_RUN(test_other_prefix);
  TEST_RUN(test_home_entry_with_other_counts);
  return TEST_FINISH();
}
