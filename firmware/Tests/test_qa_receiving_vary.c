/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA scenarios of Receiving Vary Speed sessions through the menu (references/internal/training_spec.md sections 24.4,
 * 24.6, 24.9 and 24.11: AC-T70, AC-T72 (4) to (6) for RX, AC-T73, F10 to F12, F14, F15, F19, mutants M20, M21, M28
 * and M32; ui-ux.md 5.22.5, 5.22.6 and 9.10: V-247, V-248, V-250, V-251, V-253). The real menu, buttons, modes,
 * engine, RNG, keyboard and callsign generator run with a fake player, keyer and Koch item source. The tracker of
 * qa/qa_vary_nav.h predicts each item and each item speed from the seed (the tick of the Start press) and checks
 * every header and every player_start().
 */

#include "qa/qa_vary_nav.h"

#define RX_WPM_DEFAULT 32U
#define LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))

#define ANSWER_RIGHT 0U
#define ANSWER_WRONG_REPLAY 1U /* wrong, a long enter replay in the retry, then right */
#define ANSWER_SKIP_REPLAY 2U  /* the long next skip, a long enter answer replay, then the enter tap */
#define ANSWER_WRONG_THRICE 3U /* three wrong answers, then the enter tap in the answer state */
#define ANSWER_KINDS 4U

