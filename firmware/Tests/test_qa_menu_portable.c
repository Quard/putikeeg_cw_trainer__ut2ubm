/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of portable callsigns at the menu seam (references/internal/training_spec.md section 28: AC-T98 to AC-T100,
 * F39, F41, F42, F43, F45, F46, D-T190; mutants M69, M70, M73; ui-ux.md 5.23 and 9.13: V-268 to V-280). The real menu,
 * buttons, modes, engine, keyboard and callsign generator run with a fake keyer, player and Koch item source. Items
 * of a given length come from a start tick that qa/qa_portable_model.h predicts; the slot x comes from qpm_slot_x().
 * The cases of the first opening after a power-on run in child processes, so each starts from the C start-up values.
 */

#define _POSIX_C_SOURCE 200809L

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "cw/morse.h"
#include "koch/keyboard.h"
#include "koch/koch.h"
#include "menu_internal.h"
#include "modes/training.h"
#include "qa/qa_portable_model.h"
#include "support/training_harness.h"

#define RX_WPM 32U
#define TX_WPM 20U
#define FULL 40U
#define START 7
#define PORT_ROW 3
#define VPORT_ROW 6
#define LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))

/* ---------- Navigation of ui-ux.md 9.9 to 9.13 ---------- */

static void step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static void play(const button_event_t* events, size_t count) {
  size_t index;
  for (index = 0U; index < count; ++index) {
    step(events[index]);
  }
}

#define PLAY(events) play((events), sizeof(events) / sizeof((events)[0]))
#define N BUTTON_EVENT_NEXT
#define P BUTTON_EVENT_PREV
#define E BUTTON_EVENT_ENTER
#define B BUTTON_EVENT_MENU

static const button_event_t cfg_keys[] = {N, N, E, E};
static const button_event_t vcfg_keys[] = {N, N, E, N, E};
static const button_event_t chars_full_keys[] = {P, P, E, N, E, N, N};
static const button_event_t mode_tx_keys[] = {N, E, N, E, P};
static const button_event_t mode_rx_keys[] = {N, E, P, E, P};
static const button_event_t port_on_keys[] = {P, E, N, E, N};
static const button_event_t port_off_keys[] = {P, E, P, E, N};
static const button_event_t vtype_cs_keys[] = {P, P, P, E, N, E, N, N};
static const button_event_t vtype_random_keys[] = {P, P, E, P, E, N, N, N};

static void power_on(uint16_t rx_level, uint16_t tx_level, bool is_marker_shown) {
  fake_iap_reset();
  harness_marker(is_marker_shown);
  if ((rx_level != 0U) || (tx_level != 0U)) {
    progress_fixture_write(PROGRESS_MODE_RECEIVING, RX_WPM, rx_level);
    progress_fixture_add(PROGRESS_MODE_SENDING, TX_WPM, tx_level);
  }
  harness_power_on();
  fake_koch_item_reset();
  harness_set_time(HARNESS_T0);
}

static bool has_no_iap_write(void) { return (fake_iap_command_count(2U) == 0U) && (fake_iap_command_count(3U) == 0U); }

static void run_to_phase(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (guard < 20000U); ++guard) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
  }
}

/* A step that must dirty exactly @p mask, also the pages whose bytes changed. */
static bool step_dirty(button_event_t event, uint8_t mask) {
  bool is_ok;
  harness_mark_frame();
  step(event);
  is_ok = TEST_ASSERT(dirty_is(mask));
  return TEST_ASSERT(dirty_matches_change()) && is_ok;
}

/* Runs @p scenario in a child process with the C start-up values of this process; a failure there fails here. */
static void run_fresh(void (*scenario)(void), const char* name) {
  const unsigned long failures = test_failure_count;
  pid_t pid;
  int status = 0;
  (void)fflush(stdout);
  (void)fflush(stderr);
  pid = fork();
  if (pid == 0) {
    scenario();
    (void)fflush(stdout);
    (void)fflush(stderr);
    _exit((test_failure_count == failures) ? 0 : 1);
  }
  if (!TEST_ASSERT(pid > 0)) {
    return;
  }
  (void)waitpid(pid, &status, 0);
  if (!TEST_ASSERT(WIFEXITED(status) && (WEXITSTATUS(status) == 0))) {
    fprintf(stderr, "fresh run %s failed\n", name);
  }
}

/* ---------- Value setters (the values stay in RAM over a host power-on, so each run sets them all) ---------- */

static const button_event_t chars_learned_keys[] = {P, P, E, P, E, N, N};
static const button_event_t vport_on_keys[] = {P, E, N, E, N};
static const button_event_t vport_off_keys[] = {P, E, P, E, N};

/* Callsigns screen, focus on Start: Mode, Chars and Portable; the focus ends on Start. */
static void cs_config(bool is_tx, bool is_full, bool is_on) {
  if (is_tx) {
    PLAY(mode_tx_keys);
  } else {
    PLAY(mode_rx_keys);
  }
  if (is_full) {
    PLAY(chars_full_keys);
  } else {
    PLAY(chars_learned_keys);
  }
  if (is_on) {
    PLAY(port_on_keys);
  } else {
    PLAY(port_off_keys);
  }
}

