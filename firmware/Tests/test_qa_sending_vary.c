/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA scenarios of Sending Vary Speed sessions through the menu (references/internal/training_spec.md sections 24.4,
 * 24.6, 24.9 and 24.11: AC-T71, AC-T72 (6) for TX, AC-T73, F10, F14, F15, F16 at the mode, mutants M21 to M23;
 * ui-ux.md 5.22.5 and 9.10: V-249). The real menu, buttons, modes, engine, RNG and callsign generator run with a fake
 * keyer and player. The tracker of qa/qa_vary_nav.h predicts each item and each item speed from the seed and checks
 * each header and each keyer_start(): one at the session start, one in the pass of each GAP, none at a retry.
 * test_qa_keyer_restart.c checks the restart in the real keyer (F16: a held contact; the new dit and word space).
 */

#include "qa/qa_vary_nav.h"

#define LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))

#define ANSWER_RIGHT 0U
#define ANSWER_WRONG_ONCE 1U   /* a wrong first character, then the item at the retry */
#define ANSWER_SKIP 2U         /* the long next skip in ITEM */
#define ANSWER_WRONG_THRICE 3U /* three wrong attempts (FAILED), or unlimited: five, then right */
#define ANSWER_PAUSE 4U        /* a word space after the first character of a word: the pause error, then right */
#define ANSWER_KINDS 5U

/* Answers the current item in the way of @p kind. Returns true when the item scores. */
static bool tx_answer(uint8_t kind) {
  unsigned attempt;
  if (!qvn_run_to(TRAINING_PHASE_ITEM)) {
    return false;
  }
  if (kind == ANSWER_SKIP) {
    qvn_input(LONG_EVENT(R_TAP));
    TEST_ASSERT(training_is_skipped());
    return false;
  }
  if (kind == ANSWER_WRONG_THRICE) {
    for (attempt = 0U; attempt < 5U; ++attempt) {
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      qvn_tx_key_text(true);
      if (training_last_check() == TRAINING_CHECK_FAILED) {
        return false;
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    }
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    qvn_tx_key_text(false);
    return false;
  }
  if ((kind == ANSWER_PAUSE) && (training_item_length() > 1U)) {
    qvn_key_char(training_item_text()[0]);
    qvn_key_event(KEYER_EVENT_WORD_GAP, false);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    TEST_ASSERT(status("Wrong: pause too long"));
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
  } else if (kind != ANSWER_RIGHT) {
    qvn_tx_key_text(true);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
  }
  qvn_tx_key_text(false);
  return TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check()) && (kind == ANSWER_RIGHT);
}

/* Enter disabled while @p is_disabled: a P3.2 closure for one probe gives no menu event. */
static bool enter_gives_event(void) {
  bool has_enter = false;
  uint16_t elapsed;
  fake_button_pins_set(BUTTON_BIT_ENTER);
  for (elapsed = 0U; elapsed < QVN_PROBE_MS; ++elapsed) {
    button_event_t event;
    harness_set_time((uint16_t)(harness_now + 1U));
    fake_tick_set_now(harness_now);
    for (event = buttons_poll(); event != BUTTON_EVENT_NONE; event = buttons_poll()) {
      has_enter = has_enter || (BUTTON_EVENT_CODE(event) == BUTTON_EVENT_ENTER);
    }
  }
  fake_button_pins_set(0U);
  for (elapsed = 0U; elapsed < QVN_PROBE_MS; ++elapsed) {
    harness_set_time((uint16_t)(harness_now + 1U));
    fake_tick_set_now(harness_now);
    while (buttons_poll() != BUTTON_EVENT_NONE) {
    }
  }
  return has_enter;
}

/* ---------- Scenarios ---------- */

/*
 * AC-T71 (1), (3), (4), V-249, M21, M22: TX Speed 40, TX Eff. Speed 12, Full, Random Length 6 with Vary Length,
 * then Callsigns content; 3 attempts and unlimited. Every answer kind, with the pause error. One keyer_start() at
 * the start and one in each GAP (20 in all) with the item speed and 12, none at a retry; every header shows the item
 * pair. END stops the keyer once and enables enter.
 */
