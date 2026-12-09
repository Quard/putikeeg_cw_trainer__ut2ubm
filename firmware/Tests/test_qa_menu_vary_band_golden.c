/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * QA goldens of the speed band work (references/internal/training_spec.md section 26: AC-T84, AC-T85, AC-T83 rows
 * 1-5 and 7, F27, F28, F32; ui-ux.md 9.11: V-262). The real menu, buttons, modes, engine, RNG, keyboard and callsign
 * generator run with a fake keyer, player and Koch item source.
 *
 * Each script records every pass and every input that makes a page dirty: the tick, the dirty mask and the whole
 * frame. Then it clears the dirty flags. A hash of the records is the golden. The goldens first came from this file
 * built against commit 5c62558, the code before the speed band. The file uses only interfaces of that commit, so it
 * builds there unchanged. The portable callsign work (training_spec.md section 28) adds the Portable row to both
 * configuration screens, so the goldens now come from that tree. A QA_BAND_DUMP compare with the build at commit
 * c070856 shows only the Portable row, the focus step to it and the dirty pages that the row adds (AC-T101 (a), (b),
 * (c) and (e)).
 *
 * Koch, Callsigns, the menu, the Free Training list and the configuration screens must be bit-identical, frames and
 * dirty masks. In a Vary Speed session state, the band page (RX page 5, TX page 6) is left out of the frame, and its
 * dirty bit is left out from the session start to the leave. So every other page of a Vary Speed session must equal
 * the code without the band, and the end screen and the list after it must be bit-identical too. A session pass that
 * makes only the band page dirty is counted and goes into the hash (0 before the band).
 *
 * QA_BAND_DUMP=<file> writes the records to the file, for a byte compare of the two builds.
 */

#include <stdlib.h>

#include "modes/free_training.h"
#include "qa/qa_vary_nav.h"

#define G_FB_SIZE (LCD_PAGE_COUNT * LCD_WIDTH)
#define G_NO_PAGE (-1)
#define G_GUARD 30000U
#define G_LONG_HOLD_MS ((uint16_t)(BUTTONS_DEBOUNCE_MS + BUTTONS_LONG_PRESS_MS + 50U))
#define G_CS_ROW_MODE 1U
#define G_CS_ROW_CHARS 2U
/*
 * The focus places of the Callsigns screen from Start to Start: Mode, Chars and Start, and with the Portable row of
 * ui-ux.md 5.23.2 also Portable. The file builds at commit c070856 too (no TRAINING_FREE_PORTABLE there), so a
 * QA_BAND_DUMP of both builds can be compared.
 */
#if defined(TRAINING_FREE_PORTABLE)
#define G_CS_FOCUS_PLACES 4U
#else
#define G_CS_FOCUS_PLACES 3U
#endif

/* ---------- Recorder ---------- */

static FILE* g_dump;
static uint32_t g_hash;
static unsigned g_records;
static unsigned g_band_only;
static unsigned g_noband_failures;
/* The band page of the Vary Speed session that runs, or G_NO_PAGE. */
static int g_band_page = G_NO_PAGE;
/* The band row that must stay off (Koch and Callsigns sessions), or G_NO_PAGE. */
static int g_noband_row = G_NO_PAGE;

static void g_add(uint8_t value) {
  g_hash ^= value;
  g_hash *= 16777619U;
}

static bool g_is_session_phase(void) {
  const training_phase_t phase = training_phase();
  return (phase == TRAINING_PHASE_GAP) || (phase == TRAINING_PHASE_ITEM) || (phase == TRAINING_PHASE_RESULT);
}

static void g_begin(const char* name) {
  g_hash = 2166136261U;
  g_records = 0U;
  g_band_only = 0U;
  g_noband_failures = 0U;
  g_band_page = G_NO_PAGE;
  g_noband_row = G_NO_PAGE;
  if (g_dump != NULL) {
    fprintf(g_dump, "\n#section %s\n", name);
  }
}

