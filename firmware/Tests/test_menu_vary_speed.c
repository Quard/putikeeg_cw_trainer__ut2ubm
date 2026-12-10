/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * Free Training and the Vary Speed program at the menu seam (references/internal/training_spec.md sections 24.4 to
 * 24.7 and 24.9, AC-T70 to AC-T73; ui-ux.md sections 5.22 and 9.10, V-235 to V-254). The real menu, buttons, modes,
 * engine, progress, RNG and callsign generator run with a fake keyer, a fake player and fake Koch items.
 *
 * V-247 to V-249 also check the speed band of section 26 (ui-ux.md 9.11, VBAND).
 *
 * AC-T88 and AC-T89 check the default Length of section 27 (D-T155): at a character level it comes from the last word
 * level at or below it.
 *
 * The values of a program stay in C variables until a power-off, and a host power-on keeps them. So the vectors of a
 * first opening after a power-on run in a child process that fork() makes before any test opens Vary Speed.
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
#include "support/training_harness.h"

#define F_MODE 1
#define F_CHARS 2
#define F_TYPE 3
#define F_LENGTH 4
#define F_VARY 5
#define F_PORT 6
#define F_START 7
#define CMD_PROGRAM 2U
#define CMD_ERASE 3U
#define RX_WPM 32U /* the default RX Speed */
#define TX_WPM 20U /* the default TX Speed */
#define ITEMS TRAINING_FREE_ITEMS
/* Row 6 holds the Portable row on every opening (ui-ux.md 5.23.5, V-235 and V-251 of 9.13). */
#define ALL_PAGES 0xFFU
/* Columns of '<' (ui-ux.md 5.22.2, UX-95). */
#define MARK_MODE 19
#define MARK_CHARS 7
#define MARK_TYPE 13
#define MARK_LENGTH 20
#define MARK_VARY 18
#define MARK_PORT 18

static void step(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
}

static void steps(button_event_t event, unsigned count) {
  for (; count > 0U; --count) {
    step(event);
  }
}

/* A step that must dirty exactly @p mask, which is also the set of the pages whose bytes changed. */
static void step_dirty(button_event_t event, uint8_t mask) {
  harness_mark_frame();
  step(event);
  TEST_ASSERT(dirty_matches_change());
  TEST_ASSERT(dirty_is(mask));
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

/* ---------- Navigation ---------- */

/* FTL then next: the Free Training list with the cursor on Vary Speed (VSL). */
static void open_vary_list(void) {
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
}

/* VCFG */
static void open_vary(void) {
  open_vary_list();
  step(BUTTON_EVENT_ENTER);
}

/*
 * From the focus on Start (with Content Type Random for rows 4 and 5): the value of @p row goes to @p value. The
 * focus is on Start again at the end.
 */
static void set_value(int row, unsigned value) {
  const unsigned first = (row == F_LENGTH) ? TRAINING_VARY_LENGTH_MIN : 0U;

  steps(BUTTON_EVENT_NEXT, (unsigned)row);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, KOCH_WORD_LEN_MAX);
  steps(BUTTON_EVENT_NEXT, value - first);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, (unsigned)row);
}

/* Callsigns: Mode RX, Chars Learned and Portable Off, as set_default_values() of test_menu_free_training.c. */
static void reset_callsigns(void) {
  static const button_event_t events[] = {
      BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT,  BUTTON_EVENT_ENTER, BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER,
  };
  size_t index;
  for (index = 0U; index < sizeof(events) / sizeof(events[0]); ++index) {
    step(events[index]);
  }
}

/*
 * VPORT OFF of ui-ux.md 9.13, from the focus on Start with Content Type Callsigns: prev, enter, prev, enter, next.
 * The focus is on Start again at the end.
 */
