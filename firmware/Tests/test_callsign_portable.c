/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * Host tests of the portable callsign generator (references/internal/training_spec.md sections 28.3 and 28.4,
 * AC-T94 to AC-T96, D-T179). The generator runs with the real callsign.c, koch.c and RNG. The model below is typed
 * from sections 23.2, 23.3 and 28.3; it uses rng_fair_below() for each pick.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "callsign/callsign.h"
#include "callsign/callsign_portable.h"
#include "koch/koch.h"
#include "test_assert.h"
#include "util/rng.h"

#define FULL KOCH_WORD_ALPHABET_MAX
#define SLASH_COUNT 24U /* '/' is Koch character 23 */
#define Q_COUNT 25U     /* 'Q' is Koch character 24 */
#define TEXT_SIZE (CALLSIGN_PORTABLE_LENGTH_MAX + 1U)
#define PREFIX_COUNT 100U
#define SUFFIX_COUNT 5U
#define NO_ENTRY 0xFFU

/* Section 23.2 in table order. */
static const char* const model_prefixes[PREFIX_COUNT] = {
    "UR",  "US",  "UT",  "UU",  "UV",  "UW", "UX",  "UY",  "UZ", "EM", "EN", "EO",  "K",  "W",  "N",  "AA", "KB",
    "KH6", "KL7", "KP4", "KH2", "VE",  "VA", "XE",  "CO",  "P4", "HK", "PY", "PU",  "LU", "CE", "CX", "DL", "DK",
    "DJ",  "DO",  "SP",  "SQ",  "OK",  "OM", "HA",  "YO",  "LZ", "YU", "9A", "S5",  "E7", "Z3", "SV", "5B", "TA",
    "ER",  "OE",  "HB",  "HB0", "I",   "IK", "IZ",  "IS0", "9H", "F",  "ON", "PA",  "LX", "G",  "M",  "GM", "GW",
    "EI",  "EA",  "EC",  "EA6", "EA8", "CT", "CT3", "OZ",  "SM", "LA", "OH", "OH0", "TF", "ES", "YL", "LY", "4X",
    "A6",  "UN",  "VU",  "BY",  "HL",  "JA", "JH",  "JR",  "DU", "YB", "VK", "ZL",  "ZS", "CN", "D4",
};

/* D-T165 in list order. */
static const char* const model_suffixes[SUFFIX_COUNT] = {"P", "M", "MM", "AM", "QRP"};

typedef struct {
  char text[TEXT_SIZE];
  uint8_t home_entry;
  uint8_t prefix_entry; /* NO_ENTRY without a portable prefix */
  uint8_t suffix;       /* NO_ENTRY without a portable suffix */
  uint8_t form;         /* NO_ENTRY for a home callsign */
} model_t;

static bool in_set(char character, unsigned count) {
  const unsigned limit = (count > FULL) ? FULL : count;
  return koch_index_of(character) < limit;
}

static bool is_text_allowed(const char* text, unsigned count) {
  for (; *text != '\0'; ++text) {
    if (!in_set(*text, count)) {
      return false;
    }
  }
  return true;
}

/* The @p k-th allowed prefix with @p skipped left out, or NO_ENTRY. Writes the allowed count to @p total. */
static uint8_t model_prefix(unsigned count, unsigned k, uint8_t skipped, unsigned* total) {
  uint8_t found = NO_ENTRY;
  unsigned seen = 0U;
  unsigned index;

  for (index = 0U; index < PREFIX_COUNT; ++index) {
    if ((index != skipped) && is_text_allowed(model_prefixes[index], count)) {
      if (seen == k) {
        found = (uint8_t)index;
      }
      ++seen;
    }
  }
  *total = seen;
  return found;
}

