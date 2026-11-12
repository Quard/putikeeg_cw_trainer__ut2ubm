/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA test F23 of references/internal/training_spec.md section 25.6: a Koch session, then a Vary Speed session, then a
 * Callsigns session run in the real engine from one seed with no seed in between. Each item and each item speed
 * equals its model: D-T131 (qa/qa_koch_model.h), D-T133 and 23.3 (qa/qa_vary_model.h). One RNG chain through the
 * three sessions proves that no session reads the RNG outside the order of the models (M40, M41).
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "fake_iap.h"
#include "fake_tick.h"
#include "koch/koch.h"
#include "modes/training.h"
#include "progress/progress.h"
#include "qa/qa_koch_model.h"
#include "qa/qa_vary_model.h"
#include "support/progress_fixture.h"
#include "test_assert.h"
#include "util/rng.h"

#define RX TRAINING_MODE_RECEIVING
#define TX TRAINING_MODE_SENDING
#define STEP_MS 3000U
#define MAX_WORD_LEN 5U
#define WPM 20U
#define TOP_WPM 30U

typedef struct {
  uint8_t mode;
  uint16_t koch_level;
  uint8_t vary_shape;
  uint8_t vary_count;
  uint8_t callsign_count;
  uint16_t seed;
} chain_case_t;

static uint16_t now;
static unsigned mismatches;
static unsigned compared_items;

static training_event_t poll_at(uint16_t time) {
  now = time;
  fake_tick_set_now(now);
  return training_poll();
}

/* Polls to the next ITEM or END event. A GAP event draws the next item speed in the Vary Speed model. */
static training_event_t next_event(qvm_session_t* vary) {
  unsigned guard;
  for (guard = 0U; guard < 50U; ++guard) {
    const training_event_t event = poll_at((uint16_t)(now + STEP_MS));
    if ((event == TRAINING_EVENT_GAP) && (vary != NULL)) {
      qvm_session_next(vary);
    }
    if ((event == TRAINING_EVENT_ITEM) || (event == TRAINING_EVENT_END)) {
      return event;
    }
  }
  return TRAINING_EVENT_NONE;
}

static void answer_correct(void) {
  const char MEM_XDATA* item = training_item_text();
  uint8_t index;
  for (index = 0U; index < training_item_length(); ++index) {
    (void)training_add_char(item[index]);
  }
}

static void compare_item(const char* session, unsigned item, const char* expected, uint8_t expected_wpm) {
  ++compared_items;
  if ((strcmp((const char*)training_item_text(), expected) != 0) ||
      (training_item_length() != (uint8_t)strlen(expected)) || (training_item_wpm() != expected_wpm)) {
    if (mismatches < 8U) {
      fprintf(stderr, "%s item %u: got '%s' at %u, model '%s' at %u\n", session, item,
              (const char*)training_item_text(), (unsigned)training_item_wpm(), expected, (unsigned)expected_wpm);
    }
    ++mismatches;
  }
}

/* A Koch session at the earned level: every item equals the D-T131 model. */
static void run_koch(const chain_case_t* test_case) {
  char expected[QKM_LEN_MAX + 1U];
  unsigned item = 0U;

  training_prepare(test_case->mode, WPM, MAX_WORD_LEN, false);
  training_start();
  TEST_ASSERT_EQUAL(test_case->koch_level, training_level());
  TEST_ASSERT(!training_is_free());
  while (next_event(NULL) == TRAINING_EVENT_ITEM) {
    ++item;
    (void)qkm_item(test_case->koch_level, MAX_WORD_LEN, expected);
    compare_item("Koch", item, expected, WPM);
    answer_correct();
  }
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT_EQUAL(koch_item_count(test_case->koch_level), item);
}

/* A Vary Speed session of 20 items: every item text and item speed equals the D-T133 model. */
static void run_vary(const chain_case_t* test_case) {
  qvm_session_t vary;
  unsigned item = 0U;

  training_prepare(test_case->mode, TOP_WPM, MAX_WORD_LEN, false);
  training_set_free(test_case->vary_count);
  training_set_vary_speed(test_case->vary_shape);
  training_start();
  qvm_session_start(&vary, test_case->vary_shape, test_case->vary_count, TOP_WPM);
  TEST_ASSERT_EQUAL(vary.speed, training_item_wpm());
  while (next_event(&vary) == TRAINING_EVENT_ITEM) {
    ++item;
    qvm_session_item(&vary);
    compare_item("Vary Speed", item, vary.text, (uint8_t)vary.speed);
    answer_correct();
  }
  TEST_ASSERT_EQUAL(QVM_ITEMS, item);
  TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
}

/* A Callsigns session of 20 items: every item equals the 23.3 model. */
static void run_callsigns(const chain_case_t* test_case) {
  char expected[QVM_TEXT_SIZE];
  unsigned item = 0U;

  training_prepare(test_case->mode, WPM, MAX_WORD_LEN, false);
  training_set_free(test_case->callsign_count);
  training_start();
  TEST_ASSERT(!training_is_vary_speed());
  while (next_event(NULL) == TRAINING_EVENT_ITEM) {
    ++item;
    (void)qvm_callsign(test_case->callsign_count, expected);
    compare_item("Callsigns", item, expected, WPM);
    answer_correct();
  }
  TEST_ASSERT_EQUAL(QVM_ITEMS, item);
  TEST_ASSERT_EQUAL(TRAINING_OUTCOME_FREE, training_outcome());
}

static void run_chain(const chain_case_t* test_case) {
  fake_iap_reset();
  progress_fixture_write(test_case->mode, WPM, test_case->koch_level);
  (void)progress_load();
  fake_tick_reset(1000U);
  fake_tick_set_advance_per_read(0U);
  now = 1000U;
  fake_tick_set_now(now);

  rng_seed(test_case->seed);
  qkm_seed(test_case->seed);
  run_koch(test_case);
  /* The two models share one RNG chain, as the engine does. */
  qvm_seed(qkm_state);
  run_vary(test_case);
  run_callsigns(test_case);
  TEST_ASSERT_EQUAL(qvm_next(), rng_next());
}

/* F23: CHAR, WORD and final Koch levels, Random words with and without Vary Length, Callsign counts 18 to 40. */
static void test_chains(void) {
  static const chain_case_t cases[] = {
      {RX, 0U, 0x83U, 2U, 18U, 0x0001U},
      {TX, 1U, 0x08U, 3U, 40U, 0x00F0U},
      {RX, 17U, 0x85U, 13U, 25U, 0x1234U},
      {TX, 30U, 0x07U, 22U, 31U, 0xBEEFU},
      {RX, 61U, 0x88U, 40U, 40U, 0x0000U},
      {TX, 62U, 0x03U, 40U, 19U, 0x8000U},
      {RX, KOCH_FINAL_LEVEL, 0x86U, 40U, 40U, 0xFFFFU},
      {TX, 65535U, 0x84U, 33U, 22U, 0x5A5AU},
  };
  unsigned case_index;

  for (case_index = 0U; case_index < (sizeof(cases) / sizeof(cases[0])); ++case_index) {
    mismatches = 0U;
    run_chain(&cases[case_index]);
    if (!TEST_ASSERT_EQUAL(0U, mismatches)) {
      fprintf(stderr, "case %u failed\n", case_index);
    }
  }
  /* Koch items 50 + 50 + 10 + 50 + 50 + 10 + 10 + 100, and 40 free items per case. */
  TEST_ASSERT_EQUAL(330U + 8U * 2U * QVM_ITEMS, compared_items);
}

int main(void) {
  TEST_RUN(test_chains);
  return TEST_FINISH();
}