/* Answers the current item (phase ITEM) in the way of @p kind. */
static void rx_answer(uint8_t kind) {
  unsigned attempt;
  size_t starts;
  if (!qvn_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  if (kind == ANSWER_SKIP_REPLAY) {
    qvn_act(LONG_EVENT(R_TAP));
    TEST_ASSERT(training_is_skipped());
    starts = fake_player_start_count();
    qvn_act(LONG_EVENT(ENTER_EVENT));
    TEST_ASSERT_EQUAL(starts + 1U, fake_player_start_count());
    qvn_act(ENTER_EVENT);
    return;
  }
  if (kind == ANSWER_WRONG_THRICE) {
    for (attempt = 0U; attempt < TRAINING_ATTEMPTS; ++attempt) {
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      qvn_rx_pick_text(true);
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_FAILED, training_last_check());
    TEST_ASSERT(status("Wrong. The answer is:"));
    starts = fake_player_start_count();
    qvn_act(LONG_EVENT(ENTER_EVENT));
    TEST_ASSERT_EQUAL(starts + 1U, fake_player_start_count());
    qvn_act(ENTER_EVENT);
    return;
  }
  if (kind == ANSWER_WRONG_REPLAY) {
    qvn_rx_pick_text(true);
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    starts = fake_player_start_count();
    qvn_act(LONG_EVENT(ENTER_EVENT));
    TEST_ASSERT_EQUAL(starts + 1U, fake_player_start_count());
  }
  qvn_rx_pick_text(false);
  TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
}

/* A session started with qvn_start(): 20 items with the answers of @p kinds (NULL: all right), to the end screen. */
static unsigned rx_session(const uint8_t* kinds) {
  unsigned item;
  unsigned score = 0U;
  for (item = 0U; item < QVM_ITEMS; ++item) {
    const uint8_t kind = (kinds != NULL) ? kinds[item] : ANSWER_RIGHT;
    rx_answer(kind);
    score += (kind == ANSWER_RIGHT) ? 1U : 0U;
  }
  (void)qvn_run_to(TRAINING_PHASE_END);
  TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
  TEST_ASSERT_EQUAL(score, training_score());
  return score;
}

static bool end_screen_has(unsigned score) {
  char text[16];
  (void)snprintf(text, sizeof(text), "Score %u/20", score);
  return status(NULL) && text_at(2, 7, text) && body_off(3, 6) && ok_button();
}

/*
 * VCFGV of 9.10 with the focus on Start, rows checked as text (the pixel vectors are in test_qa_menu_vary_speed.c).
 * VCFGV is VCFGP of 9.13: row 6 holds Portable, '-' with Random and Off with Callsigns.
 */
static bool is_vary_config(const char* mode, const char* chars, const char* type, const char* length,
                           const char* vary) {
  const row_text_t title = {0, "Vary Speed", true};
  const char* portable = (strcmp(type, "Random") == 0) ? "-" : "Off";
  return (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE) &&
         row_matches(0, 0, 127, &title, 1U) && menu_row_is(1, "Mode", mode, false) &&
         menu_row_is(2, "Chars", chars, false) && menu_row_is(3, "Content Type", type, false) &&
         menu_row_is(4, "Length", length, false) && menu_row_is(5, "Vary Length", vary, false) &&
         menu_row_is(6, "Portable", portable, false) && start_button();
}

/* A blank cell of the title bar: every pixel of cell (0, @p column) is on (inverted). */
static bool cell_is_title_blank(int column) {
  int x;
  int y;
  for (y = 0; y < 8; ++y) {
    for (x = 2 + 5 * column; x < 7 + 5 * column; ++x) {
      if (!pixel(x, y)) {
        return false;
      }
    }
  }
  return true;
}

/* ---------- Scenarios ---------- */

/*
 * AC-T70 (1) to (4), F11, V-248, M20, M21: RX Speed 50, RX Eff. Speed 10, Full, Random Length 5 with Vary Length.
 * Every answer kind: retries with a replay, skips with an answer replay, the answer state. Every item and speed
 * equals the model; every player_start() has the item speed and 10; every header shows <w>/min(10, w). Items at or
 * below 10 WPM show <w>/<w>. The end screen and enter: the Vary Speed screen with the same values.
 */
static void test_model_session_with_every_answer(void) {
  uint8_t kinds[QVM_ITEMS];
  unsigned seen_low = 0U;
  unsigned seen_high = 0U;
  unsigned run;

  for (run = 0U; run < 3U; ++run) {
    unsigned item;
    unsigned score;
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
    (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 10U);
    qvn_open_vary();
    qvn_configure(false, true, false, 5U, false);
    TEST_ASSERT(is_vary_config("RX", "Full", "Random", "5", "On"));
    for (item = 0U; item < QVM_ITEMS; ++item) {
      kinds[item] = (uint8_t)((item + run) % ANSWER_KINDS);
    }
    qvn_start((uint16_t)(HARNESS_T0 + 17U * run), qvn_shape(false, 5U, false), KOCH_WORD_ALPHABET_MAX);
    for (item = 0U; item < QVM_ITEMS; ++item) {
      rx_answer(kinds[item]);
      if (qvn.model.speed <= 10U) {
        ++seen_low;
      } else {
        ++seen_high;
      }
      TEST_ASSERT((qvn.model.speed >= 5U) && (qvn.model.speed <= 50U));
    }
    TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
    score = training_score();
    TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
    TEST_ASSERT(end_screen_has(score));
    TEST_ASSERT(qvn_header_is_model());
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
    TEST_ASSERT_EQUAL(0U, fake_koch_item_count());
    /* Every play: 20 items, 5 retry plays, 5 + 5 replays in the retries and answer states, 5 FAILED answer plays. */
    TEST_ASSERT(qvn.player_checks >= 20U);
    qvn_step(BUTTON_EVENT_ENTER);
    TEST_ASSERT(is_vary_config("RX", "Full", "Random", "5", "On"));
  }
  printf("F11: %u items at or below 10 WPM, %u above\n", seen_low, seen_high);
  TEST_ASSERT(seen_low > 0U);
  TEST_ASSERT(seen_high > 0U);
}

/* AC-T70, AC-T68 (6) through the mode: Callsigns content, RX Speed 35 and Eff. Speed 35, both Chars values. */
static void test_callsigns_content(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    qvn_power_on(24U, 0U);
    (void)settings_set(SETTINGS_ID_RX_WPM, 32U);
    qvn_open_vary();
    qvn_configure(false, run == 1U, true, 6U, false);
    TEST_ASSERT(is_vary_config("RX", (run == 1U) ? "Full" : "Learned L25", "Callsigns", "-", "-"));
    qvn_start((uint16_t)(HARNESS_T0 + 3U * run), QVM_SHAPE_CALLSIGNS,
              (run == 1U) ? KOCH_WORD_ALPHABET_MAX : koch_learned_count(24U));
    TEST_ASSERT_EQUAL((run == 1U) ? KOCH_WORD_ALPHABET_MAX : koch_learned_count(24U), keyboard_count());
    (void)rx_session(NULL);
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
    TEST_ASSERT(end_screen_has(20U));
    TEST_ASSERT(qvn_has_no_iap_write());
  }
}