/* Vary Speed screen, focus on Start: row 1 to 3 with next to value @p value, back with prev. */
static void vary_set(unsigned row, unsigned value) {
  unsigned index;
  for (index = 0U; index < row; ++index) {
    step(N);
  }
  step(E);
  step(P);
  if (value != 0U) {
    step(N);
  }
  step(E);
  for (index = 0U; index < row; ++index) {
    step(P);
  }
}

/* Vary Speed screen, focus on Start: Mode, Chars, Portable (through Callsigns) and the Content Type. */
static void vary_config(bool is_tx, bool is_full, bool is_callsigns, bool is_on) {
  vary_set(1U, is_tx ? 1U : 0U);
  vary_set(2U, is_full ? 1U : 0U);
  vary_set(3U, 1U);
  if (is_on) {
    PLAY(vport_on_keys);
  } else {
    PLAY(vport_off_keys);
  }
  if (!is_callsigns) {
    vary_set(3U, 0U);
  }
}

/* ---------- Screen probes ---------- */

/* CFGP(m, c, p, f) of 9.13 with @p focus 1 Mode, 2 Chars, 3 Portable or 7 Start; rows 4-6 blank. */
static bool cfgp(const char* mode, const char* chars, const char* port, int focus) {
  const row_text_t title = {0, "Callsigns", true};
  return (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE) &&
         row_matches(0, 0, 127, &title, 1U) && menu_row_is(1, "Mode", mode, focus == 1) &&
         menu_row_is(2, "Chars", chars, focus == 2) && menu_row_is(PORT_ROW, "Portable", port, focus == PORT_ROW) &&
         body_off(4, 6) && ((focus == START) ? start_button() : text_at(7, 10, "Start"));
}

/* VCFGP(m, c, t, l, v, p, f) of 9.13 with @p focus a row 1-6 or 7. */
static bool vcfgp(const char* mode, const char* chars, const char* type, const char* length, const char* vary,
                  const char* port, int focus) {
  const row_text_t title = {0, "Vary Speed", true};
  return (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE) &&
         row_matches(0, 0, 127, &title, 1U) && menu_row_is(1, "Mode", mode, focus == 1) &&
         menu_row_is(2, "Chars", chars, focus == 2) && menu_row_is(3, "Content Type", type, focus == 3) &&
         menu_row_is(4, "Length", length, focus == 4) && menu_row_is(5, "Vary Length", vary, focus == 5) &&
         menu_row_is(VPORT_ROW, "Portable", port, focus == VPORT_ROW) &&
         ((focus == START) ? start_button() : text_at(7, 10, "Start"));
}

static bool is_noslash(void) { return text_at(4, 2, "No slash learned yet") && text_at(5, 2, "Use Full or reach L34"); }

static bool is_nodigit(void) { return text_at(4, 2, "No digit learned yet") && text_at(5, 2, "Use Full or reach L25"); }

/* EDIT(r, 3) of the Portable row: the band x 91-127, the value and the marker that a step can use. */
static bool portable_edit_is(int r, bool is_on) {
  row_text_t texts[3] = {{0, "Portable", false},
                         {is_on ? 21 : 20, is_on ? "On" : "Off", true},
                         {is_on ? 18 : 24, is_on ? "<" : ">", true}};
  int x;
  for (x = 42; x <= 90; ++x) {
    int y;
    for (y = 8 * r; y < 8 * r + 8; ++y) {
      /* V-279: the pixels x 42-90 of the row are off in the edit mode. */
      if (pixel(x, y)) {
        return false;
      }
    }
  }
  return row_matches(r, 91, 127, texts, 3U);
}

/* ---------- Answers ---------- */

static const button_event_t group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

/* The taps down to @p character; with @p mask not 0, the tap that adds the character must dirty exactly @p mask. */
static void pick(char character, uint8_t mask) {
  uint8_t target = 0xFFU;
  uint8_t index;
  unsigned guard;
  for (index = 0U; index < keyboard_count(); ++index) {
    if (keyboard_char(index) == character) {
      target = index;
    }
  }
  if (!TEST_ASSERT(target != 0xFFU)) {
    return;
  }
  for (guard = 0U; guard < KEYBOARD_DEPTH_MAX; ++guard) {
    uint8_t group;
    for (group = 0U; group < KEYBOARD_GROUP_COUNT; ++group) {
      const uint8_t first = keyboard_group_first(group);
      if ((target >= first) && (target < (uint8_t)(first + keyboard_group_size(group)))) {
        break;
      }
    }
    harness_mark_frame();
    step(group_taps[group]);
    if (keyboard_depth() == 0U) {
      if (mask != 0U) {
        TEST_ASSERT(dirty_is(mask));
      }
      return;
    }
  }
}

