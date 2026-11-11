/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA tests of the keyer restart that a Vary Speed Sending session does at the start of each pause
 * (references/internal/training_spec.md D-T116, 24.4, AC-T71 (2) and (3), F16; keyer_spec.md AC-K3). The real
 * keyer_service() runs call by call. A restart at a new item speed while a contact is held must clear the queue and
 * every element memory, give no element and no tone from the held contact until it opens, and then key at the new
 * speed: the dit length and the word space of 5 Farnsworth units of the new speed pair.
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "fake_paddle_pins.h"
#include "sidetone/sidetone.h"
#include "test_assert.h"

static bool qa_is_tone;
#define KEYER_SIDETONE_ON() (qa_is_tone = true)
#define KEYER_SIDETONE_OFF() (qa_is_tone = false)
#include "cw/keyer_service.h"

static unsigned qa_events[KEYER_EVENT_OVERFLOW + 1U];
static unsigned qa_tone_calls;
static unsigned qa_mark_calls;

/* round(4800 / wpm), keyer_spec.md section 6.7. */
static unsigned qa_dit(unsigned wpm) { return (4800U + (wpm / 2U)) / wpm; }

/* One Farnsworth unit of section 6.7, the nearest integer, at least one dit. */
static unsigned qa_fu(unsigned c, unsigned s) {
  const long long numerator = 240000LL * c - 148800LL * s;
  const long long denominator = 19LL * c * s;
  long long fu = numerator / denominator;
  if ((numerator - fu * denominator) * 2 >= denominator) {
    ++fu;
  }
  return (fu < (long long)qa_dit(c)) ? qa_dit(c) : (unsigned)fu;
}

static void qa_reset_counts(void) {
  memset(qa_events, 0, sizeof(qa_events));
  qa_tone_calls = 0U;
  qa_mark_calls = 0U;
}

static void qa_run(unsigned calls) {
  unsigned index;
  for (index = 0U; index < calls; ++index) {
    keyer_event_t event;
    keyer_service();
    if (qa_is_tone) {
      ++qa_tone_calls;
    }
    if ((keyer_phase == KEYER_PHASE_ELEMENT) || (keyer_phase == KEYER_PHASE_STRAIGHT_DOWN)) {
      ++qa_mark_calls;
    }
    for (event = keyer_read_event(); event != KEYER_EVENT_NONE; event = keyer_read_event()) {
      if (event <= KEYER_EVENT_OVERFLOW) {
        ++qa_events[event];
      }
    }
  }
}

static void qa_contacts(bool is_tip, bool is_ring) {
  fake_paddle_pins_set_tip_closed(is_tip);
  fake_paddle_pins_set_ring_closed(is_ring);
}

/*
 * F16, AC-T71 (2): keying at @p w1 with the contact @p is_ring held, a restart at (@p w2, @p e2) in the middle of the
 * keying (as the GAP restart of sending.c), events of the old speed left unread in the queue.
 */
static void restart_case(uint8_t key_type, bool is_ring, unsigned w1, unsigned w2, unsigned e2, unsigned offset) {
  const unsigned element = is_ring ? 3U * qa_dit(w2) : qa_dit(w2);

  fake_paddle_pins_reset();
  sidetone_set_ramp_ms(6U);
  keyer_init();
  qa_contacts(false, false);
  keyer_start(key_type, false, (uint8_t)w1, (uint8_t)w1);
  qa_run(1U);
  qa_contacts(!is_ring, is_ring);
  /* Elements of the old speed run; the events stay in the queue, as the mode does not read them in the pause. */
  {
    unsigned index;
    for (index = 0U; index < 6U * qa_dit(w1) + offset; ++index) {
      keyer_service();
    }
  }
  keyer_start(key_type, false, (uint8_t)w2, (uint8_t)e2);
  qa_reset_counts();
  qa_run(1U);
  TEST_ASSERT_EQUAL(KEYER_EVENT_NONE, keyer_read_event());
  TEST_ASSERT_EQUAL(qa_dit(w2), keyer_dit_ticks);
  TEST_ASSERT_EQUAL(5U * qa_fu(w2, (e2 < w2) ? e2 : w2), keyer_word_gap_ticks);
  TEST_ASSERT(!keyer_has_dit_memory && !keyer_has_dah_memory && !keyer_was_squeezed);
  /* The held contact gives nothing until it opens. */
  qa_run(8000U);
  TEST_ASSERT_EQUAL(0U, qa_tone_calls);
  TEST_ASSERT_EQUAL(0U, qa_mark_calls);
  TEST_ASSERT_EQUAL(0U, qa_events[KEYER_EVENT_DIT] + qa_events[KEYER_EVENT_DAH] + qa_events[KEYER_EVENT_CHAR_GAP] +
                            qa_events[KEYER_EVENT_WORD_GAP]);
  qa_contacts(false, false);
  qa_run(20U);
  TEST_ASSERT_EQUAL(0U, qa_mark_calls);
  TEST_ASSERT_EQUAL(0U, qa_events[KEYER_EVENT_DIT] + qa_events[KEYER_EVENT_DAH]);
  /* A new closure keys one element of the new speed, then the gap events. */
  qa_reset_counts();
  qa_contacts(!is_ring, is_ring);
  qa_run(30U);
  qa_contacts(false, false);
  qa_run(6U * qa_fu(w2, (e2 < w2) ? e2 : w2) + 4U * element);
  TEST_ASSERT_EQUAL(1U, qa_events[is_ring ? KEYER_EVENT_DAH : KEYER_EVENT_DIT]);
  TEST_ASSERT_EQUAL(0U, qa_events[is_ring ? KEYER_EVENT_DIT : KEYER_EVENT_DAH]);
  TEST_ASSERT_EQUAL(1U, qa_events[KEYER_EVENT_CHAR_GAP]);
  TEST_ASSERT_EQUAL(1U, qa_events[KEYER_EVENT_WORD_GAP]);
  if (key_type != KEYER_KEY_STRAIGHT) {
    if (!TEST_ASSERT_EQUAL(element, qa_mark_calls)) {
      fprintf(stderr, "key %u w %u -> %u: mark %u calls\n", key_type, w1, w2, qa_mark_calls);
    }
  }
  keyer_stop();
}

static void test_restart_while_held(void) {
  static const unsigned pairs[][3] = {{20U, 35U, 35U}, {50U, 5U, 5U}, {12U, 40U, 10U}, {5U, 50U, 50U}, {30U, 30U, 7U}};
  static const uint8_t key_types[] = {KEYER_KEY_STRAIGHT, KEYER_KEY_IAMBIC_A, KEYER_KEY_IAMBIC_B};
  unsigned pair;
  unsigned key;
  unsigned offset;
  for (pair = 0U; pair < sizeof(pairs) / sizeof(pairs[0]); ++pair) {
    for (key = 0U; key < sizeof(key_types); ++key) {
      for (offset = 0U; offset < 4U * 240U; offset += 97U) {
        restart_case(key_types[key], false, pairs[pair][0], pairs[pair][1], pairs[pair][2], offset);
        if (key_types[key] != KEYER_KEY_STRAIGHT) {
          restart_case(key_types[key], true, pairs[pair][0], pairs[pair][1], pairs[pair][2], offset);
        }
      }
    }
  }
}

int main(void) {
  TEST_RUN(test_restart_while_held);
  return TEST_FINISH();
}
