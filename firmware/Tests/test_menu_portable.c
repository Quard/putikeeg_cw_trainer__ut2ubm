/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * Portable callsigns at the menu seam (references/internal/training_spec.md section 28, AC-T93, AC-T98 to AC-T100;
 * ui-ux.md sections 5.23 and 9.13, V-266 to V-281). The real menu, buttons, modes, engine, progress and callsign
 * generator run with a fake keyer, a fake player and fake Koch items.
 *
 * The session goldens of AC-T93 come from this file built at commit c070856: without TRAINING_FREE_PORTABLE, it uses
 * the navigation of that commit and runs only the golden sessions.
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
#include "util/rng.h"

#if defined(TRAINING_FREE_PORTABLE)
#include "callsign/callsign_portable.h"
#define HAS_PORTABLE 1
#else
#define HAS_PORTABLE 0
#endif

#define RX_WPM 32U /* the default RX Speed */
#define TX_WPM 20U /* the default TX Speed */
#define ITEMS TRAINING_FREE_ITEMS
#define FULL KOCH_WORD_ALPHABET_MAX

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

#if HAS_PORTABLE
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
#endif

static void run_to_phase(training_phase_t phase) {
  unsigned guard = 0U;
  while ((training_phase() != phase) && (guard < 20000U)) {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  }
}

/* Passes from the next ms until the blank moment or the end screen. */
static void run_to_next_item(void) {
  unsigned guard = 0U;
  do {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  } while ((training_phase() != TRAINING_PHASE_GAP) && (training_phase() != TRAINING_PHASE_END) && (guard < 20000U));
}

/* ---------- Navigation of ui-ux.md 9.9 to 9.13 ---------- */

/* CFG and VCFG. */
static void open_callsigns(void) {
  static const button_event_t events[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_ENTER};
  PLAY(events);
}

static void open_vary(void) {
  static const button_event_t events[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
                                          BUTTON_EVENT_ENTER};
  PLAY(events);
}

/* MODE TX and CHARS FULL of the Callsigns screen, from the focus on Start back to it. */
static void callsigns_tx(void) {
#if HAS_PORTABLE
  static const button_event_t events[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
                                          BUTTON_EVENT_PREV};
#else
  static const button_event_t events[] = {BUTTON_EVENT_NEXT,  BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
                                          BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,  BUTTON_EVENT_NEXT};
#endif
  PLAY(events);
}

static void callsigns_full(void) {
#if HAS_PORTABLE
  static const button_event_t events[] = {BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
                                          BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT};
#else
  static const button_event_t events[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
                                          BUTTON_EVENT_NEXT};
#endif
  PLAY(events);
}

/* MODE TX and CHARS FULL of the Vary Speed screen; the same keys for both content types. */
static void vary_tx(void) {
  static const button_event_t events[] = {BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
                                          BUTTON_EVENT_PREV};
  PLAY(events);
}

static void vary_full(void) {
  static const button_event_t events[] = {BUTTON_EVENT_NEXT,  BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
                                          BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_PREV};
  PLAY(events);
}

/* VTYPE CS (from Random) and VTYPE RANDOM (from Callsigns). */
static void vary_type_callsigns(void) {
#if HAS_PORTABLE
  static const button_event_t events[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
                                          BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT};
#else
  static const button_event_t events[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
                                          BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT};
#endif
  PLAY(events);
}

#if HAS_PORTABLE
static void vary_type_random(void) {
  static const button_event_t events[] = {BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,
                                          BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT,  BUTTON_EVENT_NEXT};
  PLAY(events);
}

