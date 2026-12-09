/*
 * SPDX-FileCopyrightText: 2026 Vadym Zakovinko
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QA_PORTABLE_MODEL_H
#define QA_PORTABLE_MODEL_H

/*
 * QA reference model of portable callsigns (references/internal/training_spec.md sections 23.3, 28.1 and 28.3). It
 * extends qa/qa_vary_model.h and uses its RNG, Koch order and prefix table. The suffix rule is the general allowed
 * rule of D-T165: a suffix is allowed when each of its characters is in the set. The model does not use the
 * "4 or 5 suffixes" facts of D-T185, so a test can check those facts against it.
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "qa/qa_vary_model.h"

#define QPM_SUFFIX_COUNT 5U
#define QPM_NONE 0xFFU
#define QPM_FORM_PREFIX 0U
#define QPM_FORM_SUFFIX_A 1U
#define QPM_FORM_SUFFIX_B 2U
#define QPM_FORM_BOTH 3U
#define QPM_LENGTH_MAX 14U
#define QPM_SLASH_INDEX 23U

/* D-T165 in list order. */
static const char* const qpm_suffixes[QPM_SUFFIX_COUNT] = {"P", "M", "MM", "AM", "QRP"};

typedef struct {
  char text[QVM_TEXT_SIZE];
  unsigned length;
  unsigned home_entry;   /* the prefix entry of the home callsign */
  unsigned prefix_entry; /* QPM_NONE without a portable prefix */
  unsigned suffix;       /* QPM_NONE without a portable suffix */
  unsigned form;         /* QPM_NONE for a home callsign */
} qpm_item_t;

static inline bool qpm_text_allowed(const char* text, unsigned count) { return qvm_prefix_allowed(text, count); }

/* The allowed prefix entries, with @p skipped left out. */
static inline unsigned qpm_prefix_list(unsigned count, unsigned skipped, unsigned* out) {
  unsigned total = 0U;
  unsigned index;
  for (index = 0U; index < QVM_PREFIX_COUNT; ++index) {
    if ((index != skipped) && qpm_text_allowed(qvm_prefixes[index], count)) {
      out[total] = index;
      ++total;
    }
  }
  return total;
}

/* The allowed suffixes by the general rule of D-T165. */
static inline unsigned qpm_suffix_list(unsigned count, unsigned* out) {
  unsigned total = 0U;
  unsigned index;
  for (index = 0U; index < QPM_SUFFIX_COUNT; ++index) {
    if (qpm_text_allowed(qpm_suffixes[index], count)) {
      out[total] = index;
      ++total;
    }
  }
  return total;
}

/* D-T77: a digit, a letter and an allowed prefix. */
static inline bool qpm_home_possible(unsigned count) {
  unsigned entries[QVM_PREFIX_COUNT];
  char characters[26];
  return (qvm_set_chars(count, '0', '9', characters) != 0U) && (qvm_set_chars(count, 'A', 'Z', characters) != 0U) &&
         (qpm_prefix_list(count, QPM_NONE, entries) != 0U);
}

/* D-T170, 28.3: the home rule and '/' in the set. */
static inline bool qpm_is_possible(unsigned count) { return qpm_home_possible(count) && qvm_in_set('/', count); }

/* Section 23.3 steps 1 to 6 for a legal count, with the prefix entry. */
static inline unsigned qpm_home(unsigned count, char* out, unsigned* entry) {
  unsigned entries[QVM_PREFIX_COUNT];
  char digits[10];
  char letters[26];
  const unsigned prefix_total = qpm_prefix_list(count, QPM_NONE, entries);
  const unsigned digit_total = qvm_set_chars(count, '0', '9', digits);
  const unsigned letter_total = qvm_set_chars(count, 'A', 'Z', letters);
  const char* prefix;
  unsigned length;

  *entry = entries[qvm_fair(prefix_total)];
  prefix = qvm_prefixes[*entry];
  length = (unsigned)strlen(prefix);
  memcpy(out, prefix, length);
  if (length < 3U) {
    out[length] = digits[qvm_fair(digit_total)];
    ++length;
  }
  out[length] = letters[qvm_fair(letter_total)];
  ++length;
  if (qvm_fair(5U) != 0U) {
    out[length] = letters[qvm_fair(letter_total)];
    ++length;
    if (qvm_fair(2U) != 0U) {
      out[length] = letters[qvm_fair(letter_total)];
      ++length;
    }
  }
  out[length] = '\0';
  return length;
}

/* Section 28.3 steps 1 to 6 for a legal count (qpm_is_possible() true). */
static inline unsigned qpm_portable(unsigned count, qpm_item_t* item) {
  char home[QVM_TEXT_SIZE];
  unsigned list[QVM_PREFIX_COUNT];
  unsigned total;

  memset(item, 0, sizeof(*item));
  item->prefix_entry = QPM_NONE;
  item->suffix = QPM_NONE;
  item->form = QPM_NONE;
  if (qvm_fair(4U) != 0U) {
    item->length = qpm_home(count, item->text, &item->home_entry);
    return item->length;
  }
  item->form = qvm_fair(4U);
  (void)qpm_home(count, home, &item->home_entry);
  if ((item->form == QPM_FORM_PREFIX) || (item->form == QPM_FORM_BOTH)) {
    total = qpm_prefix_list(count, item->home_entry, list);
    item->prefix_entry = list[qvm_fair(total)];
    strcat(item->text, qvm_prefixes[item->prefix_entry]);
    strcat(item->text, "/");
  }
  strcat(item->text, home);
  if (item->form != QPM_FORM_PREFIX) {
    total = qpm_suffix_list(count, list);
    item->suffix = list[qvm_fair(total)];
    strcat(item->text, "/");
    strcat(item->text, qpm_suffixes[item->suffix]);
  }
  item->length = (unsigned)strlen(item->text);
  return item->length;
}

/* D-T171 with the table of D-T181: p is the largest pitch with p (n - 1) + 8 <= 125, at most 16. */
static inline int qpm_pitch(unsigned n) {
  int p = 16;
  while ((p * ((int)n - 1)) + 8 > 125) {
    --p;
  }
  return p;
}

/* The x of slot @p k of an item of @p n characters; n = 1 uses the x of section 5.11.2 for the character item. */
static inline int qpm_slot_x(unsigned n, unsigned k) {
  const int p = qpm_pitch(n);
  if (n <= 1U) {
    return 60;
  }
  return 64 - (((p * ((int)n - 1)) + 8) / 2) + (p * (int)k);
}

#endif /* QA_PORTABLE_MODEL_H */