/* The @p k-th character of the set from @p first to @p last in Koch order. Writes the count to @p total. */
static char model_char(unsigned count, char first, char last, unsigned k, unsigned* total) {
  char found = '\0';
  unsigned seen = 0U;
  unsigned index;

  for (index = 0U; (index < count) && (index < FULL); ++index) {
    const char character = koch_char((uint8_t)index);
    if ((character >= first) && (character <= last)) {
      if (seen == k) {
        found = character;
      }
      ++seen;
    }
  }
  *total = seen;
  return found;
}

static char model_pick_char(unsigned count, char first, char last) {
  unsigned total;

  (void)model_char(count, first, last, 0U, &total);
  return model_char(count, first, last, rng_fair_below((uint8_t)total), &total);
}

/* Section 23.3 steps 1 to 6. */
static void model_home(unsigned count, char* out, uint8_t* entry) {
  unsigned total;
  size_t length;

  (void)model_prefix(count, 0U, NO_ENTRY, &total);
  *entry = model_prefix(count, rng_fair_below((uint8_t)total), NO_ENTRY, &total);
  strcpy(out, model_prefixes[*entry]);
  length = strlen(out);
  if (length < CALLSIGN_PREFIX_SIZE) {
    out[length++] = model_pick_char(count, '0', '9');
  }
  out[length++] = model_pick_char(count, 'A', 'Z');
  if (rng_fair_below(5U) != 0U) {
    out[length++] = model_pick_char(count, 'A', 'Z');
    if (rng_fair_below(2U) != 0U) {
      out[length++] = model_pick_char(count, 'A', 'Z');
    }
  }
  out[length] = '\0';
}

/* Section 28.3 steps 1 to 6. */
static void model_portable(unsigned count, model_t* model) {
  char home[TEXT_SIZE];
  unsigned total;
  unsigned index;
  unsigned seen = 0U;

  memset(model, 0, sizeof(*model));
  model->prefix_entry = NO_ENTRY;
  model->suffix = NO_ENTRY;
  model->form = NO_ENTRY;
  if (rng_fair_below(4U) != 0U) {
    model_home(count, model->text, &model->home_entry);
    return;
  }
  model->form = rng_fair_below(4U);
  model_home(count, home, &model->home_entry);
  if ((model->form == 0U) || (model->form == 3U)) {
    (void)model_prefix(count, 0U, model->home_entry, &total);
    model->prefix_entry = model_prefix(count, rng_fair_below((uint8_t)total), model->home_entry, &total);
    strcat(model->text, model_prefixes[model->prefix_entry]);
    strcat(model->text, "/");
  }
  strcat(model->text, home);
  if (model->form != 0U) {
    for (index = 0U; index < SUFFIX_COUNT; ++index) {
      seen += is_text_allowed(model_suffixes[index], count) ? 1U : 0U;
    }
    total = rng_fair_below((uint8_t)seen);
    for (index = 0U; index < SUFFIX_COUNT; ++index) {
      if (is_text_allowed(model_suffixes[index], count)) {
        if (total == 0U) {
          break;
        }
        --total;
      }
    }
    model->suffix = (uint8_t)index;
    strcat(model->text, "/");
    strcat(model->text, model_suffixes[index]);
  }
}

/* Runs the generator from @p seed into an exact-size heap buffer; returns its length. */
static uint8_t make_from(uint16_t seed, unsigned count, char* out) {
  char* text = malloc(TEXT_SIZE);
  uint8_t length;

  rng_seed(seed);
  length = callsign_portable_make((uint8_t)count, text);
  memcpy(out, text, TEXT_SIZE);
  free(text);
  return length;
}

/* D-T170, 28.3: false for the counts 0 to 23, true from 24; no RNG step. */
static void test_is_possible(void) {
  unsigned count;
  uint16_t expected;

  for (count = 0U; count < 256U; ++count) {
    if (!TEST_ASSERT_EQUAL(count >= SLASH_COUNT, callsign_portable_is_possible((uint8_t)count))) {
      fprintf(stderr, "count %u\n", count);
    }
  }
  rng_seed(0x1234U);
  expected = rng_next();
  rng_seed(0x1234U);
  (void)callsign_portable_is_possible(FULL);
  (void)callsign_portable_is_possible(10U);
  TEST_ASSERT_EQUAL(expected, rng_next());
}