/* PORT ON / PORT OFF, and VPORT ON / VPORT OFF with Content Type Callsigns: the same keys. */
static void portable(bool is_on) {
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(is_on ? BUTTON_EVENT_NEXT : BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
}
#endif

/*
 * The RAM values of both programs as at a power-on: RX, Learned, Off; RX, Learned, Random, Vary Length On, Off. Each
 * part starts and ends with the focus on Start, whatever the values were before.
 */
static void reset_programs(void) {
  static const button_event_t callsigns[] = {
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
#if HAS_PORTABLE
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
#endif
  };
#if HAS_PORTABLE
  /* Content Type Callsigns, then Portable Off from the Content Type row. */
  static const button_event_t vary_portable_off[] = {
      BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT,  BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
      BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT, BUTTON_EVENT_ENTER,
      BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
  };
#endif
  static const button_event_t vary_random[] = {BUTTON_EVENT_NEXT,  BUTTON_EVENT_NEXT, BUTTON_EVENT_NEXT,
                                               BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
                                               BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV, BUTTON_EVENT_PREV};
  static const button_event_t vary_rx_learned[] = {
      BUTTON_EVENT_NEXT,  BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER, BUTTON_EVENT_NEXT,
      BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV,  BUTTON_EVENT_PREV,
  };
  static const button_event_t vary_on[] = {BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER, BUTTON_EVENT_PREV, BUTTON_EVENT_ENTER,
                                           BUTTON_EVENT_NEXT};

  open_callsigns();
  PLAY(callsigns);
  harness_power_on();
  open_vary();
#if HAS_PORTABLE
  PLAY(vary_portable_off);
#endif
  PLAY(vary_random);
  PLAY(vary_rx_learned);
  PLAY(vary_on);
}

/* A power-on with an empty EEPROM, or with RX level @p rx at RX Speed and TX level @p tx at TX Speed (EARN). */
static void power_on_with(uint16_t rx, uint16_t tx, bool is_marker_shown) {
  fake_iap_reset();
  harness_power_on();
  reset_programs();
  fake_iap_reset();
  harness_marker(is_marker_shown);
  if ((rx != 0U) || (tx != 0U)) {
    progress_fixture_write(PROGRESS_MODE_RECEIVING, RX_WPM, rx);
    progress_fixture_add(PROGRESS_MODE_SENDING, TX_WPM, tx);
  }
  harness_power_on();
  fake_koch_item_reset();
}

/* ---------- Answers ---------- */

static const button_event_t group_taps[KEYBOARD_GROUP_COUNT] = {L_TAP, M_TAP, R_TAP, ENTER_EVENT};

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

static char other_char(char character) { return (character == 'K') ? 'M' : 'K'; }

static void drain(void) {
  unsigned guard = 0U;
  do {
    harness_set_time((uint16_t)(harness_now + 1U));
    harness_pass();
    ++guard;
  } while ((fake_keyer_pending_count() != 0U) && (guard < 100U));
}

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

static void answer_char(bool is_tx, char character) {
  if (is_tx) {
    key_char(character);
  } else {
    pick(character);
  }
}

/* ---------- AC-T93, V-281: Portable Off keeps the sessions of commit c070856 ---------- */

static uint32_t golden_hash;

static void golden_add(uint32_t value) {
  golden_hash ^= value;
  golden_hash *= 16777619U;
}

/* The frame, the dirty pages, the item and the player and keyer inputs go into the hash. */
static void golden_step(void) {
  const char* text = training_item_text();
  uint8_t page;
  unsigned column;

  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    for (column = 0U; column < LCD_WIDTH; ++column) {
      golden_add(lcd_fb_page(page)[column]);
    }
  }
  golden_add(lcd_fb_dirty_mask());
  for (; *text != '\0'; ++text) {
    golden_add((uint8_t)*text);
  }
  golden_add((uint32_t)fake_player_start_count());
  golden_add(fake_player_last_wpm());
  golden_add(fake_player_last_eff_wpm());
  golden_add((uint32_t)fake_keyer_start_count());
  golden_add(fake_keyer_last_wpm());
  harness_clear_dirty();
}

/*
 * The session from the start action at HARNESS_T0 to the end screen: item 1 wrong once, item 2 skipped, the other
 * items right. Each step goes into the hash.
 */