static void key(keyer_event_t event) {
  fake_keyer_push_event(event);
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_pass();
}

/* The elements of @p character, then the character gap (one pass each). */
static void key_char(char character) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    key((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
  }
  harness_mark_frame();
  key(KEYER_EVENT_CHAR_GAP);
}

/* ---------- Item line ---------- */

static const char* glyph(char character) {
  static char glyphs[QPM_LENGTH_MAX + 1U][2];
  static unsigned next;
  char* text = glyphs[next];
  next = (next + 1U) % (QPM_LENGTH_MAX + 1U);
  text[0] = character;
  text[1] = '\0';
  return text;
}

/* The first @p shown glyphs, the block on @p block (-1: none) with bars on the later slots, or one bar on @p bar. */
static bool line_is(const char* item, unsigned shown, int block, int bar) {
  const unsigned n = (unsigned)strlen(item);
  unsigned k;
  item_expect_reset();
  for (k = 0U; k < shown; ++k) {
    item_expect(ITEM_PART_BIG, qpm_slot_x(n, k), glyph(item[k]));
  }
  if (block >= 0) {
    item_expect(ITEM_PART_BLOCK, qpm_slot_x(n, (unsigned)block), NULL);
    for (k = (unsigned)block + 1U; k < n; ++k) {
      item_expect(ITEM_PART_BAR, qpm_slot_x(n, k), NULL);
    }
  }
  if (bar >= 0) {
    item_expect(ITEM_PART_BAR, qpm_slot_x(n, (unsigned)bar), NULL);
  }
  return item_line_is();
}

/* A start tick whose first item of Full has @p n characters; Vary Speed draws the item speed first. */
static uint16_t tick_for_length(unsigned n, bool is_vary, unsigned top) {
  unsigned tick;
  for (tick = HARNESS_T0 + 100U; tick < 65000U; ++tick) {
    qpm_item_t item;
    qvm_seed((uint16_t)tick);
    if (is_vary) {
      (void)qvm_speed(top);
    }
    if (qpm_portable(FULL, &item) == n) {
      return (uint16_t)tick;
    }
  }
  return 0U;
}

/* PRX(n) or PTX(n) of 9.13: CFG, CHARS FULL, PORT ON (MODE TX), enter on Start at a tick for an item of n chars. */
static void start_portable(bool is_tx, unsigned n, bool is_marker_shown, char* item) {
  const uint16_t tick = tick_for_length(n, false, 0U);
  qpm_item_t expected;
  power_on(0U, 0U, is_marker_shown);
  PLAY(cfg_keys);
  cs_config(is_tx, true, true);
  harness_set_time((uint16_t)(tick - 1U));
  step(E);
  run_to_phase(TRAINING_PHASE_ITEM);
  qvm_seed(tick);
  (void)qpm_portable(FULL, &expected);
  TEST_ASSERT_EQUAL(0, strcmp(expected.text, (const char*)training_item_text()));
  TEST_ASSERT_EQUAL(n, training_item_length());
  memcpy(item, (const char*)training_item_text(), TRAINING_TEXT_SIZE);
}

/*
 * V-268, AC-T98, C-24: PRX(9), PRX(11), PRX(14), RX Attempts 3. Four right picks, then wrong picks to the check, then
 * the retry, then two more wrong answers to the answer state. Each player_start() gets the whole item.
 */
static void test_v268_rx_answers(void) {
  static const unsigned lengths[] = {9U, 11U, 14U};
  unsigned index;
  for (index = 0U; index < 3U; ++index) {
    const unsigned n = lengths[index];
    char item[TRAINING_TEXT_SIZE];
    unsigned k;
    unsigned attempt;
    start_portable(false, n, true, item);
    TEST_ASSERT_EQUAL(0, strcmp(item, fake_player_last_text()));
    for (k = 0U; k < 4U; ++k) {
      pick(item[k], (uint8_t)(PAGE(3) | PAGE(4) | PAGE(7)));
    }
    TEST_ASSERT(line_is(item, 4U, 4, -1));
    for (k = 4U; k + 1U < n; ++k) {
      pick('.', 0U);
    }
    pick('.', (uint8_t)(PAGE(1) | PAGE(3) | PAGE(4) | PAGE(7)));
    TEST_ASSERT(status("Wrong"));
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT(status("Try 2 of 3"));
    TEST_ASSERT(line_is(item, 0U, 0, -1));
    TEST_ASSERT_EQUAL(0, strcmp(item, fake_player_last_text()));
    for (attempt = 0U; attempt < 2U; ++attempt) {
      run_to_phase(TRAINING_PHASE_ITEM);
      for (k = 0U; k < n; ++k) {
        pick((k == 0U) ? '.' : item[k], 0U);
      }
    }
    run_to_phase(TRAINING_PHASE_RESULT);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
    TEST_ASSERT(line_is(item, n, -1, -1));
    TEST_ASSERT(keys("", "", "", "Next"));
    TEST_ASSERT_EQUAL(0, strcmp(item, fake_player_last_text()));
    TEST_ASSERT_EQUAL(n, strlen(fake_player_last_text()));
  }
}

