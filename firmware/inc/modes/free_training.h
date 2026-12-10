/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MODES_FREE_TRAINING_H
#define MODES_FREE_TRAINING_H

/*
 * The Free Training programs Callsigns and Vary Speed: the configuration screen of the program, then a free session
 * of the Receiving or Sending code (references/internal/training_spec.md sections 23.5 and 24.5, ui-ux.md sections
 * 5.21 and 5.22). Main loop only; only menu.c calls these functions.
 */

#include <stdbool.h>
#include <stdint.h>

#include "buttons/buttons.h"

#define FREE_TRAINING_PROGRAM_CALLSIGNS 0U
#define FREE_TRAINING_PROGRAM_VARY_SPEED 1U

/**
 * Opens the configuration screen of @p program (another value gives Callsigns) with its values from RAM (D-T75,
 * D-T107). training_stop(). Draws nothing.
 */
void free_training_enter(uint8_t program);
/** Draws the whole screen for the current state. menu_render() calls it after the clear. */
void free_training_render(void);
/** In a session (engine phase not IDLE): receiving_poll() or sending_poll() of the session mode. Else nothing. */
void free_training_poll(void);
/**
 * Applies @p event (never a long menu/back, section 23.6). Returns true when the user leaves to the Free Training
 * list. Configuration screen and end screen: the controls of ui-ux.md 5.21 and 5.22. GAP, ITEM and RESULT:
 * receiving_handle() or sending_handle().
 */
bool free_training_handle(button_event_t event);
/** Stops a running session with receiving_leave() or sending_leave(). Keeps the values. Draws nothing. */
void free_training_leave(void);

#endif /* MODES_FREE_TRAINING_H */
