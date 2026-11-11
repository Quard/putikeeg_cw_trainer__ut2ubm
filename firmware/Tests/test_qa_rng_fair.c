/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of rng_fair_below() (references/internal/training_spec.md sections 24.3 and 24.9, D-T94, D-T119, AC-T69).
 * The oracle is the model of qa/qa_vary_model.h, typed from D-T94 and the xorshift of util/rng.h. A call and the
 * model must give the same result and leave the same RNG state: the next rng_next() value proves the step count.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "qa/qa_vary_model.h"
#include "test_assert.h"
#include "util/rng.h"

#define STATES 65535U
#define N46 46U
#define N46_LIMIT 230U /* 46 * (255 / 46) */

/* AC-T69: n = 0 gives 0 and does not step, from many states. */
static void test_zero_does_not_step(void) {
  unsigned seed;
  for (seed = 1U; seed <= STATES; seed += 97U) {
    rng_seed((uint16_t)seed);
    qvm_seed((uint16_t)seed);
    TEST_ASSERT_EQUAL(0U, rng_fair_below(0U));
    TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  }
}

/*
 * AC-T69, 24.3: for every n from 1 to 255 and 2 341 seeds per n, the result is below n and equals the D-T94 model,
 * and the RNG state after the call is the state of the model (the same steps). The range n = 1 to 46 is the callsign
 * pick of 23.3, and its model is the same function. Three calls in a row also prove that no state stays behind.
 */
static void test_every_n_matches_the_model(void) {
  unsigned n;
  unsigned long mismatches = 0UL;
  unsigned long out_of_range = 0UL;
  unsigned long multi_step = 0UL;

  for (n = 1U; n <= 255U; ++n) {
    unsigned seed;
    for (seed = 1U + (n % 7U); seed <= STATES; seed += 28U) {
      unsigned call;
      rng_seed((uint16_t)seed);
      qvm_seed((uint16_t)seed);
      for (call = 0U; call < 3U; ++call) {
        const unsigned steps_before = qvm_steps;
        const unsigned expected = qvm_fair(n);
        const unsigned actual = rng_fair_below((uint8_t)n);
        if (actual >= n) {
          ++out_of_range;
        }
        if (actual != expected) {
          if (mismatches < 5UL) {
            fprintf(stderr, "n %u seed 0x%04X call %u: got %u, model %u\n", n, seed, call, actual, expected);
          }
          ++mismatches;
        }
        if (qvm_steps - steps_before > 1U) {
          ++multi_step;
        }
      }
      if (qvm_next() != rng_next()) {
        if (mismatches < 5UL) {
          fprintf(stderr, "n %u seed 0x%04X: the RNG state differs from the model\n", n, seed);
        }
        ++mismatches;
      }
    }
  }
  TEST_ASSERT_EQUAL(0UL, out_of_range);
  TEST_ASSERT_EQUAL(0UL, mismatches);
  /* The retry path ran: a fair pick of most n rejects some high bytes. */
  printf("calls with a retry: %lu\n", multi_step);
  TEST_ASSERT(multi_step > 10000UL);
}

/*
 * AC-T69 exact count for n = 46 over all 65 535 non-zero states. The first high byte of each state decides: below
 * 230 it is accepted with one step, and the result is the high byte modulo 46, so each result has exactly 5 accepted
 * high bytes. The first rng_next() maps the non-zero states one to one onto the non-zero values, so the high byte 0
 * comes 255 times and every other high byte 256 times: result 0 gets 1279 states, every other result 1280.
 */