/*
 * V-269: PTX(9), PTX(11), PTX(14), TX Attempts 3. Marker On: the bar on slot 0, on slot 3 after 3 right characters,
 * the wrong character, the retry on slot 0, 5 right characters and a pause too long on slot 5. Marker Off: the bar
 * on slot 0 until the first right character, then none, then on slot 3 at the wrong result (UX-82).
 */
static void test_v269_tx_bar(void) {
  static const unsigned lengths[] = {9U, 11U, 14U};
  unsigned index;
  for (index = 0U; index < 6U; ++index) {
    const unsigned n = lengths[index % 3U];
    const bool is_marker_shown = index < 3U;
    char item[TRAINING_TEXT_SIZE];
    char text[32];
    unsigned k;
    char wrong;
    start_portable(true, n, is_marker_shown, item);
    TEST_ASSERT(line_is(item, n, -1, 0));
    for (k = 0U; k < 3U; ++k) {
      key_char(item[k]);
      if (!is_marker_shown) {
        TEST_ASSERT(line_is(item, n, -1, -1));
      }
    }
    if (is_marker_shown) {
      TEST_ASSERT(line_is(item, n, -1, 3));
    }
    wrong = (item[3] == 'E') ? 'T' : 'E';
    key_char(wrong);
    (void)snprintf(text, sizeof(text), "Wrong: %c", wrong);
    TEST_ASSERT(status(text));
    TEST_ASSERT(line_is(item, n, -1, 3));
    TEST_ASSERT(dirty_is((uint8_t)(PAGE(1) | PAGE(3) | PAGE(4))));
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT(line_is(item, n, -1, 0));
    if (!is_marker_shown) {
      continue;
    }
    for (k = 0U; k < 5U; ++k) {
      key_char(item[k]);
    }
    TEST_ASSERT(line_is(item, n, -1, 5));
    key(KEYER_EVENT_WORD_GAP);
    TEST_ASSERT(status("Wrong: pause too long"));
    TEST_ASSERT(line_is(item, n, -1, 5));
  }
}

/* V-280, F41: PRX(14) and PTX(14): the header, the keys of the whole set, a wrong result, a skip, the end screen. */
static void test_v280_long_sessions(void) {
  char item[TRAINING_TEXT_SIZE];
  unsigned count;
  start_portable(false, 14U, true, item);
  TEST_ASSERT(hdr("RX 32/32 Callsigns   1/20"));
  TEST_ASSERT(keys("A-J", "K-T", "U-3", "4-/"));
  TEST_ASSERT_EQUAL(FULL, keyboard_count());
  for (count = 0U; count < TRAINING_FREE_ITEMS; ++count) {
    run_to_phase(TRAINING_PHASE_ITEM);
    if (training_phase() != TRAINING_PHASE_ITEM) {
      break;
    }
    step(LONG_EVENT(R_TAP));
    step(ENTER_EVENT);
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(text_at(2, 7, "Score 0/20"));
  TEST_ASSERT(ok_button());
  TEST_ASSERT(has_no_iap_write());
  start_portable(true, 14U, true, item);
  TEST_ASSERT(hdr("TX 20/20 Callsigns   1/20"));
  for (count = 0U; count < 14U; ++count) {
    key_char(item[count]);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  TEST_ASSERT_EQUAL(1U, training_score());
  for (count = 1U; count < TRAINING_FREE_ITEMS; ++count) {
    run_to_phase(TRAINING_PHASE_ITEM);
    step(LONG_EVENT(R_TAP));
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(text_at(2, 7, "Score 1/20"));
  TEST_ASSERT(has_no_iap_write());
}

/* AC-T100, V-280: Vary Speed, Callsigns, VPORT ON, VRX(40,40): a 14-character item at its item speed, header, band. */
static void test_v280_vary(void) {
  const uint16_t tick = tick_for_length(14U, true, 40U);
  unsigned speed;
  char band[16];
  qpm_item_t expected;
  power_on(0U, 0U, true);
  (void)settings_set(SETTINGS_ID_RX_WPM, 40U);
  (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 40U);
  PLAY(vcfg_keys);
  vary_config(false, true, true, true);
  TEST_ASSERT(vcfgp("RX", "Full", "Callsigns", "-", "-", "On", START));
  harness_set_time((uint16_t)(tick - 1U));
  step(E);
  qvm_seed(tick);
  speed = qvm_speed(40U);
  (void)qpm_portable(FULL, &expected);
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(training_is_vary_speed());
  TEST_ASSERT_EQUAL(0, strcmp(expected.text, (const char*)training_item_text()));
  TEST_ASSERT_EQUAL(speed, training_item_wpm());
  TEST_ASSERT_EQUAL(speed, fake_player_last_wpm());
  TEST_ASSERT(line_is(expected.text, 0U, 0, -1));
  /* SPEEDBAND(5, w, e) of ui-ux.md 9.11: the Eff. Speed is at most the item speed. */
  (void)snprintf(band, sizeof(band), "%u/%u WPM", speed, (speed < 40U) ? speed : 40U);
  {
    const row_text_t text = {(25 - (int)strlen(band)) / 2, band, true};
    const int x0 = (5 * text.column) - 3;
    const int x1 = (5 * text.column) + (5 * (int)strlen(band)) + 6;
    TEST_ASSERT(row_matches(5, x0, x1, &text, 1U));
  }
}

/* ---------- Configuration screens ---------- */

/* V-270, D-T166 (first entry): the default Off, the four focus places and their dirty pages. */
static void fresh_v270(void) {
  power_on(0U, 0U, true);
  step(N);
  step(N);
  step(E);
  TEST_ASSERT(step_dirty(E, (uint8_t)(PAGE(0) | PAGE(1) | PAGE(2) | PAGE(3) | PAGE(7))));
  TEST_ASSERT(cfgp("RX", "Learned L1", "Off", START));
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(1) | PAGE(7))) && cfgp("RX", "Learned L1", "Off", 1));
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(1) | PAGE(2))) && cfgp("RX", "Learned L1", "Off", 2));
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(2) | PAGE(3))) && cfgp("RX", "Learned L1", "Off", 3));
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(3) | PAGE(7))) && cfgp("RX", "Learned L1", "Off", START));
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(3) | PAGE(7))) && cfgp("RX", "Learned L1", "Off", 3));
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(2) | PAGE(3))) && cfgp("RX", "Learned L1", "Off", 2));
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(1) | PAGE(2))) && cfgp("RX", "Learned L1", "Off", 1));
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(1) | PAGE(7))) && cfgp("RX", "Learned L1", "Off", START));
  TEST_ASSERT_EQUAL(0U, fake_iap_access_count());
}

