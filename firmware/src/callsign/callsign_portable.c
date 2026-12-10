/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "callsign/callsign_portable.h"

#include <stdbool.h>
#include <stdint.h>

#include "callsign/callsign.h"
#include "koch/koch.h"
#include "mcu/compiler.h"
#include "util/rng.h"

/* Result 0 of a pick of 4 gives a portable form, so 1 in 4 callsigns get one (D-T164). */
#define PORTABLE_PICK 4U
/* A pick of 4: 0 is prefix only, 1 and 2 suffix only, 3 both. So the shares are 1:2:1 (Q-T7). */
#define PORTABLE_FORM_PICK 4U
#define PORTABLE_FORM_PREFIX 0U
#define PORTABLE_FORM_BOTH 3U
/* The home callsign is written after the room of the longest prefix and its '/', then moves left (section 28.3). */
#define PORTABLE_HOME_OFFSET (CALLSIGN_PREFIX_SIZE + 1U)
#define PORTABLE_SEPARATOR '/'

/*
 * The suffixes of D-T165 in list order, each with its '/' and a NUL, so a row is the text to append. When a portable
 * callsign is possible, the set holds P, M, A and R, so the first four rows are always allowed, and /QRP only with Q
 * (D-T185; test_callsign_portable.c checks it for every count).
 */
#define PORTABLE_ROW_SIZE (1U + CALLSIGN_PORTABLE_SUFFIX_MAX + 1U)
static const MEM_CODE char portable_suffixes[][PORTABLE_ROW_SIZE] = {"/P", "/M", "/MM", "/AM", "/QRP"};

#define PORTABLE_SUFFIX_COUNT ((uint8_t)(sizeof(portable_suffixes) / sizeof(portable_suffixes[0])))
#define PORTABLE_SUFFIXES_WITHOUT_Q (PORTABLE_SUFFIX_COUNT - 1U)
#define PORTABLE_Q_LETTER 'Q'

/* Work values in xdata, so the calls below need no internal RAM to keep them (5 B with the text parameter). */
static MEM_XDATA uint8_t portable_count;
/* The form pick until the suffix step, then the suffix. */
static MEM_XDATA uint8_t portable_work;
/* The length that callsign_make_other_prefix() returned, or 0 with no portable prefix. */
static MEM_XDATA uint8_t portable_prefix_length;

/*
 * Joins the portable_prefix_length characters of the prefix at text[0], a '/' when there are any, the text at
 * text[PORTABLE_HOME_OFFSET], and the row of the suffix portable_work when it is below PORTABLE_SUFFIX_COUNT. Returns
 * the length.
 */
static uint8_t portable_join(char MEM_XDATA* text) {
  uint8_t length = portable_prefix_length;
  uint8_t index = PORTABLE_HOME_OFFSET;
  const char MEM_CODE* suffix;
  char character;

  if (length != 0U) {
    text[length] = PORTABLE_SEPARATOR;
    ++length;
  }
  do {
    character = text[index];
    text[length] = character;
    ++length;
    ++index;
  } while (character != '\0');
  --length;
  if (portable_work < PORTABLE_SUFFIX_COUNT) {
    suffix = portable_suffixes[portable_work];
    index = 0U;
    do {
      character = suffix[index];
      text[length] = character;
      ++length;
      ++index;
    } while (character != '\0');
    --length;
  }
  return length;
}

bool callsign_portable_is_possible(uint8_t char_count) {
  if (koch_index_of(PORTABLE_SEPARATOR) >= char_count) {
    return false;
  }
  return callsign_is_possible(char_count);
}

/*
 * The steps and the RNG order of training_spec.md section 28.3. The home callsign goes to
 * text[PORTABLE_HOME_OFFSET] and the prefix to text[0]; portable_join() then writes the text in place.
 */
uint8_t callsign_portable_make(uint8_t char_count, char MEM_XDATA* MEM_XDATA text) {
  portable_count = char_count;
  if (rng_fair_below(PORTABLE_PICK) != 0U) {
    return callsign_make(portable_count, text);
  }
  portable_work = rng_fair_below(PORTABLE_FORM_PICK);
  (void)callsign_make(portable_count, &text[PORTABLE_HOME_OFFSET]);
  portable_prefix_length = 0U;
  if ((portable_work == PORTABLE_FORM_PREFIX) || (portable_work == PORTABLE_FORM_BOTH)) {
    portable_prefix_length = callsign_make_other_prefix(portable_count, text);
  }
  /* Section 28.3 step 5: each allowed suffix with the same chance (Q-T8): the first four rows, and /QRP with Q. */
  if (portable_work == PORTABLE_FORM_PREFIX) {
    portable_work = PORTABLE_SUFFIX_COUNT;
  } else {
    portable_work = rng_fair_below((koch_index_of(PORTABLE_Q_LETTER) < portable_count) ? PORTABLE_SUFFIX_COUNT
                                                                                       : PORTABLE_SUFFIXES_WITHOUT_Q);
  }
  return portable_join(text);
}