/* Records the frame when a page is dirty, then clears the dirty flags. */
static void g_after(void) {
  static uint8_t frame[G_FB_SIZE];
  const bool is_masked_frame = (g_band_page != G_NO_PAGE) && g_is_session_phase();
  uint8_t dirty = lcd_fb_dirty_mask();
  uint8_t page;

  if ((g_noband_row != G_NO_PAGE) && g_is_session_phase()) {
    int x;
    int y;
    for (y = 8 * g_noband_row; y < 8 * g_noband_row + 8; ++y) {
      for (x = 0; x < 128; ++x) {
        if (pixel(x, y)) {
          ++g_noband_failures;
        }
      }
    }
  }
  if (g_band_page != G_NO_PAGE) {
    const uint8_t band_bit = PAGE(g_band_page);
    if (((dirty & band_bit) != 0U) && ((dirty & (uint8_t)~band_bit) == 0U) && g_is_session_phase()) {
      ++g_band_only;
    }
    dirty = (uint8_t)(dirty & (uint8_t)~band_bit);
  }
  if (dirty != 0U) {
    for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
      memcpy(&frame[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
    }
    if (is_masked_frame) {
      memset(&frame[(size_t)g_band_page * LCD_WIDTH], 0, LCD_WIDTH);
    }
    g_add((uint8_t)harness_now);
    g_add((uint8_t)(harness_now >> 8));
    g_add(dirty);
    for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
      size_t index;
      for (index = 0U; index < LCD_WIDTH; ++index) {
        g_add(frame[page * LCD_WIDTH + index]);
      }
    }
    if (g_dump != NULL) {
      size_t index;
      fprintf(g_dump, "t=%u dirty=%02X ", (unsigned)harness_now, (unsigned)dirty);
      for (index = 0U; index < G_FB_SIZE; ++index) {
        fprintf(g_dump, "%02X", frame[index]);
      }
      fputc('\n', g_dump);
    }
    ++g_records;
  }
  harness_clear_dirty();
}

/* Whole-screen render probes (V-263): on at each change of the session state while g_is_probing is set. */
static bool g_is_probing;
static uint8_t g_probe_key[5];

/* Records a whole-screen render of the state, then puts the frame of the step back. */
static void g_probe(void) {
  static uint8_t saved[G_FB_SIZE];
  uint8_t page;
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    memcpy(&saved[page * LCD_WIDTH], lcd_fb_page(page), LCD_WIDTH);
  }
  menu_render();
  g_after();
  for (page = 0U; page < LCD_PAGE_COUNT; ++page) {
    memcpy(lcd_fb_page(page), &saved[page * LCD_WIDTH], LCD_WIDTH);
  }
  harness_clear_dirty();
}

static void g_after_step(void) {
  uint8_t key[5];
  g_after();
  if (!g_is_probing) {
    return;
  }
  key[0] = (uint8_t)training_phase();
  key[1] = training_wrong_attempts();
  key[2] = (uint8_t)training_answer_length();
  key[3] = training_is_skipped() ? 1U : 0U;
  key[4] = training_item_number();
  if (memcmp(key, g_probe_key, sizeof(key)) != 0) {
    memcpy(g_probe_key, key, sizeof(key));
    g_probe();
  }
}

static bool g_end(uint32_t expected, const char* name) {
  g_add((uint8_t)g_band_only);
  g_add((uint8_t)g_noband_failures);
  printf("golden %s: 0x%08lXU, %u records, %u band-only passes, %u band pixels\n", name, (unsigned long)g_hash,
         g_records, g_band_only, g_noband_failures);
  if (g_dump != NULL) {
    fprintf(g_dump, "#end %s hash=0x%08lX band_only=%u noband=%u\n", name, (unsigned long)g_hash, g_band_only,
            g_noband_failures);
  }
  return TEST_ASSERT_EQUAL(expected, g_hash) && TEST_ASSERT_EQUAL(0U, g_band_only) &&
         TEST_ASSERT_EQUAL(0U, g_noband_failures);
}

/* ---------- Drivers that record ---------- */

static void g_pass(void) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_pass();
  g_after_step();
}

static void g_ev(button_event_t event) {
  harness_set_time((uint16_t)(harness_now + 1U));
  harness_event(event);
  g_after_step();
}

static void g_evs(button_event_t event, unsigned count) {
  for (; count > 0U; --count) {
    g_ev(event);
  }
}

static void g_run_ms(unsigned duration) {
  for (; duration > 0U; --duration) {
    g_pass();
  }
}

static bool g_run_to(training_phase_t phase) {
  unsigned guard;
  for (guard = 0U; (training_phase() != phase) && (guard < G_GUARD); ++guard) {
    g_pass();
  }
  return TEST_ASSERT_EQUAL(phase, training_phase());
}

/* Passes until the blank moment or the end screen. */
static void g_run_to_gap_or_end(void) {
  unsigned guard;
  for (guard = 0U;
       (training_phase() != TRAINING_PHASE_GAP) && (training_phase() != TRAINING_PHASE_END) && (guard < G_GUARD);
       ++guard) {
    g_pass();
  }
}