/*
 * D-T185: the generator takes the first four suffixes as allowed whenever a portable callsign is possible. That holds
 * when the set then holds P, M, A and R; a change of the Koch order that breaks it fails here.
 */
static void test_suffix_letters_when_possible(void) {
  static const char letters[] = "PMAR";
  unsigned count;
  unsigned possible = 0U;
  size_t index;

  for (count = 0U; count < 256U; ++count) {
    if (!callsign_portable_is_possible((uint8_t)count)) {
      continue;
    }
    ++possible;
    for (index = 0U; letters[index] != '\0'; ++index) {
      if (!TEST_ASSERT(in_set(letters[index], count))) {
        fprintf(stderr, "count %u: '%c' not in the set\n", count, letters[index]);
      }
    }
  }
  TEST_ASSERT_EQUAL(256U - SLASH_COUNT, possible);
}

/* AC-T94: the generator equals the model of 28.3 and 23.3 character for character, with the same RNG state after. */
static void test_model_order(void) {
  static const unsigned counts[] = {SLASH_COUNT, Q_COUNT, 33U, FULL, 41U, 255U};
  unsigned count_index;
  unsigned seed;
  char text[TEXT_SIZE];
  model_t model;
  uint16_t generator_state;
  uint8_t length;

  for (count_index = 0U; count_index < sizeof(counts) / sizeof(counts[0]); ++count_index) {
    for (seed = 1U; seed <= 1000U; ++seed) {
      length = make_from((uint16_t)(seed * 37U), counts[count_index], text);
      generator_state = rng_next();
      rng_seed((uint16_t)(seed * 37U));
      model_portable(counts[count_index], &model);
      if (!TEST_ASSERT(strcmp(model.text, text) == 0) || !TEST_ASSERT_EQUAL(strlen(model.text), length) ||
          !TEST_ASSERT_EQUAL(rng_next(), generator_state)) {
        fprintf(stderr, "count %u seed %u: model '%s', generator '%s'\n", counts[count_index], seed, model.text, text);
        return;
      }
    }
  }
}

/* AC-T95, AC-T96 with Full: the shares, the form of each item, and no prefix equal to the home entry. */
static void test_full_shares(void) {
  enum { RUNS = 40000 };
  unsigned forms[4] = {0U};
  unsigned suffixes[SUFFIX_COUNT] = {0U};
  unsigned portable = 0U;
  bool has_longest = false;
  unsigned run;
  model_t model;
  char text[TEXT_SIZE];
  uint8_t length;

  rng_seed(0xBEEFU);
  for (run = 0U; run < RUNS; ++run) {
    const uint16_t state = rng_next();
    length = make_from(state, FULL, text);
    rng_seed(state);
    model_portable(FULL, &model);
    rng_seed((uint16_t)(state ^ 0x5A5AU));
    TEST_ASSERT((length >= CALLSIGN_LENGTH_MIN) && (length <= CALLSIGN_PORTABLE_LENGTH_MAX));
    TEST_ASSERT(is_text_allowed(text, FULL));
    if (model.form == NO_ENTRY) {
      TEST_ASSERT(strchr(text, '/') == NULL);
      continue;
    }
    ++portable;
    ++forms[model.form];
    TEST_ASSERT(model.prefix_entry != model.home_entry);
    if (model.suffix != NO_ENTRY) {
      ++suffixes[model.suffix];
    }
    has_longest = has_longest || (length == CALLSIGN_PORTABLE_LENGTH_MAX);
  }
  /* 4 sigma of the binomial: n = 40000, p = 1/4 gives 4 * 86.6. */
  TEST_ASSERT((portable > 10000U - 347U) && (portable < 10000U + 347U));
  /* Of about 10000 portable items: 1/4, 1/2 and 1/4 of the forms, within 4 sigma (173 and 200). */
  TEST_ASSERT((forms[0] > portable / 4U - 180U) && (forms[0] < portable / 4U + 180U));
  TEST_ASSERT((forms[1] + forms[2] > portable / 2U - 210U) && (forms[1] + forms[2] < portable / 2U + 210U));
  TEST_ASSERT((forms[3] > portable / 4U - 180U) && (forms[3] < portable / 4U + 180U));
  for (run = 0U; run < SUFFIX_COUNT; ++run) {
    const unsigned expected = (forms[1] + forms[2] + forms[3]) / SUFFIX_COUNT;
    if (!TEST_ASSERT((suffixes[run] > expected - 150U) && (suffixes[run] < expected + 150U))) {
      fprintf(stderr, "suffix %u: %u of about %u\n", run, suffixes[run], expected);
    }
  }
  TEST_ASSERT(has_longest);
}