/* V-271: the Portable edit field, its markers and limits, menu/back, and the other rows unchanged. */
static void test_v271_edit(void) {
  power_on(0U, 0U, true);
  PLAY(cfg_keys);
  cs_config(false, false, false);
  TEST_ASSERT(cfgp("RX", "Learned L1", "Off", START));
  step(P);
  TEST_ASSERT(step_dirty(E, PAGE(3)));
  TEST_ASSERT(portable_edit_is(PORT_ROW, false));
  TEST_ASSERT(step_dirty(P, 0U));
  TEST_ASSERT(step_dirty(N, PAGE(3)) && portable_edit_is(PORT_ROW, true));
  TEST_ASSERT(step_dirty(N, 0U));
  TEST_ASSERT(step_dirty(P, PAGE(3)) && portable_edit_is(PORT_ROW, false));
  TEST_ASSERT(step_dirty(N, PAGE(3)) && portable_edit_is(PORT_ROW, true));
  TEST_ASSERT(menu_row_is(1, "Mode", "RX", false) && menu_row_is(2, "Chars", "Learned L1", false) && body_off(4, 6));
  TEST_ASSERT(step_dirty(B, PAGE(3)) && cfgp("RX", "Learned L1", "On", PORT_ROW));
  step(E);
  step(P);
  step(E);
  TEST_ASSERT(cfgp("RX", "Learned L1", "Off", PORT_ROW));
  TEST_ASSERT(has_no_iap_write());
}