static void test_model_sessions(void) {
  unsigned run;
  for (run = 0U; run < 4U; ++run) {
    const bool is_callsigns = run >= 2U;
    uint8_t kinds[QVM_ITEMS];
    unsigned item;
    unsigned score = 0U;
    size_t stops;
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_TX_WPM, 40U);
    (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 12U);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, (run & 1U));
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, (run & 1U));
    qvn_open_vary();
    qvn_configure(true, true, is_callsigns, 6U, false);
    for (item = 0U; item < QVM_ITEMS; ++item) {
      kinds[item] = (uint8_t)((item + run) % ANSWER_KINDS);
    }
    qvn_start((uint16_t)(HARNESS_T0 + 11U * run), qvn_shape(is_callsigns, 6U, false), KOCH_WORD_ALPHABET_MAX);
    TEST_ASSERT(!enter_gives_event());
    for (item = 0U; item < QVM_ITEMS; ++item) {
      if (tx_answer(kinds[item])) {
        ++score;
      }
      TEST_ASSERT(fake_keyer_is_running());
    }
    stops = fake_keyer_stop_count();
    TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
    TEST_ASSERT_EQUAL(stops + 1U, fake_keyer_stop_count());
    TEST_ASSERT(!fake_keyer_is_running());
    TEST_ASSERT_EQUAL(score, training_score());
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
    TEST_ASSERT_EQUAL(20U, fake_keyer_start_count());
    TEST_ASSERT_EQUAL(19U, qvn.gap_restarts);
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
    TEST_ASSERT(qvn.header_checks >= 40U);
    TEST_ASSERT(qvn_header_is_model());
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT(enter_gives_event());
  }
}

/*
 * AC-T71 (2), F16 at the mode, M23: a character keyed in RESULT whose CHAR_GAP the restart loses (the real keyer
 * clears its queue) sets the drop flag. The restart clears it, so the first character of the next item counts. The
 * same with a half-keyed character in ITEM that the long next skip ends, and with elements in the pause after the
 * restart (dropped with their CHAR_GAP, D-T15).
 */
static void test_lost_char_gap_at_the_restart(void) {
  unsigned item;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 25U);
  qvn_open_vary();
  qvn_configure(true, true, false, 4U, true);
  qvn_start(HARNESS_T0, qvn_shape(false, 4U, true), KOCH_WORD_ALPHABET_MAX);
  for (item = 0U; item < 9U; ++item) {
    unsigned starts;
    (void)tx_answer(ANSWER_RIGHT);
    TEST_ASSERT_EQUAL(TRAINING_PHASE_RESULT, training_phase());
    starts = (unsigned)fake_keyer_start_count();
    if (item % 3U == 0U) {
      /* Elements in RESULT; their CHAR_GAP never comes. */
      qvn_key_event(KEYER_EVENT_DAH, false);
      qvn_key_event(KEYER_EVENT_DIT, false);
    }
    (void)qvn_run_to(TRAINING_PHASE_GAP);
    TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
    if (item % 3U == 1U) {
      /* Elements in the pause after the restart, with their CHAR_GAP: dropped, and the flag ends. */
      qvn_key_event(KEYER_EVENT_DIT, false);
      qvn_key_event(KEYER_EVENT_CHAR_GAP, false);
    }
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    qvn_key_char(training_item_text()[0]);
    TEST_ASSERT_EQUAL(1U, training_answer_length());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
    if (item % 3U == 2U) {
      /* A half-keyed second character, then the skip: the next item starts clean after its GAP. */
      qvn_key_event(KEYER_EVENT_DIT, true);
      qvn_input(LONG_EVENT(R_TAP));
      TEST_ASSERT(training_is_skipped());
      (void)qvn_run_to(TRAINING_PHASE_GAP);
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      qvn_key_char(training_item_text()[0]);
      TEST_ASSERT_EQUAL(1U, training_answer_length());
      ++item;
    }
    {
      size_t index;
      char text[TRAINING_TEXT_SIZE];
      memcpy(text, (const char*)training_item_text(), sizeof(text));
      for (index = 1U; text[index] != '\0'; ++index) {
        qvn_key_char(text[index]);
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    }
  }
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
}