static void test_n46_exact_count(void) {
  unsigned accepted[N46] = {0U};
  unsigned per_high_byte[256] = {0U};
  unsigned high_bytes_per_result[N46] = {0U};
  unsigned rejected = 0U;
  unsigned state;
  unsigned index;

  for (index = 0U; index < 256U; ++index) {
    if (index < N46_LIMIT) {
      ++high_bytes_per_result[index % N46];
    }
  }
  for (index = 0U; index < N46; ++index) {
    TEST_ASSERT_EQUAL(5U, high_bytes_per_result[index]);
  }
  for (state = 1U; state <= STATES; ++state) {
    unsigned high;
    unsigned result;
    rng_seed((uint16_t)state);
    qvm_seed((uint16_t)state);
    high = (unsigned)(qvm_next() >> 8);
    ++per_high_byte[high];
    qvm_seed((uint16_t)state);
    result = rng_fair_below(N46);
    TEST_ASSERT(result < N46);
    if (high < N46_LIMIT) {
      TEST_ASSERT_EQUAL(high % N46, result);
      ++accepted[result];
      /* One step: the next value is the second value of the sequence. */
      (void)qvm_next();
      TEST_ASSERT_EQUAL(qvm_next(), rng_next());
    } else {
      ++rejected;
    }
  }
  TEST_ASSERT_EQUAL(255U, per_high_byte[0]);
  for (index = 1U; index < 256U; ++index) {
    TEST_ASSERT_EQUAL(256U, per_high_byte[index]);
  }
  TEST_ASSERT_EQUAL(1279U, accepted[0]);
  for (index = 1U; index < N46; ++index) {
    if (!TEST_ASSERT_EQUAL(1280U, accepted[index])) {
      fprintf(stderr, "result %u\n", index);
    }
  }
  TEST_ASSERT_EQUAL(26U * 256U, rejected);
}

/* M18 and M33 at the RNG seam: rng_below() is not fair, and rng_fair_below() is not rng_below(). */
static void test_fair_is_not_below(void) {
  unsigned differs = 0U;
  unsigned state;
  for (state = 1U; state <= STATES; state += 13U) {
    unsigned below;
    unsigned fair;
    rng_seed((uint16_t)state);
    below = rng_below(46U);
    rng_seed((uint16_t)state);
    fair = rng_fair_below(46U);
    if (below != fair) {
      ++differs;
    }
  }
  TEST_ASSERT(differs > 1000U);
}

/* AC-T69: rng_below() keeps (hi * n) >> 8 with one step, for every state and some n, after fair picks ran. */
static void test_below_unchanged(void) {
  static const unsigned limits[] = {1U, 2U, 5U, 18U, 40U, 46U, 100U, 255U};
  unsigned state;
  for (state = 1U; state <= STATES; ++state) {
    const unsigned n = limits[state % (sizeof(limits) / sizeof(limits[0]))];
    unsigned high;
    rng_seed((uint16_t)state);
    (void)rng_fair_below((uint8_t)n);
    rng_seed((uint16_t)state);
    qvm_seed((uint16_t)state);
    high = (unsigned)(qvm_next() >> 8);
    TEST_ASSERT_EQUAL((high * n) >> 8, rng_below((uint8_t)n));
    TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  }
  rng_seed(1U);
  TEST_ASSERT_EQUAL(0U, rng_below(0U));
  TEST_ASSERT_EQUAL(0x8181U, rng_next());
}

/* The mix and the seed keep their contract next to the new function: seed 0 and a mix to 0 give 0xACE1. */
static void test_seed_and_mix_unchanged(void) {
  rng_seed(0U);
  qvm_seed(0U);
  TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  rng_seed(0x1234U);
  rng_mix(0x1234U);
  qvm_seed(0x1234U);
  qvm_mix(0x1234U);
  TEST_ASSERT_EQUAL(qvm_next(), rng_next());
  TEST_ASSERT_EQUAL(qvm_fair(46U), rng_fair_below(46U));
  TEST_ASSERT_EQUAL(qvm_next(), rng_next());
}

int main(void) {
  TEST_RUN(test_zero_does_not_step);
  TEST_RUN(test_every_n_matches_the_model);
  TEST_RUN(test_n46_exact_count);
  TEST_RUN(test_fair_is_not_below);
  TEST_RUN(test_below_unchanged);
  TEST_RUN(test_seed_and_mix_unchanged);
  return TEST_FINISH();
}