static uint32_t run_golden_session(bool is_tx) {
  char item[TRAINING_TEXT_SIZE];
  unsigned number;
  uint8_t index;

  harness_set_time(HARNESS_T0);
  harness_event(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  golden_hash = 2166136261U;
  harness_clear_dirty();
  golden_step();
  for (number = 1U; number <= ITEMS; ++number) {
    run_to_phase(TRAINING_PHASE_ITEM);
    golden_step();
    memcpy(item, training_item_text(), sizeof(item));
    if (number == 1U) {
      for (index = 0U; item[index] != '\0'; ++index) {
        answer_char(is_tx, (index == 0U) ? other_char(item[0]) : item[index]);
        golden_step();
        if (training_phase() != TRAINING_PHASE_ITEM) {
          break;
        }
      }
      run_to_phase(TRAINING_PHASE_ITEM);
      golden_step();
    }
    if (number == 2U) {
      step(LONG_EVENT(BUTTON_EVENT_NEXT));
      golden_step();
      if (!is_tx) {
        step(ENTER_EVENT);
        golden_step();
      }
    } else {
      for (index = 0U; item[index] != '\0'; ++index) {
        answer_char(is_tx, item[index]);
        golden_step();
      }
      TEST_ASSERT_EQUAL(TRAINING_CHECK_CORRECT, training_last_check());
    }
    run_to_next_item();
    golden_step();
  }
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  TEST_ASSERT(ok_button());
  return golden_hash;
}

static bool golden_is(uint32_t expected, uint32_t actual, const char* name) {
  if (expected != actual) {
    fprintf(stderr, "golden %s: 0x%08lXU\n", name, (unsigned long)actual);
    return false;
  }
  return true;
}

/* The hashes come from this file built at commit c070856. */
static void test_v281_off_sessions(void) {
  /* Callsigns RX with Learned at index 33, and TX with Learned at index 60. */
  power_on_with(33U, 60U, true);
  open_callsigns();
  TEST_ASSERT(golden_is(0x88ECE0D7U, run_golden_session(false), "Callsigns RX L34"));
  power_on_with(33U, 60U, true);
  open_callsigns();
  callsigns_tx();
  TEST_ASSERT(golden_is(0xD14F3695U, run_golden_session(true), "Callsigns TX L61"));
  power_on_with(0U, 0U, true);
  open_callsigns();
  callsigns_full();
  TEST_ASSERT(golden_is(0x8344DFBDU, run_golden_session(false), "Callsigns RX Full"));
  /* Vary Speed with Content Type Callsigns, RX and TX, Learned at index 33 and Full. */
  power_on_with(33U, 60U, true);
  open_vary();
  vary_type_callsigns();
  TEST_ASSERT(golden_is(0xC12BC048U, run_golden_session(false), "Vary Callsigns RX L34"));
  power_on_with(0U, 0U, true);
  open_vary();
  vary_type_callsigns();
  vary_tx();
  vary_full();
  TEST_ASSERT(golden_is(0x6E765E3EU, run_golden_session(true), "Vary Callsigns TX Full"));
}

#if HAS_PORTABLE

/* ---------- Probes ---------- */

/* SLOTX(n, k) of ui-ux.md 5.23.1, typed from its tables; n = 1 to 8 from section 5.11.2. */
static int slot_x(unsigned n, unsigned k) {
  static const int x0[] = {4, 2, 5, 5, 6, 2};
  static const int pitch[] = {14, 13, 11, 10, 9, 9};

  if (n <= 8U) {
    return 68 - (8 * (int)n) + (16 * (int)k);
  }
  return x0[n - 9U] + (pitch[n - 9U] * (int)k);
}

static const char* glyph(char character) {
  static char glyphs[TRAINING_TEXT_SIZE][2];
  static unsigned next;
  char* text = glyphs[next];
  next = (next + 1U) % TRAINING_TEXT_SIZE;
  text[0] = character;
  text[1] = '\0';
  return text;
}

/*
 * ITEMLINE() with LINE() of the first @p shown characters of @p item, the block under slot @p block (or none for a
 * negative value), and the bars under the slots from @p first_bar to @p last_bar.
 */
static bool item_line(const char* item, unsigned shown, int block, int first_bar, int last_bar) {
  const unsigned n = (unsigned)strlen(item);
  unsigned k;
  int slot;

  item_expect_reset();
  for (k = 0U; k < shown; ++k) {
    item_expect(ITEM_PART_BIG, slot_x(n, k), glyph(item[k]));
  }
  if (block >= 0) {
    item_expect(ITEM_PART_BLOCK, slot_x(n, (unsigned)block), NULL);
  }
  for (slot = first_bar; slot <= last_bar; ++slot) {
    item_expect(ITEM_PART_BAR, slot_x(n, (unsigned)slot), NULL);
  }
  return item_line_is();
}

/* The pixels x 0, 1 and 127 are off in y 24-39. */
static bool edges_off(void) {
  int y;
  for (y = 24; y <= 39; ++y) {
    if (pixel(0, y) || pixel(1, y) || pixel(127, y)) {
      return false;
    }
  }
  return true;
}

static bool is_noslash(void) { return text_at(4, 2, "No slash learned yet") && text_at(5, 2, "Use Full or reach L34"); }

static bool is_nodigit(void) { return text_at(4, 2, "No digit learned yet") && text_at(5, 2, "Use Full or reach L25"); }

/* CFGP(m, c, p, f) with the focus row @p focus (1 Mode, 2 Chars, 3 Portable, 7 Start). */
static bool is_cfgp(const char* mode, const char* chars, const char* port, int focus) {
  const row_text_t title = {0, "Callsigns", true};
  bool is_ok = (menu_screen() == MENU_SCREEN_FREE_TRAINING) && (training_phase() == TRAINING_PHASE_IDLE);
  is_ok = is_ok && row_matches(0, 0, 127, &title, 1U);
  is_ok = is_ok && menu_row_is(1, "Mode", mode, focus == 1);
  is_ok = is_ok && menu_row_is(2, "Chars", chars, focus == 2);
  is_ok = is_ok && menu_row_is(3, "Portable", port, focus == 3) && blank(6);
  return is_ok && ((focus == 7) ? start_button() : text_at(7, 10, "Start"));
}

/* EDIT(r, 3) of the Portable row with the markers of ui-ux.md 5.4. */
static bool portable_edit_is(int r, const char* value) {
  row_text_t texts[3] = {{0, "Portable", false}, {23 - (int)strlen(value), value, true}};
  const bool is_on = (strcmp(value, "On") == 0);

  texts[2].column = is_on ? 18 : 24;
  texts[2].text = is_on ? "<" : ">";
  texts[2].is_inverted = true;
  return row_matches(r, 91, 127, texts, 3U);
}

/* A press time whose first portable item of @p count characters has @p length characters. */
static uint16_t seed_for_length(uint8_t count, uint8_t length) {
  char text[TRAINING_TEXT_SIZE];
  unsigned seed;

  for (seed = HARNESS_T0; seed < HARNESS_T0 + 60000U; ++seed) {
    rng_seed((uint16_t)seed);
    if (callsign_portable_make(count, text) == length) {
      return (uint16_t)seed;
    }
  }
  TEST_ASSERT(false);
  return HARNESS_T0;
}

/* PRX(n) or PTX(n): Full, Portable On, then the start at a press time that gives an item of @p n characters. */
static void start_portable(bool is_tx, uint8_t n, bool is_marker_shown) {
  const uint16_t seed = seed_for_length(FULL, n);

  power_on_with(0U, 0U, is_marker_shown);
  open_callsigns();
  if (is_tx) {
    callsigns_tx();
  }
  callsigns_full();
  portable(true);
  harness_set_time(seed);
  harness_event(BUTTON_EVENT_ENTER);
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT_EQUAL(n, training_item_length());
}

/* ---------- V-266 to V-269: the item line ---------- */

/* V-266, AC-T98: the slot x of each length from 9 to 14, in RX and in TX. */
static void test_v266_item_line(void) {
  uint8_t n;
  char item[TRAINING_TEXT_SIZE];

  for (n = 9U; n <= TRAINING_ITEM_LEN_MAX; ++n) {
    start_portable(false, n, true);
    memcpy(item, training_item_text(), sizeof(item));
    if (!TEST_ASSERT(item_line(item, 0U, 0, 1, (int)n - 1))) {
      fprintf(stderr, "RX n %u item %s\n", (unsigned)n, item);
    }
    TEST_ASSERT(edges_off());
    TEST_ASSERT_EQUAL(0, strcmp(fake_player_last_text(), item));
    start_portable(true, n, true);
    memcpy(item, training_item_text(), sizeof(item));
    if (!TEST_ASSERT(item_line(item, n, -1, 0, 0))) {
      fprintf(stderr, "TX n %u item %s\n", (unsigned)n, item);
    }
    TEST_ASSERT(edges_off());
  }
}

/* V-267: at n = 14 two neighbor bars have 2 blank px; at n = 10, 6. */
static void test_v267_bar_gaps(void) {
  static const uint8_t lengths[] = {10U, 14U};
  size_t index;
  unsigned k;
  int y;

  for (index = 0U; index < sizeof(lengths); ++index) {
    const unsigned n = lengths[index];
    const int gap = (n == 14U) ? 2 : 6;
    start_portable(false, (uint8_t)n, true);
    for (k = 1U; k + 1U < n; ++k) {
      for (y = 38; y <= 39; ++y) {
        int x;
        TEST_ASSERT(pixel(slot_x(n, k) + 6, y));
        for (x = slot_x(n, k) + 7; x < slot_x(n, k) + 7 + gap; ++x) {
          TEST_ASSERT(!pixel(x, y));
        }
        TEST_ASSERT(pixel(slot_x(n, k) + 7 + gap, y));
      }
    }
  }
}

/* V-268: four right picks, then a wrong answer and the retry; the player gets the whole item. */
static void test_v268_rx_picks(void) {
  static const uint8_t lengths[] = {9U, 11U, 14U};
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  uint8_t k;

  for (index = 0U; index < sizeof(lengths); ++index) {
    const uint8_t n = lengths[index];
    start_portable(false, n, true);
    memcpy(item, training_item_text(), sizeof(item));
    TEST_ASSERT_EQUAL(n, strlen(fake_player_last_text()));
    for (k = 0U; k < 4U; ++k) {
      harness_mark_frame();
      pick(item[k]);
      TEST_ASSERT(dirty_is((uint8_t)(PAGE(3) | PAGE(4) | PAGE(7))));
    }
    TEST_ASSERT(item_line(item, 4U, 4, 5, (int)n - 1));
    for (k = 4U; k < n; ++k) {
      pick((k == 4U) ? other_char(item[k]) : item[k]);
    }
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    TEST_ASSERT(status("Wrong"));
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT(status("Try 2 of 3"));
    TEST_ASSERT(item_line(item, 0U, 0, 1, (int)n - 1));
    TEST_ASSERT(edges_off());
  }
}

/* V-269: the TX bar with TX Char Marker On and Off, a wrong character and a pause too long. */
static void test_v269_tx_bar(void) {
  static const uint8_t lengths[] = {9U, 11U, 14U};
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  uint8_t k;

  for (index = 0U; index < sizeof(lengths); ++index) {
    const uint8_t n = lengths[index];
    start_portable(true, n, true);
    memcpy(item, training_item_text(), sizeof(item));
    TEST_ASSERT(item_line(item, n, -1, 0, 0));
    for (k = 0U; k < 3U; ++k) {
      key_char(item[k]);
    }
    TEST_ASSERT(item_line(item, n, -1, 3, 3));
    key_char(other_char(item[3]));
    TEST_ASSERT_EQUAL(TRAINING_CHECK_WRONG, training_last_check());
    TEST_ASSERT(item_line(item, n, -1, 3, 3));
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT(item_line(item, n, -1, 0, 0));
    start_portable(true, n, false);
    memcpy(item, training_item_text(), sizeof(item));
    TEST_ASSERT(item_line(item, n, -1, 0, 0));
    key_char(item[0]);
    TEST_ASSERT(item_line(item, n, -1, 0, -1));
    key_char(item[1]);
    key_char(item[2]);
    key_char(other_char(item[3]));
    TEST_ASSERT(item_line(item, n, -1, 3, 3));
  }
}

/* ---------- V-270 to V-279: the configuration screens ---------- */

/* V-271, UX-107: the Portable edit of the Callsigns screen. */
static void test_v271_portable_edit(void) {
  power_on_with(0U, 0U, true);
  open_callsigns();
  step(BUTTON_EVENT_PREV);
  TEST_ASSERT(is_cfgp("RX", "Learned L1", "Off", 3));
  step_dirty(BUTTON_EVENT_ENTER, PAGE(3));
  TEST_ASSERT(portable_edit_is(3, "Off"));
  step_dirty(BUTTON_EVENT_PREV, 0U);
  step_dirty(BUTTON_EVENT_NEXT, PAGE(3));
  TEST_ASSERT(portable_edit_is(3, "On"));
  step_dirty(BUTTON_EVENT_NEXT, 0U);
  step_dirty(BUTTON_EVENT_PREV, PAGE(3));
  TEST_ASSERT(portable_edit_is(3, "Off"));
  step_dirty(BUTTON_EVENT_NEXT, PAGE(3));
  step_dirty(BUTTON_EVENT_MENU, PAGE(3));
  TEST_ASSERT(is_cfgp("RX", "Learned L1", "On", 3));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_cfgp("RX", "Learned L1", "Off", 3));
  TEST_ASSERT_EQUAL(0U, fake_iap_access_count());
}