static void g_pins_for(uint8_t mask, unsigned duration) {
  fake_button_pins_set(mask);
  g_run_ms(duration);
}

static void g_long_back(void) {
  g_pins_for(BUTTON_BIT_MENU, G_LONG_HOLD_MS);
  g_pins_for(0U, QVN_PROBE_MS);
}

/* RX: the group taps from the whole set down to @p character. */
static void g_pick(char character) {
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
    g_ev(qvn_group_taps[group]);
    if (keyboard_depth() == 0U) {
      return;
    }
  }
}

static char g_other(char character) { return (keyboard_char(0U) == character) ? keyboard_char(1U) : keyboard_char(0U); }

/* RX: the whole item, with a wrong first character when @p is_wrong. */
static void g_rx_answer(bool is_wrong) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    g_pick(((index == 0U) && is_wrong) ? g_other(item[0]) : item[index]);
    if (training_phase() != TRAINING_PHASE_ITEM) {
      return;
    }
  }
}

static void g_key(keyer_event_t event) {
  fake_keyer_push_event(event);
  g_pass();
}

/* TX: the elements of @p character, without the CHAR_GAP when @p is_half. */
static void g_key_char(char character, bool is_half) {
  const uint8_t pattern = morse_encode(character);
  uint8_t shift = 0U;
  while ((uint8_t)(pattern >> shift) > 1U) {
    ++shift;
  }
  while (shift != 0U) {
    --shift;
    g_key((((pattern >> shift) & 1U) != 0U) ? KEYER_EVENT_DAH : KEYER_EVENT_DIT);
    if (is_half) {
      return;
    }
  }
  g_key(KEYER_EVENT_CHAR_GAP);
}

static char g_tx_wrong(char character) { return (character == 'E') ? 'T' : 'E'; }

/* TX: the item from position @p first, with a wrong character at position @p wrong (or none past the end). */
static void g_tx_key_text(size_t wrong) {
  char item[TRAINING_TEXT_SIZE];
  size_t index;
  memcpy(item, (const char*)training_item_text(), sizeof(item));
  for (index = 0U; item[index] != '\0'; ++index) {
    if (index == wrong) {
      g_key_char(g_tx_wrong(item[index]), false);
      return;
    }
    g_key_char(item[index], false);
  }
}

/* ---------- Program screens ---------- */

/* Callsigns screen, from the focus on Start: row @p row (Mode or Chars) gets value @p value, the focus back on Start.
 */
static void g_cs_set(uint8_t row, uint8_t value) {
  g_evs(BUTTON_EVENT_NEXT, row);
  g_ev(BUTTON_EVENT_ENTER);
  g_ev(BUTTON_EVENT_PREV);
  g_evs(BUTTON_EVENT_NEXT, value);
  g_ev(BUTTON_EVENT_ENTER);
  g_evs(BUTTON_EVENT_PREV, row);
}

