/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MODES_TRAINING_SCREEN_INTERNAL_H
#define MODES_TRAINING_SCREEN_INTERNAL_H

/*
 * Draw helpers of training_screen.c for receiving.c, sending.c and free_training.c (ui-ux.md sections 5.11 to 5.15
 * and 5.21). Private to the training modes. A text is composed in training_screen_text and then drawn.
 */

#include <stdbool.h>
#include <stdint.h>

#include "gfx/gfx.h"
#include "mcu/compiler.h"

#define TRAINING_SCREEN_COLUMNS 25U
#define TRAINING_SCREEN_STATUS_ROW 1U
#define TRAINING_SCREEN_ITEM_FIRST_ROW 3U /* the item line is rows 3 and 4, y 24-39 */
#define TRAINING_SCREEN_ITEM_LAST_ROW 4U
#define TRAINING_SCREEN_LAST_ROW 7U
/* The centered code group: the Sending answer code and the start screen code, marks on y 43 and 44. */
#define TRAINING_SCREEN_CODE_GROUP_ROW 5U
#define TRAINING_SCREEN_RX_BAND_ROW 5U /* the Receiving speed band: y 41-47, gap line y 40 (ui-ux.md UX-101) */
#define TRAINING_SCREEN_TX_BAND_ROW 6U /* the Sending speed band: y 49-55, gap line y 48 */

extern MEM_XDATA char training_screen_text[TRAINING_SCREEN_COLUMNS + 1U];

/** Empties training_screen_text. */
void training_screen_compose(void);
/** Appends @p text to training_screen_text, at most up to TRAINING_SCREEN_COLUMNS characters. */
void training_screen_append(const char* text);
/** Appends the decimal digits of @p value. */
void training_screen_append_u16(uint16_t value);
/**
 * Draws @p label centered in row TRAINING_SCREEN_LAST_ROW, inverted inside a band one cell wider on each side, y 57-63
 * (ui-ux.md sections 5.15 and 5.16.1, SL-5). The gap line y 56 stays off across the band.
 */
void training_screen_draw_band(const char* label);
/**
 * In a Vary Speed session: clears the band row of the session mode and draws "<w>/<e> WPM" there as the speed band
 * (ui-ux.md 5.22.9, UX-101, UX-102). The pair is the one of the header. Outside a Vary Speed session: nothing.
 */
void training_screen_draw_speed_band(void);
/** Sets every pixel of rows @p first_row to @p last_row off. */
void training_screen_clear_rows(uint8_t first_row, MEM_XDATA uint8_t last_row);
/** Clears row @p row and draws training_screen_text centered in it (ui-ux.md section 5.11: (25 - length) / 2). */
void training_screen_draw_centered(uint8_t row);
/** Draws @p text in normal video, 5 x 8 font, from cell (@p row, @p column). */
void training_screen_draw_text(uint8_t row, MEM_XDATA uint8_t column, const char* MEM_XDATA text);
/**
 * Clears the item line and draws the characters of @p text in @p style, in the 8 x 16 font, at the slots of an item of
 * training_item_length() characters (ui-ux.md section 5.11.2): an item of one character is centered, a word has one
 * cell per character.
 */
void training_screen_draw_item_text(const char MEM_XDATA* text, MEM_XDATA uint8_t style);
/** Draws the status row of ui-ux.md section 5.14 for the engine state; Sending shows the keyed text in @p style. */
void training_screen_draw_status(uint8_t style);
/** Draws the block (@p is_block) or the bar under slot @p slot of an item of @p count characters. */
void training_screen_draw_mark(uint8_t slot, MEM_XDATA uint8_t count, MEM_XDATA bool is_block);
/**
 * Draws one code mark in row @p row from pixel x @p x: a dah when @p is_dah, else a dit, on y = 8 row + 3 and
 * 8 row + 4 (ui-ux.md 5.13.3). Returns the x of the next mark: x + mark width + mark gap.
 */
uint8_t training_screen_draw_code_mark(uint8_t x, MEM_XDATA uint8_t row, MEM_XDATA bool is_dah);
/**
 * Draws the marks of @p first and, when @p second is above MORSE_PATTERN_EMPTY, the character gap and the marks of
 * @p second, as one group centered in row TRAINING_SCREEN_CODE_GROUP_ROW: x = (128 - w) / 2, w = the pixel width
 * from the first mark to the end of the last mark. Does not clear the row.
 */
void training_screen_draw_code_group(uint8_t first, MEM_XDATA uint8_t second);

#endif /* MODES_TRAINING_SCREEN_INTERNAL_H */