static void set_vary_portable(bool is_on) {
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(is_on ? BUTTON_EVENT_NEXT : BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
}

/* Vary Speed: RX, Learned, Random, the RX default Length (a Mode step sets it), Vary Length On, Portable Off. */
static void reset_vary(void) {
  open_vary();
  set_value(F_TYPE, 1U);
  set_vary_portable(false);
  set_value(F_TYPE, 0U);
  set_value(F_MODE, 1U);
  set_value(F_MODE, 0U);
  set_value(F_CHARS, 0U);
  set_value(F_VARY, 0U);
}

/* Power-on with an empty EEPROM, or with RX level @p rx at RX Speed and TX level @p tx at TX Speed (EARN). */
static void write_progress(uint16_t rx, uint16_t tx) {
  fake_iap_reset();
  if ((rx != 0U) || (tx != 0U)) {
    progress_fixture_write(PROGRESS_MODE_RECEIVING, RX_WPM, rx);
    progress_fixture_add(PROGRESS_MODE_SENDING, TX_WPM, tx);
  }
}

static void power_on_with(uint16_t rx, uint16_t tx) {
  write_progress(rx, tx);
  harness_power_on();
  reset_callsigns();
  harness_power_on();
  reset_vary();
  harness_power_on();
  fake_koch_item_reset();
}

/* ---------- Probes ---------- */

/* FTLIST (cursor 0) or FTLIST2 (cursor 1). */
static bool is_list_at(unsigned cursor) {
  const row_text_t title = {0, "Free Training", true};
  return row_matches(0, 0, 127, &title, 1U) && menu_row_is(1, "Callsigns", NULL, cursor == 0U) &&
         menu_row_is(2, "Vary Speed", NULL, cursor == 1U) && body_off(3, 7) && (menu_screen() == MENU_SCREEN_LIST) &&
         (menu_node() == MENU_NODE_FREE_TRAINING) && (menu_cursor() == cursor);
}

static bool is_message_shown(void) {
  return text_at(4, 2, "No digit learned yet") && text_at(5, 2, "Use Full or reach L25");
}

/*
 * VCFGP(m, c, t, l, v, p, f) of ui-ux.md 9.13, with VNODIGIT (or VNOSLASH for @p portable "On") in rows 4 and 5
 * when @p has_message. With Random, @p portable is "-".
 */
static bool is_vary_p(const char* mode, const char* chars, const char* type, const char* length, const char* vary,
                      const char* portable, int focus, bool has_message) {
  const row_text_t title = {0, "Vary Speed", true};
  bool is_ok = (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE);
  is_ok = is_ok && row_matches(0, 0, 127, &title, 1U);
  is_ok = is_ok && menu_row_is(1, "Mode", mode, focus == F_MODE);
  is_ok = is_ok && menu_row_is(2, "Chars", chars, focus == F_CHARS);
  is_ok = is_ok && menu_row_is(3, "Content Type", type, focus == F_TYPE);
  if (has_message) {
    is_ok = is_ok && ((strcmp(portable, "On") == 0)
                          ? (text_at(4, 2, "No slash learned yet") && text_at(5, 2, "Use Full or reach L34"))
                          : is_message_shown());
  } else {
    is_ok = is_ok && menu_row_is(4, "Length", length, focus == F_LENGTH);
    is_ok = is_ok && menu_row_is(5, "Vary Length", vary, focus == F_VARY);
  }
  is_ok = is_ok && menu_row_is(6, "Portable", portable, focus == F_PORT);
  return is_ok && ((focus == F_START) ? (start_button() && margins_off()) : text_at(7, 10, "Start"));
}

/* VCFGV(m, c, t, l, v, f) of ui-ux.md 9.13: VCFGP with Portable "-" for Random and "Off" for Callsigns. */
static bool is_vary(const char* mode, const char* chars, const char* type, const char* length, const char* vary,
                    int focus, bool has_message) {
  return is_vary_p(mode, chars, type, length, vary, (strcmp(type, "Random") == 0) ? "-" : "Off", focus, has_message);
}

/* CFGV of the Callsigns program (ui-ux.md 9.13). */
static bool is_callsigns(const char* mode, const char* chars) {
  const row_text_t title = {0, "Callsigns", true};
  return (menu_screen() == MENU_SCREEN_FREE_TRAINING) && row_matches(0, 0, 127, &title, 1U) &&
         menu_row_is(1, "Mode", mode, false) && menu_row_is(2, "Chars", chars, false) &&
         menu_row_is(3, "Portable", "Off", false) && body_off(4, 6) && start_button();
}

/* An edit field with '<' in @p marker and the band from the pixel before it (EDIT of ui-ux.md 9, UX-95). */
static bool edit_row_is(int r, const char* label, const char* value, int marker, bool has_prev, bool has_next) {
  row_text_t texts[4] = {{0, label, false}, {23 - (int)strlen(value), value, true}};
  size_t count = 2U;
  if (has_prev) {
    texts[count].column = marker;
    texts[count].text = "<";
    texts[count].is_inverted = true;
    ++count;
  }
  if (has_next) {
    texts[count].column = 24;
    texts[count].text = ">";
    texts[count].is_inverted = true;
    ++count;
  }
  return row_matches(r, (5 * marker) + 1, 127, texts, count);
}

/* VHDR(m, i): the item speed pair of 24.6 and the program name in columns 9-18. */
static bool vary_header_is(const char* mode, unsigned item, unsigned eff_setting) {
  const unsigned wpm = training_item_wpm();
  const unsigned eff = (eff_setting < wpm) ? eff_setting : wpm;
  char speeds[32];
  char number[16];
  char text[80];

  (void)snprintf(speeds, sizeof(speeds), "%s %u/%u", mode, wpm, eff);
  (void)snprintf(number, sizeof(number), "%u/20", item);
  (void)snprintf(text, sizeof(text), "%-9sVary Speed%*s", speeds, (int)(25U - 19U), number);
  if (!hdr(text)) {
    fprintf(stderr, "header '%s'\n", text);
    return false;
  }
  return true;
}

/* VBAND(m) of ui-ux.md 9.11: "<w>/<e> WPM" inverted and centered in row 5 (RX) or 6 (TX), one blank cell each side. */
static bool vary_band_is(bool is_tx, unsigned eff_setting) {
  const unsigned wpm = training_item_wpm();
  const unsigned eff = (eff_setting < wpm) ? eff_setting : wpm;
  const int r = is_tx ? 6 : 5;
  char text[16];
  row_text_t row_text;
  int length;

  (void)snprintf(text, sizeof(text), "%u/%u WPM", wpm, eff);
  length = (int)strlen(text);
  row_text.column = (25 - length) / 2;
  row_text.text = text;
  row_text.is_inverted = true;
  if (!row_matches(r, (5 * row_text.column) - 3, (5 * row_text.column) + (5 * length) + 6, &row_text, 1U)) {
    fprintf(stderr, "band '%s'\n", text);
    return false;
  }
  return true;
}

static bool has_no_iap_write(void) {
  return (fake_iap_command_count(CMD_PROGRAM) == 0U) && (fake_iap_command_count(CMD_ERASE) == 0U);
}

/* Passes from the next ms until the engine is in @p phase. */
static void run_to_phase(training_phase_t phase) {
  unsigned guard = 0U;
  while ((training_phase() != phase) && (guard < 20000U)) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  }
}

/* ---------- RX answers through the group keyboard ---------- */

static const button_event_t group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

/* Taps the groups that lead to @p character, up to the pick. */
static void pick(char character) {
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
    if (!TEST_ASSERT(group < KEYBOARD_GROUP_COUNT)) {
      return;
    }
    step(group_taps[group]);
    if (keyboard_depth() == 0U) {
      return;
    }
  }
}

/* A character of the set that is not @p character. */
static char other_char(char character) { return (character == 'K') ? 'M' : 'K'; }

/* Picks the item, with a wrong first character when @p is_wrong. Returns the check. */
static training_check_t rx_pick_item(bool is_wrong) {
  char item[TRAINING_TEXT_SIZE];
  uint8_t index;

  memcpy(item, training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    pick(((index == 0U) && is_wrong) ? other_char(item[0]) : item[index]);
  }
  return training_last_check();
}

/* The current RX item: right at once, or a full wrong answer first, then right. */
static void rx_answer(bool is_wrong_first) {
  run_to_phase(TRAINING_PHASE_ITEM);
  if (is_wrong_first) {
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, rx_pick_item(true));
    run_to_phase(TRAINING_PHASE_ITEM);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, rx_pick_item(false));
}

/* ---------- TX answers through the fake keyer ---------- */

static void drain(void) {
  unsigned guard = 0U;
  do {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  } while ((fake_keyer_pending_count() != 0U) && (guard < 100U));
}

/* The elements of @p character, then a CHAR_GAP. */
static void key_char(char character) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;

  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    fake_keyer_push_event((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
    drain();
  }
  fake_keyer_push_event(KEYER_EVENT_CHAR_GAP);
  drain();
}