/* V-272, F43, M69: the value over a session, the end screen enter, a leave and a new entry; Vary Speed has its own. */
static void test_v272_value_life(void) {
  unsigned count;
  power_on(0U, 0U, true);
  PLAY(vcfg_keys);
  vary_config(false, false, true, false);
  step(B);
  step(P);
  step(E);
  cs_config(false, true, true);
  step(E);
  TEST_ASSERT(training_is_free() && !training_is_vary_speed());
  for (count = 0U; count < TRAINING_FREE_ITEMS; ++count) {
    run_to_phase(TRAINING_PHASE_ITEM);
    step(LONG_EVENT(R_TAP));
    step(ENTER_EVENT);
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(step_dirty(E, (uint8_t)(PAGE(0) | PAGE(1) | PAGE(2) | PAGE(3) | PAGE(7))));
  TEST_ASSERT(cfgp("RX", "Full", "On", START));
  step(B);
  step(N);
  step(E);
  TEST_ASSERT(vcfgp("RX", "Learned L1", "Callsigns", "-", "-", "Off", START));
  step(B);
  step(P);
  step(E);
  TEST_ASSERT(cfgp("RX", "Full", "On", START));
  harness_pins_for(BUTTON_BIT_MENU, LONG_HOLD_MS);
  harness_pins_for(0U, 40U);
  step(E);
  TEST_ASSERT(cfgp("RX", "Full", "On", START));
  TEST_ASSERT(has_no_iap_write());
}

/* The focus of the Vary Speed screen with Callsigns, rows checked as text. */
static bool vfocus_is(int focus) { return vcfgp("RX", "Learned L1", "Callsigns", "-", "-", "Off", focus); }

/* V-273 (D-T190): the first entry, the six focus places of Random, then Callsigns with presses and holds. */
static void fresh_v273(void) {
  static const int next_places[5] = {1, 2, 3, VPORT_ROW, START};
  static const int prev_places[5] = {VPORT_ROW, 3, 2, 1, START};
  static const uint8_t next_masks[5] = {PAGE(1) | PAGE(7), PAGE(1) | PAGE(2), PAGE(2) | PAGE(3), PAGE(3) | PAGE(6),
                                        PAGE(6) | PAGE(7)};
  static const uint8_t prev_masks[5] = {PAGE(6) | PAGE(7), PAGE(3) | PAGE(6), PAGE(2) | PAGE(3), PAGE(1) | PAGE(2),
                                        PAGE(1) | PAGE(7)};
  static const int random_places[6] = {1, 2, 3, 4, 5, START};
  unsigned index;
  uint16_t start;
  power_on(0U, 0U, true);
  step(N);
  step(N);
  step(E);
  step(N);
  TEST_ASSERT(step_dirty(E, 0xFFU));
  TEST_ASSERT(vcfgp("RX", "Learned L1", "Random", "3", "On", "-", START));
  for (index = 0U; index < 6U; ++index) {
    step(N);
    TEST_ASSERT(vcfgp("RX", "Learned L1", "Random", "3", "On", "-", random_places[index]));
  }
  PLAY(vtype_cs_keys);
  TEST_ASSERT(vfocus_is(START));
  for (index = 0U; index < 5U; ++index) {
    TEST_ASSERT(step_dirty(N, next_masks[index]) && vfocus_is(next_places[index]));
  }
  for (index = 0U; index < 5U; ++index) {
    TEST_ASSERT(step_dirty(P, prev_masks[index]) && vfocus_is(prev_places[index]));
  }
  /* The holds: the press acts after the debounce, the repeats at 400 ms and then every 80 ms, no wrap. */
  harness_run_to((uint16_t)(harness_now + 100U));
  start = harness_now;
  fake_button_pins_set(BUTTON_BIT_NEXT);
  harness_run_to((uint16_t)(start + 60U));
  TEST_ASSERT(vfocus_is(1));
  harness_run_to((uint16_t)(start + 460U));
  TEST_ASSERT(vfocus_is(2));
  harness_run_to((uint16_t)(start + 540U));
  TEST_ASSERT(vfocus_is(3));
  harness_run_to((uint16_t)(start + 620U));
  TEST_ASSERT(vfocus_is(VPORT_ROW));
  harness_run_to((uint16_t)(start + 700U));
  TEST_ASSERT(vfocus_is(START));
  harness_mark_frame();
  harness_run_to((uint16_t)(start + 1000U));
  fake_button_pins_set(0U);
  harness_run_to((uint16_t)(start + 1100U));
  TEST_ASSERT(dirty_is(0U) && vfocus_is(START));
  harness_run_to((uint16_t)(start + 2000U));
  fake_button_pins_set(BUTTON_BIT_PREV);
  harness_run_to((uint16_t)(start + 2060U));
  TEST_ASSERT(vfocus_is(VPORT_ROW));
  harness_run_to((uint16_t)(start + 2460U));
  TEST_ASSERT(vfocus_is(3));
  harness_run_to((uint16_t)(start + 2540U));
  TEST_ASSERT(vfocus_is(2));
  harness_run_to((uint16_t)(start + 2620U));
  TEST_ASSERT(vfocus_is(1));
  harness_mark_frame();
  harness_run_to((uint16_t)(start + 3000U));
  fake_button_pins_set(0U);
  harness_run_to((uint16_t)(start + 3100U));
  TEST_ASSERT(dirty_is(0U) && vfocus_is(1));
}

/* V-274, F42: the Content Type steps with a stored On, the Portable edit of row 6, and a Random session. */
static void test_v274_vary_row(void) {
  unsigned count;
  power_on(0U, 0U, true);
  PLAY(vcfg_keys);
  vary_config(false, false, true, true);
  TEST_ASSERT(vcfgp("RX", "Learned L1", "Callsigns", "-", "-", "On", START));
  step(P);
  step(P);
  step(E);
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6))));
  TEST_ASSERT(menu_row_is(4, "Length", "3", false) && menu_row_is(5, "Vary Length", "On", false) &&
              menu_row_is(VPORT_ROW, "Portable", "-", false));
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6))));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false) && menu_row_is(5, "Vary Length", "-", false) &&
              menu_row_is(VPORT_ROW, "Portable", "On", false));
  step(E);
  step(N);
  TEST_ASSERT(step_dirty(E, PAGE(6)) && portable_edit_is(VPORT_ROW, true));
  TEST_ASSERT(step_dirty(P, PAGE(6)) && portable_edit_is(VPORT_ROW, false));
  TEST_ASSERT(step_dirty(N, PAGE(6)) && portable_edit_is(VPORT_ROW, true));
  step(E);
  step(N);
  /* F42: Random with the stored On gives Random words of K and M; back to Callsigns it shows On. */
  PLAY(vtype_random_keys);
  TEST_ASSERT(vcfgp("RX", "Learned L1", "Random", "3", "On", "-", START));
  step(E);
  TEST_ASSERT(training_is_vary_speed());
  TEST_ASSERT_EQUAL(2U, training_alphabet_count());
  for (count = 0U; count < 5U; ++count) {
    const char* text;
    size_t index;
    run_to_phase(TRAINING_PHASE_ITEM);
    text = (const char*)training_item_text();
    TEST_ASSERT(strlen(text) == 3U);
    for (index = 0U; text[index] != '\0'; ++index) {
      TEST_ASSERT((text[index] == 'K') || (text[index] == 'M'));
    }
    step(LONG_EVENT(R_TAP));
    step(ENTER_EVENT);
  }
  step(LONG_EVENT(B));
  step(E);
  PLAY(vtype_cs_keys);
  TEST_ASSERT(vcfgp("RX", "Learned L1", "Callsigns", "-", "-", "On", START));
}