/* V-270 opening: the start-up value Off. It runs first in a child process with the C start-up values. */
static void fresh_v270_opening(void) {
  fake_iap_reset();
  harness_power_on();
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_ENTER, (uint8_t)(PAGE(0) | PAGE(1) | PAGE(2) | PAGE(3) | PAGE(7)));
  TEST_ASSERT(is_cfgp("RX", "Learned L1", "Off", 7));
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(menu_row_is(6, "Portable", "-", false));
  vary_type_callsigns();
  TEST_ASSERT(menu_row_is(6, "Portable", "Off", false));
}

/* V-272, F43, M69: the value stays over a session, an end screen enter and a leave; each program has its own. */
static void test_v272_values_kept(void) {
  unsigned item;

  power_on_with(0U, 0U, true);
  open_callsigns();
  portable(true);
  callsigns_full();
  step(BUTTON_EVENT_ENTER);
  for (item = 0U; item < ITEMS; ++item) {
    run_to_phase(TRAINING_PHASE_ITEM);
    step(LONG_EVENT(BUTTON_EVENT_NEXT));
    step(ENTER_EVENT);
  }
  run_to_phase(TRAINING_PHASE_END);
  step_dirty(BUTTON_EVENT_ENTER, (uint8_t)(PAGE(0) | PAGE(1) | PAGE(2) | PAGE(3) | PAGE(7)));
  TEST_ASSERT(is_cfgp("RX", "Full", "On", 7));
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  vary_type_callsigns();
  TEST_ASSERT(menu_row_is(6, "Portable", "Off", false));
  step(BUTTON_EVENT_MENU);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_cfgp("RX", "Full", "On", 7));
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_cfgp("RX", "Full", "On", 7));
  TEST_ASSERT_EQUAL(0U, fake_iap_command_count(2U) + fake_iap_command_count(3U));
}