static void tx_answer(void) {
  char item[TRAINING_TEXT_SIZE];
  uint8_t index;

  run_to_phase(TRAINING_PHASE_ITEM);
  memcpy(item, training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    key_char(item[index]);
  }
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
}

/* ---------- First openings (fresh processes) ---------- */

/* V-235: the first opening, the separate Callsigns screen, and the list cursor. */
static void fresh_v235_open(void) {
  fake_iap_reset();
  harness_power_on();
  open_vary_list();
  TEST_ASSERT(is_list_at(1U));
  step_dirty(BUTTON_EVENT_ENTER, ALL_PAGES);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_START, false));
  TEST_ASSERT_EQUAL(0U, fake_player_start_count());
  TEST_ASSERT_EQUAL(0U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(0U, fake_sidetone_call_count());
  TEST_ASSERT_EQUAL(0U, fake_iap_access_count());
  step(BUTTON_EVENT_MENU);
  TEST_ASSERT(is_list_at(1U));
  step(BUTTON_EVENT_PREV);
  TEST_ASSERT(is_list_at(0U));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_callsigns("RX", "Learned L1"));
  step(BUTTON_EVENT_MENU);
  TEST_ASSERT(is_list_at(0U));
}

/* V-242, FT-14 (2): each Mode step sets the default Length of the new mode, also with Content Type Callsigns. */
static void fresh_v242_mode_resets_length(void) {
  write_progress(14U, 0U);
  harness_power_on();
  open_vary();
  TEST_ASSERT(is_vary("RX", "Learned L15", "Random", "4", "On", F_START, false));
  set_value(F_LENGTH, 7U);
  TEST_ASSERT(menu_row_is(4, "Length", "7", false));
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2) | PAGE(4)));
  TEST_ASSERT(edit_row_is(1, "Mode", "TX", MARK_MODE, true, false));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L1", false));
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(1) | PAGE(2) | PAGE(4)));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L15", false));
  TEST_ASSERT(menu_row_is(4, "Length", "4", false));
  step_dirty(BUTTON_EVENT_ENTER, PAGE(1));
  step(BUTTON_EVENT_PREV);
  set_value(F_TYPE, 1U);
  TEST_ASSERT(is_vary("RX", "Learned L15", "Callsigns", "-", "-", F_START, false));
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2)));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_PREV);
  set_value(F_TYPE, 0U);
  TEST_ASSERT(is_vary("TX", "Learned L1", "Random", "3", "On", F_START, false));
}

/* V-243, FT-14 (D-T155): the default Length at the first opening for one RX level and Max Word Length. */
static uint16_t fresh_level;
static uint8_t fresh_max_word_len;
static const char* fresh_length;
static const char* fresh_chars;

static void fresh_v243_default_length(void) {
  write_progress(fresh_level, 0U);
  harness_power_on();
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, fresh_max_word_len);
  open_vary();
  if (!TEST_ASSERT(is_vary("RX", fresh_chars, "Random", fresh_length, "On", F_START, false))) {
    fprintf(stderr, "level %u max word length %u\n", (unsigned)fresh_level, (unsigned)fresh_max_word_len);
  }
}

static void run_v243(uint16_t level, uint8_t max_word_len, const char* chars, const char* length) {
  fresh_level = level;
  fresh_max_word_len = max_word_len;
  fresh_chars = chars;
  fresh_length = length;
  run_fresh(fresh_v243_default_length, "V-243");
}

/* V-243, last run: RX index 0 gives 3, a Mode step to TX at index 20 gives the TX default. */
static void fresh_v243_tx_default(void) {
  fake_iap_reset();
  progress_fixture_write(PROGRESS_MODE_SENDING, TX_WPM, 20U);
  harness_power_on();
  open_vary();
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
  set_value(F_MODE, 1U);
  if (!TEST_ASSERT(menu_row_is(4, "Length", "5", false))) {
    fprintf(stderr, "TX word length %u\n", (unsigned)koch_word_length(20U, 5U));
  }
}

/* V-245 run 1, UX-97: the message in rows 4 and 5, its clear by a Content Type step, and Random never blocks. */
static void fresh_v245_message(void) {
  fake_iap_reset();
  harness_power_on();
  open_vary();
  set_value(F_TYPE, 1U);
  step_dirty(BUTTON_EVENT_ENTER, (uint8_t)(PAGE(4) | PAGE(5)));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_START, true));
  TEST_ASSERT_EQUAL(0U, fake_player_start_count());
  TEST_ASSERT_EQUAL(0U, fake_keyer_start_count());
  step_dirty(BUTTON_EVENT_ENTER, 0U);
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(6) | PAGE(7)));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_PORT, true));
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(6)));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_TYPE, true));
  step_dirty(BUTTON_EVENT_ENTER, PAGE(3));
  TEST_ASSERT(edit_row_is(3, "Content Type", "Callsigns", MARK_TYPE, true, false));
  TEST_ASSERT(is_message_shown());
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6)));
  TEST_ASSERT(menu_row_is(6, "Portable", "-", false));
  TEST_ASSERT(edit_row_is(3, "Content Type", "Random", MARK_TYPE, false, true));
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
  TEST_ASSERT(menu_row_is(5, "Vary Length", "On", false));
  step_dirty(BUTTON_EVENT_ENTER, PAGE(3));
  steps(BUTTON_EVENT_NEXT, 3U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_START, false));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT(vary_header_is("RX", 1U, RX_WPM));
  TEST_ASSERT(keys("K", "M", "", ""));
}

/* V-245 run 2: a Mode step clears the message, and TX index 0 blocks too. */
static void fresh_v245_mode_clears(void) {
  fake_iap_reset();
  harness_power_on();
  open_vary();
  set_value(F_TYPE, 1U);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(4) | PAGE(5)));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L1", false));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false));
  TEST_ASSERT(menu_row_is(5, "Vary Length", "-", false));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_PREV);
  step_dirty(BUTTON_EVENT_ENTER, (uint8_t)(PAGE(4) | PAGE(5)));
  TEST_ASSERT(is_vary("TX", "Learned L1", "Callsigns", "-", "-", F_START, true));
}