/* D-T165, AC-T96: with count 24, no QRP and no Q; every character of an item is in the set or is '/'. */
static void test_count_24(void) {
  unsigned run;
  unsigned suffixes = 0U;
  char text[TEXT_SIZE];

  for (run = 1U; run <= 20000U; ++run) {
    (void)make_from((uint16_t)run, SLASH_COUNT, text);
    TEST_ASSERT(strchr(text, 'Q') == NULL);
    TEST_ASSERT(is_text_allowed(text, SLASH_COUNT));
    suffixes += (strstr(text, "/QRP") != NULL) ? 1U : 0U;
  }
  TEST_ASSERT_EQUAL(0U, suffixes);
}

/* The longest form of D-T163 comes: KH6/KL7ABC/QRP. */
static void test_longest_form(void) {
  unsigned seed;
  bool is_found = false;
  char text[TEXT_SIZE];

  for (seed = 1U; (seed < 65536U) && !is_found; ++seed) {
    if (make_from((uint16_t)seed, FULL, text) == CALLSIGN_PORTABLE_LENGTH_MAX) {
      is_found = (strlen(text) == CALLSIGN_PORTABLE_LENGTH_MAX) && (text[3] == '/') && (text[10] == '/');
    }
  }
  TEST_ASSERT(is_found);
}

/*
 * D-T179, M71, M72: after a home callsign, the portable prefixes are every allowed entry but the home entry, each
 * with the same chance. Each pick of n - 1 has a known result, so a sweep of the RNG states covers each k.
 */
static void test_other_prefix_excludes_home(void) {
  static const uint16_t home_seeds[] = {1U, 77U, 1234U, 40000U};
  unsigned seed_index;
  unsigned state;
  unsigned total;
  unsigned hits[PREFIX_COUNT];
  char home[TEXT_SIZE];
  char prefix[CALLSIGN_PREFIX_SIZE + 1U];
  uint8_t home_entry;
  uint8_t length;
  unsigned index;

  for (seed_index = 0U; seed_index < sizeof(home_seeds) / sizeof(home_seeds[0]); ++seed_index) {
    rng_seed(home_seeds[seed_index]);
    model_home(FULL, home, &home_entry);
    memset(hits, 0, sizeof(hits));
    for (state = 1U; state < 65536U; state += 7U) {
      rng_seed(home_seeds[seed_index]);
      (void)callsign_make(FULL, home);
      rng_seed((uint16_t)state);
      length = callsign_make_other_prefix(FULL, prefix);
      TEST_ASSERT_EQUAL(strlen(prefix), length);
      for (index = 0U; index < PREFIX_COUNT; ++index) {
        if (strcmp(model_prefixes[index], prefix) == 0) {
          ++hits[index];
          break;
        }
      }
      TEST_ASSERT(index < PREFIX_COUNT);
    }
    (void)model_prefix(FULL, 0U, NO_ENTRY, &total);
    TEST_ASSERT_EQUAL(PREFIX_COUNT, total);
    TEST_ASSERT_EQUAL(0U, hits[home_entry]);
    for (index = 0U; index < PREFIX_COUNT; ++index) {
      /* 9362 draws over 99 entries: about 94.6 each. */
      if ((index != home_entry) && !TEST_ASSERT((hits[index] > 50U) && (hits[index] < 140U))) {
        fprintf(stderr, "home %u entry %u: %u hits\n", (unsigned)home_entry, index, hits[index]);
      }
    }
  }
}