/* V-274, F42: the Vary Speed Portable row with a Content Type step, its edit, and Random with a stored On. */
static void test_v274_vary_portable(void) {
  power_on_with(0U, 0U, true);
  open_vary();
  vary_type_callsigns();
  portable(true);
  TEST_ASSERT(menu_row_is(6, "Portable", "On", false));
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6)));
  TEST_ASSERT(menu_row_is(4, "Length", "3", false));
  TEST_ASSERT(menu_row_is(5, "Vary Length", "On", false));
  TEST_ASSERT(menu_row_is(6, "Portable", "-", false));
  step_dirty(BUTTON_EVENT_NEXT, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5) | PAGE(6)));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false));
  TEST_ASSERT(menu_row_is(6, "Portable", "On", false));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step_dirty(BUTTON_EVENT_ENTER, PAGE(6));
  TEST_ASSERT(portable_edit_is(6, "On"));
  step_dirty(BUTTON_EVENT_PREV, PAGE(6));
  TEST_ASSERT(portable_edit_is(6, "Off"));
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  /* Random with the stored On: no flag, Random words of 3 to 8 characters with no '/'. */
  vary_type_random();
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  run_to_phase(TRAINING_PHASE_ITEM);
  TEST_ASSERT(strchr(training_item_text(), '/') == NULL);
  TEST_ASSERT(training_item_length() <= KOCH_WORD_LEN_MAX);
  step(LONG_EVENT(BUTTON_EVENT_MENU));
  step(BUTTON_EVENT_ENTER);
  vary_type_callsigns();
  TEST_ASSERT(menu_row_is(6, "Portable", "On", false));
}