/* V-245 run 3: a Chars step to Full clears the message, and the callsign session starts. */
static void fresh_v245_full_starts(void) {
  fake_iap_reset();
  harness_power_on();
  open_vary();
  set_value(F_TYPE, 1U);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_NEXT, 2U);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(2) | PAGE(4) | PAGE(5)));
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, 2U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  TEST_ASSERT(training_is_vary_speed());
  TEST_ASSERT(vary_header_is("RX", 1U, RX_WPM));
  TEST_ASSERT_EQUAL(KOCH_WORD_ALPHABET_MAX, keyboard_count());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT((training_item_length() >= 3U) && (training_item_length() <= 6U));
}

/* ---------- Default Length at a character level (training_spec.md section 27) ---------- */

typedef struct {
  uint16_t level;
  uint8_t max_word_len;
  uint8_t length;
} length_vector_t;

/* AC-T88: the vectors of 27.5, with the default Length of D-T155. */
static const length_vector_t length_vectors[] = {
    {0U, 8U, 3U},  {1U, 8U, 3U},  {2U, 8U, 3U},  {3U, 8U, 3U},  {12U, 8U, 3U}, {14U, 8U, 4U}, {15U, 8U, 4U},
    {16U, 4U, 4U}, {29U, 8U, 6U}, {30U, 8U, 6U}, {31U, 8U, 6U}, {30U, 4U, 4U}, {30U, 5U, 5U}, {31U, 7U, 6U},
    {32U, 8U, 7U}, {61U, 8U, 8U}, {61U, 5U, 5U}, {62U, 8U, 8U}, {63U, 8U, 8U}, {63U, 4U, 4U}, {65535U, 8U, 8U},
};
#define LENGTH_VECTOR_COUNT (sizeof(length_vectors) / sizeof(length_vectors[0]))

static void learned_text(char* text, size_t size, uint16_t level) {
  (void)snprintf(text, size, "Learned L%u", (unsigned)koch_shown_level(level));
}

/* VCFGV with Random and Vary Length On, focus on Start, for @p level and @p length. */
static bool is_vary_default(const char* mode, uint16_t level, uint8_t length) {
  char chars[24];
  char value[4];

  learned_text(chars, sizeof(chars), level);
  (void)snprintf(value, sizeof(value), "%u", (unsigned)length);
  return is_vary(mode, chars, "Random", value, "On", F_START, false);
}

/* Power-on with RX level @p rx and TX level @p tx, Max Word Length @p max_word_len, then the first opening. */
static void open_first(uint16_t rx, uint16_t tx, uint8_t max_word_len) {
  write_progress(rx, tx);
  harness_power_on();
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, max_word_len);
  open_vary();
}

/* From the focus on Start: edit mode on Mode. */
static void edit_mode(void) {
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
}

static const length_vector_t* fresh_vector;

/* AC-T88 in RX: the first opening shows the default of the RX level. */
static void fresh_t88_rx_default(void) {
  open_first(fresh_vector->level, 0U, fresh_vector->max_word_len);
  if (!TEST_ASSERT(is_vary_default("RX", fresh_vector->level, fresh_vector->length))) {
    fprintf(stderr, "RX level %u max word length %u\n", (unsigned)fresh_vector->level,
            (unsigned)fresh_vector->max_word_len);
  }
}

static void run_t88_rx(void) {
  size_t index;

  for (index = 0U; index < LENGTH_VECTOR_COUNT; ++index) {
    fresh_vector = &length_vectors[index];
    run_fresh(fresh_t88_rx_default, "AC-T88 RX");
  }
}

/* AC-T89 (1), the user report: RX index 29 and TX index 30 both give 6, so a Mode step leaves row 4 as it is. */
static void fresh_t89_user_report(void) {
  open_first(29U, 30U, 8U);
  TEST_ASSERT(is_vary_default("RX", 29U, 6U));
  edit_mode();
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2)));
  TEST_ASSERT(edit_row_is(1, "Mode", "TX", MARK_MODE, true, false));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L31", false));
  TEST_ASSERT(menu_row_is(4, "Length", "6", false));
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(1) | PAGE(2)));
  TEST_ASSERT(edit_row_is(1, "Mode", "RX", MARK_MODE, false, true));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L30", false));
  TEST_ASSERT(menu_row_is(4, "Length", "6", false));
}

/* AC-T89 (2): RX index 0 gives 3, TX index 30 gives 6, and each Mode step rewrites row 4. */
static void fresh_t89_mode_steps(void) {
  open_first(0U, 30U, 8U);
  TEST_ASSERT(is_vary_default("RX", 0U, 3U));
  edit_mode();
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(1) | PAGE(2) | PAGE(4)));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L31", false));
  TEST_ASSERT(menu_row_is(4, "Length", "6", false));
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(1) | PAGE(2) | PAGE(4)));
  TEST_ASSERT(menu_row_is(2, "Chars", "Learned L1", false));
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
}

/* AC-T89 (3): a Mode step replaces the user value 8 with the TX default. */
static void fresh_t89_user_value_lost(void) {
  open_first(0U, 30U, 8U);
  set_value(F_LENGTH, 8U);
  TEST_ASSERT(menu_row_is(4, "Length", "8", false));
  set_value(F_MODE, 1U);
  TEST_ASSERT(is_vary_default("TX", 30U, 6U));
}

/* AC-T89 (4), D-T156: with Content Type Callsigns, the Mode step sets the hidden Length too. */
static void fresh_t89_callsigns(void) {
  open_first(0U, 30U, 8U);
  set_value(F_TYPE, 1U);
  set_value(F_MODE, 1U);
  TEST_ASSERT(is_vary("TX", "Learned L31", "Callsigns", "-", "-", F_START, false));
  set_value(F_TYPE, 0U);
  TEST_ASSERT(is_vary_default("TX", 30U, 6U));
}

/* AC-T89 (5): Max Word Length 4 clamps both character levels to 4. */
static void fresh_t89_max_word_len_4(void) {
  open_first(30U, 31U, 4U);
  TEST_ASSERT(is_vary_default("RX", 30U, 4U));
  set_value(F_MODE, 1U);
  TEST_ASSERT(is_vary_default("TX", 31U, 4U));
}

/* AC-T89 (6), R-T27: a later Max Word Length change waits for the next Mode step. */
static void fresh_t89_max_word_len_later(void) {
  open_first(30U, 0U, 8U);
  TEST_ASSERT(is_vary_default("RX", 30U, 6U));
  step(BUTTON_EVENT_MENU);
  TEST_ASSERT(is_list_at(1U));
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, 4U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_vary_default("RX", 30U, 6U));
  set_value(F_MODE, 1U);
  TEST_ASSERT(is_vary_default("TX", 0U, 3U));
  set_value(F_MODE, 0U);
  TEST_ASSERT(is_vary_default("RX", 30U, 4U));
}