/*
 * V-275, V-276, F39, F45, M73: the Callsigns start for every RX index 0 to 34 with Portable On and Off. On: the slash
 * message below a count of 24, never the digit message, nothing runs, no EEPROM write. Off: the digit message below a
 * count of 18, else a session of home callsigns of 3 to 6 characters.
 */
static void test_v275_v276_start_rule(void) {
  unsigned level;
  for (level = 0U; level <= 34U; ++level) {
    unsigned value;
    const unsigned count = koch_learned_count((uint16_t)level);
    for (value = 0U; value < 2U; ++value) {
      const bool is_on = value != 0U;
      power_on((uint16_t)level, 0U, true);
      PLAY(cfg_keys);
      cs_config(false, false, is_on);
      if (is_on && (count < 24U)) {
        TEST_ASSERT(step_dirty(E, (uint8_t)(PAGE(4) | PAGE(5))));
        if (!TEST_ASSERT(is_noslash())) {
          fprintf(stderr, "level %u\n", level);
        }
        TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
        TEST_ASSERT_EQUAL(0U, fake_player_call_count());
        TEST_ASSERT_EQUAL(0U, fake_keyer_start_count());
        TEST_ASSERT(has_no_iap_write());
        TEST_ASSERT(step_dirty(E, 0U));
      } else if (!is_on && (count < 18U)) {
        step(E);
        if (!TEST_ASSERT(is_nodigit())) {
          fprintf(stderr, "level %u\n", level);
        }
        TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
      } else {
        unsigned item;
        step(E);
        TEST_ASSERT(training_is_free());
        TEST_ASSERT_EQUAL(count, training_alphabet_count());
        for (item = 0U; item < 3U; ++item) {
          run_to_phase(TRAINING_PHASE_ITEM);
          if (!is_on) {
            TEST_ASSERT((training_item_length() >= 3U) && (training_item_length() <= 6U));
            TEST_ASSERT(strchr((const char*)training_item_text(), '/') == NULL);
          }
          step(LONG_EVENT(R_TAP));
          step(ENTER_EVENT);
        }
        step(LONG_EVENT(B));
      }
    }
  }
  /* V-275: index 24 with On: focus steps keep the message; PORT OFF clears it, then the session starts. */
  power_on(24U, 0U, true);
  PLAY(cfg_keys);
  cs_config(false, false, true);
  step(E);
  TEST_ASSERT(is_noslash() && menu_row_is(1, "Mode", "RX", false) && menu_row_is(2, "Chars", "Learned L25", false) &&
              menu_row_is(PORT_ROW, "Portable", "On", false) && blank_row(6) && start_button());
  step(N);
  step(P);
  TEST_ASSERT(is_noslash());
  step(P);
  step(E);
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5))));
  TEST_ASSERT(body_off(4, 5));
  step(E);
  step(N);
  TEST_ASSERT(cfgp("RX", "Learned L25", "Off", START));
  step(E);
  TEST_ASSERT(hdr("RX 32/32 Callsigns   1/20"));
  /* Full at index 0 with On: a session. */
  power_on(0U, 0U, true);
  PLAY(cfg_keys);
  cs_config(false, true, true);
  step(E);
  TEST_ASSERT(training_is_free());
  TEST_ASSERT_EQUAL(FULL, training_alphabet_count());
}

