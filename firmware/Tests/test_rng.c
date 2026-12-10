/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/* Host tests of the xorshift RNG (references/internal/training_spec.md sections 5.5 and 24.3, AC-T3 and AC-T69). */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "test_assert.h"
#include "util/rng.h"

#define RNG_PERIOD 65535UL
#define FAIR_MODEL_N_MAX 46U   /* the item speeds 5..50 (D-T113) */
#define FAIR_N46_PER_RESULT 5U /* 255 / 46 accepted high bytes for each result */

static uint16_t reference_step(uint16_t state) {
  state ^= (uint16_t)(state << 7);
  state ^= (uint16_t)(state >> 9);
  state ^= (uint16_t)(state << 8);
  return state;
}

/* Runs first: the C start-up state 0 acts as the fallback seed. */
static void test_start_up_state_acts_as_fallback(void) {
  TEST_ASSERT_EQUAL(reference_step(RNG_SEED_FALLBACK), rng_next());
}

static void test_reference_values(void) {
  rng_seed(1U);
  TEST_ASSERT_EQUAL(0x8181U, rng_next());
  TEST_ASSERT_EQUAL(0x6021U, rng_next());
  TEST_ASSERT_EQUAL(0xE999U, rng_next());
  TEST_ASSERT_EQUAL(0x2E0BU, rng_next());
  TEST_ASSERT_EQUAL(0xB59EU, rng_next());
}

static void test_period_and_never_zero(void) {
  unsigned long step;
  unsigned long zero_count = 0UL;
  unsigned long first_return = 0UL;
  uint16_t value;

  rng_seed(1U);
  for (step = 1UL; step <= RNG_PERIOD; ++step) {
    value = rng_next();
    if (value == 0U) {
      ++zero_count;
    }
    if ((value == 1U) && (first_return == 0UL)) {
      first_return = step;
    }
  }
  TEST_ASSERT_EQUAL(0UL, zero_count);
  TEST_ASSERT_EQUAL(RNG_PERIOD, first_return);
}

static void test_seed_zero_gives_fallback(void) {
  uint16_t expected;

  rng_seed(RNG_SEED_FALLBACK);
  expected = rng_next();
  rng_seed(0U);
  TEST_ASSERT_EQUAL(expected, rng_next());
}

static void test_mix(void) {
  uint16_t expected;

  /* A mix that gives 0 gives the fallback. */
  rng_seed(RNG_SEED_FALLBACK);
  expected = rng_next();
  rng_seed(0x1234U);
  rng_mix(0x1234U);
  TEST_ASSERT_EQUAL(expected, rng_next());

  /* A mix XORs and does not step. */
  rng_seed(1U);
  rng_mix(0U);
  TEST_ASSERT_EQUAL(0x8181U, rng_next());
  rng_seed(0x0001U);
  rng_mix(0x0102U);
  TEST_ASSERT_EQUAL(reference_step(0x0103U), rng_next());
}

static void test_below_range(void) {
  unsigned limit;
  unsigned long step;
  unsigned long out_of_range = 0UL;

  for (limit = 1U; limit <= 255U; ++limit) {
    rng_seed((uint16_t)limit);
    for (step = 0UL; step < RNG_PERIOD; ++step) {
      if (rng_below((uint8_t)limit) >= limit) {
        ++out_of_range;
      }
    }
  }
  TEST_ASSERT_EQUAL(0UL, out_of_range);
}

static void test_below_formula(void) {
  uint16_t state;

  rng_seed(1U);
  /* 0x8181: high byte 0x81, (0x81 * 10) >> 8 = 5. */
  TEST_ASSERT_EQUAL(5U, rng_below(10U));
  /* 0x6021: (0x60 * 255) >> 8 = 95. */
  TEST_ASSERT_EQUAL(95U, rng_below(255U));
  TEST_ASSERT_EQUAL(0U, rng_below(1U));

  rng_seed(0x5A5AU);
  state = 0x5A5AU;
  for (unsigned step = 0U; step < 1000U; ++step) {
    state = reference_step(state);
    TEST_ASSERT_EQUAL(((unsigned)(state >> 8) * 37U) >> 8, rng_below(37U));
  }
}

static void test_below_zero_does_not_step(void) {
  rng_seed(1U);
  TEST_ASSERT_EQUAL(0U, rng_below(0U));
  TEST_ASSERT_EQUAL(0x8181U, rng_next());
}

/* The fair pick of training_spec.md section 23.3 (callsign.c): the result and the RNG steps from @p state. */
static uint8_t model_fair_pick(uint16_t* state, uint8_t n, unsigned* steps) {
  uint8_t high;
  uint8_t limit;

  *steps = 0U;
  if (n == 0U) {
    return 0U;
  }
  limit = (uint8_t)(n * (255U / n));
  do {
    *state = reference_step(*state);
    ++*steps;
    high = (uint8_t)(*state >> 8);
  } while (high >= limit);
  return (uint8_t)(high % n);
}

static void test_fair_zero_does_not_step(void) {
  rng_seed(1U);
  TEST_ASSERT_EQUAL(0U, rng_fair_below(0U));
  TEST_ASSERT_EQUAL(0x8181U, rng_next());
}