/* AC-T89 (7), FT-18: enter on the end screen keeps the default 6, also after a Max Word Length change. */
static void fresh_t89_end_enter(void) {
  unsigned item;

  open_first(30U, 0U, 8U);
  set_value(F_CHARS, 1U);
  TEST_ASSERT(is_vary("RX", "Full", "Random", "6", "On", F_START, false));
  step(BUTTON_EVENT_ENTER);
  for (item = 1U; item <= ITEMS; ++item) {
    rx_answer(false);
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(ok_button());
  (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, 4U);
  step_dirty(BUTTON_EVENT_ENTER, ALL_PAGES);
  TEST_ASSERT(is_vary("RX", "Full", "Random", "6", "On", F_START, false));
  TEST_ASSERT(has_no_iap_write());
}

/* ---------- Scenarios ---------- */

/* AC-T72 (1), D-T106: the Free Training node holds Callsigns, then Vary Speed. The item speed starts at 5 WPM. */
static void test_tree(void) {
  const menu_node_t MEM_CODE* free_node = &menu_nodes[MENU_NODE_FREE_TRAINING];

  TEST_ASSERT_EQUAL(2U, free_node->item_count);
  TEST_ASSERT_EQUAL(0, strcmp(free_node->items[1].label, "Vary Speed"));
  TEST_ASSERT_EQUAL(MENU_KIND_MODE, free_node->items[1].kind);
  TEST_ASSERT_EQUAL(MENU_MODE_VARY_SPEED, free_node->items[1].target);
  TEST_ASSERT_EQUAL(TRAINING_VARY_WPM_MIN, settings_min(SETTINGS_ID_RX_WPM));
  TEST_ASSERT_EQUAL(TRAINING_VARY_WPM_MIN, settings_min(SETTINGS_ID_TX_WPM));
}

/* V-236, UX-99: the six focus places and their pages. */
static void test_v236_focus(void) {
  static const int places[] = {F_MODE, F_CHARS, F_TYPE, F_LENGTH, F_VARY, F_START};
  static const uint8_t next_pages[] = {PAGE(1) | PAGE(7), PAGE(1) | PAGE(2), PAGE(2) | PAGE(3),
                                       PAGE(3) | PAGE(4), PAGE(4) | PAGE(5), PAGE(5) | PAGE(7)};
  size_t index;

  power_on_with(0U, 0U);
  open_vary();
  for (index = 0U; index < 6U; ++index) {
    step_dirty(BUTTON_EVENT_NEXT, next_pages[index]);
    TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", places[index], false));
  }
  for (index = 6U; index > 0U; --index) {
    step_dirty(BUTTON_EVENT_PREV, next_pages[index - 1U]);
    TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", (index >= 2U) ? places[index - 2U] : F_START, false));
  }
}

/* V-237: a repeat walks the places and stops at Start or Mode. */
static void test_v237_repeat(void) {
  power_on_with(0U, 0U);
  open_vary();
  step(BUTTON_EVENT_NEXT);
  harness_pins_for(BUTTON_BIT_NEXT, 750U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_START, false));
  harness_mark_frame();
  harness_pins_for(BUTTON_BIT_NEXT, 400U);
  harness_pins_for(0U, 1000U);
  TEST_ASSERT(dirty_is(0U));
  harness_pins_for(BUTTON_BIT_PREV, 1100U);
  harness_pins_for(0U, 100U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_MODE, false));
}

/* V-238, V-239, UX-94, UX-95: the Content Type edit field, the '-' rows and the focus skip. */
static void test_v238_v239_content_type(void) {
  power_on_with(0U, 0U);
  open_vary();
  steps(BUTTON_EVENT_NEXT, 3U);
  step_dirty(BUTTON_EVENT_ENTER, PAGE(3));
  TEST_ASSERT(edit_row_is(3, "Content Type", "Random", MARK_TYPE, false, true));
  step_dirty(BUTTON_EVENT_PREV, 0U);
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6)));
  TEST_ASSERT(edit_row_is(3, "Content Type", "Callsigns", MARK_TYPE, true, false));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false));
  TEST_ASSERT(menu_row_is(5, "Vary Length", "-", false));
  TEST_ASSERT(menu_row_is(6, "Portable", "Off", false));
  step_dirty(BUTTON_EVENT_NEXT, 0U);
  step_dirty(BUTTON_EVENT_ENTER, PAGE(3));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_TYPE, false));
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(3) | PAGE(6)));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_PORT, false));
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(6)));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_TYPE, false));
  /* V-239 of 9.13 (the Callsigns part of V-273): five places, and a repeat never reaches rows 4 and 5. */
  steps(BUTTON_EVENT_PREV, 3U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_START, false));
  harness_pins_for(BUTTON_BIT_NEXT, 1000U);
  harness_pins_for(0U, 100U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_START, false));
  harness_pins_for(BUTTON_BIT_PREV, 1000U);
  harness_pins_for(0U, 100U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Callsigns", "-", "-", F_MODE, false));
  step(BUTTON_EVENT_PREV);
  steps(BUTTON_EVENT_NEXT, 3U);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6)));
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_PREV, 3U);
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_START, false));
}

/* V-240, FT-16: Length steps 3..8 with no wrap, and only row 4 changes. */
static void test_v240_length(void) {
  static const char* const values[] = {"3", "4", "5", "6", "7", "8"};
  unsigned index;

  power_on_with(0U, 0U);
  open_vary();
  steps(BUTTON_EVENT_PREV, 2U);
  step_dirty(BUTTON_EVENT_ENTER, PAGE(4));
  TEST_ASSERT(edit_row_is(4, "Length", "3", MARK_LENGTH, false, true));
  step_dirty(BUTTON_EVENT_PREV, 0U);
  for (index = 1U; index < 6U; ++index) {
    step_dirty(BUTTON_EVENT_NEXT, PAGE(4));
    TEST_ASSERT(edit_row_is(4, "Length", values[index], MARK_LENGTH, true, index < 5U));
  }
  step_dirty(BUTTON_EVENT_NEXT, 0U);
  harness_pins_for(BUTTON_BIT_PREV, 1000U);
  harness_pins_for(0U, 100U);
  TEST_ASSERT(edit_row_is(4, "Length", "3", MARK_LENGTH, false, true));
  step_dirty(BUTTON_EVENT_ENTER, PAGE(4));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "On", F_LENGTH, false));
}

