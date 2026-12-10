/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "koch/koch.h"
#include "mcu/compiler.h"
#include "util/rng.h"

/* Work values in xdata, so the calls below need no internal RAM to keep them. */
static MEM_XDATA uint8_t item_length;
/* Koch index of a CHAR item. */
static MEM_XDATA uint8_t item_value;

uint8_t koch_make_item(uint16_t level, MEM_XDATA uint8_t max_word_len, char MEM_XDATA* MEM_XDATA text) {
  if (koch_kind(level) == KOCH_KIND_CHAR) {
    /* Half of the items are the new character; the older characters share the other half evenly. */
    item_value = (uint8_t)(koch_learned_count(level) - 1U);
    if (rng_fair_below(2U) != 0U) {
      item_value = rng_fair_below(item_value);
    }
    text[0] = koch_char(item_value);
    text[1] = '\0';
    return 1U;
  }
  item_length = koch_word_length(level, max_word_len);
  koch_make_word(koch_alphabet_count(level), item_length, text);
  return item_length;
}