/* F10 for TX: TX Speed 5 and Eff. Speed 5: the header 5/5, every keyer_start() at 5 and 5. */
static void test_top_speed_5(void) {
  unsigned item;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 5U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 5U);
  qvn_open_vary();
  qvn_configure(true, true, false, 3U, false);
  qvn_start(HARNESS_T0, qvn_shape(false, 3U, false), KOCH_WORD_ALPHABET_MAX);
  TEST_ASSERT(hdr("TX 5/5   Vary Speed  1/20"));
  TEST_ASSERT(body_off(1, 5));
  /* ui-ux.md 9.11 (training_spec.md AC-T87 (1)): SPEEDBAND(6,5,5), "5/5 WPM" inverted from cell 9, x 42-86. */
  {
    const row_text_t band = {9, "5/5 WPM", true};
    TEST_ASSERT(row_matches(6, 42, 86, &band, 1U) && pixel(42, 52) && pixel(86, 52) && !pixel(41, 52) &&
                !pixel(87, 52));
  }
  TEST_ASSERT(body_off(7, 7));
  for (item = 0U; item < QVM_ITEMS; ++item) {
    (void)tx_answer(ANSWER_RIGHT);
    TEST_ASSERT_EQUAL(5U, fake_keyer_last_wpm());
    TEST_ASSERT_EQUAL(5U, fake_keyer_last_eff_wpm());
  }
  TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
  TEST_ASSERT(hdr("TX 5/5   Vary Speed 20/20"));
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
}

/*
 * F14 for TX, V-252: a long menu/back in the start pause, ITEM while keying, a Wrong result, the FAILED result, the
 * pause between items and the end screen. The keyer stops once (not at the end screen, where it already stopped),
 * enter is enabled, the list shows the cursor on Vary Speed, no IAP write, and a new entry shows the kept values.
 */
static void test_long_back_every_phase(void) {
  unsigned state;
  for (state = 0U; state < 6U; ++state) {
    size_t stops;
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_TX_WPM, 22U);
    qvn_open_vary();
    qvn_configure(true, true, false, 5U, true);
    qvn_start(HARNESS_T0, qvn_shape(false, 5U, true), KOCH_WORD_ALPHABET_MAX);
    if ((state >= 1U) && (state <= 4U)) {
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      qvn_key_event(KEYER_EVENT_DIT, true);
    }
    if (state == 2U) {
      qvn_key_event(KEYER_EVENT_CHAR_GAP, false);
      if (training_last_check() != TRAINING_CHECK_WRONG) {
        qvn_tx_key_text(true);
      }
    } else if (state == 3U) {
      unsigned attempt;
      qvn_key_event(KEYER_EVENT_CHAR_GAP, false);
      for (attempt = 0U; (attempt < 3U) && (training_last_check() != TRAINING_CHECK_FAILED); ++attempt) {
        (void)qvn_run_to(TRAINING_PHASE_ITEM);
        qvn_tx_key_text(true);
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
    } else if (state == 4U) {
      qvn_key_event(KEYER_EVENT_CHAR_GAP, false);
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      (void)tx_answer(ANSWER_RIGHT);
      (void)qvn_run_to(TRAINING_PHASE_GAP);
    } else if (state == 5U) {
      unsigned item;
      for (item = 0U; item < QVM_ITEMS; ++item) {
        (void)tx_answer(ANSWER_RIGHT);
      }
      (void)qvn_run_to(TRAINING_PHASE_END);
    }
    stops = fake_keyer_stop_count();
    harness_pins_for(BUTTON_BIT_MENU, LONG_HOLD_MS);
    TEST_ASSERT(qvn_is_list_at(1U));
    TEST_ASSERT_EQUAL(stops + ((state == 5U) ? 0U : 1U), fake_keyer_stop_count());
    harness_pins_for(0U, QVN_PROBE_MS);
    TEST_ASSERT(!fake_keyer_is_running());
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT(qvn_is_leave_clean());
    TEST_ASSERT_EQUAL(MENU_SCREEN_FREE_TRAINING, menu_screen());
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    TEST_ASSERT(menu_row_is(1, "Mode", "TX", false) && menu_row_is(4, "Length", "5", false) &&
                menu_row_is(5, "Vary Length", "Off", false));
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  }
}