static void test_fair_range(void) {
  unsigned n;
  unsigned call;
  unsigned long out_of_range = 0UL;

  for (n = 1U; n <= 255U; ++n) {
    rng_seed((uint16_t)(n * 257U));
    for (call = 0U; call < 2000U; ++call) {
      if (rng_fair_below((uint8_t)n) >= n) {
        ++out_of_range;
      }
    }
  }
  TEST_ASSERT_EQUAL(0UL, out_of_range);
}

/*
 * AC-T69: for n = 1..46, the same result and the same RNG steps as the callsign pick, call after call. The next
 * rng_next() proves the step count: it must be the step after the model state.
 */
static void test_fair_matches_callsign_pick_model(void) {
  uint16_t state;
  unsigned steps;
  unsigned long mismatch = 0UL;
  unsigned long rejected = 0UL;
  unsigned n;
  unsigned call;
  uint8_t expected;

  for (n = 1U; n <= FAIR_MODEL_N_MAX; ++n) {
    state = (uint16_t)(0x1357U + (n * 101U));
    rng_seed(state);
    for (call = 0U; call < 3000U; ++call) {
      expected = model_fair_pick(&state, (uint8_t)n, &steps);
      if (steps > 1U) {
        ++rejected;
      }
      if (rng_fair_below((uint8_t)n) != expected) {
        ++mismatch;
      }
    }
    state = reference_step(state);
    if (!TEST_ASSERT_EQUAL(state, rng_next())) {
      fprintf(stderr, "n %u\n", n);
    }
  }
  TEST_ASSERT_EQUAL(0UL, mismatch);
  /* Each n here rejects at least the high byte 255, so the runs pass the reject path. */
  TEST_ASSERT(rejected != 0UL);
}

/*
 * AC-T69, exact count for n = 46: the limit is 230. Over all 65535 states, the first step is accepted exactly when
 * its high byte is below 230, and the result is that byte modulo 46. So each result gets exactly 5 accepted high
 * bytes, each seen at 256 states; the high byte 0 has only 255 non-zero states, so result 0 gets one less.
 */
static void test_fair_n46_exact_count(void) {
  static bool is_accepted[FAIR_MODEL_N_MAX][256];
  unsigned long first_step_count[FAIR_MODEL_N_MAX] = {0UL};
  unsigned long wrong = 0UL;
  unsigned long state;
  unsigned result;
  unsigned bytes;
  unsigned high;
  uint8_t value;
  uint16_t next;

  for (state = 1UL; state <= RNG_PERIOD; ++state) {
    next = reference_step((uint16_t)state);
    high = (unsigned)(next >> 8);
    rng_seed((uint16_t)state);
    value = rng_fair_below(FAIR_MODEL_N_MAX);
    if (high < (FAIR_MODEL_N_MAX * FAIR_N46_PER_RESULT)) {
      if (value != (high % FAIR_MODEL_N_MAX)) {
        ++wrong;
      }
      /* One step only: the next state is the step after the first one. */
      if (rng_next() != reference_step(next)) {
        ++wrong;
      }
      is_accepted[value][high] = true;
      ++first_step_count[value];
    } else if (rng_next() == reference_step(next)) {
      /* A rejected first byte must step again. */
      ++wrong;
    }
  }
  TEST_ASSERT_EQUAL(0UL, wrong);
  for (result = 0U; result < FAIR_MODEL_N_MAX; ++result) {
    bytes = 0U;
    for (high = 0U; high < 256U; ++high) {
      if (is_accepted[result][high]) {
        ++bytes;
      }
    }
    if (!TEST_ASSERT_EQUAL(FAIR_N46_PER_RESULT, bytes) ||
        !TEST_ASSERT_EQUAL((FAIR_N46_PER_RESULT * 256UL) - ((result == 0U) ? 1UL : 0UL), first_step_count[result])) {
      fprintf(stderr, "result %u\n", result);
    }
  }
}

/* The fair pick leaves rng_below() as it is: the same state gives the same rng_below() values as before. */
static void test_below_unchanged_after_fair(void) {
  uint16_t state = 0x2468U;
  unsigned step;

  rng_seed(0x1111U);
  (void)rng_fair_below(46U);
  rng_seed(state);
  for (step = 0U; step < 1000U; ++step) {
    state = reference_step(state);
    TEST_ASSERT_EQUAL(((unsigned)(state >> 8) * 46U) >> 8, rng_below(46U));
  }
}

int main(void) {
  TEST_RUN(test_start_up_state_acts_as_fallback);
  TEST_RUN(test_reference_values);
  TEST_RUN(test_period_and_never_zero);
  TEST_RUN(test_seed_zero_gives_fallback);
  TEST_RUN(test_mix);
  TEST_RUN(test_below_range);
  TEST_RUN(test_below_formula);
  TEST_RUN(test_below_zero_does_not_step);
  TEST_RUN(test_fair_zero_does_not_step);
  TEST_RUN(test_fair_range);
  TEST_RUN(test_fair_matches_callsign_pick_model);
  TEST_RUN(test_fair_n46_exact_count);
  TEST_RUN(test_below_unchanged_after_fair);
  return TEST_FINISH();
}