/* F10, V-247: RX Speed 5 and Eff. Speed 5: every item and every play at 5 WPM, the header 5/5, no message. */
static void test_top_speed_5(void) {
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 5U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 5U);
  TEST_ASSERT_EQUAL(5U, settings_get(SETTINGS_ID_RX_EFF_WPM));
  qvn_open_vary();
  qvn_configure(false, true, false, 3U, false);
  qvn_start(HARNESS_T0, qvn_shape(false, 3U, false), KOCH_WORD_ALPHABET_MAX);
  TEST_ASSERT(hdr("RX 5/5   Vary Speed  1/20"));
  TEST_ASSERT(status(NULL));
  TEST_ASSERT(body_off(2, 4));
  /* V-247, ui-ux.md 9.11 (training_spec.md AC-T87 (1)): SPEEDBAND(5,5,5), "5/5 WPM" inverted from cell 9, x 42-86. */
  {
    const row_text_t band = {9, "5/5 WPM", true};
    TEST_ASSERT(row_matches(5, 42, 86, &band, 1U) && pixel(42, 44) && pixel(86, 44) && !pixel(41, 44) &&
                !pixel(87, 44));
  }
  (void)rx_session(NULL);
  TEST_ASSERT(hdr("RX 5/5   Vary Speed 20/20"));
  TEST_ASSERT(end_screen_has(20U));
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  TEST_ASSERT_EQUAL(5U, fake_player_last_wpm());
  TEST_ASSERT_EQUAL(5U, fake_player_last_eff_wpm());
  TEST_ASSERT(qvn_has_no_iap_write());
}

/*
 * V-250 with a seed: RX Speed and Eff. Speed 50, Full, Length 8, Vary Length Off, all items right. The test searches
 * the Start tick for which the model gives 50 WPM to item 20 (the session runs, and the tracker proves the model
 * at each step). Then: 8 slots at the x of 5.11.2, HDR("RX 50/50 Vary Speed 20/20") at item 20 with the cell (0,19)
 * blank inside the title bar, the same header on the end screen, Score 20/20, NOIAP. Then V-251: enter keeps Length 8.
 */
static void test_v250_header_50_50_at_item_20(void) {
  unsigned candidate;
  bool is_found = false;

  for (candidate = 0U; (candidate < 400U) && !is_found; ++candidate) {
    unsigned item;
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
    (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 50U);
    qvn_open_vary();
    qvn_configure(false, true, false, 8U, true);
    qvn_start((uint16_t)(HARNESS_T0 + candidate), qvn_shape(false, 8U, true), KOCH_WORD_ALPHABET_MAX);
    for (item = 1U; item < QVM_ITEMS; ++item) {
      rx_answer(ANSWER_RIGHT);
    }
    (void)qvn_run_to(TRAINING_PHASE_GAP);
    TEST_ASSERT_EQUAL(20U, qvn.model.item_number + 1U);
    if (qvn.model.speed != 50U) {
      qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
      TEST_ASSERT(qvn_is_list_at(1U));
      TEST_ASSERT_EQUAL(0U, qvn.mismatches);
      continue;
    }
    is_found = true;
    printf("V-250: Start tick %u gives 50 WPM to item 20\n", (unsigned)(HARNESS_T0 + candidate));
    TEST_ASSERT(hdr("RX 50/50 Vary Speed 20/20"));
    TEST_ASSERT(cell_is_title_blank(19));
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(8U, training_item_length());
    item_expect_reset();
    item_expect(ITEM_PART_BLOCK, 4, NULL);
    for (item = 1U; item < 8U; ++item) {
      item_expect(ITEM_PART_BAR, (int)(4U + 16U * item), NULL);
    }
    TEST_ASSERT(item_line_is());
    TEST_ASSERT(hdr("RX 50/50 Vary Speed 20/20"));
    rx_answer(ANSWER_RIGHT);
    TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
    TEST_ASSERT(hdr("RX 50/50 Vary Speed 20/20"));
    TEST_ASSERT(end_screen_has(20U));
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
    qvn_step(BUTTON_EVENT_ENTER);
    TEST_ASSERT(is_vary_config("RX", "Full", "Random", "8", "Off"));
  }
  TEST_ASSERT(is_found);
}

