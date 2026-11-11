/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QA_VARY_MODEL_H
#define QA_VARY_MODEL_H

/*
 * QA reference model of Vary Speed sessions (references/internal/training_spec.md sections 24.2, 24.3, D-T111,
 * D-T113, D-T123), with the callsign model of section 23.3 and the prefix table of 23.2. It is typed from the
 * documents, apart from the production code: the xorshift and the mix of util/rng.h, the fair pick of D-T94, the
 * Koch order of section 2.1 and the shape bits of 24.2 as literal values. It keeps its own RNG state, so a test
 * runs it beside the real engine from the same seed and compares every item text and every item speed.
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

/* 24.2, typed as values: a test checks that the production macros equal them. */
#define QVM_WPM_MIN 5U
#define QVM_LENGTH_MIN 3U
#define QVM_LENGTH_MAX 8U
#define QVM_LENGTH_MASK 0x0FU
#define QVM_SHAPE_OFF 0x00U
#define QVM_SHAPE_CALLSIGNS 0x40U
#define QVM_SHAPE_VARY_LENGTH 0x80U
#define QVM_ITEMS 20U
#define QVM_WORD_CHARS 40U
#define QVM_PREFIX_COUNT 100U
#define QVM_TEXT_SIZE 16U

/* Section 2.1: the first 40 Koch characters, the word alphabet (no prosign). */
static const char qvm_koch_order[] = "KMRSUAPTLOWI.NJEF0Y,VG5/Q9ZH38B?427C1D6X";

/* Section 23.2 in table order. */
static const char* const qvm_prefixes[QVM_PREFIX_COUNT] = {
    "UR",  "US",  "UT",  "UU",  "UV",  "UW", "UX",  "UY",  "UZ", "EM", "EN", "EO",  "K",  "W",  "N",  "AA", "KB",
    "KH6", "KL7", "KP4", "KH2", "VE",  "VA", "XE",  "CO",  "P4", "HK", "PY", "PU",  "LU", "CE", "CX", "DL", "DK",
    "DJ",  "DO",  "SP",  "SQ",  "OK",  "OM", "HA",  "YO",  "LZ", "YU", "9A", "S5",  "E7", "Z3", "SV", "5B", "TA",
    "ER",  "OE",  "HB",  "HB0", "I",   "IK", "IZ",  "IS0", "9H", "F",  "ON", "PA",  "LX", "G",  "M",  "GM", "GW",
    "EI",  "EA",  "EC",  "EA6", "EA8", "CT", "CT3", "OZ",  "SM", "LA", "OH", "OH0", "TF", "ES", "YL", "LY", "4X",
    "A6",  "UN",  "VU",  "BY",  "HL",  "JA", "JH",  "JR",  "DU", "YB", "VK", "ZL",  "ZS", "CN", "D4",
};

/* util/rng.h: xorshift 7, 9, 8; the state 0 acts as 0xACE1. */
static uint16_t qvm_state;
/* RNG steps since qvm_seed(): a test can compare the step count of a pick. */
static unsigned qvm_steps;

static inline void qvm_seed(uint16_t seed) {
  qvm_state = (seed == 0U) ? 0xACE1U : seed;
  qvm_steps = 0U;
}

static inline void qvm_mix(uint16_t entropy) {
  qvm_state ^= entropy;
  if (qvm_state == 0U) {
    qvm_state = 0xACE1U;
  }
}

static inline uint16_t qvm_next(void) {
  uint16_t state = (qvm_state == 0U) ? 0xACE1U : qvm_state;
  state ^= (uint16_t)(state << 7);
  state ^= (uint16_t)(state >> 9);
  state ^= (uint16_t)(state << 8);
  qvm_state = state;
  ++qvm_steps;
  return state;
}

/* D-T94: 0..n-1 from the high byte below n * (255 / n); n = 0 gives 0 with no step. */
static inline unsigned qvm_fair(unsigned n) {
  unsigned limit;
  unsigned value;
  if (n == 0U) {
    return 0U;
  }
  limit = n * (255U / n);
  do {
    value = (unsigned)(qvm_next() >> 8);
  } while (value >= limit);
  return value % n;
}

/* rng_below() of util/rng.h: (hi * n) >> 8. Used only to compute the mutant M18 and M33 groups. */
static inline unsigned qvm_below_bytes(unsigned value, unsigned n) {
  return (((value + 1U) * 256U + n - 1U) / n) - ((value * 256U + n - 1U) / n);
}

/* D-T113: the item speed for the top speed @p top. */
static inline unsigned qvm_speed(unsigned top) {
  if (top < QVM_WPM_MIN) {
    return QVM_WPM_MIN;
  }
  return QVM_WPM_MIN + qvm_fair(top + 1U - QVM_WPM_MIN);
}

static inline unsigned qvm_cap(unsigned count) { return (count > QVM_WORD_CHARS) ? QVM_WORD_CHARS : count; }

