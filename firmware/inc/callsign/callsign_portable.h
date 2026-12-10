/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef CALLSIGN_CALLSIGN_PORTABLE_H
#define CALLSIGN_CALLSIGN_PORTABLE_H

/*
 * Portable callsigns for Free Training (references/internal/training_spec.md section 28.3): a home callsign of
 * callsign.h with a portable prefix, a portable suffix, or both. Main loop only.
 */

#include <stdbool.h>
#include <stdint.h>

#include "callsign/callsign.h"
#include "mcu/compiler.h"

#define CALLSIGN_PORTABLE_SUFFIX_MAX 3U /* "QRP" */
#define CALLSIGN_PORTABLE_LENGTH_MAX \
  (CALLSIGN_PREFIX_SIZE + 1U + CALLSIGN_LENGTH_MAX + 1U + CALLSIGN_PORTABLE_SUFFIX_MAX) /* 14, D-T163 */

/** True when callsign_is_possible(@p char_count) is true and the set holds '/' (D-T170). Uses no RNG. */
bool callsign_portable_is_possible(uint8_t char_count);
/**
 * Writes one callsign, a portable callsign in 1 of 4 calls, then a NUL, to @p text (at least
 * CALLSIGN_PORTABLE_LENGTH_MAX + 1 bytes). Returns its length, CALLSIGN_LENGTH_MIN..CALLSIGN_PORTABLE_LENGTH_MAX.
 * RNG order of section 28.3. Call it only when callsign_portable_is_possible(@p char_count) is true.
 */
uint8_t callsign_portable_make(uint8_t char_count, char MEM_XDATA* MEM_XDATA text);

#endif /* CALLSIGN_CALLSIGN_PORTABLE_H */