/* Every item of a session after a qvn_start() has exactly 8 slots with Length 8 and Vary Length Off (V-250). */
static void test_length_8_slots_every_item(void) {
  unsigned item;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 40U);
  qvn_open_vary();
  qvn_configure(false, true, false, 8U, true);
  qvn_start(HARNESS_T0, qvn_shape(false, 8U, true), KOCH_WORD_ALPHABET_MAX);
  for (item = 0U; item < QVM_ITEMS; ++item) {
    unsigned slot;
    (void)qvn_run_to(TRAINING_PHASE_ITEM);
    TEST_ASSERT_EQUAL(8U, training_item_length());
    item_expect_reset();
    item_expect(ITEM_PART_BLOCK, 4, NULL);
    for (slot = 1U; slot < 8U; ++slot) {
      item_expect(ITEM_PART_BAR, (int)(4U + 16U * slot), NULL);
    }
    TEST_ASSERT(item_line_is());
    rx_answer(ANSWER_RIGHT);
  }
  TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
}

/*
 * F12, AC-T72 (5): Learned at level index 0 (count 2) with Random: the keyboard holds K and M, every item has only K
 * and M. Level 65535 (count 43, capped at 40): no prosign in an item or on the keyboard. Learned with no digit and
 * Random starts (M25).
 */
static void test_learned_extremes(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    const uint16_t level = (run == 0U) ? 0U : 65535U;
    const uint8_t count = (run == 0U) ? 2U : KOCH_WORD_ALPHABET_MAX;
    uint8_t index;
    unsigned item;
    qvn_power_on(level, 0U);
    qvn_open_vary();
    qvn_configure(false, false, false, 4U, false);
    qvn_start((uint16_t)(HARNESS_T0 + run), qvn_shape(false, 4U, false), count);
    TEST_ASSERT_EQUAL(count, keyboard_count());
    for (index = 0U; index < keyboard_count(); ++index) {
      TEST_ASSERT(koch_index_of(keyboard_char(index)) < count);
    }
    if (run == 0U) {
      TEST_ASSERT(keys("K", "M", "", ""));
    }
    for (item = 0U; item < QVM_ITEMS; ++item) {
      size_t position;
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      for (position = 0U; position < training_item_length(); ++position) {
        TEST_ASSERT(qvm_in_set(training_item_text()[position], count));
      }
      rx_answer(ANSWER_RIGHT);
    }
    TEST_ASSERT(qvn_run_to(TRAINING_PHASE_END));
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  }
}

/*
 * F14 for RX, AC-T72 (6), V-252: a long menu/back in the start pause, an item while it plays, a Wrong result, the
 * answer state, the blank pause between items and the end screen. Each opens the list with the cursor on Vary Speed,
 * stops the player, ends tap mode, enables enter, and writes nothing. A new entry shows the kept values, no session.
 */