static inline int qvm_koch_index(char character) {
  const char* found = (character == '\0') ? NULL : strchr(qvm_koch_order, character);
  return (found == NULL) ? -1 : (int)(found - qvm_koch_order);
}

static inline bool qvm_in_set(char character, unsigned count) {
  const int index = qvm_koch_index(character);
  return (index >= 0) && ((unsigned)index < qvm_cap(count));
}

/* D-T111, D-T123: the length pick (Vary Length only), then one fair pick per character, left to right. */
static inline unsigned qvm_random_word(unsigned shape, unsigned count, char* out) {
  unsigned length = shape & QVM_LENGTH_MASK;
  unsigned index;
  if (length < QVM_LENGTH_MIN) {
    length = QVM_LENGTH_MIN;
  } else if (length > QVM_LENGTH_MAX) {
    length = QVM_LENGTH_MAX;
  }
  if ((shape & QVM_SHAPE_VARY_LENGTH) != 0U) {
    length = QVM_LENGTH_MIN + qvm_fair(length + 1U - QVM_LENGTH_MIN);
  }
  for (index = 0U; index < length; ++index) {
    /* The free count is at most 40 in every legal session; a larger count reads past the word alphabet. */
    const unsigned pick = qvm_fair(count);
    out[index] = (pick < QVM_WORD_CHARS) ? qvm_koch_order[pick] : '#';
  }
  out[length] = '\0';
  return length;
}

static inline bool qvm_prefix_allowed(const char* prefix, unsigned count) {
  for (; *prefix != '\0'; ++prefix) {
    if (!qvm_in_set(*prefix, count)) {
      return false;
    }
  }
  return true;
}

/* The characters from @p first to @p last of the set, in Koch order. */
static inline unsigned qvm_set_chars(unsigned count, char first, char last, char* out) {
  unsigned total = 0U;
  unsigned index;
  for (index = 0U; index < qvm_cap(count); ++index) {
    const char character = qvm_koch_order[index];
    if ((character >= first) && (character <= last)) {
      out[total] = character;
      ++total;
    }
  }
  return total;
}

/* Section 23.3 steps 1 to 6 for a legal count (callsign_is_possible() true). */
static inline unsigned qvm_callsign(unsigned count, char* out) {
  unsigned indexes[QVM_PREFIX_COUNT];
  char digits[10];
  char letters[26];
  unsigned prefix_total = 0U;
  unsigned index;
  const unsigned digit_total = qvm_set_chars(count, '0', '9', digits);
  const unsigned letter_total = qvm_set_chars(count, 'A', 'Z', letters);
  const char* prefix;
  unsigned length;

  for (index = 0U; index < QVM_PREFIX_COUNT; ++index) {
    if (qvm_prefix_allowed(qvm_prefixes[index], count)) {
      indexes[prefix_total] = index;
      ++prefix_total;
    }
  }
  prefix = qvm_prefixes[indexes[qvm_fair(prefix_total)]];
  length = (unsigned)strlen(prefix);
  memcpy(out, prefix, length);
  if (length < 3U) {
    out[length] = digits[qvm_fair(digit_total)];
    ++length;
  }
  out[length] = letters[qvm_fair(letter_total)];
  ++length;
  if (qvm_fair(5U) != 0U) {
    out[length] = letters[qvm_fair(letter_total)];
    ++length;
    if (qvm_fair(2U) != 0U) {
      out[length] = letters[qvm_fair(letter_total)];
      ++length;
    }
  }
  out[length] = '\0';
  return length;
}

/* The content of one item of @p shape: a shape with a bit outside QVM_SHAPE_CALLSIGNS is a Random shape. */
static inline unsigned qvm_item(unsigned shape, unsigned count, char* out) {
  if ((shape & ~QVM_SHAPE_CALLSIGNS & 0xFFU) != 0U) {
    return qvm_random_word(shape, count, out);
  }
  return qvm_callsign(count, out);
}

/*
 * A session model: qvm_session_start() draws the speed of item 1. qvm_session_item() draws the content of item n
 * (GAP to ITEM). qvm_session_next() draws the speed of item n + 1 (RESULT to GAP, not after item 20).
 */
typedef struct {
  unsigned shape;
  unsigned count;
  unsigned top;
  unsigned item_number;
  unsigned speed;
  char text[QVM_TEXT_SIZE];
} qvm_session_t;

static inline void qvm_session_start(qvm_session_t* session, unsigned shape, unsigned count, unsigned top) {
  session->shape = shape;
  session->count = count;
  session->top = top;
  session->item_number = 0U;
  session->text[0] = '\0';
  session->speed = qvm_speed(top);
}

static inline void qvm_session_item(qvm_session_t* session) {
  ++session->item_number;
  (void)qvm_item(session->shape, session->count, session->text);
}

static inline void qvm_session_next(qvm_session_t* session) {
  if (session->item_number < QVM_ITEMS) {
    session->speed = qvm_speed(session->top);
  }
}

#endif /* QA_VARY_MODEL_H */