/* Vary Speed screen: qvn_set() through the recorder. */
static void g_vary_set(uint8_t row, uint8_t value) {
  const bool is_up = row <= QVN_ROW_TYPE;
  const unsigned moves = is_up ? row : (unsigned)(QVN_ROW_VARY + 1U - row);
  const uint8_t low = (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MIN : 0U;
  const uint8_t high = (row == QVN_ROW_LENGTH) ? QVM_LENGTH_MAX : 1U;
  g_evs(is_up ? BUTTON_EVENT_NEXT : BUTTON_EVENT_PREV, moves);
  g_ev(BUTTON_EVENT_ENTER);
  g_evs(BUTTON_EVENT_PREV, (unsigned)(high - low));
  g_evs(BUTTON_EVENT_NEXT, (unsigned)(value - low));
  g_ev(BUTTON_EVENT_ENTER);
  g_evs(is_up ? BUTTON_EVENT_PREV : BUTTON_EVENT_NEXT, moves);
}

static void g_vary_configure(bool is_tx, bool is_callsigns, uint8_t length, bool is_vary_off) {
  g_vary_set(QVN_ROW_MODE, is_tx ? 1U : 0U);
  g_vary_set(QVN_ROW_CHARS, 1U);
  g_vary_set(QVN_ROW_TYPE, 0U);
  g_vary_set(QVN_ROW_LENGTH, length);
  g_vary_set(QVN_ROW_VARY, is_vary_off ? 1U : 0U);
  if (is_callsigns) {
    g_vary_set(QVN_ROW_TYPE, 1U);
  }
}

/* Main menu row 3, enter: the Free Training list. */
static void g_open_list(void) {
  g_evs(BUTTON_EVENT_NEXT, 2U);
  g_ev(BUTTON_EVENT_ENTER);
}

static void g_power_on(void) {
  fake_iap_reset();
  harness_power_on();
  fake_koch_item_reset();
  harness_clear_dirty();
  harness_set_time(HARNESS_T0);
}

/* A Callsigns session from the main menu: Mode @p is_tx, Chars Full. The press on Start at the next tick. */
static void g_start_callsigns(bool is_tx) {
  g_open_list();
  g_ev(BUTTON_EVENT_ENTER);
  g_cs_set(G_CS_ROW_MODE, is_tx ? 1U : 0U);
  g_cs_set(G_CS_ROW_CHARS, 1U);
  g_ev(BUTTON_EVENT_ENTER);
  TEST_ASSERT(training_is_free() && !training_is_vary_speed());
}

/* A Vary Speed session from the main menu with Chars Full. */
static void g_start_vary(bool is_tx, bool is_callsigns, uint8_t length, bool is_vary_off) {
  g_open_list();
  g_ev(BUTTON_EVENT_NEXT);
  g_ev(BUTTON_EVENT_ENTER);
  g_vary_configure(is_tx, is_callsigns, length, is_vary_off);
  g_band_page = is_tx ? 6 : 5;
  g_ev(BUTTON_EVENT_ENTER);
  TEST_ASSERT(training_is_vary_speed());
}

/* ---------- Session scripts ---------- */

#define RX_RIGHT 0U
#define RX_WRONG_ONCE 1U
#define RX_FAILED 2U
#define RX_SKIP 3U
#define RX_SKIP_WRONG 4U
#define RX_KINDS 5U

/* RX: one item in the way of @p kind, with replays and a narrowing tap undo, to its last RESULT. */
static void g_rx_item(uint8_t kind) {
  unsigned attempt;
  if (!g_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  if (kind == RX_SKIP) {
    g_ev(LONG_EVENT(R_TAP));
    g_ev(LONG_EVENT(ENTER_EVENT));
    g_ev(ENTER_EVENT);
    return;
  }
  if (kind == RX_SKIP_WRONG) {
    g_rx_answer(true);
    g_ev(LONG_EVENT(R_TAP));
    g_ev(ENTER_EVENT);
    return;
  }
  if (kind == RX_FAILED) {
    /* With unlimited attempts, four wrong answers and then the skip (the answer state comes only from a skip). */
    attempt = 0U;
    do {
      (void)g_run_to(TRAINING_PHASE_ITEM);
      g_rx_answer(true);
      ++attempt;
    } while ((attempt < 4U) && (training_last_check() != TRAINING_CHECK_FAILED));
    if (training_last_check() != TRAINING_CHECK_FAILED) {
      g_ev(LONG_EVENT(R_TAP));
    }
    g_ev(LONG_EVENT(ENTER_EVENT));
    g_ev(ENTER_EVENT);
    return;
  }
  if (kind == RX_WRONG_ONCE) {
    g_ev(L_TAP);
    g_ev(LONG_EVENT(M_TAP));
    g_rx_answer(true);
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_ev(LONG_EVENT(ENTER_EVENT));
  }
  g_rx_answer(false);
}

#define TX_RIGHT 0U
#define TX_WRONG_ONCE 1U
#define TX_PAUSE 2U
#define TX_FAILED 3U
#define TX_SKIP_HALF 4U
#define TX_SKIP_WRONG 5U
#define TX_KINDS 6U

/* TX: one item in the way of @p kind, with a dropped start-pause element. */
static void g_tx_item(uint8_t kind) {
  unsigned attempt;
  /* An element in the pause is dropped up to its CHAR_GAP (D-T15). */
  g_key(KEYER_EVENT_DIT);
  g_key(KEYER_EVENT_CHAR_GAP);
  if (!g_run_to(TRAINING_PHASE_ITEM)) {
    return;
  }
  if (kind == TX_SKIP_HALF) {
    if (training_item_length() > 1U) {
      g_key_char(training_item_text()[0], false);
    }
    g_key(KEYER_EVENT_DAH);
    g_ev(LONG_EVENT(R_TAP));
    return;
  }
  if (kind == TX_SKIP_WRONG) {
    g_tx_key_text(0U);
    g_ev(LONG_EVENT(R_TAP));
    return;
  }
  if (kind == TX_FAILED) {
    attempt = 0U;
    do {
      (void)g_run_to(TRAINING_PHASE_ITEM);
      g_tx_key_text(training_item_length() - 1U);
      ++attempt;
    } while ((attempt < 6U) && (training_last_check() != TRAINING_CHECK_FAILED));
    if (training_last_check() != TRAINING_CHECK_FAILED) {
      (void)g_run_to(TRAINING_PHASE_ITEM);
      g_tx_key_text(99U);
    }
    return;
  }
  if ((kind == TX_PAUSE) && (training_item_length() > 1U)) {
    g_key_char(training_item_text()[0], false);
    g_key(KEYER_EVENT_WORD_GAP);
    (void)g_run_to(TRAINING_PHASE_ITEM);
  } else if (kind != TX_RIGHT) {
    g_tx_key_text(0U);
    (void)g_run_to(TRAINING_PHASE_ITEM);
  }
  g_tx_key_text(99U);
}

static void g_rx_session(unsigned first_kind) {
  unsigned item = 0U;
  while ((training_phase() != TRAINING_PHASE_END) && (item < 60U)) {
    g_rx_item((uint8_t)((item + first_kind) % RX_KINDS));
    g_run_to_gap_or_end();
    ++item;
  }
}

static void g_tx_session(unsigned first_kind) {
  unsigned item = 0U;
  while ((training_phase() != TRAINING_PHASE_END) && (item < 60U)) {
    g_tx_item((uint8_t)((item + first_kind) % TX_KINDS));
    g_run_to_gap_or_end();
    ++item;
  }
}

/* The free end screen: enter opens the configuration screen; then menu/back and a second menu/back to the main menu. */
static void g_leave_end_screen(void) {
  g_ev(BUTTON_EVENT_ENTER);
  g_band_page = G_NO_PAGE;
  g_ev(BUTTON_EVENT_MENU);
  g_ev(BUTTON_EVENT_MENU);
}

/* ---------- Scenarios ---------- */

/* AC-T84: the main menu, the Free Training list, the Vary Speed and Callsigns screens with every step and message. */
static void test_menu_and_screens(void) {
  g_power_on();
  g_begin("screens");
  lcd_fb_mark_all_dirty();
  g_after();
  g_open_list();
  g_ev(BUTTON_EVENT_NEXT);
  g_ev(BUTTON_EVENT_PREV);
  g_ev(BUTTON_EVENT_NEXT);
  g_ev(BUTTON_EVENT_ENTER);
  g_evs(BUTTON_EVENT_NEXT, 6U);
  g_evs(BUTTON_EVENT_PREV, 6U);
  g_vary_set(QVN_ROW_LENGTH, 8U);
  g_vary_set(QVN_ROW_VARY, 1U);
  g_vary_set(QVN_ROW_TYPE, 1U);
  g_ev(BUTTON_EVENT_ENTER);
  g_vary_set(QVN_ROW_MODE, 1U);
  g_ev(BUTTON_EVENT_ENTER);
  g_vary_set(QVN_ROW_TYPE, 0U);
  g_vary_set(QVN_ROW_MODE, 0U);
  g_ev(BUTTON_EVENT_MENU);
  g_ev(BUTTON_EVENT_PREV);
  g_ev(BUTTON_EVENT_ENTER);
  g_evs(BUTTON_EVENT_NEXT, G_CS_FOCUS_PLACES);
  g_ev(BUTTON_EVENT_ENTER);
  g_cs_set(G_CS_ROW_MODE, 1U);
  g_cs_set(G_CS_ROW_MODE, 0U);
  g_ev(BUTTON_EVENT_MENU);
  g_ev(BUTTON_EVENT_MENU);
  g_ev(BUTTON_EVENT_NEXT);
  g_ev(BUTTON_EVENT_PREV);
  TEST_ASSERT(g_end(0x7FE5CF0CU, "screens"));
}

/* V-262, F28: Koch Receiving with every answer kind to the end screen, the start screen again, the main menu. */
static void test_koch_rx(void) {
  g_power_on();
  g_begin("koch rx");
  fake_koch_item_push("K");
  fake_koch_item_push("M");
  fake_koch_item_push("KM");
  fake_koch_item_push("MK");
  fake_koch_item_push("K");
  harness_open_start_screen(0U);
  g_after();
  g_ev(BUTTON_EVENT_NEXT);
  g_noband_row = 5;
  g_ev(BUTTON_EVENT_ENTER);
  g_rx_session(1U);
  TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
  g_noband_row = G_NO_PAGE;
  g_ev(BUTTON_EVENT_ENTER);
  g_ev(BUTTON_EVENT_MENU);
  TEST_ASSERT(g_end(0x6390C493U, "koch rx"));
}

/* V-262, F28: Koch Sending in the 4 combinations of Show CW Code and TX Char Marker, unlimited in two of them. */
static void test_koch_tx(void) {
  unsigned run;
  for (run = 0U; run < 4U; ++run) {
    char name[32];
    (void)snprintf(name, sizeof(name), "koch tx %u", run);
    g_power_on();
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, run & 1U);
    (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, (run >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, ((run + 1U) >> 1U) & 1U);
    g_begin(name);
    fake_koch_item_push("KM");
    fake_koch_item_push("K");
    fake_koch_item_push("MKM");
    fake_koch_item_push("M");
    harness_open_start_screen(1U);
    g_after();
    g_noband_row = 6;
    g_ev(BUTTON_EVENT_ENTER);
    g_tx_session(run);
    TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
    g_noband_row = G_NO_PAGE;
    g_ev(BUTTON_EVENT_ENTER);
    g_ev(BUTTON_EVENT_MENU);
    {
      static const uint32_t expected[4] = {0x2F8DA2DEU, 0x1EB0A71CU, 0x0E62D379U, 0xA1A03923U};
      TEST_ASSERT(g_end(expected[run], name));
    }
  }
}

/* V-262, F28: Callsigns RX and TX sessions with every answer kind to the end screen and back to the main menu. */
static void test_callsigns(void) {
  unsigned run;
  for (run = 0U; run < 2U; ++run) {
    static const uint32_t expected[2] = {0xBED0D303U, 0x97BF07EAU};
    const bool is_tx = run == 1U;
    g_power_on();
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
    g_begin(is_tx ? "callsigns tx" : "callsigns rx");
    g_noband_row = is_tx ? 6 : 5;
    g_start_callsigns(is_tx);
    if (is_tx) {
      g_tx_session(0U);
    } else {
      g_rx_session(0U);
    }
    TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
    g_noband_row = G_NO_PAGE;
    g_ev(BUTTON_EVENT_ENTER);
    g_ev(BUTTON_EVENT_MENU);
    g_ev(BUTTON_EVENT_MENU);
    TEST_ASSERT(g_end(expected[run], is_tx ? "callsigns tx" : "callsigns rx"));
  }
}

/*
 * AC-T85, F32, AC-T84 (end screen): Vary Speed sessions of both modes and content types with every answer kind,
 * the band page left out. The end screen, the configuration screen after it and the list are bit-identical.
 */
static void test_vary_sessions(void) {
  unsigned run;
  for (run = 0U; run < 6U; ++run) {
    static const uint32_t expected[6] = {0x08DA4AA5U, 0x0F21BBAAU, 0x410D6915U, 0x243A35BDU, 0xCB97BF65U, 0x61CD0C2DU};
    const bool is_tx = (run & 1U) != 0U;
    const bool is_callsigns = run >= 4U;
    char name[32];
    (void)snprintf(name, sizeof(name), "vary %u", run);
    g_power_on();
    (void)settings_set(is_tx ? SETTINGS_ID_TX_WPM : SETTINGS_ID_RX_WPM, (run < 2U) ? 50U : 12U);
    (void)settings_set(is_tx ? SETTINGS_ID_TX_EFF_WPM : SETTINGS_ID_RX_EFF_WPM, (run < 2U) ? 10U : 12U);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, (run >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_RX_UNLIMITED, (run >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, (run >> 2U) & 1U);
    g_begin(name);
    g_start_vary(is_tx, is_callsigns, (uint8_t)(3U + run), (run & 2U) != 0U);
    if (is_tx) {
      g_tx_session(run);
    } else {
      g_rx_session(run);
    }
    TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
    g_leave_end_screen();
    TEST_ASSERT(g_end(expected[run], name));
  }
}

/*
 * AC-T83, F27, V-259 rows 1-5 and 7: VTX(30, 30), Length 4, Vary Length Off, in the 8 combinations of Show CW Code,
 * TX Char Marker and TX Attempts. Cases (a) to (f) on their own items, a half-keyed character at the skips.
 */
static void test_tx_answer_state_rows(void) {
  unsigned combination;
  for (combination = 0U; combination < 8U; ++combination) {
    static const uint32_t expected[8] = {0xD78B4994U, 0x87F83186U, 0x3754A3DDU, 0x0A5057C6U,
                                         0xA7ED59A8U, 0xA62A4169U, 0xBE46A428U, 0x2EE033E9U};
    const bool is_unlimited = (combination & 4U) != 0U;
    char name[32];
    unsigned attempt;
    (void)snprintf(name, sizeof(name), "v259 %u", combination);
    g_power_on();
    (void)settings_set(SETTINGS_ID_TX_WPM, 30U);
    (void)settings_set(SETTINGS_ID_TX_EFF_WPM, 30U);
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, combination & 1U);
    (void)settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, (combination >> 1U) & 1U);
    (void)settings_set(SETTINGS_ID_TX_UNLIMITED, is_unlimited ? 1U : 0U);
    g_begin(name);
    g_start_vary(true, false, 4U, true);
    if (!is_unlimited) {
      /* (a): the third wrong attempt is a wrong character at the third position. */
      for (attempt = 0U; attempt < 3U; ++attempt) {
        (void)g_run_to(TRAINING_PHASE_ITEM);
        g_tx_key_text(2U);
      }
      g_run_to_gap_or_end();
      /* (b): the third wrong attempt is a pause too long after two correct characters. */
      for (attempt = 0U; attempt < 3U; ++attempt) {
        (void)g_run_to(TRAINING_PHASE_ITEM);
        g_key_char(training_item_text()[0], false);
        g_key_char(training_item_text()[1], false);
        g_key(KEYER_EVENT_WORD_GAP);
      }
      g_run_to_gap_or_end();
    }
    /* (c): a long next in Item before a correct character, a half-keyed character. */
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_key_char(training_item_text()[0], true);
    g_ev(LONG_EVENT(R_TAP));
    g_run_to_gap_or_end();
    /* (d): a long next after two correct characters, a half-keyed third. */
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_key_char(training_item_text()[0], false);
    g_key_char(training_item_text()[1], false);
    g_key_char(training_item_text()[2], true);
    g_ev(LONG_EVENT(R_TAP));
    g_run_to_gap_or_end();
    /* (e): a long next in a Wrong: <character> result. */
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_key_char(training_item_text()[0], false);
    g_tx_key_text(1U);
    g_ev(LONG_EVENT(R_TAP));
    g_run_to_gap_or_end();
    /* (f): a long next in a Wrong: pause too long result. */
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_key_char(training_item_text()[0], false);
    g_key(KEYER_EVENT_WORD_GAP);
    g_ev(LONG_EVENT(R_TAP));
    g_run_to_gap_or_end();
    (void)g_run_to(TRAINING_PHASE_ITEM);
    g_long_back();
    g_band_page = G_NO_PAGE;
    g_ev(BUTTON_EVENT_MENU);
    TEST_ASSERT(g_end(expected[combination], name));
  }
}

/*
 * F29: a long menu/back in each session state of V-252 (start pause, Item, Wrong, the answer state or failed result,
 * the blank moment, the end screen) and menu/back on the end screen, both modes. The list after it is bit-identical.
 * F28: then a Callsigns session, then Koch Receiving and Koch Sending from the main menu.
 */
static void test_leaves_then_other_programs(void) {
  unsigned run;
  for (run = 0U; run < 14U; ++run) {
    static const uint32_t expected[14] = {0xD803A77EU, 0x34A36A11U, 0xC1DE219AU, 0xC415A79FU, 0x3C92D12FU,
                                          0xD86069ABU, 0x79761BC1U, 0x463C89C0U, 0xBFD266D0U, 0x3ABBCEE6U,
                                          0x387C7FCDU, 0x2EDA3B5EU, 0x773EAA1BU, 0x599A80CAU};
    const bool is_tx = run >= 7U;
    const unsigned state = run % 7U;
    char name[32];
    unsigned attempt;
    (void)snprintf(name, sizeof(name), "leave %u", run);
    g_power_on();
    g_begin(name);
    g_start_vary(is_tx, false, 4U, false);
    if (state >= 1U) {
      (void)g_run_to(TRAINING_PHASE_ITEM);
    }
    if (state == 2U) {
      if (is_tx) {
        g_tx_key_text(0U);
      } else {
        g_rx_answer(true);
      }
    } else if (state == 3U) {
      for (attempt = 0U; attempt < 3U; ++attempt) {
        (void)g_run_to(TRAINING_PHASE_ITEM);
        if (is_tx) {
          g_tx_key_text(0U);
        } else {
          g_rx_answer(true);
        }
      }
    } else if (state == 4U) {
      if (is_tx) {
        g_tx_key_text(99U);
      } else {
        g_rx_answer(false);
      }
      (void)g_run_to(TRAINING_PHASE_GAP);
    } else if (state >= 5U) {
      if (is_tx) {
        g_tx_session(0U);
      } else {
        g_rx_session(0U);
      }
    }
    if (state == 6U) {
      g_ev(BUTTON_EVENT_MENU);
    } else {
      g_long_back();
    }
    g_band_page = G_NO_PAGE;
    TEST_ASSERT(qvn_is_list_at(1U));
    g_ev(BUTTON_EVENT_ENTER);
    g_ev(BUTTON_EVENT_MENU);
    g_ev(BUTTON_EVENT_PREV);
    g_ev(BUTTON_EVENT_ENTER);
    g_cs_set(G_CS_ROW_MODE, is_tx ? 1U : 0U);
    g_cs_set(G_CS_ROW_CHARS, 1U);
    g_noband_row = is_tx ? 6 : 5;
    g_ev(BUTTON_EVENT_ENTER);
    if (is_tx) {
      g_tx_item(TX_FAILED);
      g_run_to_gap_or_end();
      g_tx_item(TX_RIGHT);
    } else {
      g_rx_item(RX_FAILED);
      g_run_to_gap_or_end();
      g_rx_item(RX_RIGHT);
    }
    g_run_to_gap_or_end();
    g_noband_row = G_NO_PAGE;
    g_long_back();
    g_ev(BUTTON_EVENT_MENU);
    g_evs(BUTTON_EVENT_PREV, 2U);
    fake_koch_item_push("KM");
    fake_koch_item_push("K");
    g_ev(BUTTON_EVENT_ENTER);
    g_noband_row = 5;
    g_ev(BUTTON_EVENT_ENTER);
    g_rx_item(RX_WRONG_ONCE);
    g_run_to_gap_or_end();
    g_noband_row = G_NO_PAGE;
    g_long_back();
    g_ev(BUTTON_EVENT_NEXT);
    g_ev(BUTTON_EVENT_ENTER);
    g_noband_row = 6;
    g_ev(BUTTON_EVENT_ENTER);
    g_tx_item(TX_PAUSE);
    g_run_to_gap_or_end();
    g_noband_row = G_NO_PAGE;
    g_long_back();
    TEST_ASSERT(g_end(expected[run], name));
  }
}

/*
 * V-263, F26, and the render order of receiving_render() and sending_render() (header first): a whole-screen render
 * at each change of the session state equals the render of the code before the band. Koch Receiving from the start
 * screen, Koch Sending with Show CW Code On, Callsigns RX and TX, and Vary Speed RX and TX, each to the end screen.
 */
static void test_render_probes(void) {
  unsigned run;
  for (run = 0U; run < 6U; ++run) {
    static const uint32_t expected[6] = {0xE84E5A67U, 0xB397CD14U, 0xFD46C727U, 0xFCFB35DBU, 0xD8A3308EU, 0x031B7FD6U};
    const bool is_tx = (run & 1U) != 0U;
    char name[32];
    (void)snprintf(name, sizeof(name), "render %u", run);
    g_power_on();
    (void)settings_set(SETTINGS_ID_SHOW_CW_CODE, 1U);
    g_begin(name);
    memset(g_probe_key, 0xFF, sizeof(g_probe_key));
    g_is_probing = true;
    if (run < 2U) {
      fake_koch_item_push("KM");
      fake_koch_item_push("K");
      fake_koch_item_push("MK");
      harness_open_start_screen(is_tx ? 1U : 0U);
      g_after_step();
      g_ev(BUTTON_EVENT_ENTER);
    } else if (run < 4U) {
      g_start_callsigns(is_tx);
    } else {
      g_start_vary(is_tx, false, 3U, false);
    }
    if (is_tx) {
      g_tx_session(1U);
    } else {
      g_rx_session(1U);
    }
    TEST_ASSERT_EQUAL(TRAINING_PHASE_END, training_phase());
    g_is_probing = false;
    g_band_page = G_NO_PAGE;
    TEST_ASSERT(g_end(expected[run], name));
  }
}

int main(void) {
  const char* path = getenv("QA_BAND_DUMP");
  if (path != NULL) {
    g_dump = fopen(path, "w");
  }
  TEST_RUN(test_menu_and_screens);
  TEST_RUN(test_koch_rx);
  TEST_RUN(test_koch_tx);
  TEST_RUN(test_callsigns);
  TEST_RUN(test_vary_sessions);
  TEST_RUN(test_tx_answer_state_rows);
  TEST_RUN(test_leaves_then_other_programs);
  TEST_RUN(test_render_probes);
  if (g_dump != NULL) {
    (void)fclose(g_dump);
  }
  return TEST_FINISH();
}