/* V-241: Vary Length On, then Off; menu/back ends edit mode and keeps the screen. */
static void test_v241_vary_length(void) {
  power_on_with(0U, 0U);
  open_vary();
  step(BUTTON_EVENT_PREV);
  step_dirty(BUTTON_EVENT_ENTER, PAGE(5));
  TEST_ASSERT(edit_row_is(5, "Vary Length", "On", MARK_VARY, false, true));
  step_dirty(BUTTON_EVENT_NEXT, PAGE(5));
  TEST_ASSERT(edit_row_is(5, "Vary Length", "Off", MARK_VARY, true, false));
  step_dirty(BUTTON_EVENT_NEXT, 0U);
  step_dirty(BUTTON_EVENT_PREV, PAGE(5));
  step_dirty(BUTTON_EVENT_NEXT, PAGE(5));
  step_dirty(BUTTON_EVENT_MENU, PAGE(5));
  TEST_ASSERT(is_vary("RX", "Learned L1", "Random", "3", "Off", F_VARY, false));
  TEST_ASSERT_EQUAL(0U, fake_iap_access_count());
}

/* V-244, FT-13: the values of the two programs are separate and stay after a leave. */
static void test_v244_values_kept(void) {
  power_on_with(0U, 0U);
  open_vary();
  set_value(F_MODE, 1U);
  set_value(F_CHARS, 1U);
  set_value(F_LENGTH, 6U);
  set_value(F_VARY, 1U);
  step(BUTTON_EVENT_MENU);
  TEST_ASSERT(is_list_at(1U));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_vary("TX", "Full", "Random", "6", "Off", F_START, false));
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_callsigns("RX", "Learned L1"));
  /* MODE TX of the Callsigns screen. */
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  steps(BUTTON_EVENT_NEXT, 2U);
  step(BUTTON_EVENT_MENU);
  TEST_ASSERT(is_list_at(0U));
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_vary("TX", "Full", "Random", "6", "Off", F_START, false));
  set_value(F_TYPE, 1U);
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_vary("TX", "Full", "Callsigns", "-", "-", F_START, false));
  TEST_ASSERT(has_no_iap_write());
}

/* V-246, D-T112: index 23 blocks with Callsigns and starts with Random; index 24 starts. Both modes. */
static void check_learned_edge(bool is_tx, uint16_t level, bool has_callsigns, bool is_started) {
  power_on_with(is_tx ? 0U : level, is_tx ? level : 0U);
  open_vary();
  if (is_tx) {
    set_value(F_MODE, 1U);
  }
  if (has_callsigns) {
    set_value(F_TYPE, 1U);
  }
  step(BUTTON_EVENT_ENTER);
  if (!TEST_ASSERT_EQUAL(is_started ? TRAINING_PHASE_GAP : TRAINING_PHASE_IDLE, training_phase())) {
    fprintf(stderr, "tx %d level %u callsigns %d\n", (int)is_tx, (unsigned)level, (int)has_callsigns);
  }
  if (!is_started) {
    TEST_ASSERT(is_message_shown());
  }
}

static void test_v246_learned_edge(void) {
  bool is_tx;

  for (is_tx = false;; is_tx = true) {
    check_learned_edge(is_tx, 23U, true, false);
    check_learned_edge(is_tx, 24U, true, true);
    check_learned_edge(is_tx, 23U, false, true);
    if (is_tx) {
      break;
    }
  }
}

/* V-247, F10, AC-T70 (4), AC-T73: top speed 5 gives every item at 5 WPM; the free end screen; no progress write. */
static void test_v247_rx_top_5(void) {
  unsigned item;

  power_on_with(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 5U);
  open_vary();
  set_value(F_CHARS, 1U);
  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT(hdr("RX 5/5   Vary Speed  1/20"));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(2, 4));
  TEST_ASSERT(vary_band_is(false, 5U));
  TEST_ASSERT_EQUAL(KOCH_WORD_ALPHABET_MAX, keyboard_count());
  harness_run_to(HARNESS_T0 + TRAINING_START_MS);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
  TEST_ASSERT_EQUAL(1U, fake_player_start_count());
  TEST_ASSERT_EQUAL(5U, fake_player_last_wpm());
  TEST_ASSERT_EQUAL(5U, fake_player_last_eff_wpm());
  TEST_ASSERT_EQUAL(3U, training_item_length());
  for (item = 1U; item <= ITEMS; ++item) {
    rx_answer(item > 17U);
    TEST_ASSERT_EQUAL(5U, fake_player_last_wpm());
    if (item == 11U) {
      run_to_phase(TRAINING_PHASE_GAP);
      TEST_ASSERT(hdr("RX 5/5   Vary Speed 12/20"));
    }
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(hdr("RX 5/5   Vary Speed 20/20"));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(text_at(2, 7, "Score 17/20"));
  TEST_ASSERT(body_off(3, 6));
  TEST_ASSERT(ok_button());
  TEST_ASSERT(has_no_iap_write());
  TEST_ASSERT_EQUAL(0U, fake_koch_item_count());
}

/*
 * V-248, F11, AC-T70 (1) and (2): each play of an item, its retry and its replay, uses the item speed and RX Eff.
 * Speed 10; the header and the band show the pair from the GAP before the item to the next GAP.
 */