/* One start action of the Callsigns screen at RX index @p rx; @p is_on gives PORT ON first. */
static void callsigns_start(uint16_t rx, bool is_on, bool is_full) {
  power_on_with(rx, 0U, true);
  open_callsigns();
  if (is_full) {
    callsigns_full();
  }
  if (is_on) {
    portable(true);
  }
  step(BUTTON_EVENT_ENTER);
}

/* V-275, V-276, V-278, F39, F45, M73, C-27: the message rule by the Portable value on the Callsigns screen. */
static void test_v275_v276_callsigns_message(void) {
  static const uint16_t blocked_on[] = {0U, 5U, 17U, 23U, 24U, 30U, 32U};
  static const uint16_t started_on[] = {33U, 34U, 60U};
  static const uint16_t blocked_off[] = {0U, 12U, 23U};
  static const uint16_t started_off[] = {24U, 32U, 33U};
  char text[16];
  size_t index;

  for (index = 0U; index < sizeof(blocked_on) / sizeof(blocked_on[0]); ++index) {
    callsigns_start(blocked_on[index], true, false);
    (void)snprintf(text, sizeof(text), "Learned L%u", (unsigned)(blocked_on[index] + 1U));
    TEST_ASSERT(is_cfgp("RX", text, "On", 7));
    TEST_ASSERT(is_noslash());
    TEST_ASSERT_EQUAL(0U, fake_player_start_count());
    TEST_ASSERT_EQUAL(0U, fake_iap_command_count(2U) + fake_iap_command_count(3U));
  }
  for (index = 0U; index < sizeof(started_on) / sizeof(started_on[0]); ++index) {
    callsigns_start(started_on[index], true, false);
    TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  }
  callsigns_start(0U, true, true);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  for (index = 0U; index < sizeof(blocked_off) / sizeof(blocked_off[0]); ++index) {
    callsigns_start(blocked_off[index], false, false);
    TEST_ASSERT(is_nodigit());
  }
  for (index = 0U; index < sizeof(started_off) / sizeof(started_off[0]); ++index) {
    callsigns_start(started_off[index], false, false);
    TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
    run_to_phase(TRAINING_PHASE_ITEM);
    TEST_ASSERT(strchr(training_item_text(), '/') == NULL);
  }
  /* V-275 index 24: a second enter, focus steps, then PORT OFF clears the message, and the start works. */
  callsigns_start(24U, true, false);
  step_dirty(BUTTON_EVENT_ENTER, 0U);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_PREV);
  TEST_ASSERT(is_noslash());
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(3) | PAGE(4) | PAGE(5)));
  TEST_ASSERT(body_off(4, 5));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  TEST_ASSERT(is_cfgp("RX", "Learned L25", "Off", 7));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(hdr("RX 32/32 Callsigns   1/20"));
}