/* F46, M70, C-26: a blocked start with On, a Portable step to Off clears it, a new start shows the digit text. */
static void test_f46_text_follows_value(void) {
  power_on(10U, 0U, true);
  PLAY(cfg_keys);
  cs_config(false, false, true);
  step(E);
  TEST_ASSERT(is_noslash());
  step(P);
  step(E);
  TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5))));
  TEST_ASSERT(body_off(4, 5));
  step(E);
  step(N);
  step(E);
  TEST_ASSERT(is_nodigit());
  /* And back: a step to On clears the digit message; the next start shows the slash text. */
  step(P);
  step(E);
  TEST_ASSERT(step_dirty(N, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5))));
  TEST_ASSERT(body_off(4, 5));
  step(E);
  step(N);
  step(E);
  TEST_ASSERT(is_noslash());
}

/*
 * V-277: the Vary Speed screen with Callsigns and VPORT ON: index 24 blocks with the slash text in rows 4 and 5 and
 * row 6 in view; a Portable step to Off shows the '-' rows again; index 0 blocks; index 33 starts; Random never
 * blocks.
 */
static void test_v277_vary_message(void) {
  static const uint16_t levels[3] = {24U, 0U, 33U};
  unsigned index;
  for (index = 0U; index < 3U; ++index) {
    power_on(levels[index], 0U, true);
    PLAY(vcfg_keys);
    vary_config(false, false, true, true);
    if (levels[index] == 33U) {
      step(E);
      TEST_ASSERT(training_is_vary_speed());
      TEST_ASSERT_EQUAL(24U, training_alphabet_count());
      continue;
    }
    TEST_ASSERT(step_dirty(E, (uint8_t)(PAGE(4) | PAGE(5))));
    TEST_ASSERT(is_noslash() && menu_row_is(VPORT_ROW, "Portable", "On", false) && start_button());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    if (levels[index] != 24U) {
      continue;
    }
    step(P);
    step(E);
    TEST_ASSERT(step_dirty(P, (uint8_t)(PAGE(4) | PAGE(5) | PAGE(6))));
    TEST_ASSERT(menu_row_is(4, "Length", "-", false) && menu_row_is(5, "Vary Length", "-", false));
    step(E);
    step(N);
    step(E);
    TEST_ASSERT(training_is_vary_speed());
    TEST_ASSERT_EQUAL(18U, training_alphabet_count());
  }
  power_on(24U, 0U, true);
  PLAY(vcfg_keys);
  vary_config(false, false, false, true);
  step(E);
  TEST_ASSERT(training_is_vary_speed());
}

/* V-278: the proof of L34 in both modes and both programs; the mixed run blocks in TX. */
static void test_v278_l34(void) {
  unsigned run;
  for (run = 0U; run < 8U; ++run) {
    const bool is_tx = (run & 1U) != 0U;
    const bool is_vary = (run & 2U) != 0U;
    const uint16_t level = ((run & 4U) != 0U) ? 33U : 32U;
    power_on(is_tx ? 0U : level, is_tx ? level : 0U, true);
    if (is_vary) {
      PLAY(vcfg_keys);
      vary_config(is_tx, false, true, true);
    } else {
      PLAY(cfg_keys);
      cs_config(is_tx, false, true);
    }
    TEST_ASSERT(menu_row_is(2, "Chars", (level == 33U) ? "Learned L34" : "Learned L33", false));
    step(E);
    if (level == 32U) {
      TEST_ASSERT(is_noslash());
      TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    } else {
      TEST_ASSERT(training_is_free());
      TEST_ASSERT_EQUAL(24U, training_alphabet_count());
      TEST_ASSERT_EQUAL(is_tx ? TRAINING_MODE_SENDING : TRAINING_MODE_RECEIVING, training_mode());
    }
  }
  power_on(33U, 32U, true);
  PLAY(cfg_keys);
  cs_config(true, false, true);
  step(E);
  TEST_ASSERT(is_noslash());
}

/* V-279: the longest texts with On, the Portable edit of both screens. */
static void test_v279_longest(void) {
  power_on(65534U, 0U, true);
  PLAY(cfg_keys);
  cs_config(false, false, true);
  TEST_ASSERT(cfgp("RX", "Learned L65535", "On", START));
  step(P);
  step(E);
  TEST_ASSERT(portable_edit_is(PORT_ROW, true));
  step(E);
  step(N);
  step(B);
  step(N);
  step(E);
  vary_config(false, false, true, true);
  step(P);
  step(E);
  TEST_ASSERT(portable_edit_is(VPORT_ROW, true));
}

int main(void) {
  run_fresh(fresh_v270, "V-270");
  run_fresh(fresh_v273, "V-273");
  TEST_RUN(test_v271_edit);
  TEST_RUN(test_v272_value_life);
  TEST_RUN(test_v274_vary_row);
  TEST_RUN(test_v275_v276_start_rule);
  TEST_RUN(test_f46_text_follows_value);
  TEST_RUN(test_v277_vary_message);
  TEST_RUN(test_v278_l34);
  TEST_RUN(test_v279_longest);
  TEST_RUN(test_v268_rx_answers);
  TEST_RUN(test_v269_tx_bar);
  TEST_RUN(test_v280_long_sessions);
  TEST_RUN(test_v280_vary);
  return TEST_FINISH();
}