static void test_v248_rx_item_speed(void) {
  unsigned item;
  size_t first_call;
  uint8_t wpm;
  uint8_t pages_0_5[2U * LCD_WIDTH];

  power_on_with(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 10U);
  open_vary();
  set_value(F_CHARS, 1U);
  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  memcpy(pages_0_5, lcd_fb_page(0U), LCD_WIDTH);
  memcpy(&pages_0_5[LCD_WIDTH], lcd_fb_page(5U), LCD_WIDTH);
  for (item = 1U; item <= ITEMS; ++item) {
    TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
    TEST_ASSERT(vary_header_is("RX", item, 10U));
    TEST_ASSERT(vary_band_is(false, 10U));
    wpm = training_item_wpm();
    TEST_ASSERT((wpm >= TRAINING_VARY_WPM_MIN) && (wpm <= 50U));
    first_call = fake_player_start_count();
    run_to_phase(TRAINING_PHASE_ITEM);
    if (item == 1U) {
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, rx_pick_item(true));
      run_to_phase(TRAINING_PHASE_ITEM);
      step(LONG_EVENT(BUTTON_EVENT_ENTER));
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, rx_pick_item(false));
    TEST_ASSERT(vary_header_is("RX", item, 10U));
    TEST_ASSERT(vary_band_is(false, 10U));
    if (item == 1U) {
      TEST_ASSERT_EQUAL(0, memcmp(pages_0_5, lcd_fb_page(0U), LCD_WIDTH));
      TEST_ASSERT_EQUAL(0, memcmp(&pages_0_5[LCD_WIDTH], lcd_fb_page(5U), LCD_WIDTH));
    }
    TEST_ASSERT_EQUAL(wpm, training_item_wpm());
    TEST_ASSERT_EQUAL((item == 1U) ? 3U : 1U, fake_player_start_count() - first_call);
    TEST_ASSERT_EQUAL(wpm, fake_player_last_wpm());
    TEST_ASSERT_EQUAL(10U, fake_player_last_eff_wpm());
    if (item < ITEMS) {
      run_to_phase(TRAINING_PHASE_GAP);
      TEST_ASSERT(body_off(1, 4));
      TEST_ASSERT(vary_band_is(false, 10U));
    }
  }
  run_to_phase(TRAINING_PHASE_END);
}

/* V-249, AC-T71 (1): the keyer starts at the session start and at each GAP with the item speed, not at a retry. */
static void test_v249_tx_keyer_restart(void) {
  unsigned item;
  size_t starts;
  char item_text[TRAINING_TEXT_SIZE];

  power_on_with(0U, 0U);
  open_vary();
  set_value(F_MODE, 1U);
  set_value(F_CHARS, 1U);
  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(1U, fake_keyer_start_count());
  TEST_ASSERT(body_off(7, 7));
  for (item = 1U; item <= 3U; ++item) {
    TEST_ASSERT(vary_header_is("TX", item, TX_WPM));
    TEST_ASSERT(vary_band_is(true, TX_WPM));
    TEST_ASSERT_EQUAL(item, fake_keyer_start_count());
    TEST_ASSERT_EQUAL(training_item_wpm(), fake_keyer_last_wpm());
    TEST_ASSERT_EQUAL(TX_WPM, fake_keyer_last_eff_wpm());
    starts = fake_keyer_start_count();
    if (item == 1U) {
      run_to_phase(TRAINING_PHASE_ITEM);
      memcpy(item_text, training_item_text(), sizeof(item_text));
      key_char(other_char(item_text[0]));
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
      run_to_phase(TRAINING_PHASE_ITEM);
      TEST_ASSERT_EQUAL(starts, fake_keyer_start_count());
      TEST_ASSERT(vary_header_is("TX", item, TX_WPM));
      TEST_ASSERT(vary_band_is(true, TX_WPM));
    }
    tx_answer();
    run_to_phase(TRAINING_PHASE_GAP);
  }
}

/* V-250, V-251, AC-T70 (4): Length 8 with Vary Length Off gives 8 slots; enter on the end screen keeps the values. */
static void test_v250_v251_length_8(void) {
  unsigned item;

  power_on_with(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  open_vary();
  set_value(F_CHARS, 1U);
  set_value(F_LENGTH, 8U);
  set_value(F_VARY, 1U);
  step(BUTTON_EVENT_ENTER);
  for (item = 1U; item <= ITEMS; ++item) {
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(8U, training_item_length());
    rx_answer(false);
  }
  run_to_phase(TRAINING_PHASE_END);
  TEST_ASSERT(vary_header_is("RX", ITEMS, settings_get(SETTINGS_ID_RX_EFF_WPM)));
  TEST_ASSERT(text_at(2, 7, "Score 20/20"));
  TEST_ASSERT(ok_button());
  TEST_ASSERT(has_no_iap_write());
  step_dirty(BUTTON_EVENT_PREV, 0U);
  step_dirty(BUTTON_EVENT_NEXT, 0U);
  step_dirty(BUTTON_EVENT_ENTER, ALL_PAGES);
  TEST_ASSERT(is_vary("RX", "Full", "Random", "8", "Off", F_START, false));
  TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
}

/* V-251 run 2, V-252, AC-T72 (6): menu/back and a long menu/back open the list with the cursor on Vary Speed. */
static void test_v252_leave(void) {
  unsigned state;

  for (state = 0U; state < 5U; ++state) {
    power_on_with(0U, 0U);
    open_vary();
    set_value(F_CHARS, 1U);
    if (state == 1U) {
      steps(BUTTON_EVENT_NEXT, 3U);
      step(BUTTON_EVENT_ENTER);
    } else if (state >= 2U) {
      step(BUTTON_EVENT_ENTER);
      if (state >= 3U) {
        run_to_phase(TRAINING_PHASE_ITEM);
      }
      if (state == 4U) {
        unsigned item;
        for (item = 1U; item <= ITEMS; ++item) {
          rx_answer(false);
        }
        run_to_phase(TRAINING_PHASE_END);
      }
    }
    step(LONG_EVENT(BUTTON_EVENT_MENU));
    if (!TEST_ASSERT(is_list_at(1U))) {
      fprintf(stderr, "state %u\n", state);
    }
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    TEST_ASSERT(!fake_player_is_running());
    step(BUTTON_EVENT_ENTER);
    TEST_ASSERT(is_vary("RX", "Full", "Random", "3", "On", F_START, false));
    step(BUTTON_EVENT_MENU);
    TEST_ASSERT(is_list_at(1U));
  }
  TEST_ASSERT(has_no_iap_write());
}

/* V-253, F15, M32: after Vary Speed, Callsigns and Receiving run at fixed speeds with their own headers. */
static void test_v253_after_vary(void) {
  power_on_with(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 50U);
  open_vary();
  set_value(F_CHARS, 1U);
  step(BUTTON_EVENT_ENTER);
  rx_answer(false);
  rx_answer(false);
  run_to_phase(TRAINING_PHASE_ITEM);
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  /* CHARS FULL of the Callsigns screen (ui-ux.md 9.13). */
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(hdr("RX 50/50 Callsigns   1/20"));
  TEST_ASSERT(!training_is_vary_speed());
  rx_answer(false);
  TEST_ASSERT_EQUAL(50U, fake_player_last_wpm());
  TEST_ASSERT_EQUAL(50U, fake_player_last_eff_wpm());
  rx_answer(false);
  TEST_ASSERT_EQUAL(50U, fake_player_last_wpm());
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_MENU);
  steps(BUTTON_EVENT_PREV, 2U);
  fake_koch_item_push("K");
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_SCREEN_RECEIVING, menu_screen());
  TEST_ASSERT(hdr("RX 50/50 L1          1/50"));
}