static void test_long_back_every_phase(void) {
  unsigned state;
  for (state = 0U; state < 6U; ++state) {
    qvn_power_on(0U, 0U);
    (void)settings_set(SETTINGS_ID_RX_WPM, 30U);
    qvn_open_vary();
    qvn_configure(false, true, false, 6U, true);
    qvn_start(HARNESS_T0, qvn_shape(false, 6U, true), KOCH_WORD_ALPHABET_MAX);
    if (state >= 1U) {
      (void)qvn_run_to(TRAINING_PHASE_ITEM);
      TEST_ASSERT(fake_player_is_running());
    }
    if (state == 2U) {
      qvn_rx_pick_text(true);
      TEST_ASSERT_EQUAL(TRAINING_PHASE_RESULT, training_phase());
    } else if (state == 3U) {
      qvn_act(LONG_EVENT(R_TAP));
      TEST_ASSERT(training_is_skipped());
    } else if (state == 4U) {
      rx_answer(ANSWER_RIGHT);
      (void)qvn_run_to(TRAINING_PHASE_GAP);
    } else if (state == 5U) {
      (void)rx_session(NULL);
    }
    harness_pins_for(BUTTON_BIT_MENU, LONG_HOLD_MS);
    TEST_ASSERT(qvn_is_list_at(1U));
    harness_pins_for(0U, QVN_PROBE_MS);
    TEST_ASSERT(qvn_is_list_at(1U));
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    TEST_ASSERT(!fake_player_is_running());
    TEST_ASSERT(!fake_keyer_is_running());
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT(qvn_is_leave_clean());
    TEST_ASSERT(is_vary_config("RX", "Full", "Random", "6", "Off"));
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  }
}

/*
 * F19 (B-1): enter held from the last RESULT across END. The engine reaches END while P3.2 (enter) is held; no
 * configuration screen opens until a new press.
 */
static void test_enter_held_across_end(void) {
  unsigned item;
  qvn_power_on(0U, 0U);
  qvn_open_vary();
  qvn_configure(false, true, false, 3U, true);
  qvn_start(HARNESS_T0, qvn_shape(false, 3U, true), KOCH_WORD_ALPHABET_MAX);
  for (item = 1U; item < QVM_ITEMS; ++item) {
    rx_answer(ANSWER_RIGHT);
  }
  rx_answer(ANSWER_RIGHT);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_RESULT, training_phase());
  harness_pins_for(BUTTON_BIT_ENTER, 3000U);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT_EQUAL(MENU_SCREEN_FREE_TRAINING, menu_screen());
  TEST_ASSERT(end_screen_has(20U));
  harness_pins_for(0U, QVN_PROBE_MS);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT(end_screen_has(20U));
  harness_pins_for(BUTTON_BIT_ENTER, QVN_PROBE_MS);
  harness_pins_for(0U, QVN_PROBE_MS);
  TEST_ASSERT(is_vary_config("RX", "Full", "Random", "3", "Off"));
}

/*
 * F15, AC-T68 (7) through the menu, V-253, M28, M32: a Vary Speed session at RX Speed 50, a long menu/back, then the
 * Callsigns program: its header and every play at 50/50, no item speed. Then Receiving from the main menu: the Koch
 * start screen header with the fixed speed, and the Koch session plays at 50.
 */