/* F46, C-26: a blocked start with On, then Portable Off: the message goes; the next block shows the digit text. */
static void test_f46_message_text_follows_value(void) {
  callsigns_start(0U, true, false);
  TEST_ASSERT(is_noslash());
  portable(false);
  TEST_ASSERT(body_off(4, 5));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_nodigit());
  portable(true);
  TEST_ASSERT(body_off(4, 5));
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_noslash());
}

/* V-277, V-278: the message rule on the Vary Speed screen; Random never blocks. */
static void test_v277_vary_message(void) {
  power_on_with(24U, 32U, true);
  open_vary();
  vary_type_callsigns();
  portable(true);
  step_dirty(BUTTON_EVENT_ENTER, (uint8_t)(PAGE(4) | PAGE(5)));
  TEST_ASSERT(is_noslash());
  TEST_ASSERT(menu_row_is(6, "Portable", "On", false));
  TEST_ASSERT(start_button());
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  step_dirty(BUTTON_EVENT_PREV, (uint8_t)(PAGE(4) | PAGE(5) | PAGE(6)));
  TEST_ASSERT(menu_row_is(4, "Length", "-", false));
  TEST_ASSERT(menu_row_is(5, "Vary Length", "-", false));
  step(BUTTON_EVENT_ENTER);
  step(BUTTON_EVENT_NEXT);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  /* TX index 32 blocks, index 33 starts (V-278). */
  power_on_with(24U, 32U, true);
  open_vary();
  vary_type_callsigns();
  vary_tx();
  portable(true);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT(is_noslash());
  power_on_with(24U, 33U, true);
  open_vary();
  vary_type_callsigns();
  vary_tx();
  portable(true);
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
  /* Random with a stored On never blocks. */
  power_on_with(0U, 0U, true);
  open_vary();
  vary_type_callsigns();
  portable(true);
  vary_type_random();
  step(BUTTON_EVENT_ENTER);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_GAP, training_phase());
}