/*
 * AC-T71 (1), D-T118, F15, M22, M28, M32: a Callsigns program session and a Koch session after a Vary Speed session
 * each start the keyer exactly once, at TX Speed and TX Eff. Speed, and never in a GAP.
 */
static void test_callsigns_and_koch_after_vary(void) {
  unsigned item;
  size_t starts;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_TX_WPM, 30U);
  (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 18U);
  qvn_open_vary();
  qvn_configure(true, true, false, 3U, true);
  qvn_start(HARNESS_T0, qvn_shape(false, 3U, true), KOCH_WORD_ALPHABET_MAX);
  (void)tx_answer(ANSWER_RIGHT);
  (void)tx_answer(ANSWER_RIGHT);
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
  TEST_ASSERT(qvn_is_list_at(1U));
  /* The Callsigns program: Mode TX, Chars Full. Portable is between Chars and Start (ui-ux.md 5.23.2). */
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_NEXT);
  starts = fake_keyer_start_count();
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(training_is_free());
  TEST_ASSERT(!training_is_vary_speed());
  TEST_ASSERT(hdr("TX 30/18 Callsigns   1/20"));
  TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(30U, fake_keyer_last_wpm());
  TEST_ASSERT_EQUAL(18U, fake_keyer_last_eff_wpm());
  for (item = 0U; item < QVM_ITEMS; ++item) {
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(30U, training_item_wpm());
    qvn_tx_key_text(false);
  }
  (void)qvn_run_to(TRAINING_PHASE_END);
  TEST_ASSERT(hdr("TX 30/18 Callsigns  20/20"));
  TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT(qvn_is_list_at(0U));
  qvn_step(BUTTON_EVENT_MENU);
  qvn_step(BUTTON_EVENT_PREV);
  TEST_ASSERT_EQUAL(1U, menu_cursor());
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_SCREEN_SENDING, menu_screen());
  TEST_ASSERT(hdr("TX 30/18 L1          1/50"));
  TEST_ASSERT(!training_is_vary_speed());
  starts = fake_keyer_start_count();
  {
    unsigned index;
    for (index = 0U; index < 60U; ++index) {
      fake_koch_item_push("K");
    }
  }
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
  TEST_ASSERT_EQUAL(30U, fake_keyer_last_wpm());
  for (item = 0U; item < 5U; ++item) {
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(30U, training_item_wpm());
    qvn_key_char('K');
    (void)qvn_run_to(TRAINING_PHASE_GAP);
  }
  TEST_ASSERT_EQUAL(starts + 1U, fake_keyer_start_count());
}

/* AC-T73 for TX: sessions of both content types keep every level and write nothing. */
static void test_progress_kept(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    unsigned item;
    qvn_power_on(30U, 40U);
    qvn_open_vary();
    qvn_configure(true, false, run == 1U, 8U, false);
    qvn_start((uint16_t)(HARNESS_T0 + run), qvn_shape(run == 1U, 8U, false), koch_learned_count(40U));
    for (item = 0U; item < QVM_ITEMS; ++item) {
      (void)tx_answer(ANSWER_RIGHT);
    }
    TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT_EQUAL(30U, progress_level(PROGRESS_MODE_RECEIVING, 32U));
    TEST_ASSERT_EQUAL(40U, progress_level(PROGRESS_MODE_SENDING, 20U));
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  }
}

int main(void) {
  TEST_RUN(test_model_sessions);
  TEST_RUN(test_lost_char_gap_at_the_restart);
  TEST_RUN(test_top_speed_5);
  TEST_RUN(test_long_back_every_phase);
  TEST_RUN(test_callsigns_and_koch_after_vary);
  TEST_RUN(test_progress_kept);
  return TEST_FINISH();
}
