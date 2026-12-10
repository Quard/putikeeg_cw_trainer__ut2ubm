/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QA_KOCH_MODEL_H
#define QA_KOCH_MODEL_H

/*
 * QA reference model of the Koch items (references/internal/training_spec.md sections 6, 7 and 25: D-T130, D-T131).
 * It is typed from the documents, apart from the production code: the xorshift of util/rng.h, the fair pick of D-T94,
 * the Koch order of section 2.1 and the level table of section 6 as literal values. Only the prosign codes come from
 * cw/morse.h. It keeps its own RNG state, so a test runs it beside the real code from the same seed.
 */

#include <stdbool.h>
#include <stdint.h>

#include "cw/morse.h"

#define QKM_CHARS 43U
#define QKM_WORD_ALPHABET 40U
#define QKM_FIRST_LEARNED 2U
#define QKM_LEN_MIN 2U
#define QKM_LEN_MAX 8U
#define QKM_FINAL_LEVEL 63U /* section 6: KOCH_FINAL_LEVEL for 43 characters */
#define QKM_SEED_FALLBACK 0xACE1U

/* Section 2.1: the Koch order, then BT, SK and AR. */
static const char qkm_order[QKM_CHARS] = {
    'K', 'M', 'R', 'S', 'U', 'A', 'P', 'T', 'L', 'O', 'W',           'I',           '.',           'N', 'J',
    'E', 'F', '0', 'Y', ',', 'V', 'G', '5', '/', 'Q', '9',           'Z',           'H',           '3', '8',
    'B', '?', '4', '2', '7', 'C', '1', 'D', '6', 'X', MORSE_CHAR_BT, MORSE_CHAR_SK, MORSE_CHAR_AR,
};

static uint16_t qkm_state;
/* RNG steps since qkm_seed(). */
static unsigned long qkm_steps;

static inline void qkm_seed(uint16_t seed) {
  qkm_state = (seed == 0U) ? QKM_SEED_FALLBACK : seed;
  qkm_steps = 0UL;
}

/* util/rng.h: x ^= x << 7; x ^= x >> 9; x ^= x << 8. */
static inline uint16_t qkm_next(void) {
  uint16_t x = (qkm_state == 0U) ? QKM_SEED_FALLBACK : qkm_state;
  x ^= (uint16_t)(x << 7);
  x ^= (uint16_t)(x >> 9);
  x ^= (uint16_t)(x << 8);
  qkm_state = x;
  ++qkm_steps;
  return x;
}

/* D-T94: read the high byte until it is below n * (255 / n), then take it modulo n. n = 0 gives 0, no step. */
static inline unsigned qkm_fair(unsigned n) {
  unsigned high;
  if (n == 0U) {
    return 0U;
  }
  do {
    high = (unsigned)(qkm_next() >> 8);
  } while (high >= n * (255U / n));
  return high % n;
}

/* rng_below() of section 5.5: (hi * n) >> 8. Only the oracle checks of the statistics use it. */
static inline unsigned qkm_below(unsigned n) {
  if (n == 0U) {
    return 0U;
  }
  return (((unsigned)(qkm_next() >> 8)) * n) >> 8;
}

/* High bytes that rng_below(n) maps to @p index. */
static inline unsigned qkm_below_bytes(unsigned index, unsigned n) {
  unsigned high;
  unsigned total = 0U;
  for (high = 0U; high < 256U; ++high) {
    if (((high * n) >> 8) == index) {
      ++total;
    }
  }
  return total;
}

static inline char qkm_char(unsigned index) { return (index < QKM_CHARS) ? qkm_order[index] : '\0'; }

/* Section 6. */
static inline bool qkm_is_word(unsigned level) { return (level >= QKM_FINAL_LEVEL) || ((level % 3U) == 2U); }

static inline unsigned qkm_learned(unsigned level) {
  if (level >= QKM_FINAL_LEVEL) {
    return QKM_CHARS;
  }
  return ((level % 3U) == 0U) ? (2U + 2U * (level / 3U)) : (3U + 2U * (level / 3U));
}

static inline unsigned qkm_clamp_len(unsigned max_word_len) {
  if (max_word_len < QKM_LEN_MIN) {
    return QKM_LEN_MIN;
  }
  return (max_word_len > QKM_LEN_MAX) ? QKM_LEN_MAX : max_word_len;
}

static inline unsigned qkm_word_length(unsigned level, unsigned max_word_len) {
  const unsigned max = qkm_clamp_len(max_word_len);
  unsigned length;
  if (!qkm_is_word(level)) {
    return 0U;
  }
  if (level >= QKM_FINAL_LEVEL) {
    return max;
  }
  length = 2U + (level / 3U) / 2U;
  return (length < max) ? length : max;
}

static inline unsigned qkm_alphabet(unsigned level) {
  const unsigned learned = qkm_learned(level);
  if (!qkm_is_word(level)) {
    return learned;
  }
  return (learned < QKM_WORD_ALPHABET) ? learned : QKM_WORD_ALPHABET;
}

/* D-T130: @p length fair picks of @p count, left to right, then the NUL. */
static inline void qkm_word(unsigned count, unsigned length, char* out) {
  unsigned position;
  for (position = 0U; position < length; ++position) {
    out[position] = qkm_char(qkm_fair(count));
  }
  out[length] = '\0';
}

/* D-T131: one item of @p level. Returns its length. */
static inline unsigned qkm_item(unsigned level, unsigned max_word_len, char* out) {
  unsigned length;
  if (!qkm_is_word(level)) {
    const unsigned learned = qkm_learned(level);
    unsigned index = learned - 1U;
    if (qkm_fair(2U) != 0U) {
      index = qkm_fair(learned - 1U);
    }
    out[0] = qkm_char(index);
    out[1] = '\0';
    return 1U;
  }
  length = qkm_word_length(level, max_word_len);
  qkm_word(qkm_alphabet(level), length, out);
  return length;
}

#endif /* QA_KOCH_MODEL_H */