/* callsign_make() still leaves out no entry: its prefix shares cover all 100 entries after a portable item. */
static void test_home_keeps_all_entries(void) {
  unsigned run;
  unsigned hits[PREFIX_COUNT] = {0U};
  char text[TEXT_SIZE];
  uint8_t entry;
  unsigned index;

  rng_seed(0x4321U);
  for (run = 0U; run < 20000U; ++run) {
    (void)callsign_make(FULL, text);
    for (index = 0U; index < PREFIX_COUNT; ++index) {
      const size_t length = strlen(model_prefixes[index]);
      if ((strncmp(model_prefixes[index], text, length) == 0) &&
          ((length == CALLSIGN_PREFIX_SIZE) || ((text[length] >= '0') && (text[length] <= '9')))) {
        ++hits[index];
      }
    }
  }
  for (entry = 0U; entry < PREFIX_COUNT; ++entry) {
    TEST_ASSERT(hits[entry] > 0U);
  }
}

/* callsign_is_possible() gives the same results before and after callsign_make() (the home entry is left out). */
static void test_is_possible_after_make(void) {
  unsigned count;
  unsigned seed;
  char text[TEXT_SIZE];

  for (seed = 1U; seed < 300U; ++seed) {
    rng_seed((uint16_t)seed);
    (void)callsign_make(FULL, text);
    for (count = 0U; count < 256U; ++count) {
      if (!TEST_ASSERT_EQUAL(count >= 18U, callsign_is_possible((uint8_t)count))) {
        fprintf(stderr, "seed %u count %u\n", seed, count);
        return;
      }
    }
  }
}

/*
 * AC-T96, F40: calls against the precondition stay in their buffers and write a NUL-terminated text. It runs first,
 * so the first call of callsign_make_other_prefix() comes with no callsign_make() before it.
 */
static void test_out_of_contract(void) {
  unsigned count;
  unsigned seed;
  char* text;
  uint8_t length;

  for (count = 0U; count < SLASH_COUNT; ++count) {
    text = malloc(CALLSIGN_PREFIX_SIZE + 1U);
    rng_seed((uint16_t)(count + 1U));
    length = callsign_make_other_prefix((uint8_t)count, text);
    TEST_ASSERT(length <= CALLSIGN_PREFIX_SIZE);
    TEST_ASSERT_EQUAL(length, strlen(text));
    free(text);
    for (seed = 1U; seed <= 200U; ++seed) {
      text = malloc(TEXT_SIZE);
      rng_seed((uint16_t)(seed * 101U));
      length = callsign_portable_make((uint8_t)count, text);
      TEST_ASSERT(length <= CALLSIGN_PORTABLE_LENGTH_MAX);
      TEST_ASSERT(memchr(text, '\0', TEXT_SIZE) != NULL);
      free(text);
    }
  }
  text = malloc(CALLSIGN_PREFIX_SIZE + 1U);
  TEST_ASSERT_EQUAL(0U, callsign_make_other_prefix(0U, text));
  TEST_ASSERT_EQUAL('\0', text[0]);
  free(text);
}

int main(void) {
  TEST_RUN(test_out_of_contract);
  TEST_RUN(test_is_possible);
  TEST_RUN(test_suffix_letters_when_possible);
  TEST_RUN(test_model_order);
  TEST_RUN(test_full_shares);
  TEST_RUN(test_count_24);
  TEST_RUN(test_longest_form);
  TEST_RUN(test_other_prefix_excludes_home);
  TEST_RUN(test_home_keeps_all_entries);
  TEST_RUN(test_is_possible_after_make);
  return TEST_FINISH();
}