/* V-254: the longest texts stay inside the 25 columns, with the Chars edit field of fw 14. */
static void test_v254_longest(void) {
  char length[4];

  power_on_with(65534U, 0U);
  (void)snprintf(length, sizeof(length), "%u",
                 (unsigned)koch_word_length(65534U, (uint8_t)settings_get(SETTINGS_ID_MAX_WORD_LEN)));
  open_vary();
  TEST_ASSERT(is_vary("RX", "Learned L65535", "Random", length, "On", F_START, false));
  steps(BUTTON_EVENT_NEXT, 2U);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(edit_row_is(2, "Chars", "Learned L65535", MARK_CHARS, false, true));
}

/* AC-T88 in TX: the TX level at TX Speed, then a Mode step to TX, shows the default of the TX level. */
static void test_t88_tx_default(void) {
  size_t index;

  for (index = 0U; index < LENGTH_VECTOR_COUNT; ++index) {
    const length_vector_t* const vector = &length_vectors[index];

    power_on_with(0U, vector->level);
    (void)settings_set(SETTINGS_ID_MAX_WORD_LEN, vector->max_word_len);
    open_vary();
    set_value(F_MODE, 1U);
    if (!TEST_ASSERT(is_vary_default("TX", vector->level, vector->length))) {
      fprintf(stderr, "TX level %u max word length %u\n", (unsigned)vector->level, (unsigned)vector->max_word_len);
    }
  }
}

/*
 * UX-99, C-1: a random walk on the Vary Speed screen. After each event, exactly the pages whose bytes changed are
 * dirty, and the frame equals a full render of the same state.
 */
static void test_config_walk(void) {
  static const button_event_t events[] = {
      BUTTON_EVENT_PREV,
      BUTTON_EVENT_NEXT,
      BUTTON_EVENT_ENTER,
      BUTTON_EVENT_MENU,
      REPEAT_EVENT(BUTTON_EVENT_PREV),
      REPEAT_EVENT(BUTTON_EVENT_NEXT),
      LONG_EVENT(BUTTON_EVENT_PREV),
      LONG_EVENT(BUTTON_EVENT_NEXT),
  };
  static uint8_t incremental[LCD_PAGE_COUNT * LCD_WIDTH];
  unsigned walk_step;
  unsigned seed = 91U;
  uint8_t page;

  power_on_with(0U, 0U);
  open_vary();
  for (walk_step = 0U; walk_step < 4000U; ++walk_step) {
    seed = (seed * 1103515245U) + 12345U;
    harness_mark_frame();
    step(events[(seed >> 16) % (sizeof(events) / sizeof(events[0]))]);
    if (menu_screen() != MENU_SCREEN_FREE_TRAINING) {
      step(BUTTON_EVENT_ENTER);
      continue;
    }
    if (training_phase() != TRAINING_PHASE_IDLE) {
      step(LONG_EVENT(BUTTON_EVENT_MENU));
      step(BUTTON_EVENT_ENTER);
      continue;
    }
    TEST_ASSERT(dirty_matches_change());
    for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
      memcpy(&incremental[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
    }
    menu_render();
    for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
      if (!TEST_ASSERT_EQUAL(0, memcmp(&incremental[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH))) {
        fprintf(stderr, "walk step %u page %u\n", walk_step, (unsigned)page);
      }
    }
  }
  TEST_ASSERT(has_no_iap_write());
}

int main(void) {
  /* First: the fresh runs need a parent that never opened Vary Speed. */
  run_fresh(fresh_v235_open, "V-235");
  run_fresh(fresh_v242_mode_resets_length, "V-242");
  run_v243(0U, 5U, "Learned L1", "3");
  run_v243(2U, 5U, "Learned L3", "3");
  run_v243(14U, 5U, "Learned L15", "4");
  run_v243(29U, 5U, "Learned L30", "5");
  run_v243(29U, 8U, "Learned L30", "6");
  run_v243(65534U, 8U, "Learned L65535", "8");
  run_v243(65534U, 4U, "Learned L65535", "4");
  run_fresh(fresh_v243_tx_default, "V-243 TX");
  run_fresh(fresh_v245_message, "V-245 run 1");
  run_fresh(fresh_v245_mode_clears, "V-245 run 2");
  run_fresh(fresh_v245_full_starts, "V-245 run 3");
  run_t88_rx();
  run_fresh(fresh_t89_user_report, "AC-T89 (1)");
  run_fresh(fresh_t89_mode_steps, "AC-T89 (2)");
  run_fresh(fresh_t89_user_value_lost, "AC-T89 (3)");
  run_fresh(fresh_t89_callsigns, "AC-T89 (4)");
  run_fresh(fresh_t89_max_word_len_4, "AC-T89 (5)");
  run_fresh(fresh_t89_max_word_len_later, "AC-T89 (6)");
  run_fresh(fresh_t89_end_enter, "AC-T89 (7)");
  TEST_RUN(test_tree);
  TEST_RUN(test_v236_focus);
  TEST_RUN(test_v237_repeat);
  TEST_RUN(test_v238_v239_content_type);
  TEST_RUN(test_v240_length);
  TEST_RUN(test_v241_vary_length);
  TEST_RUN(test_v244_values_kept);
  TEST_RUN(test_v246_learned_edge);
  TEST_RUN(test_v247_rx_top_5);
  TEST_RUN(test_v248_rx_item_speed);
  TEST_RUN(test_v249_tx_keyer_restart);
  TEST_RUN(test_v250_v251_length_8);
  TEST_RUN(test_v252_leave);
  TEST_RUN(test_v253_after_vary);
  TEST_RUN(test_v254_longest);
  TEST_RUN(test_t88_tx_default);
  TEST_RUN(test_config_walk);
  return TEST_FINISH();
}