/* V-279: the longest texts stay inside column 24; the edit band leaves x 42-90 of the row off. */
static void test_v279_longest_texts(void) {
  int y;
  int x;

  power_on_with(65534U, 0U, true);
  open_callsigns();
  portable(true);
  TEST_ASSERT(is_cfgp("RX", "Learned L65535", "On", 7));
  step(BUTTON_EVENT_PREV);
  step(BUTTON_EVENT_ENTER);
  for (y = 24; y <= 31; ++y) {
    for (x = 42; x <= 90; ++x) {
      TEST_ASSERT(!pixel(x, y));
    }
  }
}

/* V-280, AC-T100: a 14-character portable item in an RX session; the header, the keys and the player input. */
static void test_v280_session(void) {
  start_portable(false, TRAINING_ITEM_LEN_MAX, true);
  TEST_ASSERT(hdr("RX 32/32 Callsigns   1/20"));
  TEST_ASSERT_EQUAL(FULL, keyboard_count());
  TEST_ASSERT_EQUAL(TRAINING_ITEM_LEN_MAX, strlen(fake_player_last_text()));
  start_portable(true, TRAINING_ITEM_LEN_MAX, true);
  TEST_ASSERT(hdr("TX 20/20 Callsigns   1/20"));
}

#endif

int main(void) {
#if HAS_PORTABLE
  run_fresh(fresh_v270_opening, "V-270 opening");
#endif
  TEST_RUN(test_v281_off_sessions);
#if HAS_PORTABLE
  TEST_RUN(test_v266_item_line);
  TEST_RUN(test_v267_bar_gaps);
  TEST_RUN(test_v268_rx_picks);
  TEST_RUN(test_v269_tx_bar);
  TEST_RUN(test_v271_portable_edit);
  TEST_RUN(test_v272_values_kept);
  TEST_RUN(test_v274_vary_portable);
  TEST_RUN(test_v275_v276_callsigns_message);
  TEST_RUN(test_f46_message_text_follows_value);
  TEST_RUN(test_v277_vary_message);
  TEST_RUN(test_v279_longest_texts);
  TEST_RUN(test_v280_session);
#endif
  return TEST_FINISH();
}
