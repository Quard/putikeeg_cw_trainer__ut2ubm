/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "util/rng.h"

#include "mcu/compiler.h"

/* The C start-up value 0 acts as RNG_SEED_FALLBACK on the first rng_next(). */
static MEM_XDATA uint16_t rng_state;
/* The n of rng_fair_below(): it lives across rng_next(), so it stays out of internal RAM. */
static MEM_XDATA uint8_t rng_fair_n;

void rng_seed(uint16_t seed) { rng_state = (seed == 0U) ? RNG_SEED_FALLBACK : seed; }

void rng_mix(uint16_t entropy) {
  rng_state ^= entropy;
  if (rng_state == 0U) {
    rng_state = RNG_SEED_FALLBACK;
  }
}

uint16_t rng_next(void) {
  uint16_t state = rng_state;

  if (state == 0U) {
    state = RNG_SEED_FALLBACK;
  }
  /* The 7, 9, 8 xorshift has the full period 65535 over the non-zero states. */
  state ^= (uint16_t)(state << 7);
  state ^= (uint16_t)(state >> 9);
  state ^= (uint16_t)(state << 8);
  rng_state = state;
  return state;
}

uint8_t rng_below(uint8_t limit) {
  uint8_t high;

  if (limit == 0U) {
    return 0U;
  }
  high = (uint8_t)(rng_next() >> 8);
  /* hi * limit is at most 255 * 255, so the high byte is below limit. Two byte operands give one MUL AB. */
  return (uint8_t)((uint16_t)((uint16_t)high * limit) >> 8);
}

/*
 * The limit is a multiple of n, so each result gets 255 / n of the accepted high bytes. The loop ends: the state
 * passes every non-zero value, and the high byte 0 is below every limit. Byte operands give one DIV AB and one MUL AB.
 */
uint8_t rng_fair_below(uint8_t n) {
  uint8_t high;

  if (n == 0U) {
    return 0U;
  }
  rng_fair_n = n;
  do {
    high = (uint8_t)(rng_next() >> 8);
  } while (high >= (uint8_t)(rng_fair_n * (uint8_t)((uint8_t)0xFFU / rng_fair_n)));
  return (uint8_t)(high % rng_fair_n);
}