static void test_callsigns_and_koch_after_vary(void) {
  unsigned item;
  qvn_power_on(0U, 0U);
  (void)settings_set(SETTINGS_ID_RX_WPM, 50U);
  (void)settings_set(SETTINGS_ID_RX_EFF_WPM, 50U);
  qvn_open_vary();
  qvn_configure(false, true, false, 4U, false);
  qvn_start(HARNESS_T0, qvn_shape(false, 4U, false), KOCH_WORD_ALPHABET_MAX);
  rx_answer(ANSWER_RIGHT);
  rx_answer(ANSWER_RIGHT);
  (void)qvn_run_to(TRAINING_PHASE_ITEM);
  TEST_ASSERT_EQUAL(0U, qvn.mismatches);
  qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
  TEST_ASSERT(qvn_is_list_at(1U));
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  /* Callsigns: Mode RX is the start-up value; Chars Full. Portable is between Chars and Start (ui-ux.md 5.23.2). */
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_PREV);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_ENTER);
  qvn_step(BUTTON_EVENT_NEXT);
  qvn_step(BUTTON_EVENT_NEXT);
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT(!training_is_vary_speed());
  TEST_ASSERT(training_is_free());
  TEST_ASSERT(hdr("RX 50/50 Callsigns   1/20"));
  for (item = 0U; item < 2U; ++item) {
    char text[TRAINING_TEXT_SIZE];
    size_t index;
    harness_run_to((uint16_t)(harness_now + 5000U));
    if (training_phase() != TRAINING_PHASE_ITEM) {
      harness_run_to((uint16_t)(harness_now + 3000U));
    }
    TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
    TEST_ASSERT_EQUAL(50U, training_item_wpm());
    TEST_ASSERT_EQUAL(50U, fake_player_last_wpm());
    TEST_ASSERT_EQUAL(50U, fake_player_last_eff_wpm());
    memcpy(text, (const char*)training_item_text(), sizeof(text));
    for (index = 0U; text[index] != '\0'; ++index) {
      qvn_pick(text[index]);
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
  }
  qvn_step(LONG_EVENT(BUTTON_EVENT_MENU));
  TEST_ASSERT(qvn_is_list_at(0U));
  qvn_step(BUTTON_EVENT_MENU);
  TEST_ASSERT_EQUAL(MENU_NODE_MAIN, menu_node());
  qvn_steps(BUTTON_EVENT_PREV, 2U);
  TEST_ASSERT_EQUAL(0U, menu_cursor());
  qvn_step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(MENU_SCREEN_RECEIVING, menu_screen());
  TEST_ASSERT_EQUAL(TRAINING_PHASE_SELECT, training_phase());
  TEST_ASSERT(!training_is_vary_speed());
  TEST_ASSERT(!training_is_free());
  TEST_ASSERT(hdr("RX 50/50 L1          1/50"));
  fake_koch_item_push("K");
  qvn_step(BUTTON_EVENT_ENTER);
  harness_run_to((uint16_t)(harness_now + TRAINING_START_MS + 5U));
  TEST_ASSERT_EQUAL(TRAINING_PHASE_ITEM, training_phase());
  TEST_ASSERT_EQUAL(50U, training_item_wpm());
  TEST_ASSERT_EQUAL(50U, fake_player_last_wpm());
  TEST_ASSERT(fake_koch_item_count() > 0U);
}

/*
 * AC-T73 for RX: Vary Speed sessions of both content types after a stored level keep every level and write nothing;
 * the main menu still shows the earned level.
 */
static void test_progress_kept(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    qvn_power_on(30U, 5U);
    qvn_open_vary();
    qvn_configure(false, false, run == 1U, 7U, false);
    qvn_start((uint16_t)(HARNESS_T0 + run), qvn_shape(run == 1U, 7U, false), koch_learned_count(30U));
    (void)rx_session(NULL);
    TEST_ASSERT(qvn_has_no_iap_write());
    TEST_ASSERT_EQUAL(30U, progress_level(PROGRESS_MODE_RECEIVING, RX_WPM_DEFAULT));
    TEST_ASSERT_EQUAL(5U, progress_level(PROGRESS_MODE_SENDING, 20U));
    TEST_ASSERT_EQUAL(0U, qvn.mismatches);
    /* V-251 run 2, AC-T72 (6): menu/back on the end screen opens the list with the cursor on Vary Speed. */
    qvn_step(BUTTON_EVENT_MENU);
    TEST_ASSERT(qvn_is_list_at(1U));
    TEST_ASSERT_EQUAL(TRAINING_PHASE_IDLE, training_phase());
    qvn_step(BUTTON_EVENT_MENU);
    TEST_ASSERT(menu_row_is(1, "Receiving", "L31", false));
  }
}

int main(void) {
  TEST_RUN(test_model_session_with_every_answer);
  TEST_RUN(test_callsigns_content);
  TEST_RUN(test_top_speed_5);
  TEST_RUN(test_v250_header_50_50_at_item_20);
  TEST_RUN(test_length_8_slots_every_item);
  TEST_RUN(test_learned_extremes);
  TEST_RUN(test_long_back_every_phase);
  TEST_RUN(test_enter_held_across_end);
  TEST_RUN(test_callsigns_and_koch_after_vary);
  TEST_RUN(test_progress_kept);
  return TEST_FINISH();
}
