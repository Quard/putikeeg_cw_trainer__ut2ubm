# Koch training modes Receiving and Sending: implementation specification

Owner: `architector`. Status: T0-T10 implemented, final review `approved` on 2026-10-06 (section 22). Change
request D-T27 to D-T29 (four-button Receiving keyboard, user decision 2026-10-06): D1, T11 and Q2 done, final review
`approved` on 2026-10-06 (section 22.1). W2 is open. Change request D-T30/D-T31 (Sending retry screen and word
space, user decision 2026-10-07): D2, T12, Q3 and W3 done, final review `approved` on 2026-10-07 (section 22.2). Change request D-T33 (word pass rate 80 %, user
decision 2026-10-07): D3, T13, Q4 and W4 done, final review `approved` on 2026-10-07 (section 22.3). Change request
D-T35 to D-T41 (level selection in Receiving and Sending, user decisions 2026-10-07): specification published on
2026-10-07. D4 done, review `approved` on 2026-10-07 (D-T42). T14 and Q5 done, final review `approved` on
2026-10-07 after fix F1 (section 22.4). W5 ready to start (section 17.4). Change request D-T44 (Receiving waits for
`enter` after the third wrong attempt, user decision 2026-10-15): specification published on 2026-10-15. D5 done,
review `approved` on 2026-10-15 (U-32). T15 and Q6 done, final review `approved` on 2026-10-15 after test
fixes R1 and R2 (section 22.5). W6 manual and quick guide `approved`. The release notes wait for the version decision.
Change request D-T45 to D-T47 (start screen with a big level description, split end screen, user decisions
2026-10-15): specification published on 2026-10-15 (section 17.6). D6 done, review `approved` on 2026-10-15
(D-T48). T16 and Q7 done. Final review `approved` on 2026-10-15 after C1 to C6 (section 22.6). W7 ready to start. The release notes wait for the version decision. Change request D-T51 (the CW player early release follows the `Ramp` setting, plan `noble-bubbling-dahl.md`, 2026-10-16): specification published on 2026-10-16, section 17.7. Change request D-T52 to D-T60 (unlimited attempts per mode and a
long `next` skip, plan `harmonic-doodling-dragonfly.md`, user-approved): specification published on 2026-11-02,
section 17.8. D7 done, review `approved` on 2026-11-02 (D-T61). T17 and Q8 done. Final review `approved` on
2026-11-02 (section 22.7, D-T62). W8 ready to start. The release notes wait for the version decision. Change request
D-T63 to D-T65 (`TX Char Marker` setting, plan `glowing-inventing-horizon.md`, user-approved 2026-11-03):
specification published on 2026-11-03, section 17.9. D8 done, review `approved` (D-T66). T18 and Q9 done. Final
review `approved` on 2026-11-03 after C7 (section 22.8). W9 ready to start. Change request D-T69 and D-T70 (the
Sending bar under the first character with `TX Char Marker` `Off`, user decision 2026-11-04 after a device test):
specification published on 2026-11-04, section 17.10. D9 (UX-82) `approved` after C8 and C9 (D-T71). T19 and Q10 done. Final review `approved` on 2026-11-04 (section 22.9). W10 ready to start. Change request D-T73 to D-T98 (Free Training and the Callsigns program, plan `fluffy-rolling-gadget.md`, user decisions 2026-11-03): specification published on 2026-11-03, section 23. Gate G1 passed on 2026-11-03: the user approved the prefix list and answered Q-T3 (D-T99, section 20). Gate G2 passed on 2026-11-04: the user approved D10 (`ui-ux.md` 5.21, D-T100). T20 and Q11 done. Final review `approved` on 2026-11-04 (section 23.13, D-T104). W11 ready to start. The release notes wait for the version decision. Change request D-T105 to D-T125 (Free Training: the Vary Speed program, user decisions 2026-11-11): specification published on 2026-11-11, section 24. D11, T21 and Q12 done. Final review `approved` on 2026-11-11 (section 24.14). W12 ready to start. Change request D-T129 to D-T135 (one random word builder, and the fair pick for every item pick, user decision 2026-11-12): specification published on 2026-11-12, section 25. Final review `approved` on 2026-11-12 (section 25.9). Change request D-T136 to D-T147 (the speed band under the item in Vary Speed sessions, user request 2026-11-12): scope published on 2026-11-12, section 26. D12 done. Gate G3 passed on 2026-11-12 (D-T148 to D-T152). Final review `approved` on 2026-11-12 (section 26.11). Change request D-T155 to D-T160 (Vary Speed: the default `Length` at a character level comes from the last word level, user decision 2026-11-13): specification published on 2026-11-13, section 27. D13, T24 and Q15 done. Final review `approved` on 2026-11-13 (section 27.9). W14 can start. The user answered Q-T1 and Q-T2 (section 20). Section 21
reconciles this contract with the final `ui-ux.md` (sections 3.3.1, 5.11-5.15, 6.8-6.10, 9.4, UX-39 to UX-50).
Readers: `c-embedded-developer`, `qa-embedded`,
`ui-ux-embedded-designer`, `technical-writer`.

## 1. Sources and precedence

| Source | Role |
| --- | --- |
| This document | Interfaces, memory placement, level model, EEPROM record, player, session engine, task split and acceptance criteria. It refines the approved plan. It does not change a user decision. |
| Approved plan `~/.claude/plans/silly-knitting-flurry.md` | User decisions (section 2.1) and the module split. |
| Approved plan `~/.claude/plans/lively-exploring-reef.md` | Level selection: user requirements and user decisions of 2026-10-07 (D-T35), proposed interface. |
| Approved plan `~/.claude/plans/lucky-seeking-locket.md` | Start screen with a big level description and a split end screen: user decisions of 2026-10-15 (D-T45), proposed layouts. |
| Approved plan `~/.claude/plans/harmonic-doodling-dragonfly.md` | Unlimited attempts per mode and the long `next` skip: user decisions (D-T52), proposed design. |
| Approved plan `~/.claude/plans/fluffy-rolling-gadget.md` | Free Training and the Callsigns program: user decisions Q1 to Q16 (D-T73), proposed design. |
| `GLOSSARY.md` (repository root) | Terms of Free Training and callsigns (section 23). |
| `references/internal/ui-ux.md` (owner `ui-ux-embedded-designer`) | All that the user sees, hears or presses: layouts, texts, delays, control tables. Section 21 lists every value that this document takes from it. |
| `references/internal/keyer_spec.md` | Keyer contract. Decision D-T1 of this document revises D-K1 (section 3.1). The keyer timing of section 6.7 stays the reference for the timing extraction. |
| `references/internal/sidetone_spec.md` | Sidetone contract, envelope, ISR frame. |
| `references/internal/menu_subsystem_spec.md` | Menu, settings record, EEPROM driver, buttons. |
| `AGENTS.md`, `llm.md` | Project rules: memory, ISR rules, software SPI, team workflow. |

Precedence rules:

- For a UI value, `ui-ux.md` wins. UI values are layouts, glyphs, texts, delays and the reaction to a button. When
  `ui-ux.md` asks for a behavior that the interfaces of section 5 cannot give, stop and report it to `architector`.
  Do not change an interface yourself.
- For behavior, timing, memory, records and interfaces, this document wins.
- After implementation starts, only `architector` changes this document.

## 2. Scope

### 2.1 User decisions (fixed)

| Topic | Decision |
| --- | --- |
| Character session | 50 items. Pass at 45 or more correct on the first attempt (90 %). A fail repeats the level. |
| Word session | 10 words. Pass at 8 or more correct on the first attempt (80 %, user decision 2026-10-07, D-T33). |
| Final word levels | After the last character, every level is a word session. Each level adds one word: 10, 11, 12 ... capped at 100 words. Pass at 80 % (rounded up) of the word count (D-T33). |
| Item mix | All learned characters. About half of the items are the new character. Level 1 mixes K and M evenly. |
| Character set | `K M R S U A P T L O W I . N J E F 0 Y , V G 5 / Q 9 Z H 3 8 B ? 4 2 7 C 1 D 6 X`, then BT, SK, AR: 43 characters. The final word phase starts at L = 63 (Q-T1). |
| Words and prosigns | Random words contain no prosign. BT, SK and AR appear only in character sessions. Words and the Receiving word keyboard use the first 40 Koch characters. With fewer learned characters, they use the learned ones (Q-T2). |
| Word length | 2 for word sessions 1-2, 3 for 3-4, and so on (+1 every two word sessions), capped at `Max Word Length` (4..8). |
| Attempts | 3 per item. The correct answer shows only after the third wrong attempt. Revised by D-T52 (user decision, 2026-11-02): each mode has its own setting, `RX Attempts` and `TX Attempts`, with the choices 3 (default) and unlimited. With unlimited attempts, the item shows again after each wrong attempt until the answer is correct or the user skips it. |
| Skip | User decision D-T52. A long `next` skips the current item in both modes, with each attempt setting. The skip ends the item as the third wrong attempt does: the answer shows, and the item gives no point. |
| Receiving word input | Pick characters one by one. Check the whole word after the last one. Long `prev` undoes the last pick or steps out of a group. Long `enter` replays (D-T27). |
| Progress key | One 16-bit level per mode per character WPM (5..50). The effective speed has no effect. The level stops at 65535 and never wraps. |
| Manual level | Revised by D-T35 (user decision 2026-10-07). The user selects the level of the next session on a start screen and on the session end screen. The range is level 1 up to the earned level, the stored level of the mode at the current speed. `Reset Statistics` sets all levels back to level 1. |
| Replay | A pass below the earned level never changes or saves the stored level. A pass at the earned level advances and saves it. After a session, the selector shows the next level after a pass and the same level after a fail. Example: earned L20, the user passes L5. The selector then shows L6, the store keeps L20, and the selector still reaches L20 (D-T35). |
| Level selector | `prev` and `next` move the selected level by one, with auto-repeat. No wrap: the steps stop at L1 and at the earned level. A line under the selector describes the selected level (`New char F`, `Words of 4`). Layout and texts: `ui-ux.md` (task D4). Revised by D-T45: the selector is on the start screen only. |
| Start screen and end screen | User decisions 2026-10-15 (D-T45). The start screen shows the selector in row 1. Below it, the level description shows in the 8 x 16 font, in the place of the item line, for every level kind. In Sending, it also shows the CW code of the new character, independent of `Show CW Code`. The end screen shows only the score and the result. An `enter` press there opens the start screen at the preselected level. A second `enter` starts the session. Layout and texts: `ui-ux.md` (task D6). |
| Main menu level | The main menu shows the earned level next to `Receiving` and `Sending`, at the current `RX Speed` and `TX Speed` (D-T41). |
| Button order on the case | `menu/back`, `prev`, `next`, `enter` from left to right (user fact 2026-10-06: `enter` is right of `next`). The four group labels follow this order (D-T27). |
| Receiving keyboard | Four groups, one per button, in the case order (user decision 2026-10-06, D-T27). Three groups were confusing. |
| Sending retry screen | At the retry, the code row (row 7) and the answer code row (row 5) are blank, as for a new item. The bar goes back to the first character. The status keeps `Try 2 of 3` or `Try 3 of 3`, as in Receiving (user decision 2026-10-07, D-T30). |
| Sending word space | Inside a word item, the space between two characters must stay shorter than the keyer word space (5 Farnsworth units at `TX Eff. Speed`). A word space after an accepted character of an unfinished item is a wrong attempt (user decision 2026-10-07, D-T30). |

"Done" means: host tests pass, the build checks pass, QA approves, `architector` approves. Device behavior stays
unverified until the user tests it (section 18).

### 2.2 In scope

- `morse_encode()`.
- Timing extraction from `keyer_start()` into `cw/timing`.
- CW player with its ISR service, the three-call Timer 0 ISR and the `check_asm.sh` rules R6 and R7.
- RNG, Koch tables, level model, item generation, group keyboard.
- CRC-8 move to `util/crc8`, progress record in EEPROM page 1, `stats_reset()` with a result.
- Button tap mode for the Receiving screen, all four buttons, with a long `enter` event (D-T7, D-T28).
- Session engine, Receiving mode, Sending mode, shared screen helpers, menu and `main.c` wiring.
- Host fakes, host tests, memory, stack and ISR-time report.

### 2.3 Out of scope

- A level above the earned level. The user cannot skip ahead (D-T35).
- Statistics other than the level.
- Any change in `firmware/drivers/`.
- Any change of the keyer behavior or timing.

## 3. Decisions

### 3.1 D-T1: three-call Timer 0 ISR (revises D-K1 of `keyer_spec.md`)

Decision:

- The ISR body of `sidetone_timer0_isr` is `keyer_service(); player_service(); sidetone_service();` in this order.
- `firmware/inc/cw/player_service.h` defines `static void player_service(void)` and the ISR-private player state,
  with the same rules as `keyer_service.h`. On the target, only `sidetone.c` includes it, after `keyer_service.h`
  and before the ISR. So `player_service()` is a function of `sidetone.c`.
- `sidetone.c` defines `PLAYER_SIDETONE_ON()` and `PLAYER_SIDETONE_OFF()` before the include, with the same bodies
  as the keyer macros. If an includer does not define both, the header gives an `#error`.
- At most one of the keyer and the player is enabled at a time (D-T12). Both write the same sidetone request bit.
- `check_asm.sh` checks the call list automatically (rule R6) and rejects `sdcc_atomic` symbols (rule R7). Section
  13.2 lists the tool changes.

Rationale:

- The player must run in the 4 kHz interrupt. A main-loop player on `tick_now()` jitters, because the LCD drawing
  delays the loop. The jitter changes element lengths, which a CW trainer must not do.
- The D-K1 layout already proves that a `static` function from a header is a function of the ISR file. A third
  service keeps the same rule with no compiler-specific behavior.
- The cost is one more `LCALL`/`RET` pair and one bit test per call, about 10 clocks on the disabled path. The ISR
  frame does not grow: all three calls are at the same depth.
- Rejected: the player inside `keyer_service()` (it mixes two state machines in one leaf and makes the keyer tests
  depend on the player). Rejected: a conditional call in the ISR (it saves no stack and adds a branch to review).

In these cases, stop and report to `architector`: the build shows an `sdcc_atomic` symbol, the link fails, or R6
fails. Do not try another layout.

### 3.2 Other decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T2 | The dit and Farnsworth math moves from `keyer_start()` to `cw_timing_compute()` in `src/cw/timing.c`. The keyer and the player both call it. The keyer tick values stay bit-exact (AC-K9, AC-K16 unchanged). | One copy of the 32-bit math. |
| D-T3 | User decision (Q-T1). The Koch table holds the 43 characters of the user list, in that order. `KOCH_CHAR_COUNT` = 43, `KOCH_FINAL_LEVEL` = 63. All level formulas use `KOCH_CHAR_COUNT`. | The user answered 43. The 44 of the plan was a counting error. |
| D-T4 | User decision (Q-T2). Words and the Receiving word keyboard use only the first `min(m, KOCH_WORD_ALPHABET_MAX)` Koch characters, with `KOCH_WORD_ALPHABET_MAX` = 40. BT, SK and AR appear only in character sessions. `koch_alphabet_count()` gives this count. | A prosign takes up to 6 cells. A word of 8 prosigns does not fit one row in either font. In CW, a prosign is not part of a word. |
| D-T5 | The shown level is `L + 1`, saturated at 65535. Level indexes 65534 and 65535 both show 65535. | `L + 1` = 65536 does not fit `uint16_t` and `gfx_format_u16()`. The case needs 65535 passed sessions. |
| D-T6 | An attempt covers the whole item. A wrong check ends the attempt. The next attempt starts again at the first character, with an empty answer. | One rule for both modes and for words. The score counts items, not characters. UI dependency U-15. |
| D-T7 | Button tap mode (revised by D-T28). It applies on the Receiving screen to all four buttons. A button gives its press event at the release, and only for a release before the long-press time. A hold gives only the long event. `enter` (button or paddle tip) has a long event only in tap mode. | A press event comes before the long event of the same hold. Without the tap mode, a long `prev` first narrows a group (or picks a character and checks the word) and only then undoes. A long `enter` replays, so a tap of `enter` must not pick first. UI dependency U-11, U-23. |
| D-T8 | The placeholder screen and its text `Not ready` go away. `MENU_SCREEN_PLACEHOLDER` (2) is no longer defined. No other screen number changes. | No menu item uses it after this change. Dead code costs flash. |
| D-T9 | The progress module keeps the whole 188-byte record image in xdata. The image is the level cache. | No second buffer for the save. 4 bytes more than a 184-byte cache. |
| D-T10 | The CRC-8 function moves from `settings.c` to `src/util/crc8.c` as `crc8_compute()`. `src/settings/settings_crc.h` goes away. Existing tests change only the include and the function name. | Settings and progress share one function. |
| D-T11 | `stats_reset()` returns `bool`. True means that the reset levels are stored. The menu shows `Statistics reset` on true and `Not saved` on false. | A reset that is not stored comes back after a power cycle. The user must know. UI dependency U-17. |
| D-T12 | Receiving never starts the keyer. Sending never starts the player. Every leave path stops the module of its mode. A menu host test checks that the fake keyer and the fake player never run at the same time. | Both write `sidetone_is_on_requested`. |
| D-T13 | No `player_init()`. The C start-up RAM clear sets `player_is_enabled` and `player_is_start_requested` to 0 (same reason as R-5 of `keyer_spec.md`). | Flash. |
| D-T14 | Result hold (`ui-ux.md` Q-14), revised by D-T44. After the third wrong attempt, Receiving plays the item once more. `training_hold_result(true)` stops the RESULT delay. The hold stays on until the user taps `enter`. `training_hold_result(false)` clears the hold and sets the delay to 0, so the next `training_poll()` ends the RESULT. The mode does not call `training_hold_result()` on each poll. | The engine stays free of the player and of the buttons. One function gives both the hold and the release. |
| D-T15 | Dropped-character rule (`ui-ux.md` Q-15, item 1). In Sending, a DIT or DAH outside phase ITEM sets a drop flag. While the flag is set, the mode drops every keyer event up to and including the next CHAR_GAP, also in phase ITEM. That CHAR_GAP clears the flag. | A character that starts during a delay never counts and never uses an attempt. |
| D-T16 | Overflow (`ui-ux.md` Q-15, item 2). In phase ITEM, OVERFLOW empties the pattern and sets the drop flag of D-T15. No check, no attempt, no status. | A lost event is a fault of the device, not of the user. If the lost events held a CHAR_GAP, the next character is dropped too. The user keys it again. |
| D-T17 | Top level outcome. A pass at level index 65535 gives `TRAINING_OUTCOME_PASS_TOP`. The end screen then shows `Top level L65535`. Revised text (D-T42, UX-56): row 3 shows `Passed`, and the selector shows `L65535 of 65535`. | `ui-ux.md` UX-47 has its own text for this case. |
| D-T18 | Test seam for items. `koch_make_item()` is in its own file, `src/koch/koch_item.c`. The modes and menu test groups link `Tests/fakes/fake_koch_item.c` in its place. The level, and so the keyboard set and the session kind, come from a progress record in the fake EEPROM. | The V-tests of `ui-ux.md` 9.4 need scripted items. The production code has no test hook. |
| D-T20 | `check_asm.sh` R7 stays strict: any `sdcc_atomic` text in any scanned `.asm` file is a violation. The stale `accept/real_image` fixture is regenerated from the current build (section 13.2). | Any `sdcc_atomic` text in a new build means that `--norestartseqatomics` is lost. A narrow R7 (for example only `sdcc_atomic_maybe_rollback`) lets the helper code back in unseen. The fixture shows real compiler output, so it must come from the current flags. |
| D-T21 | Accepted implementation details of T0-T6. The koch test group links `src/cw/morse.c` (AC-T4 calls `morse_encode()`). The Koch tables use `[]` with a `_Static_assert` on the size. `keyboard_group_first()` returns `range_first + range_count` for an unknown group. The player start call loads `player_ticks = 1` in the gap state and uses the normal countdown, with the same result as section 9.2. The `stats_reset()` result wiring in `menu.c` came in T4. The clang-tidy finding `bugprone-easily-swappable-parameters` stays on `player_start()`, `koch_word_length()` and the internal `progress_offset()`: no suppression and no signature change. | Each detail keeps the contract behavior. AC-T12, AC-T4 and AC-T8 prove it. The signatures are part of the contract. |
| D-T22 | Tap mode and a late poll. Tap or hold follows the debounced state (D-K4 of `keyer_spec.md`). A release that debounces at or after `BUTTONS_LONG_PRESS_MS` after the press event is a hold. Then only the long event comes. A late poll does not change this. | One rule for the long event and for the tap. The user held the button for the long time. |
| D-T23 | Final memory of T0-T10 accepted: flash +7538 B (target 6144, hard limit 8192), xdata +411 B (target 384, hard limit 512). No cut is required. | Both stay under the hard limits. The image uses 26 593 of 61 440 B and xdata 1811 of 3072 B. The internal RAM grew by 4 B, the stack margin is 108 B and the ISR worst path is 403 clocks. A cut now costs rework during QA for no user benefit. If a later change needs flash, the first candidate is the largest new file, `training_screen.c` (1707 B). |
| D-T24 | `ui-ux.md` V-104, second run, is wrong. The start pause ends at `TRAINING_START_MS` = 1000 ms, and the first item plays from then (`ui-ux.md` 5.12.2, this document 12.2). A hold from 300 ms leaves at 1100 ms with the player running, so the log is `play`, then `stop`. The designer changes the second run to a hold from 100 ms: the main menu at 900 ms, empty player log. The developer test follows the new text. It keeps the 300 ms case as an extra check with `play` then `stop`. | The contract and the `ui-ux.md` item flow agree. Only the test vector has the wrong time. |
| D-T25 | Accepted implementation details of T7-T10. The Receiving and Sending tests link the menu group, because the `ui-ux.md` 9.4 scenarios start from the menu. `src/modes/training_screen_internal.h` holds the draw helpers that `training_screen.c`, `receiving.c` and `sending.c` share. `training_screen_draw_header()` reads the speeds with `settings_get()`. No settings edit can run on a training screen, so the values equal those of the mode start (UX-49). `sending_leave()` at END does not call `keyer_stop()` again: END already stopped the keyer and gave P3.2 back. Most scenario taps go to `menu_handle()` directly. V-94 to V-97, V-104, V-108 and V-120 use the real buttons. The extra `training_hold_result(true)` at the FAILED check stays. The clang-tidy finding `bugprone-easily-swappable-parameters` stays also on `training_start()` and the internal `training_set_phase()` (D-T21). | Each detail keeps the contract behavior. AC-T15 tests tap mode itself. |
| D-T26 | Two V-test steps have no host test: the P5.5 step of V-97 and the entry-mask step of V-110. They are keyer behavior. AC-K3 covers the entry mask, and no code outside the keyer reads P5.5. The V-110 test still checks that the keyer starts once with `Iambic B`, `Normal`, 20 WPM and 20 WPM. | The menu-group tests use the fake keyer, which has no pins. |
| D-T27 | User decision and user facts (2026-10-06). The Receiving keyboard has four groups, one per button. The case order is `menu/back`, `prev`, `next`, `enter` from left to right (closes the `ui-ux.md` C-4 note "position of `enter` not documented"). Run `k` (0..3, left to right) of a range of `c` characters has `(c + 3 - k) / 4` characters (integer division). This equals the proposed rule "each run gets ceil(remaining / buttons left)": 43 -> 11/11/11/10, 40 -> 10/10/10/10. `KEYBOARD_GROUP_COUNT` = 4, `KEYBOARD_DEPTH_MAX` = 3: at most 3 selects per pick for 2..64 characters. In Receiving: an `enter` tap selects the right run, a long `enter` replays, long `menu/back` exits, long `prev` undoes, long `next` does nothing. On the end screen, an `enter` tap (or the tip) starts the next session and a `menu/back` tap leaves. P3.2 is also the paddle tip. A short dit-lever or straight-key closure selects the right run. A closure of 800 ms replays. A plug insertion can select a run (accepted, `ui-ux.md` F-20 and D-5). Sending, Free Input and the menu do not change. | Three keys for four buttons confused the user. The balanced split keeps the keyboard order and gives sizes that differ by at most 1, larger runs first. The closed form needs no division chain (a shift by 2 on the target). |
| D-T28 | Interface of D-T27. The long `enter` event is `BUTTON_EVENT_ENTER \| BUTTON_EVENT_LONG_FLAG` (0x44). No new event macro: every long event is a code with `BUTTON_EVENT_LONG_FLAG`, and the modes decode it with `BUTTON_EVENT_CODE()`. `buttons_poll()` gives long `enter` only in tap mode. Tap mode covers all four buttons. `buttons_set_tap_mode()` and both values of `buttons_set_enter_enabled()` drop the pending press and the long-pending state of `enter`. Long events come in the order `menu/back`, `enter`, `prev`, `next`, the same order as the press events. The keyboard group names follow the buttons (`KEYBOARD_GROUP_MENU` ... `KEYBOARD_GROUP_ENTER`). `LEFT`, `MIDDLE` and `RIGHT` go away. | A second spelling of a long event adds a name with no new meaning. Outside tap mode, `enter` stays the paddle tip with no long event (AC-K45 unchanged). New group names make every old use a compile error, so no use keeps the old "right = `next`" meaning in silence. |
| D-T29 | Decisions on the D1 result (`ui-ux.md` UX-51). (1) The labels use row 7 only. The fields are at pixel x 2-26, 30-54 and 58-82 (5 cells each) and x 87-126 (8 cells, right-aligned at x = 127 - 5n). (2) Accepted: the key bar is four 1 px segments at y 55 over the four fields, not one line. The mode draws the segments only in a full render. A label redraw does not touch them, and they stay in GAP. (3) Accepted: a label of one character uses the short text (the `rx_short_style()` style), so `<AR/+>` never shows in a label. The item line keeps the full text. (4) R-T7 is corrected: a glitch pick can fill the last slot and use an attempt. | The script check of D1 passes for 84 sets, 3 `Prosigns` values and 12 096 labels, so row 6 stays free. The segments show which field belongs to which button. They cost four line draws on a full render only. One label style removes a branch from the label code. |
| D-T30 | User decisions (2026-10-07), Sending only. (1) Retry screen: at the RETRY event, rows 5 and 7 go blank, so the screen looks like a new item. The bar goes back to the first character. The status keeps `Try 2 of 3` or `Try 3 of 3` (the user first asked to clear it, then kept it, so that both modes act the same). This applies after every kind of wrong attempt. During RESULT, row 7 still shows the marks of the keyed character. Receiving already clears its slots at a retry and keeps `Try N of 3`: no change. (2) Word space: the keyer gives KEYER_EVENT_WORD_GAP when a space reaches `KEYER_WORD_GAP_UNITS` = 5 Farnsworth units at `TX Eff. Speed` (the point where Free Input inserts a space). In phase ITEM, a WORD_GAP in the space right after a character that gave PARTIAL is a wrong attempt, the same as a wrong character: it uses an attempt, the retry is the whole item (D-T6), and the third one gives FAILED. A WORD_GAP before the first character of the item (also at a retry), after the item is complete, in GAP or RESULT, or after a dropped character (D-T15, D-T16) does nothing. Character sessions do not change, because their item is complete after one character. The keyer, its timing and Free Input do not change. The user chose 5 units, not 7. | The user wants a word keyed as one word, not as single characters with long pauses. 5 units is the keyer threshold that already exists, so no new timing value and no keyer change. Farnsworth spacing (lower `TX Eff. Speed`) gives more room between characters. A blank retry screen shows that the attempt starts again. |
| D-T31 | Interface of D-T30. (1) `modes/training.h` defines `TRAINING_CHAR_WORD_SPACE` = `' '`. `sending.c` gives it to `training_add_char()` for a word-space error. No Koch item character and no `morse_decode()` result is `' '`, so the Sending compare of section 11.3 always gives a wrong attempt, and the status code can tell a word space from a keyed character. The engine code does not change: no new function, no new state. (2) `sending.c` has the flag `tx_is_word_gap_armed` (`static MEM_XDATA bool`). Only a CHAR_GAP that gives PARTIAL sets it. Every other keyer event that the mode reads clears it, also a dropped event, the WORD_GAP itself and OVERFLOW. `tx_start_session()` clears it. A WORD_GAP counts only with the flag set and the phase ITEM. (3) The word-space status text and the RESULT look are UI values (`ui-ux.md`, task D2) within the limits WS-1 to WS-6 (section 12.3). | The engine already treats every mismatch as a wrong attempt with the right delays, so a sentinel character costs no engine code. The keyer gives at most one WORD_GAP per space, always after the CHAR_GAP of that space, and a new mark cancels it (AC-K15). So "the last event was a PARTIAL CHAR_GAP" means exactly "this space follows an accepted character". The answer length alone is not enough: after OVERFLOW, a CHAR_GAP clears the drop flag and the WORD_GAP of the same space then follows a lost character. That pause is not the fault of the user (D-T16). One xdata byte buys this. |
| D-T32 | Accepted implementation details of T12. The WORD_GAP test in `tx_handle_keyer_event()` keeps its phase check (D-T31), although the armed flag is set only in ITEM. The push of `event` around `training_phase()` raises the summed-push stack bound from 65 to 66 B (margin 107 B). The real call-site depth stays 35 B. The ITEM/RETRY branch of `sending_poll()` clears rows 5 to 7 in one call: row 6 is always off in Sending. The CHAR_GAP and WORD_GAP paths share one check tail. | The phase check keeps the rule local: it does not depend on the fact that ITEM has no time-out in Sending. 1 B of stack is far inside the 64 B margin rule. The "no deeper chain" target of 14.2 is waived for this 1 B. |
| D-T33 | User decision (2026-10-07). Every word session, the final word levels included, passes at `ceil(0.8 n)` correct on the first attempt: 10 -> 8, 11 -> 9, 15 -> 12, 50 -> 40, 100 -> 80. Character sessions keep `ceil(0.9 n)` (45 of 50). Interface: `koch_pass_threshold()` takes the session kind as its first parameter, because the item count alone cannot tell the kind (a final level of 50 words has the count of a character session). `training_start()` gives `koch_kind()` of the session level. A kind other than `KOCH_KIND_WORD` uses the character rule. No change in the progress record, the level model or the engine state. The rounding rule for the final levels is an assumption, confirmed with the user by the coordinator. | One function keeps one place for the rule. Taking the kind (not the level) keeps the pure arithmetic testable for every count 0..255. Defaulting an unknown kind to the stricter character rule never lets a session pass easier by mistake. |
| D-T34 | Accepted details of T13. Flash +41 B, 1 B above the +40 B target and far below the +100 B hard limit. `koch_pass_threshold()` selects the numerator and denominator by kind and uses one formula `(p n + p) / q`. The test helper `pick()` uses 0xFF, not 0, for "not found". `training_harness.h` gets an `end_screen_is` probe. | 1 B over a target is not worth a rework. The helper change fixes test code only. QA showed that the old helper failed loudly and hid no result. |
| D-T35 | User decisions (2026-10-07), level selection. (1) Receiving and Sending open on a start screen with a level selector. No session runs before the user starts it. (2) The session end screen has the same selector. (3) The range is level index 0 up to the earned level, `progress_level(mode, wpm)` at the speed of the mode (`RX Speed` or `TX Speed`). `prev` steps down and `next` steps up. The steps stop at the limits and never wrap. (4) A pass below the earned level never changes or saves the stored level. A pass at the earned level advances and saves it, as before. (5) After a session, the selector preselects the session level + 1 after a pass, and the same level after a fail. (6) `prev` and `next` auto-repeat on the selector. If the repeat costs more than the D-T39 limit, `architector` replaces it with a long `prev` or `next` that steps by 10. (7) The description line under the selector names the selected level: `New char F`, `Words of 4`. (8) The main menu shows the earned level next to `Receiving` and `Sending`, at the current speed. This revises "Manual level: none" of section 2.1. | The user wants to repeat levels that they passed without losing progress. |
| D-T36 | Engine interface of D-T35 (section 5.10). (1) New phase `TRAINING_PHASE_SELECT` = 5: no session, the selector is active. (2) `training_prepare(mode, wpm, max_word_len)` takes the parameters of the old `training_start()`. It stores them, sets the selected level to the earned level and sets phase SELECT. It reads the progress RAM only. (3) `training_start(void)` starts a session at the selected level. It does not read the progress any more. (4) `training_select_step(bool is_up)` acts in SELECT and END only. (5) The selected level is one `static MEM_XDATA uint16_t`. The earned level has no copy: `training_earned_level()` calls `progress_level()` with the prepared mode and speed. (6) Invariant: 0 <= selected <= earned after every engine call. (7) Finish (section 11.4): only a pass with the session level equal to the earned level calls `progress_advance()` and `progress_save()`. A pass at another level gives the new outcome `TRAINING_OUTCOME_PASS_REPLAY` = 4. (8) `training_new_shown_level()` keeps its name. It now gives the shown selected level. (9) In SELECT, only `training_phase()`, `training_mode()`, `training_wpm()`, `training_selected_level()`, `training_earned_level()` and `training_new_shown_level()` have a meaning. The session accessors keep the values of the last session. | The engine owns the level rules, so both modes get the same replay rule. No copy of the earned level means no stale value. The test `!=` (not `<`) makes sure that no level other than the earned one ever reaches the store. A start without parameters makes the next session at END use the values of the mode entry (UX-49). |
| D-T37 | `koch_shown_level(uint16_t level)` in `koch/koch.h` is the one copy of the D-T5 rule (level + 1, saturated at 65535). `training.c`, `training_screen.c` and `menu_render.c` call it. The private `training_shown_of()` goes away. The D-T5 limit stays: level indexes 65534 and 65535 both show 65535, also on the selector. | Three files need the rule. The menu needs it without the engine. The level model belongs to `koch`. |
| D-T38 | Shared selector code in `training_screen.c` (section 5.11). `training_screen_draw_start()`, `training_screen_draw_select()` and `training_screen_select_input()` serve both modes. The selector input acts on `prev` and `next` press and repeat events, and on `enter` and `menu/back` press events. It ignores long events. It returns an action, and the mode starts the session or leaves. The description line reads `Max Word Length` and `Prosigns` with `settings_get()`, as the header reads the effective speed (D-T25). No `morse_format()` style changes. No table per level in flash: the text comes from the level model. | One copy of the selector code for both modes. The settings cannot change on a training screen, so `settings_get()` gives the values of the mode entry. |
| D-T39 | Tap mode in Receiving (revises D-T7 and U-11). Tap mode is on only in GAP, ITEM and RESULT. `receiving_enter()` leaves it off. `rx_start_session()` turns it on. The END event of `training_poll()` and `receiving_leave()` turn it off. So `prev` and `next` auto-repeat on the start screen and on the end screen (400 ms, then every 80 ms, `buttons_config.h`). `buttons_set_tap_mode()` drops pending presses, long-pending states and the repeat, so a button held across a switch gives no event. Cost limit for the repeat: the tap switches and the repeat acceptance can add at most 100 B of flash. Above it, the developer reports, and `architector` decides on the fallback of D-T35 (6). | The buttons module already gives repeats with tap mode off. No buttons change is necessary. |
| D-T40 | Keyer in Sending (revises 12.3 entry and the `sending_leave()` detail of D-T25). `sending_enter()` does not start the keyer and does not call `buttons_set_enter_enabled()`. P3.2 stays with the menu on the start screen, so `enter` and the paddle tip act there. `tx_start_session()` starts the keyer as before. `sending_leave()` calls `keyer_stop()` and `buttons_set_enter_enabled(true)` only in GAP, ITEM and RESULT. In SELECT and END the keyer does not run. | The keyer runs only during a session, so the selector gets every button. |
| D-T41 | Main menu level. `draw_item_row()` in `menu_render.c` draws `L<n>` for a mode item with target `MENU_MODE_RECEIVING` or `MENU_MODE_SENDING`. `n` = `koch_shown_level(progress_level(target, settings_get(SETTINGS_ID_RX_WPM or SETTINGS_ID_TX_WPM)))`. The value is read at each render. No cache. The text uses the color of the label (inverted on the selected row). The column comes from `ui-ux.md` (task D4). `Free Input` and `Settings` rows do not change. `menu_render.c` checks at compile time that `MENU_MODE_RECEIVING` equals `PROGRESS_MODE_RECEIVING` and that `MENU_MODE_SENDING` equals `PROGRESS_MODE_SENDING`. | The user sees the earned level before entering a mode. A read at each render always shows the RAM value, also after a session or a speed change. |
| D-T42 | Review of D4 (2026-10-07): `approved`. Accepted UI values of `ui-ux.md` 5.11.1, 5.15, 5.16 (UX-53 to UX-57), V-01, V-19, V-105 to V-108, V-121, V-136, V-137 to V-151 and D-35 to D-37. (1) `Start` replaces `Next` on the end screen. One band helper serves both screens (cells 9-15, x 47-81). (2) `Not saved` moves to row 1. (3) Row 3: `Passed, new level` for PASS and PASS_NOT_SAVED. `Passed` for PASS_REPLAY and PASS_TOP. `Not passed, need <t>` for FAIL. The texts `New level L`, `Repeat level L`, `Top level L` and `Next` go away. (4) Start screen header: level field `training_new_shown_level()`, item field `1/<n>` with `n` = `koch_item_count(training_selected_level())`. A step redraws pages 0, 4 and 5. The end screen header keeps the session that ended, and a step there redraws pages 4 and 5 only. (5) A-L1 to A-L5 hold for D-T36. A pass at index 65534 below an earned index 65535 is a replay and preselects 65535 (V-148). (6) The steps "no DIT from the held contact" of V-108 run 5 and V-142 have no host test, as D-T26: the keyer entry mask (AC-K3) gives this behavior. The host test checks that the keyer starts once. D-35 to D-37 are the device checks of DC-T9. | The draft meets D-T35 to D-T41 and SL-1 to SL-7. The texts are short `MEM_CODE` constants, and four old texts go away, so the flash budget of T14 holds. |
| D-T43 | Decisions on the T14 and Q5 results (2026-10-07). (1) F1, fix required: in Sending, a `prev` or `next` held from the last RESULT across END keeps its repeat and steps the selector on the end screen. The END branch of `sending_poll()` calls `buttons_set_tap_mode(false)` with `keyer_stop()` and `buttons_set_enter_enabled(true)`. The call drops the pending press, the long-pending state and the repeat, as in Receiving (D-T39). Tap mode stays off. (2) F2, accepted: `receiving_leave()` calls `player_stop()` in every phase, also in SELECT and END. A second stop has no effect (section 5.4), and D-T12 asks every leave path to stop the module of its mode. The V-143 oracle "no player call" means "no playback starts": `fake_player_start_count()` stays 0. No phase guard. (3) Accepted deviation: `training_finish()` does not assign the selected level on a fail. `training_start()` copies the selected level into the session level. `training_select_step()` acts only in SELECT and END. So the selected level equals the session level at the finish. QA mutants M5 and M9 prove that the tests guard this. (4) Accepted: the developer changed QA-owned test files (`test_qa_*`) only for the interface change and the new entry. QA reviewed each change, and no check is removed or loosened (F3). Later interface changes in QA files go through QA. | (1) The user must not lose the preselection through a button that was pressed during the session. One call gives both modes the same rule. (2) A guard costs flash and changes nothing that the user can see or hear. (3) The invariant holds by construction, and the assignment costs flash. |
| D-T44 | Receiving waits for `enter` after the third wrong attempt (user decision 2026-10-15, `ui-ux.md` UX-64). (1) Answer state: phase RESULT and `training_last_check() == TRAINING_CHECK_FAILED`, in Receiving only. `receiving.c` tests it in one helper, `rx_is_answer_shown()`, and `rx_draw_item_line()` uses the same helper. (2) Engine: in phase RESULT, `training_hold_result(true)` sets the hold. `training_hold_result(false)` clears the hold and sets the phase duration to 0. The phase start does not change. So the next `training_poll()` ends the RESULT with the normal rule of 11.2: GAP, or END after the last item (RETRY after a WRONG check). Other phases: no effect. A phase change clears the hold. (3) The FAILED check sets the hold as before (12.2). `receiving_poll()` does not call `training_hold_result()`. The hold stays on after the answer playback ends, for any time. (4) Events in the answer state (tap mode is on): an `enter` tap (button, or a short tip closure) calls `player_stop()` and `training_hold_result(false)`. It is allowed also while the answer plays. A long `enter` (button, or a tip closure of 800 ms) plays the item again from its start with `player_start()`. The screen does not change. A long `menu/back` leaves, as in every phase. All other events do nothing and draw nothing: `menu/back`, `prev` and `next` taps, long `prev`, long `next`. An acted event calls `rng_mix(tick_now())`. (5) Row 7 in the answer state: the labels of `menu/back`, `prev` and `next` are blank. On the last item (`training_item_number() == training_item_count()`), the `enter` field shows `Finish`. On other items, it shows `Next`. Both texts are `MEM_CODE` constants. LC-4 does not apply to these two texts. Position and alignment: `ui-ux.md` UX-64. The key bar segments do not change. (6) The GAP event redraws the labels of the whole set (`rx_draw_labels()`), because row 7 can hold `Next`. (7) `TRAINING_FAILED_MS` applies to Sending only. Sending does not change: it has no button input in a session (the tip is the keyer), so it keeps the 2500 ms delay after the third wrong attempt. | The fixed 2500 ms delay gave too little time to compare the answer with the wrong picks. `enter` confirms and continues on every other training screen, and it is the paddle tip, so the hand can stay on the paddle. Tap `enter` = continue and long `enter` = replay is the same pair as in phase ITEM. The changed meaning of `training_hold_result(false)` keeps one function and costs the least flash: its only caller was the poll call of D-T14. |
| D-T45 | User decisions (2026-10-15, plan `lucky-seeking-locket.md`). (1) Start screen: the selector moves to row 1. Row 2 has a label for the kind of the level. The level description shows in the 8 x 16 font in the place of the item line (y 24-39), at every level kind. Index 0 shows K and M. A character level shows the new character. A word level and the final word phase show `Words of <len>`. (2) Sending start screen: row 5 shows the CW code of the new character, for every `Show CW Code` value. At index 0 it shows the codes of K and M as one group. At a word level, row 5 is blank. Receiving: row 5 is blank at every level. (3) End screen: the score and the result only, with one band in row 7. No selector and no description. (4) End screen controls: an `enter` press or a tip closure opens the start screen at the preselected level. The preselection rule of 11.4 does not change. A second `enter` starts the session. `menu/back` opens the main menu. `prev`, `next`, long events and the ring do nothing. (5) `ui-ux-embedded-designer` fixes the texts, the L1 code gap and the band label of the end screen (task D6). This revises D-T35 (2), D-T42 (1) and (4), and SL-2, SL-4, SL-5 and SL-7. | The user wants the level details to stand out. The end screen gets simpler. The user sees the next level on the start screen before the next session starts. |
| D-T46 | Engine interface of D-T45 (section 5.10). (1) `training_select_step()` acts only in phase SELECT. In END it returns false and changes nothing. (2) New call `bool training_reopen_select(void)`. In phase END it sets phase SELECT and returns true. The selected level does not change. So the start screen shows the preselection of 11.4: the session level + 1 after a pass (saturated, D-T5), the session level after a fail. The call reads no tick and does no progress or EEPROM access. In IDLE, SELECT, GAP, ITEM and RESULT it changes nothing and returns false. (3) `TRAINING_PHASE_END` is the session end screen: the outcome and the score are ready, and no selector acts. (4) After the call, the rules of D-T36 (9) apply. The session accessors keep the values of the last session, and no screen reads them in SELECT. (5) The invariant `training_selected_level() <= training_earned_level()` holds after the call. (6) The modes call `training_start()` only in SELECT. This revises D-T36 (4) and the wording of D-T43 (3). The selected level still equals the session level at the finish, because no step acts during a session or in END. | The engine owns the phase, so one engine call does the switch. The bool result lets the selector input test and act in one call, with no extra phase read. The preselection rule stays in one place (11.4). |
| D-T47 | Shared drawing and mode rules of D-T45 (section 5.11). (1) Code marks: `tx_draw_mark()`, `tx_draw_answer_code()` and the mark constants (`TX_MARK_Y_OFFSET`, `TX_MARK_HEIGHT`, `TX_DOT_WIDTH`, `TX_DASH_WIDTH`, `TX_MARK_GAP`) move from `sending.c` to `training_screen.c`. Two shared functions replace them: `training_screen_draw_code_mark()` and `training_screen_draw_code_group()`. Sending row 7, Sending row 5 and the start screen row 5 use them. The Sending pixels do not change. (2) Big line: the static helper `screen_draw_big_text()` in `training_screen.c` is the one 8 x 16 draw path. `training_screen_draw_item_text()` keeps its signature and calls the helper for each slot. The start screen calls the helper with a centered x. It never calls `training_item_length()`, which has no meaning in SELECT. (3) `training_screen_draw_end()` draws rows 1-7 of the end screen itself. It does not call `training_screen_draw_start()`. (4) `training_screen_select_input()` in END: an `enter` press calls `training_reopen_select()`. Then it draws row 0 and the start screen (all pages) and returns NONE. All other events in END give NONE with no redraw, except a `menu/back` press (LEAVE). In SELECT the rules of D-T38 stay. So START comes only from SELECT. `receiving_handle()` and `sending_handle()` lose the branch that draws the header after a START from END. (5) Buttons across END, SELECT and the session: see the rules B-1 to B-6 (section 12.6). (6) No change of the ISR files, `buttons.c`, `keyer.c`, `player.c`, `koch`, `progress` or `firmware/drivers/`. | One copy of the code drawing costs less flash and keeps Sending and the start screen equal. A static helper keeps the public interface and the three call sites of `training_screen_draw_item_text()`. A count parameter costs a store at each call. A centered x serves all three big texts: the slots of a 2-character item (x 52 and 68) are the cells of the centered 3-cell text `K M`. The selector input owns the screen switch, so both modes get the same rule with no mode code. |
| D-T48 | Review of D6 (2026-10-15): `approved`. Accepted UI values of `ui-ux.md`: UX-65 to UX-70, A-L6 to A-L8, 5.15 and 5.16.1 to 5.16.4. Also the revised V-vectors and V-171 of 9.4, and D-42 to D-44. (1) Labels: `New chars` at L1, `New char` at a character level, blank at a word level and in the final word phase. Both texts are centered, so both start in column 8. (2) Big line: `K M` (x 52), the character text in the `Prosigns` style (x 60, 48 or 40), `Words of <len>` (x 24). One rule: `x = 64 - 4 m`. (3) Code row: the L1 code gap is 9 px. It replaces the 3 px mark gap between the last mark of K and the first mark of M. So the L1 group is 44 px wide and starts at x 42. Widest single code: `,` (43 px). (4) End screen band: `OK` in columns 11-12, band x 52-71, y 57-63. This is the SL-5 rule for a label of 2 cells. (5) B-3 is in `ui-ux.md` 5.15. (6) Designer question 1, accepted, revised by D-T49 (1): a step redraws pages 0-5 in both modes, and Receiving writes page 5 blank. One code path for both modes costs less flash than a mode branch that saves one page in Receiving. (7) Designer question 2: no fallback code now. R-T14 stays open with the fallback order of section 19, and D-43 (DC-T11) gives the decision data. (8) No change of `ui-ux.md` is necessary. | The draft meets D-T45 to D-T47, SL-1 to SL-10 and B-1 to B-6. The pixel values of V-137, V-142 and V-171 follow the formulas of SL-2b and SL-2c. |
| D-T49 | Decisions on the T16 and Q7 results (2026-10-15). (1) Dirty pages, fix required (revises D-T48 (6), SL-4, SL-10 and P5, P6). On a byte change, `gfx` marks the page dirty. Unchanged bytes leave the page clean. `lcd.c` sends only dirty pages. T16 marks pages 0-5 dirty by hand after each step, and all pages at the switch from END to SELECT. These calls send pages with no pixel change over the software SPI: page 5 of Receiving at each step, and an unchanged label or big line. They follow the D-T48 (6) text, so this is a contract fix, not a developer fault. New rule: no screen code marks a page dirty by hand on a step or at the switch. The dirty pages are the pages whose bytes change. A step changes only pages 0-5. (2) Flash, accepted: +339 B is above the +250 B target and below the +400 B hard limit. The cause is the xdata parameter stores of the contract functions and helpers. Fix (1) makes it smaller. (3) xdata, accepted: +1 B is above the +0 B target and below the +2 B hard limit. (4) Stack, accepted: the deepest chain is 71 B (+5 B, target +6 B), the margin 102 B. `architector` checked the new step: `training_screen_draw_item_text()` saves 6 registers around the `screen_draw_big_text()` call. That fits the +5 B. (5) The band draws the label in normal video, inverts y 57-63 and clears y 56. The pixels equal the old band: accepted. (6) QA notes, accepted, not blocking: M7a is killed by one check, and only the new random walk reaches END. | (1) The user asked for as few redrawn pages as possible (`ui-ux.md` UX-70). The forced pages make each step up to 2 page transfers longer, and R-T14 is the open risk of this change. With the rule of `gfx`, the fallbacks (b) and (c) of R-T14 come at no cost. (2) to (4) Each value is inside its hard limit, and a rework to register parameters changes the contract signatures for a few bytes. |
| D-T50 | Decisions on the C1 to C3 results (2026-10-15). (1) Header at the saturation step, accepted deviation from D-T49 (1). `training_screen_draw_header()` fills row 0 and draws the inverted text again, so page 0 gets dirty at every step. Indexes 65534 and 65535 both show `L65535` with 100 items (D-T5). So at the step between them, the header bytes stay the same, and the step gives `DIRTY(0,1)`, not `DIRTY(1)`. The header code does not change. (2) Flash after C1: 28 561 B (+352 against the T16 baseline, +13 against the first T16 pass), accepted under the +400 B hard limit. The +13 B buys the byte-stable label and big line: the label is one 9-cell text with no clear, and the big line clears only at a change of its length. So a step between two character levels sends pages 0, 1, 3 and 4 only (`ui-ux.md` V-138). (3) The cache `screen_big_length` is safe: every other writer of rows 3 and 4 runs before a full start screen draw, and that draw clears rows 2-6 first. | (1) The case needs about 65 000 passed sessions and costs one page transfer. A byte-stable header costs flash on every build. (2) Fewer page transfers per step lower the R-T14 risk, and the cost is far below the hard limit. |
| D-T51 | `Ramp` setting (plan `noble-bubbling-dahl.md`, user-approved 2026-10-16, `sidetone_spec.md` section 24). (1) `PLAYER_EARLY_RELEASE_TICKS` is `sidetone_ramp_calls` (4 x `Ramp` ms, 16 to 48), declared in `sidetone/sidetone_shared.h`. `player_shared.h` includes that header. `player_service.h` keeps its code, and its comment names no number. (2) `timing.h`: the dit at `CW_TIMING_WPM_MAX` is at least `2 * SIDETONE_RAMP_MAX_CALLS` (96 >= 96) and longer than `SIDETONE_ZERO_WAIT_CALLS` (section 5.3). (3) At 50 WPM with `Ramp` 12 ms the rise of a dit ends at index 31 of 32 and the fall ends one call before the mark end. Accepted (D-RM5). (4) The player and the modes never call `sidetone_set_ramp_ms()`. (5) Player tests call `sidetone_init()` or `sidetone_set_ramp_ms()` in their setup and use the call count of the ramp under test. | The fall must end at the mark end for every `Ramp` value, as it did for the fixed 8 ms. The player host group links `sidetone.c` already, so the tests need no new fake. The duty is 499 instead of 500 permille: not audible, and no click. |
| D-T52 | User decisions (2026-11-02, plan `harmonic-doodling-dragonfly.md`). (1) Each mode has its own attempt setting: `RX Attempts` for Receiving and `TX Attempts` for Sending. The choices are 3 (default) and unlimited. (2) A new list `Settings > Training` holds `RX Attempts`, `TX Attempts`, `Max Word Length` and `Show CW Code`. The last two move from `Settings`. Their ids and their stored values do not change (`menu_subsystem_spec.md` section 19). (3) A long `next` skips the current item in Receiving and in Sending, with each attempt setting. The skip ends the item as the third wrong attempt does: the answer shows, and the item gives no point. (4) The level logic does not change (D-T58). | User decisions. They revise the "Attempts" row of 2.1, and U-18 and U-20 for the long `next` (section 21). |
| D-T53 | Unlimited attempts in the engine. (1) `training_prepare()` gets a fourth parameter, `MEM_XDATA bool has_unlimited_attempts`. The engine keeps the value for the whole mode visit. `training_start()` and `training_reopen_select()` do not change it. `training_has_unlimited_attempts()` returns it. (2) A wrong answer adds 1 to the wrong counter. The counter stops at `TRAINING_WRONG_MAX` (255) and never wraps. The same add runs with 3 attempts. There the counter never goes above 3. (3) With unlimited attempts, every wrong answer gives `TRAINING_CHECK_WRONG`, also at counter 255. With 3 attempts, the third wrong answer gives `TRAINING_CHECK_FAILED`, as before. (4) `TRAINING_ATTEMPTS` stays 3. | If the counter wraps from 255 to 0, the next correct answer counts as a first-attempt answer and gives a point (11.3). The stop at 255 keeps D-T58 true. One add for both settings costs less flash than two. |
| D-T54 | `training_skip()` (section 5.10). (1) Phase ITEM: the answer does not change. (2) Phase RESULT with the last check WRONG: the engine removes the last answer character. This is the rejected character or `TRAINING_CHAR_WORD_SPACE`. (3) In both cases, the engine sets the last check to FAILED and sets the skip flag (D-T55). It reads the tick and sets phase RESULT with `TRAINING_FAILED_MS` and the hold off. The function returns FAILED. (4) The score and the wrong counter do not change. (5) In all other cases (IDLE, SELECT, GAP, END, RESULT after CORRECT or FAILED), the function returns `TRAINING_CHECK_IGNORED`. Nothing changes, and it reads no tick. (6) After a skip, `training_answer_length()` is less than `training_item_length()`. The failed position is `training_answer_length()`. In Sending, the item character at this position is the character that the user did not key correctly. (7) When the long event comes, the skip acts on the current item. If a press starts in one item and reaches `BUTTONS_LONG_PRESS_MS` in the next item, the next item is skipped. | (2) Sending gets one failed position rule for each skip: after a wrong character, after a word space and in ITEM. The removed character is the same one that the RETRY clears. In the Receiving answer state, the item line shows the item, not the answer, so the removal changes nothing on the screen. (7) The button module gives the long event 800 ms after the press. The engine does not know where a press started. A hold of 800 ms is a deliberate action. |
| D-T55 | Skip flag: a getter, not a new check value. If `training_skip()` gave the last FAILED, `bool training_is_skipped(void)` returns true. `training_start()` clears the flag. The GAP to ITEM step (a new item) clears the flag. `training_add_char()` never sets it. The check value of a skip is `TRAINING_CHECK_FAILED`. `TRAINING_CHECK_SKIPPED` is not defined. | Rejected: a new check value `TRAINING_CHECK_SKIPPED`. The engine (the RESULT end of 11.2), `rx_is_answer_shown()`, `rx_build_label()`, `rx_draw_item_line()`, `tx_draw_input()` and `training_screen_draw_status()` all compare with FAILED. Each one then needs a second compare, and a missed compare is a silent bug. With the getter, the Receiving answer state works with no change. Only the code that reads the failed position or shows a skip text reads the flag. Cost: 1 B xdata and one small function. |
| D-T56 | Receiving skip (section 12.2). Tap mode is on in GAP, ITEM and RESULT, so a hold of `next` gives only the long event (D-T28). (1) A long `next` in ITEM, or in RESULT with the last check WRONG, calls `training_skip()`. On FAILED: `keyboard_top()`, then the FAILED path of `rx_pick()`: `player_stop()`, `player_start()` of the item, `training_hold_result(true)`, `rx_draw_input()`. One static helper holds this path, and both `rx_pick()` and the skip call it. Then `rng_mix(tick_now())`, as for each acted event. (2) A long `next` in GAP, in RESULT after CORRECT and in the answer state: `training_skip()` returns IGNORED. Nothing changes: no redraw, no player call, no `rng_mix()`. (3) After a skip, the answer state of D-T44 applies: an `enter` tap continues, and a long `enter` plays the answer again. | A pick puts the keyboard at the top, but a skip can come while a group is open. The GAP event draws the labels from the keyboard state (12.2). Without `keyboard_top()`, row 7 shows the open group in the blank moment. The long press time (800 ms) is shorter than the WRONG delay (1200 ms), so the user can skip right after a wrong answer. |
| D-T57 | Sending skip (section 12.3). In a session the keyer owns P3.2 and tap mode is off, so `next` gives a press, repeats and a long event. Only the long event acts. (1) In GAP, ITEM and RESULT, `sending_handle()` calls `training_skip()` for the event `BUTTON_EVENT_NEXT \| BUTTON_EVENT_LONG_FLAG` (0x41). It ignores every other event, as before, and returns false. (2) On FAILED: if the pattern is not empty, set the drop flag (D-T15). Then empty the pattern, clear the armed flag (D-T31) and call `tx_draw_input()`. (3) On IGNORED: nothing. (4) No keyer call. The keyer runs on, and D-T15 drops the events of RESULT and GAP. | This refines the plan, which set the drop flag at each skip. A pattern that is not empty is a half-keyed character. The drop flag then drops the rest of it, up to and including its CHAR_GAP, in each phase. Consider an empty pattern and no keying until the next item. A drop flag then drops the first character of the next item. An element that the keyer did not send yet comes in RESULT, and D-T15 drops that character. |
| D-T58 | The score and the level logic do not change. (1) An item adds to the score only for CORRECT with a wrong counter of 0 (11.3). A correct answer after a retry has a counter of 1 or more. A skip never gives CORRECT. So with unlimited attempts and with skips, the score is the number of items that are correct on the first attempt, as before. (2) Each item still ends with one CORRECT or one FAILED and one RESULT. The item count, the GAP and END steps, `training_finish()`, the pass threshold, `progress_advance()` and `progress_save()` get the same inputs as before. (3) The stop at 255 of D-T53 prevents a point after a wrap. (4) For the same first-attempt results, a session with unlimited attempts gives the same score and outcome as a session with 3 attempts (AC-T49). | User decision D-T52 (4). No code in `koch`, `progress` or `training_finish()` changes. |
| D-T59 | Screen contract of the skip and of unlimited attempts. (1) Sending reads the failed position from the engine. After FAILED from `training_add_char()`, it is `training_answer_length() - 1`, as before. When `training_is_skipped()` is true, it is `training_answer_length()` (D-T54 (6)). This applies to row 5 in `tx_draw_input()`, the bar in `tx_draw_item_line()` and the status in `training_screen_draw_status()`. No code reads `training_answer_text()[training_answer_length() - 1]` after a skip, because the answer can be empty. (2) ui-ux.md (new UX decisions for unlimited attempts and skip) gives these UI values. They are the status text of a skip in each mode and Sending row 5 after a skip. They are also the `Try N` text and its cap with unlimited attempts. The screen code selects them with `training_is_skipped()` and `training_has_unlimited_attempts()`. (3) Sending row 7 after a skip: as ui-ux.md says. If ui-ux.md gives no rule, row 7 keeps its marks, as at each FAILED (WS-5). (4) `training_screen_draw_code_group(first, second)` draws at most two codes. If ui-ux.md asks for more in row 5, the developer stops and reports to `architector`. | One failed position rule (D-T54 (6)) covers both skip cases. U-34 (section 21) tracks the UI values. |
| D-T60 | Settings and menu part (`menu_subsystem_spec.md` section 19). New ids `SETTINGS_ID_RX_UNLIMITED` (13) and `SETTINGS_ID_TX_UNLIMITED` (14): 0 gives 3 attempts (default), 1 gives unlimited attempts. Settings record layout version 4: training flags in byte 14, CRC in byte 15. New node `MENU_NODE_TRAINING` (4). `receiving_enter()` reads `SETTINGS_ID_RX_UNLIMITED` once (UX-49), and `sending_enter()` reads `SETTINGS_ID_TX_UNLIMITED` once. Each mode keeps the value in a `static MEM_XDATA bool` with plain stores, as `tx_is_swapped`, and gives it to `training_prepare()`. | SDCC needs a bit of internal RAM for a `bool` from a compare (comment in `sending_enter()`). Plain stores keep the internal RAM unchanged. |
| D-T61 | Review of D7 (2026-11-02): `approved`. Accepted UI values of `ui-ux.md`: UX-74 to UX-78 and sections 5.19 and 5.20, with the engine facts E-1 to E-6 of 5.20.5. Also the rows of 5.3, 5.14, 6.1, 6.8 and 6.9, and F-27. Also V-192 to V-206 of 9.7, the changed V-02, V-20, V-21, V-80, V-96, V-119 and V-182, and D-48 to D-52. (1) Status texts: `Skipped. The answer is:` (Receiving, column 1) and `Skipped` (Sending, column 9). (2) Unlimited retry status: `Try <N>` for N 2 to 99, then `Try 99+`. (3) Sending row 5 after a skip: the code of one character, at the failed position of D-T54 (6). Row 7 does not change. The bar does not move. (4) Training list: choices `3` and `Unlimited`, fw 9. `Max Word Length` and `Show CW Code` keep fw 1 and fw 3. (5) The skip acts in Item and in a `Wrong` result only. This equals D-T54 (1), (2) and (5). (6) Editorial note E-1 for `ui-ux-embedded-designer`, not blocking: the result column of V-119 says "The long `next` skips (V-202)", but the setup of V-119 has no long `next`. A later pass makes it a plain reference to V-202. The notes for T17 Part C are in section 17.8. | Every value fits the D-T53 to D-T59 limits. No interface of section 5.10 changes. E-1 to E-6 match the engine contract, and E-3 is the D-T59 (1) bar rule. U-34 is resolved. |
| D-T62 | Decisions of the T17 final review (2026-11-02). (1) Flash +559 B is above the +450 B target and below the +700 B hard limit: accepted. `training.c` +126 B is above the Part B target of +100 B: accepted inside the whole budget. The image uses 29 664 of 61 440 B. (2) xdata +7 B is above the +6 B target and below the +8 B hard limit: accepted. The extra byte is the `MEM_XDATA bool` parameter of `training_prepare()` (D-T53). The 14.2 estimate left it out. (3) `rx_show_answer()` in `receiving.c` holds `player_stop()`, `player_start()` of the item and `training_hold_result(true)`. Each caller then calls `rx_draw_input()`. This is an accepted detail of D-T56: the call order is the same, and the pick path keeps its stack depth. (4) CRC-8 over the 16-byte record misses one 2-bit error pattern (bits 0 and 127). The magic check catches it, because bit 0 is in magic byte 0. Residual risk, no change. | (1) and (2) are inside the hard limits. No internal RAM changed, and the stack has 188 B free as before. (3) The behavior equals D-T56, and QA verified it. (4) QA finding, no field case. |
| D-T63 | User decisions (2026-11-03, plan `glowing-inventing-horizon.md`), Sending only. (1) New setting `TX Char Marker` with the choices `Off` and `On`. The default is `On`, the behavior of 0.1.2. It is the last item of `Settings > Training`, after `Show CW Code`. (2) With `Off`, the bar under the next character does not show in phase ITEM. (3) A RESULT with a wrong check always shows the bar under the failed character, with `On` and with `Off`. A wrong check is a wrong character, a word-space error (`Wrong: pause too long`), the third wrong attempt (FAILED) and a skip (FAILED). (4) A RESULT with CORRECT shows no bar, and a character item (length 1) shows no bar, as before. (5) Receiving does not change. | User decisions. The bar after an error shows the user where the error is. |
| D-T64 | Sending screen contract of D-T63 (section 12.3). (1) `sending.c` has `static MEM_XDATA bool tx_is_marker_shown;`. `sending_enter()` sets it once with plain stores, as `tx_is_code_shown`: `false`, then `true` when `settings_get(SETTINGS_ID_TX_MARKER_HIDDEN) == 0U` (UX-49). (2) `tx_draw_item_line()` draws the item text as before. Then the RESULT branch does not change, and a new `else if (!tx_is_marker_shown) return;` branch ends the ITEM path before the bar. The sketch is in 17.9 (confirmed by D-T68). (3) The bar slot rules of D-T59 (1) and the length check (`length > 1U`) do not change. (4) `training_screen_draw_item_text()` clears the item rows (y 24-39) before it draws, so the bar of a RESULT goes away at RETRY and at the next ITEM with no extra code. (5) No change in `training.c`, `training_screen.c`, `receiving.c`, the engine interface of section 5.10 or the ISR files. (6) The setting does not act on the start screen (SELECT) or on the end screen. | The RESULT branch already draws the bar for every wrong check. One branch in ITEM is the smallest change. A `bool` from a compare needs a bit of internal RAM in SDCC, so plain stores keep internal RAM unchanged (D-T60). |
| D-T65 | Settings and menu part (`menu_subsystem_spec.md` section 20). New id `SETTINGS_ID_TX_MARKER_HIDDEN` (15), `SETTINGS_ID_COUNT` 16. The id stores "marker hidden": 0 shows `On` (default), 1 shows `Off`. Bit 2 (0x04) of byte 14, `RECORD_TRAINING_FLAGS_USED` 0x07. No layout version change and no new load code. The menu item is the fifth item of `Settings > Training`, with the text table `{"On", "Off"}` indexed by the stored value and field width 3. Labels and texts: `ui-ux.md` UX-79 and later. | Layout version 4 is not released (0.1.3 is open). With inverted storage, every existing load path gives the default `On`: versions 1 to 3 and a failed load set byte 14 to 0, and the version 4 records of the development builds have bit 2 = 0. |
| D-T66 | Review of D8 (2026-11-03): `approved`. Accepted UI values of `ui-ux.md`: UX-79 to UX-81, the rows of 5.3, 5.13.5, 5.14, 5.19 and 5.20.4, E-7, and V-207 to V-213 of 9.8. Also the feedback rows of UX-79 and UX-80 and the device checks D-48 and D-53. (1) Label `TX Char Marker`, choices `On` and `Off` in this order, fw 3, default `On`. Browse mode: `On` in columns 21-22, `Off` in columns 20-22. (2) The 5.13.5 behavior table equals the 17.9 table and D-T63. With `Off`, the bar shows in the redraw of the status text and goes off at RETRY. (3) The list has 5 items and does not scroll (UX-81). (4) User answer to `ui-ux.md` Q-17 (2026-11-03): keep the edit order `On`, then `Off`. The text table is `{"On", "Off"}`, and the index is the stored value (`menu_subsystem_spec.md` 20.5). (5) Notes for T18 are in 17.9 (N9 to N11). | The values fit D-T63 to D-T65 and `menu_subsystem_spec.md` section 20. The bar positions of V-209 to V-211 follow D-T59 (1): slot x `68 - 8n + 16k` gives 36, 52, 68 and 84 for `KMRS`. U-35 is resolved. |
| D-T67 | Decisions on the T18 developer report (2026-11-03). (1) Scope addition to 15.3: the developer fixes four more developer test files that fail only by the contract change of `menu_subsystem_spec.md` section 20. `test_settings.c` (the min, max and step tables get the id 15 entry 0, 1, 1), `test_settings_paddle.c`, `test_settings_prosign.c` and `test_settings_ramp.c` (`SETTINGS_ID_COUNT` 16). Only these expected values change. The QA files with the same cause are `test_qa_menu_training.c`, `test_qa_settings.c`, `test_qa_settings_prosign.c`, `test_qa_settings_ramp.c` and `test_qa_settings_training.c` (Q9 Part A). (2) Flash +73 B is above the +60 B target and below the +120 B hard limit: accepted. Part C (`sending.c`) is +35 B against +20 B. D-T64 (1) does not change: `tx_is_marker_shown` keeps the plain-store `bool` pattern. | (1) The 15.3 list missed these files. Each change traces to section 20 and loosens no check. (2) The plain-store pattern is the one rule for every Sending setting flag (`tx_is_swapped`, `tx_is_code_shown`, `tx_is_unlimited`). A raw `uint8_t` saves about 12 B but adds a second pattern for one flag. The image stays near 29.7 of 61.4 KB. |
| D-T68 | User review of T18 (2026-11-03). (1) The user proposed one draw condition, `if ((length > 1U) && (tx_is_marker_shown \|\| (phase == TRAINING_PHASE_RESULT)))`, in place of the `else if (!tx_is_marker_shown) return;` branch. (2) Measured: `sending.c` 0x438 B, image 29 750 B, +13 B against the `else if` form (0x42B B, image 29 737 B). Five more variants (the term moved, a second `training_phase()` call, other orders) gave 0x438 or 0x43A B. No variant was smaller. (3) The user kept the `else if` form for flash size. D-T64 (2) and the 17.9 sketch do not change. | SDCC saves a register around the calls for the single-condition forms. The behavior of both forms is the same. |
| D-T69 | User decision (2026-11-04, device test of T18), Sending only. It amends D-T63 (2). (1) With `TX Char Marker` `Off`, ITEM of a word item shows the bar under the first character at an answer length of 0. This is the start of each word item and the start of each retry after a wrong result. (2) After the first accepted character (PARTIAL), the bar does not show in ITEM for the rest of the attempt, as in D-T63 (2). (3) `On` does not change. (4) The RESULT rules of D-T63 (3) and (4) do not change: the bar under the failed character after a wrong check, no bar after CORRECT. (5) A character item (length 1) shows no bar in every phase, as before. (6) Receiving, the start screen and the end screen do not change. (7) The setting, its label, its choices, its storage and its default do not change (D-T65). | User decision after a device test. The bar at slot 0 tells the user that a new attempt starts and where. A half-keyed first character does not redraw the item line, so the bar stays until the first accepted character. User feedback, verbatim: "At least for me not really clear when I can start my retry of wrong sending, moving the char indicator to the first char was totally clear for me. I suggest to always show the indicator for the first char." |
| D-T70 | Sending screen contract of D-T69. It amends D-T64 (2). (1) In `tx_draw_item_line()`, the ITEM branch ends before the bar only with marker Off and an attempt that has an accepted character: `} else if (!tx_is_marker_shown && (bar_slot != 0U)) {`. Here `bar_slot` is already `training_answer_length()`. The `else if` form of D-T68 stays. The developer can put the two terms in either order, or use an inner `if (bar_slot != 0U)` in the branch. The developer measures the forms and keeps the smallest (17.10). (2) No new redraw is needed. Checked in `sending.c` at HEAD `e1ecc9d`: at RETRY, `training_poll()` calls `training_clear_answer()` before it returns `TRAINING_EVENT_RETRY`, and `sending_poll()` then calls `tx_draw_input()` -> `tx_draw_item_line()` with an answer length of 0. The ITEM event of a new item takes the same path. At PARTIAL, `tx_handle_keyer_event()` calls `tx_draw_item_line()`, and `training_screen_draw_item_text()` clears the item rows (D-T64 (4)) before the ITEM branch returns, so the bar goes off. A DIT, DAH or OVERFLOW event does not redraw the item line. (3) `tx_is_marker_shown`, `sending_enter()`, `tx_result_slot()`, the RESULT branch, the `length > 1U` check and the D-T59 (1) slot rules do not change. (4) The comment above `tx_draw_item_line()` changes to the text of 17.10, because the old text says the bar shows only with marker On. (5) No change in `training.c`, `training_screen.c`, `receiving.c`, settings, menu, the engine interface of section 5.10 or the ISR files. | One added term in the existing branch is the smallest change. The redraw paths already exist, so the change has no new call and no new state. |
| D-T71 | Review of D9 (2026-11-04): `changes_requested`, limited to C8 and C9 below. Accepted UI values of `ui-ux.md`: UX-82 and its rows of 5.3, 5.11.2, 5.13, 5.13.5, 5.14, 5.19 and 5.20.4. Also E-7, the changed V-209 to V-213, the new V-215 and the device check D-54. (1) UX-82 equals D-T69: with `Off`, the bar is under the first character of a word item while the answer of the attempt is empty. The first correct character turns it off. Elements and a WORD_GAP before the first character keep it. A wrong check at the first character keeps it. `On`, the result rules, character items, Receiving and the start screen do not change. (2) C8: the V-214 result at t asks that page 3 is not dirty. This is a dirty-page rule that the 17.10 table and D-T70 do not have (D-T72). The designer replaces the text with the C8 text of 17.10. (3) C9: the 5.13.5 sentence "In the item line, this redraw changes only page 4." can be read as a dirty-page rule. The designer replaces it with the C9 text of 17.10. (4) Editorial note E-2, not blocking: E-7 names D-T64 only. A later pass names D-T64 and D-T70. (5) After C8 and C9, `architector` checks that the two texts equal the 17.10 texts and that no other line changed. Then D9 is `approved` with no new review decision. | Every other value fits D-T69 and D-T70. The bar positions follow D-T59 (1): `KMRS` slots at x 36, 52, 68 and 84. V-215 run 1 and run 2 cover a wrong first character, unlimited attempts and FAILED at slot 0. |
| D-T72 | Redraw rule of the Sending item line (coordinator question of 2026-11-04 on V-214). (1) The item-line contract of Sending is a pixel contract: the pixels of pages 3 and 4 after each event. No dirty-page rule applies to the item line at ITEM, PARTIAL, RESULT or RETRY. (2) `training_screen_draw_item_text()` clears rows 3 and 4 and draws them again. So pages 3 and 4 are both dirty after each item-line redraw. The final bytes of page 3 do not matter. This is the 0.1.2 behavior at every PARTIAL with `On`. (3) The redraw budget of `ui-ux.md` 5.16.4 (UX-70, D-T49) covers the start screen only. (4) T19 keeps its scope: no change of `training_screen.c`. The T19 test of V-214 checks the pixels (`harness_changed_pages()` gives page 4 only), not the dirty mask. This is accepted. (5) Q10 checks the pixel rule. A Q10 check that page 3 is not dirty at PARTIAL is out of contract. | A clean page 3 needs a redraw of page 4 only, a change in `training_screen.c` for every caller. The gain is one page of 128 B over the software SPI at a correct character. The 0.1.2 `On` path sends this page at every correct character, and the user reported no delay. If a device test shows a delay, `architector` opens a separate change. |
| D-T19 | A failed `Reset Statistics` shows `Not saved` over the Settings list. The menu stack does not change, so `OK` returns to Settings with the cursor on `Reset Statistics`. A failed settings save still shows the message after the pop, so its `OK` returns to the main menu. | This is the behavior of the current `menu_show_message()`. No menu change beyond D-T11. |

## 4. Baseline (measured)

`firmware/build.sh` at HEAD `06b28ec`, 2026-10-06, `build/putikeeg_cw_trainer.mem` and `.map`:

| Resource | Value |
| --- | --- |
| Flash | 19 055 of 61 440 B |
| xdata | 1400 of 3072 B (0x0001-0x0578) |
| DSEG (data) | 43 B (0x08-0x1F and 0x25-0x37) |
| Bit bytes | 4 B (0x20-0x23), bit bank 1 B (0x24) |
| Overlay | 5 B (0x38-0x3C) |
| Stack | starts at 0x3D, 195 B free |
| Deepest main-loop stack | 65 B, the `menu_render` text path (upper bound from the final review of `keyer_spec.md` section 17.12, not measured again here) |
| Largest ISR frame | 18 B (195 - 65 - 112 B margin of section 17.12) |
| Stack margin | 112 B |

T0 measures the deepest main-loop chain and the ISR frame again from the `.asm`.

## 5. Interfaces

General rules:

- All new modules are main-loop only, except the ISR side of the player.
- Parameters after the first are `MEM_XDATA` on the target, as in `gfx.h` and `keyer.h`. This keeps them out of
  internal RAM.
- Work variables of long calculations are `static MEM_XDATA`.
- Every public function with a parameter range clamps or rejects out-of-range values as stated. No function indexes a
  table out of range for any input.

### 5.1 Files

| File | Content | Users |
| --- | --- | --- |
| `inc/cw/morse.h`, `src/cw/morse.c` (change) | `morse_encode()` | player |
| `inc/cw/timing.h`, `src/cw/timing.c` (new) | `cw_timing_compute()` and its results | keyer, player |
| `inc/cw/keyer_shared.h`, `src/cw/keyer.c` (change) | Timing factors removed. `keyer_start()` calls `cw_timing_compute()`. | - |
| `inc/cw/player.h`, `src/cw/player.c` (new) | Main-loop player API and the shared player state | receiving |
| `inc/cw/player_shared.h` (new) | `extern` declarations of the shared player state, constants | player.c, player_service.h |
| `inc/cw/player_service.h` (new) | `static void player_service(void)` and ISR-private state | `sidetone.c` (target only), player tests |
| `src/sidetone/sidetone.c` (change) | Player macros, include, three-call ISR | - |
| `inc/util/rng.h`, `src/util/rng.c` (new) | 16-bit xorshift | koch, modes |
| `inc/util/crc8.h`, `src/util/crc8.c` (new) | `crc8_compute()` | settings, progress |
| `src/settings/settings_crc.h` (removed) | - | - |
| `inc/koch/koch.h`, `src/koch/koch.c` (new) | Koch and keyboard order tables, level model | training, keyboard |
| `src/koch/koch_item.c` (new) | `koch_make_item()` (D-T18) | training |
| `inc/koch/keyboard.h`, `src/koch/keyboard.c` (new) | Group keyboard | receiving |
| `inc/progress/progress.h`, `src/progress/progress.c` (new) | Progress record | training, stats, main |
| `inc/eeprom/eeprom_map.h` (change) | Progress page | progress |
| `inc/stats/stats.h`, `src/stats/stats.c` (change) | `bool stats_reset(void)` | menu |
| `inc/buttons/buttons.h`, `src/buttons/buttons.c` (change) | `buttons_set_tap_mode()` | receiving |
| `inc/modes/training.h`, `src/modes/training.c` (new) | Session engine | receiving, sending, training_screen |
| `inc/modes/training_screen.h`, `src/modes/training_screen.c` (new) | Header row, start screen, end screen, level selector (D-T38) | receiving, sending |
| `src/modes/training_screen_internal.h` (new, private) | Draw helpers shared by the training screens (D-T25) | `training_screen.c`, receiving, sending |
| `inc/modes/receiving.h`, `src/modes/receiving.c` (new) | Receiving mode | menu |
| `inc/modes/sending.h`, `src/modes/sending.c` (new) | Sending mode | menu |
| `inc/menu/menu.h`, `src/menu/*.c` (change) | New screens, placeholder removed | main |
| `src/main.c` (change) | `progress_load()` | - |

`firmware/CMakeLists.txt` takes all `src/**/*.c` with a glob. No firmware CMake change.

### 5.2 `cw/morse.h` addition

```c
/**
 * Returns the pattern of @p character (a table character or a prosign code MORSE_CHAR_SK to MORSE_CHAR_AS), or
 * MORSE_PATTERN_INVALID when the table has no such character. MORSE_CHAR_UNKNOWN gives MORSE_PATTERN_INVALID.
 */
uint8_t morse_encode(char character);
```

Behavior: a linear search of `morse_table` from index 2 to 127. It returns the first index whose entry equals
`character`. No new table. `morse_decode(morse_encode(c)) == c` for every table character.

### 5.3 `cw/timing.h` (new)

```c
#include <stdint.h>
#include "board/sidetone_config.h"
#include "mcu/compiler.h"

#define CW_TIMING_WPM_MIN 5U
#define CW_TIMING_WPM_MAX 50U
#define CW_TIMING_TICKS_HZ SIDETONE_SERVICE_HZ   /* the keyer and the player run in the Timer 0 ISR */
#define CW_TIMING_DIT_NUMERATOR 4800UL           /* CW_TIMING_TICKS_HZ * 1.2 s */
#define CW_TIMING_FARNSWORTH_C_FACTOR 240000UL   /* CW_TIMING_TICKS_HZ * 60 */
#define CW_TIMING_FARNSWORTH_S_FACTOR 148800UL   /* CW_TIMING_TICKS_HZ * 37.2 */
#define CW_TIMING_FARNSWORTH_DIVISOR 19UL

/* Results of the last cw_timing_compute() call, in Timer 0 calls. Main loop only. */
extern MEM_XDATA uint16_t cw_timing_dit_ticks;   /* round(4800 / wpm), 960..96 */
extern MEM_XDATA uint16_t cw_timing_unit_ticks;  /* Farnsworth unit, at least cw_timing_dit_ticks, at most 2370 */

/**
 * Computes the dit and the Farnsworth unit. @p wpm is clamped to CW_TIMING_WPM_MIN..CW_TIMING_WPM_MAX, then
 * @p eff_wpm to CW_TIMING_WPM_MIN..wpm.
 */
void cw_timing_compute(uint8_t wpm, MEM_XDATA uint8_t eff_wpm);
```

- The formulas are those of `keyer_spec.md` section 6.7, unchanged, with the same 32-bit step and the same clamp of
  the unit to the dit.
- The `#error` checks for 4000 calls per second and for the dit at 50 WPM move to `timing.h`. The dit check is
  revised by D-T51:

```c
/* The early release comes after the start call, the fall ends by the mark end, and ZERO_WAIT ends in the gap. */
#if ((CW_TIMING_DIT_NUMERATOR + (CW_TIMING_WPM_MAX / 2U)) / CW_TIMING_WPM_MAX) < (2U * SIDETONE_RAMP_MAX_CALLS)
#error "The dit at CW_TIMING_WPM_MAX must be at least two of the longest sidetone ramps"
#endif
#if ((CW_TIMING_DIT_NUMERATOR + (CW_TIMING_WPM_MAX / 2U)) / CW_TIMING_WPM_MAX) <= SIDETONE_ZERO_WAIT_CALLS
#error "The dit at CW_TIMING_WPM_MAX must be longer than the sidetone ZERO_WAIT limit"
#endif
```
- `keyer_shared.h` loses `KEYER_DIT_TICKS_NUMERATOR` and the three `KEYER_FARNSWORTH_*` macros. `keyer.h` keeps
  `KEYER_WPM_MIN` and `KEYER_WPM_MAX`, defined as `CW_TIMING_WPM_MIN` and `CW_TIMING_WPM_MAX`.
- `keyer_start()` keeps its signature and its order of section 6.1 of `keyer_spec.md`. Step 2 (clamps) and the
  tick math become one call, `cw_timing_compute(wpm, eff_wpm)`, then:
  `keyer_dit_ticks = cw_timing_dit_ticks`, `keyer_dah_ticks = 3 * dit`, `keyer_two_dit_ticks = 2 * dit`,
  `keyer_word_gap_ticks = 5 * unit`.
- The static work variables `start_dit`, `start_denominator` and `start_unit` move to `timing.c` as `static
  MEM_XDATA`. `start_key_type` stays in `keyer.c`.

### 5.4 `cw/player.h`, `cw/player_shared.h`, `cw/player_service.h` (new)

`player.h`:

```c
#include <stdbool.h>
#include <stdint.h>
#include "mcu/compiler.h"

#define PLAYER_TEXT_MAX 8U  /* equal to KOCH_WORD_LEN_MAX */

/**
 * Stops a running playback, then plays @p length characters of @p text at @p wpm with the Farnsworth spacing of
 * @p eff_wpm (both clamped as in cw_timing_compute()). Returns false and plays nothing when @p length is 0 or above
 * PLAYER_TEXT_MAX, or when a character has no Morse code. The keyer must be stopped (D-T12).
 */
bool player_start(const char MEM_XDATA* text, MEM_XDATA uint8_t length, MEM_XDATA uint8_t wpm,
                  MEM_XDATA uint8_t eff_wpm);

/** Returns true from player_start() until the last mark ends or player_stop() runs. */
bool player_is_busy(void);

/** Stops the playback and requests the sidetone off. A second call has no other effect. */
void player_stop(void);
```

`player_shared.h` (defined in `player.c`; it includes `sidetone/sidetone_shared.h` for `sidetone_ramp_calls`, D-T51):

```c
#define PLAYER_EARLY_RELEASE_TICKS sidetone_ramp_calls  /* 4 x Ramp ms: the fall ends at the mark end (D-T51) */
#define PLAYER_CHAR_GAP_UNITS 3U

extern volatile MEM_BIT player_is_enabled;          /* main sets; main and ISR clear */
extern volatile MEM_BIT player_is_start_requested;  /* main sets; ISR clears */
extern volatile MEM_XDATA uint8_t player_codes[PLAYER_TEXT_MAX];  /* play form, see below */
extern volatile MEM_XDATA uint8_t player_code_count;
extern volatile MEM_XDATA uint16_t player_dit_ticks;
extern volatile MEM_XDATA uint16_t player_dah_ticks;
extern volatile MEM_XDATA uint16_t player_char_gap_ticks;
```

Play form of one character: bit 0 is the next element (1 = dah). After each element the ISR shifts the value right
by 1. The value 1 means "no element left". `player_start()` builds it from the `morse_encode()` pattern. The
pattern has the first element in its highest bit below the start marker. Conversion:

```c
code = 1U;
while (pattern > 1U) {
  code = (uint8_t)((uint8_t)(code << 1) | (pattern & 1U));
  pattern >>= 1;
}
```

Example: A (`.-`) has pattern 0b101 and code 0b110.

`player_service.h`: same structure as `keyer_service.h`. ISR-private state, names are part of the contract (host
tests read them):

```c
static MEM_BIT player_is_mark;      /* 1: a mark runs, 0: a gap runs */
static MEM_DATA uint16_t player_ticks;  /* calls left in the current mark or gap */
static MEM_DATA uint8_t player_code;    /* play form of the current character */
static MEM_DATA uint8_t player_index;   /* index of the current character */
```

The behavior is in section 9.

### 5.5 `util/rng.h`, `util/crc8.h` (new)

```c
#define RNG_SEED_FALLBACK 0xACE1U

/** Sets the state to @p seed; a seed of 0 gives RNG_SEED_FALLBACK. */
void rng_seed(uint16_t seed);
/** XORs @p entropy into the state; a result of 0 gives RNG_SEED_FALLBACK. Does not step. */
void rng_mix(uint16_t entropy);
/** Steps the xorshift (x ^= x << 7; x ^= x >> 9; x ^= x << 8) and returns the new state. Never 0. */
uint16_t rng_next(void);
/** Returns 0..limit-1 from the high byte of rng_next(): (hi * limit) >> 8. Returns 0 and does not step for 0. */
uint8_t rng_below(uint8_t limit);
```

- State: `static MEM_XDATA uint16_t`. The C start-up value 0 acts as `RNG_SEED_FALLBACK` on the first `rng_next()`.
- Reference: from seed 1, `rng_next()` gives 0x8181, 0x6021, 0xE999, 0x2E0B, 0xB59E. The period is 65535.
- `rng_below()` multiplies two bytes into 16 bits (`MUL AB`). No library helper.

```c
/** CRC-8: polynomial 0x07, initial value 0, no reflection, no final XOR. "123456789" gives 0xF4. */
uint8_t crc8_compute(const MEM_XDATA uint8_t* data, uint8_t length);
```

The body is the current `settings_crc8()`, unchanged.

### 5.6 `koch/koch.h` (new)

```c
#include <stdint.h>
#include "mcu/compiler.h"

typedef uint8_t koch_kind_t;
#define KOCH_KIND_CHAR 0U
#define KOCH_KIND_WORD 1U

#define KOCH_CHAR_COUNT 43U          /* entries of the Koch table (D-T3, Q-T1) */
#define KOCH_FIRST_LEARNED 2U        /* level index 0 has K and M */
#define KOCH_WORD_ALPHABET_MAX 40U   /* D-T4: BT, SK and AR stay out of words */
#define KOCH_WORD_LEN_MIN 2U
#define KOCH_WORD_LEN_MAX 8U         /* equal to settings_max(SETTINGS_ID_MAX_WORD_LEN) */
#define KOCH_CHAR_ITEMS 50U
#define KOCH_WORD_ITEMS 10U
#define KOCH_FINAL_ITEMS_MAX 100U
#define KOCH_LEVEL_MAX 65535U
/* First level index of the final word phase: the first character level whose learned count is above the table. */
#define KOCH_FINAL_LEVEL (((KOCH_CHAR_COUNT % 2U) != 0U) ? (3U * ((KOCH_CHAR_COUNT - 1U) / 2U)) \
                                                         : ((3U * ((KOCH_CHAR_COUNT - 2U) / 2U)) + 1U))

/** Returns character @p index of the Koch order, or '\0' for an index at or above KOCH_CHAR_COUNT. */
char koch_char(uint8_t index);
/** Returns character @p index of the keyboard order, or '\0' for an index at or above KOCH_CHAR_COUNT. */
char koch_keyboard_char(uint8_t index);
/** Returns the index of @p character in the Koch order, or KOCH_CHAR_COUNT when it is not in the table. */
uint8_t koch_index_of(char character);

koch_kind_t koch_kind(uint16_t level);
/** Learned characters at @p level: KOCH_FIRST_LEARNED..KOCH_CHAR_COUNT. */
uint8_t koch_learned_count(uint16_t level);
/** Items of a session at @p level: KOCH_CHAR_ITEMS, KOCH_WORD_ITEMS or 10..KOCH_FINAL_ITEMS_MAX. */
uint8_t koch_item_count(uint16_t level);
/** Word length at @p level, or 0 at a character level. @p max_word_len is clamped to 2..KOCH_WORD_LEN_MAX. */
uint8_t koch_word_length(uint16_t level, MEM_XDATA uint8_t max_word_len);
/** Characters that an item of @p level can hold: the learned count, or min(learned, 40) at a word level (D-T4). */
uint8_t koch_alphabet_count(uint16_t level);
/** Level number that the user sees: @p level + 1, saturated at KOCH_LEVEL_MAX (D-T5, D-T37). */
uint16_t koch_shown_level(uint16_t level);
/**
 * Smallest score that passes a session of @p item_count items (D-T33): ceil(0.8 * item_count) for KOCH_KIND_WORD,
 * else ceil(0.9 * item_count).
 */
uint8_t koch_pass_threshold(koch_kind_t kind, MEM_XDATA uint8_t item_count);
/**
 * Writes one random item of @p level and a NUL to @p text (KOCH_WORD_LEN_MAX + 1 bytes) and returns its length.
 * Uses rng_below() in the order of section 7. Defined in src/koch/koch_item.c (D-T18).
 */
uint8_t koch_make_item(uint16_t level, MEM_XDATA uint8_t max_word_len, char MEM_XDATA* MEM_XDATA text);
```

Tables in `koch.c`, both `static const MEM_CODE char[]` with a `_Static_assert` that the size is `KOCH_CHAR_COUNT`
(D-T21):

- `koch_order`: `K M R S U A P T L O W I . N J E F 0 Y , V G 5 / Q 9 Z H 3 8 B ? 4 2 7 C 1 D 6 X`, then
  `MORSE_CHAR_BT`, `MORSE_CHAR_SK`, `MORSE_CHAR_AR`.
- `koch_keyboard_order`: the letters `A` to `Z`, the digits `0` to `9`, then `. , ? /`, then `MORSE_CHAR_BT`,
  `MORSE_CHAR_SK`, `MORSE_CHAR_AR`.

The two tables hold the same set. A host test proves it. `koch.c` adds `_Static_assert` checks: both tables have
`KOCH_CHAR_COUNT` entries, `KOCH_WORD_ALPHABET_MAX <= KOCH_CHAR_COUNT`, `KOCH_FINAL_LEVEL <= 255`.

### 5.7 `koch/keyboard.h` (new)

```c
#include <stdbool.h>
#include <stdint.h>

/* Runs from left to right, named after the button under each run (D-T27, D-T28). */
#define KEYBOARD_GROUP_MENU 0U    /* menu/back, left */
#define KEYBOARD_GROUP_PREV 1U
#define KEYBOARD_GROUP_NEXT 2U
#define KEYBOARD_GROUP_ENTER 3U   /* right */
#define KEYBOARD_GROUP_COUNT 4U
#define KEYBOARD_NO_PICK '\0'
#define KEYBOARD_DEPTH_MAX 3U     /* selects per pick, enough for 4^3 = 64 characters */

/**
 * Builds the list of the first @p koch_count Koch characters in keyboard order and shows the whole list. The count
 * is clamped to 2..KOCH_CHAR_COUNT. Receiving passes training_alphabet_count(), so a word session has no prosign.
 */
void keyboard_reset(uint8_t koch_count);
/** Number of characters in the list. */
uint8_t keyboard_count(void);
/** Character @p index of the list, or KEYBOARD_NO_PICK out of range. */
char keyboard_char(uint8_t index);
/** List index of the first character of @p group in the current range. An unknown group gives the range end. */
uint8_t keyboard_group_first(uint8_t group);
/** Characters in @p group of the current range, 0 for an empty group or an unknown group. */
uint8_t keyboard_group_size(uint8_t group);
/**
 * Selects @p group. An empty or unknown group changes nothing. A group of one character returns that character and
 * shows the whole list again. A larger group becomes the current range. Returns KEYBOARD_NO_PICK unless it picks.
 */
char keyboard_select(uint8_t group);
/** Goes back to the range before the last narrowing. Returns false at the whole list. */
bool keyboard_back(void);
/** Shows the whole list. */
void keyboard_top(void);
/** Narrowings since the whole list, 0..KEYBOARD_DEPTH_MAX - 1. */
uint8_t keyboard_depth(void);
```

The algorithm is in section 8.

### 5.8 `progress/progress.h` (new) and `eeprom/eeprom_map.h`

```c
#include <stdbool.h>
#include <stdint.h>
#include "mcu/compiler.h"

#define PROGRESS_MODE_RECEIVING 0U
#define PROGRESS_MODE_SENDING 1U
#define PROGRESS_WPM_MIN 5U          /* equal to settings_min(SETTINGS_ID_RX_WPM) and TX */
#define PROGRESS_WPM_MAX 50U         /* equal to settings_max(SETTINGS_ID_RX_WPM) and TX */
#define PROGRESS_SPEED_COUNT 46U
#define PROGRESS_RECORD_SIZE 188U
#define PROGRESS_MAGIC_0 0x4BU       /* 'K' */
#define PROGRESS_MAGIC_1 0x50U       /* 'P' */
#define PROGRESS_LAYOUT_VERSION 1U

typedef uint8_t progress_status_t;
#define PROGRESS_OK 0U
#define PROGRESS_READ_FAILED 1U
#define PROGRESS_NO_RECORD 2U        /* magic mismatch, for example an erased page */
#define PROGRESS_BAD_VERSION 3U
#define PROGRESS_BAD_CRC 4U
#define PROGRESS_SAVE_FAILED 5U

/** Reads and checks the record. On any failure every level is 0. Never writes the EEPROM. Call once at start-up. */
progress_status_t progress_load(void);
/** Level index of @p mode at @p wpm (clamped to 5..50). 0 for an unknown mode. */
uint16_t progress_level(uint8_t mode, MEM_XDATA uint8_t wpm);
/** Adds 1 to the level in RAM. Returns false and changes nothing at 65535 or for an unknown mode. */
bool progress_advance(uint8_t mode, MEM_XDATA uint8_t wpm);
/** Erases page 1 and writes the record. Returns PROGRESS_OK or PROGRESS_SAVE_FAILED. */
progress_status_t progress_save(void);
/** Sets every level to 0 in RAM, then saves. Returns PROGRESS_OK or PROGRESS_SAVE_FAILED. */
progress_status_t progress_reset(void);
```

`eeprom_map.h`:

```c
#define EEPROM_MAP_PROGRESS_PAGE 1U
#define EEPROM_MAP_PROGRESS_ADDRESS 0x0200U
#define EEPROM_MAP_FIRST_FREE_PAGE 2U     /* pages 2-7 stay free */
#define EEPROM_MAP_FREE_ADDRESS 0x0400U
#define EEPROM_MAP_FREE_SIZE 0x0C00U      /* 0x0400-0x0FFF */
```

The record is in section 10.

### 5.9 `stats/stats.h` and `buttons/buttons.h` changes

```c
/** Sets every training level back to level 1 and stores it. Returns true when the store succeeded. */
bool stats_reset(void);
```

`stats.c`: `return progress_reset() == PROGRESS_OK;`.

```c
/**
 * Tap mode on: MENU, PREV, NEXT and ENTER give no event at the press. A release before BUTTONS_LONG_PRESS_MS gives
 * the press event then. A hold of BUTTONS_LONG_PRESS_MS gives only the long event. No repeat events. The call drops
 * the pending presses, the long-pending state and the repeat of all four buttons, so a hold that started before the
 * call gives no event. buttons_init() sets tap mode off.
 */
void buttons_set_tap_mode(bool is_enabled);
```

Changes of D-T28 (`buttons.h` declarations keep their signatures, and only the comments and the behavior change):

| Item | Contract |
| --- | --- |
| Event values | No new macro. Long `enter` = `BUTTON_EVENT_ENTER \| BUTTON_EVENT_LONG_FLAG` (0x44). `BUTTON_EVENT_CODE()` gives `BUTTON_EVENT_ENTER`. |
| Tap mode off | As today: ENTER gives its press event at the press, no long event, no repeat (AC-K45 unchanged). MENU, PREV and NEXT as today. |
| Tap mode on | All four buttons: press event at a release before `BUTTONS_LONG_PRESS_MS`, only the long event for a hold, no repeat. |
| `buttons_poll()` order | Pending presses: MENU, ENTER, PREV, NEXT (unchanged). Long events: MENU, ENTER, PREV, NEXT (ENTER comes only in tap mode). Then a repeat. |
| `buttons_set_enter_enabled(false)` | Also clears the long-pending ENTER bit. |
| `buttons_set_enter_enabled(true)` | Also clears the long-pending ENTER bit. A contact closed at the call gives no tap and no long event until it opens and closes again. |
| `buttons_poll()` header comment | Names ENTER among the long-press buttons "in tap mode only". |
| File header comment of `buttons.h` | Names the long press of ENTER in tap mode. |

- "Release" and "hold" use the debounced state (D-K4 of `keyer_spec.md`). A release that debounces at or after
  `BUTTONS_LONG_PRESS_MS` is a hold, also with a late poll (D-T22).
- The order rules of `buttons_poll()` stay: pending presses first, then long events, then repeats.
- Tap mode state: `static MEM_XDATA bool buttons_is_tap_mode`.
- Press times: one 16-bit entry per long-press button, so ENTER adds one entry (+2 B xdata). The developer can merge
  the press-order and long-order tables, because both orders are now MENU, ENTER, PREV, NEXT.
- Entry by `enter`: the menu `enter` press opens Receiving and `receiving_enter()` turns tap mode on while the
  button or the tip is still closed. The call clears the long-pending ENTER, so its release gives no event and a
  hold gives no long event.

### 5.10 `modes/training.h` (new): session engine

```c
#include <stdbool.h>
#include <stdint.h>
#include "koch/koch.h"
#include "mcu/compiler.h"

#define TRAINING_MODE_RECEIVING 0U   /* equal to PROGRESS_MODE_RECEIVING */
#define TRAINING_MODE_SENDING 1U     /* equal to PROGRESS_MODE_SENDING */
#define TRAINING_ATTEMPTS 3U         /* attempts per item without unlimited attempts */
#define TRAINING_WRONG_MAX 255U      /* the wrong counter stops here and never wraps (D-T53) */
#define TRAINING_TEXT_SIZE (KOCH_WORD_LEN_MAX + 1U)
/* Sending answer character for a word space inside a word (D-T31). No item character and no decoded character is ' '. */
#define TRAINING_CHAR_WORD_SPACE ' '

/* Delays in ms, ui-ux.md sections 5.14 and 6.10 (UX-46). Each has an #ifndef guard, so -D can set it for host tests. */
#define TRAINING_START_MS 1000U
#define TRAINING_CORRECT_MS 600U
#define TRAINING_WRONG_MS 1200U
#define TRAINING_FAILED_MS 2500U          /* Sending only: Receiving waits for an enter tap (D-T44) */
#define TRAINING_RECEIVING_GAP_MS 500U
#define TRAINING_SENDING_GAP_MS 300U

typedef uint8_t training_phase_t;
#define TRAINING_PHASE_IDLE 0U    /* no session */
#define TRAINING_PHASE_GAP 1U     /* pause before an item; Sending shows a blank item area */
#define TRAINING_PHASE_ITEM 2U    /* the item is shown or played; answers count */
#define TRAINING_PHASE_RESULT 3U  /* a check result shows; answers are dropped */
#define TRAINING_PHASE_END 4U     /* session end screen: the outcome is ready; no selector acts (D-T46) */
#define TRAINING_PHASE_SELECT 5U  /* start screen: the level selector, no session (D-T36) */

typedef uint8_t training_check_t;
#define TRAINING_CHECK_PARTIAL 0U  /* the answer so far is accepted; more characters needed */
#define TRAINING_CHECK_CORRECT 1U
#define TRAINING_CHECK_WRONG 2U    /* an attempt is used; the item comes again (always with unlimited attempts) */
#define TRAINING_CHECK_FAILED 3U   /* the item ends with no point: third wrong attempt or training_skip(); the answer shows */
#define TRAINING_CHECK_IGNORED 4U  /* no effect: a character outside TRAINING_PHASE_ITEM, or a skip outside its cases */

typedef uint8_t training_event_t;
#define TRAINING_EVENT_NONE 0U
#define TRAINING_EVENT_ITEM 1U   /* ITEM began with a new item */
#define TRAINING_EVENT_RETRY 2U  /* ITEM began again with the same item after a wrong attempt */
#define TRAINING_EVENT_GAP 3U    /* GAP began after a resolved item */
#define TRAINING_EVENT_END 4U    /* END began; the outcome is ready */

typedef uint8_t training_outcome_t;
#define TRAINING_OUTCOME_FAIL 0U            /* the level repeats */
#define TRAINING_OUTCOME_PASS 1U            /* the level went up and is stored */
#define TRAINING_OUTCOME_PASS_NOT_SAVED 2U  /* the level went up in RAM only */
#define TRAINING_OUTCOME_PASS_TOP 3U        /* passed at level index 65535; no change, no save (D-T17) */
#define TRAINING_OUTCOME_PASS_REPLAY 4U     /* passed below the earned level; no change, no save (D-T36) */

/**
 * Prepares @p mode (unknown gives RECEIVING) at @p wpm with @p max_word_len and selects the earned level. With
 * @p has_unlimited_attempts, a wrong answer never ends the item (D-T53). Phase SELECT. No session runs. Reads the
 * progress RAM only (D-T36).
 */
void training_prepare(uint8_t mode, MEM_XDATA uint8_t wpm, MEM_XDATA uint8_t max_word_len,
                      MEM_XDATA bool has_unlimited_attempts);
/**
 * Starts a session at training_selected_level() with the values of training_prepare(). Phase GAP, TRAINING_START_MS.
 * No phase check: the modes call it in SELECT only (D-T46).
 */
void training_start(void);
/**
 * In phase SELECT: moves the selected level one step up (@p is_up) or down, inside 0..training_earned_level().
 * No wrap. Returns true when the level changed. Other phases, END included: no change, returns false (D-T46).
 */
bool training_select_step(bool is_up);
/**
 * In phase END: sets phase SELECT and keeps the selected level, so the start screen shows the preselection of
 * section 11.4. Reads no tick, no progress. Returns true. Other phases: no change, returns false (D-T46).
 */
bool training_reopen_select(void);
/** Level index that the next training_start() uses: 0..training_earned_level(). */
uint16_t training_selected_level(void);
/** Earned level index: progress_level() of the prepared mode and speed, read at each call. */
uint16_t training_earned_level(void);
/** Ends the session without a store. Phase IDLE. */
void training_stop(void);
/** Runs the time-based steps of section 11. Returns at most one event. Reads the tick once. */
training_event_t training_poll(void);
/** Adds @p character to the answer and checks it (section 11.3). */
training_check_t training_add_char(char character);
/** Removes the last answer character in phase ITEM. Returns false when there is none. */
bool training_undo_char(void);
/**
 * In phase RESULT: true stops the RESULT delay. False clears the hold and sets the delay to 0, so the next
 * training_poll() ends the RESULT. Other phases: no effect. A phase change clears the hold (D-T14, D-T44).
 */
void training_hold_result(bool is_held);
/**
 * In phase ITEM, or in phase RESULT after TRAINING_CHECK_WRONG: ends the item as TRAINING_CHECK_FAILED with no point
 * and sets training_is_skipped(). After WRONG, removes the rejected answer character. Phase RESULT with
 * TRAINING_FAILED_MS. Returns TRAINING_CHECK_FAILED. Other cases: no change, returns TRAINING_CHECK_IGNORED (D-T54).
 */
training_check_t training_skip(void);
/** True when training_skip() gave the last FAILED. training_start() and each new item clear it (D-T55). */
bool training_is_skipped(void);
/** The value that training_prepare() got (D-T53). */
bool training_has_unlimited_attempts(void);

training_phase_t training_phase(void);
uint8_t training_mode(void);
uint8_t training_wpm(void);                 /* the progress key of the session */
koch_kind_t training_kind(void);
uint16_t training_level(void);              /* level index of the session */
uint16_t training_shown_level(void);        /* koch_shown_level(training_level()) */
uint16_t training_new_shown_level(void);    /* koch_shown_level(training_selected_level()) (D-T36) */
uint8_t training_learned_count(void);
uint8_t training_alphabet_count(void);      /* koch_alphabet_count() of the session level */
uint8_t training_item_number(void);         /* 0 before the first item, then 1..item count */
uint8_t training_shown_item_number(void);   /* header number: GAP gives item number + 1, else the item number */
uint8_t training_item_count(void);
uint8_t training_score(void);               /* items correct on the first attempt */
uint8_t training_pass_threshold(void);
uint8_t training_wrong_attempts(void);      /* of the current item: 0..TRAINING_ATTEMPTS, unlimited: 0..TRAINING_WRONG_MAX */
training_check_t training_last_check(void);
training_outcome_t training_outcome(void);  /* meaningful in phase END */
const char MEM_XDATA* training_item_text(void);    /* NUL-terminated, 1..KOCH_WORD_LEN_MAX characters */
uint8_t training_item_length(void);
const char MEM_XDATA* training_answer_text(void);  /* NUL-terminated, 0..item length characters */
uint8_t training_answer_length(void);
```

Rules of D-T36 for the level selection:

- `training_prepare()` replaces the level read of the old `training_start()`. The clang-tidy finding
  `bugprone-easily-swappable-parameters` of D-T25 moves with the parameters to `training_prepare()`: no suppression.
- `training_start()` has no phase check. The modes call it only in SELECT (revised by D-T46: no start from END).
- `training_reopen_select()` (D-T46) is the only way from END to SELECT. `training_prepare()` also sets SELECT, but
  it selects the earned level, so it loses the preselection.
- Invariant: `training_selected_level() <= training_earned_level()` after every engine call.
- In phase SELECT, only `training_phase()`, `training_mode()`, `training_wpm()`, `training_selected_level()`,
  `training_earned_level()` and `training_new_shown_level()` have a meaning. The session accessors keep the values
  of the last session. Screen code in SELECT reads only these six functions and the `koch` level model.
- `training_poll()` returns `TRAINING_EVENT_NONE` in SELECT. `training_add_char()` returns IGNORED,
  `training_undo_char()` returns false and `training_hold_result()` does nothing, as in every phase other than ITEM
  and RESULT.

Rules of D-T53 to D-T55 for unlimited attempts and the skip:

- `training_prepare()` stores `has_unlimited_attempts`. Only the next `training_prepare()` changes it.
- `training_skip()` acts in phase ITEM, and in phase RESULT with `training_last_check()` equal to WRONG. In all other
  cases it returns IGNORED and changes no state.
- The skip flag is cleared by `training_start()` and by the GAP to ITEM step. Only `training_skip()` sets it. A
  RETRY never follows a skip, so the RETRY step does not touch the flag.
- After a skip: `training_last_check()` is FAILED, `training_is_skipped()` is true, and `training_answer_length()` is
  less than `training_item_length()`. `training_score()` and `training_wrong_attempts()` keep their values.
- The flag and the unlimited value are `static MEM_XDATA bool` in `training.c` (2 B xdata). No new internal RAM.

### 5.11 `modes/training_screen.h`, `modes/receiving.h`, `modes/sending.h` (new)

```c
/* training_screen.h: drawing shared by Receiving and Sending. Layouts: ui-ux.md (U-7, U-10). */
/** Draws row 0 (ui-ux.md 5.11.1): mode tag, speeds, shown level, training_shown_item_number() and the count. */
void training_screen_draw_header(void);
/** Draws the session end screen in rows 1-7 from the engine state, with the level selector (D-T38). */
void training_screen_draw_end(void);
```

Additions of D-T38 to `training_screen.h` (it includes `buttons/buttons.h` for `button_event_t`):

```c
typedef uint8_t training_select_action_t;
#define TRAINING_SELECT_NONE 0U   /* the event did nothing, or it only changed the selection */
#define TRAINING_SELECT_START 1U  /* the user starts a session at the selected level */
#define TRAINING_SELECT_LEAVE 2U  /* the user leaves the mode */

/** Draws the start screen in rows 1-7 (ui-ux.md, task D4): the selector, the description and the Start band. */
void training_screen_draw_start(void);
/**
 * Redraws the rows that show the selection: the selector line and the description line of the start screen (SELECT)
 * or of the end screen (END), and row 0 when ui-ux.md shows the selected level in the header of that screen.
 */
void training_screen_draw_select(void);
/**
 * Applies @p event in phase SELECT or END. prev or next, press or repeat: training_select_step() (next is up), then
 * training_screen_draw_select() when the level changed. enter press: START. menu/back press: LEAVE. A long event
 * and every other event: NONE, no redraw.
 */
training_select_action_t training_screen_select_input(button_event_t event);
```

Revision of D-T47 (task T16). The signatures above do not change. The doc comments and the behavior change to:

```c
/** Draws rows 1-7 of the session end screen from the engine state (SL-7). Does not draw the start screen (D-T47). */
void training_screen_draw_end(void);
/**
 * Draws rows 1-7 of the start screen (ui-ux.md 5.16.1, task D6): the selector, the label, the big line, the code
 * group in Sending, and the Start band. Does not draw row 0.
 */
void training_screen_draw_start(void);
/** In phase SELECT: redraws rows 0-5 for the selected level: the header and the start screen above the band (SL-4). */
void training_screen_draw_select(void);
/**
 * Applies @p event in phase SELECT or END (D-T38, D-T47). A long event: NONE, no redraw.
 * SELECT: prev or next, press or repeat: training_select_step() (next is up), then training_screen_draw_select()
 * when the level changed. enter press: START. menu/back press: LEAVE. Every other event: NONE, no redraw.
 * END: enter press: training_reopen_select(), training_screen_draw_header() and training_screen_draw_start(), then
 * NONE. menu/back press: LEAVE. Every other event, prev and next included: NONE, no redraw.
 */
training_select_action_t training_screen_select_input(button_event_t event);
```

The END branch needs no phase read: `training_reopen_select()` returns false in SELECT, and the `enter` press then
gives START. In END, `training_select_step()` returns false, so the existing `prev` and `next` path draws nothing.

Additions of D-T47 to `src/modes/training_screen_internal.h` (names and signatures binding):

```c
/* The centered code group: the Sending answer code and the start screen code, marks on y 43 and 44. */
#define TRAINING_SCREEN_CODE_GROUP_ROW 5U

/**
 * Draws one code mark in row @p row from pixel x @p x: a dah when @p is_dah, else a dit, on y = 8 row + 3 and
 * 8 row + 4 (ui-ux.md 5.13.3). Returns the x of the next mark: x + mark width + mark gap.
 */
uint8_t training_screen_draw_code_mark(uint8_t x, MEM_XDATA uint8_t row, MEM_XDATA bool is_dah);
/**
 * Draws the marks of @p first and, when @p second is above MORSE_PATTERN_EMPTY, the character gap and the marks of
 * @p second, as one group centered in row TRAINING_SCREEN_CODE_GROUP_ROW: x = (128 - w) / 2, w = the pixel width
 * from the first mark to the end of the last mark. Does not clear the row.
 */
void training_screen_draw_code_group(uint8_t first, MEM_XDATA uint8_t second);
```

Static helper of D-T47 in `src/modes/training_screen.c` (name and signature binding):

```c
/* Selects FONTS_ID_8X16, draws @p text in normal video from pixel (@p x, 24), then selects FONTS_ID_5X8 again. */
static void screen_draw_big_text(const char MEM_XDATA* text, MEM_XDATA int16_t x);
```

Rules of D-T47 for the drawing code:

- The mark geometry constants are private to `training_screen.c`: dit 2 px, dah 6 px, mark gap 3 px, mark height
  2 px, y offset 3 px (`ui-ux.md` 5.13.3, the values of the moved `TX_*` constants). The character gap of the L1 group
  is a private constant with the value of `ui-ux.md` (task D6). Use the prefix `SCREEN_CODE_`, because
  `SCREEN_MARK_WIDTH` already names the block and bar width.
- `sending.c` keeps `TX_CODE_MAX_MARKS`, `TX_CODE_ROW` (7) and `TX_CODE_X` (2). Its live mark becomes
  `tx_code_x = training_screen_draw_code_mark(tx_code_x, TX_CODE_ROW, tx_is_dah);`. Its FAILED row 5 becomes
  `training_screen_draw_code_group(morse_encode(...), MORSE_PATTERN_EMPTY)`. `tx_draw_mark()`,
  `tx_draw_answer_code()`, `tx_mark_x` and `tx_shift` go away. `sending.c` still clears row 5 before it draws.
- `training_screen_draw_item_text()` keeps its signature and its pixels. It clears the item line, then calls
  `screen_draw_big_text()` once for each slot. A font switch for each character is accepted.
- The start screen draws the big line with one `screen_draw_big_text()` call at `x = 64 - 4 m`, `m` = the cells of
  the text. It reads no session accessor.
- One static function draws rows 1-5 of the start screen. `training_screen_draw_start()` and
  `training_screen_draw_select()` both call it, so a step and a full render give the same pixels.
- One band helper draws row 7 of both screens. Its label text is a parameter: `Start`, or the end screen label of
  task D6 (SL-5).
- New work variables are `static MEM_XDATA`. If no call nests inside its use, an existing xdata work value can serve
  again (for example `screen_x`). No new `MEM_DATA`, no new `bool` outside xdata.

Contract of the selector screens. `ui-ux.md` (task D4) owns the rows, columns, texts and markers. This document owns
the data and the limits:

| ID | Rule |
| --- | --- |
| SL-1 | Selector line data: the shown selected level `training_new_shown_level()` and the shown earned level `koch_shown_level(training_earned_level())`. With `training_selected_level() > 0`, the `<` marker shows. Else it does not. With `training_selected_level() < training_earned_level()`, the `>` marker shows. Else it does not. Example of the plan: `<  L5 of 20  >`. |
| SL-2 | Revised by D-T45 and D-T47: SL-2a to SL-2c replace the description line. Old rule, kept for the data: description line data, from `L = training_selected_level()`. Level 0: the text for K and M (plan: `K and M`). Other character level (`koch_kind(L) == KOCH_KIND_CHAR`): the new character `koch_char(koch_learned_count(L) - 1)` through `morse_format()` in the `Prosigns` style (plan: `New char F`). Word level: `koch_word_length(L, max)` with `max` = `settings_get(SETTINGS_ID_MAX_WORD_LEN)` (plan: `Words of 4`). The final word levels use the word rule. Any extra value (for example the item count `koch_item_count(L)`) comes from the `koch` level model. |
| SL-2a | Start screen, row 1: the selector line of SL-1 (`ui-ux.md` 5.16.2 rules, row 1 in place of row 4). Row 2: the label of the level kind, a `MEM_CODE` constant for each of level 0, another character level, and a word level. A blank label is allowed. Texts: task D6. |
| SL-2b | Start screen, big line. It uses the 8 x 16 font with the cell top at y 24 (rows 3 and 4). One `screen_draw_big_text()` call draws it at `x = 64 - 4 m`, `m` = the cells of the text. The text has at most 15 cells. Level 0: K and M (task D6 text, for example `K M`: then K is at x 52 and M at x 68, the slots of a 2-character item). A `MEM_CODE` constant or a text built from `koch_char(0)` and `koch_char(1)` is allowed. Character level: the new character `koch_char(koch_learned_count(L) - 1)` through `morse_format()` in the `Prosigns` style, 1 to 6 cells. Word level and final word phase: `Words of <len>`, `len` = `koch_word_length(L, settings_get(SETTINGS_ID_MAX_WORD_LEN))`. |
| SL-2c | Start screen, row 5. Sending (`training_mode() == TRAINING_MODE_SENDING`): `training_screen_draw_code_group()` with `morse_encode()` of the new character and `MORSE_PATTERN_EMPTY`. Level 0: the codes of `koch_char(0)` and `koch_char(1)` as one group. Word level and final word phase: blank. `Show CW Code` has no effect. Receiving: blank at every level. |
| SL-3 | Each text is at most `TRAINING_SCREEN_COLUMNS` (25) cells, ASCII 0x20-0x7E, built in `training_screen_text`. No new `morse_format()` style, no text table per level. Fixed words are `MEM_CODE` constants. |
| SL-4 | Revised by D-T47 and D-T49. A step redraws only rows 0-5 (`training_screen_draw_select()`). Only the pages whose bytes change get dirty, inside pages 0-5. No code marks a page dirty by hand. Exception (D-T50 (1)): page 0 is dirty at every step, also at the step between indexes 65534 and 65535. Pages 6 and 7 stay. A press or a repeat at a limit changes nothing and redraws nothing. In END no step acts. |
| SL-5 | Revised by D-T47. One helper draws the band of the start screen and of the end screen. The label is its only parameter: `Start` on the start screen, the end screen label `OK` of task D6 on the end screen. The helper derives the band from the label length `n`. The text starts in column `c = floor((25 - n) / 2)`. The band covers cells `c - 1` to `c + n`, y 57-63, and the gap line y 56 stays off across it. `Start`: band x 47-81 (as before). `OK`: band x 52-71. If D6 gives another geometry, `architector` decides first. |
| SL-6 | Header in SELECT: the level field shows `training_new_shown_level()`. The item field shows `1/<n>` with `n` = `koch_item_count(training_selected_level())` (`ui-ux.md` 5.16.1). It reads no session accessor. Header in END: the header of the session that ended (`ui-ux.md` 5.11.1). No step acts in END (D-T46). |
| SL-7 | Revised by D-T45. End screen (`ui-ux.md` 5.15, task D6). Row 1: `Not saved` (PASS_NOT_SAVED only). Row 2: the score. Row 3: the result text of D-T42 (3). Rows 4-6: blank. Row 7: the band with the end screen label. No selector, no description. |
| SL-8 | The start screen reads only the six SELECT accessors of D-T36 (9), the `koch` level model, `morse_format()`, `morse_encode()` and `settings_get()`. It never reads `training_item_length()` or another session accessor. |
| SL-9 | Pixel limits. Big line pixels inside x 4-123. Code marks inside x 2-126. Pixels with x = 0, 1 and 127 off in rows 1-7. Widest texts: `<AR/+>` and `<BT/=>` (6 cells, 48 px, x 40), and `Words of 8` (10 cells, x 24). Widest codes: `,` (43 px) and the L1 group (K 20 px, the D6 gap, M 15 px). |
| SL-10 | Page budget, revised by D-T49: only the pages whose bytes change get dirty. END to SELECT (`enter` on the end screen): rows 0-7 redrawn, row 0 with the SELECT header of SL-6. START from SELECT: pages 1-7, row 0 stays (section 12.2). END event: all pages, as before. |

```c
/* receiving.h. Main loop only; only menu.c calls these functions. */
/** Seeds the RNG, reads the settings, sets the tone and prepares the engine (phase SELECT). Tap mode stays off. Draws nothing. */
void receiving_enter(void);
/** Draws the whole Receiving screen for the current state. menu_render() calls it after the clear. */
void receiving_render(void);
/** Runs the engine and the playback, and redraws the rows that change. */
void receiving_poll(void);
/** Applies a button event (section 12). Returns true when the user asks to leave. */
bool receiving_handle(button_event_t event);
/** Stops the playback and the session and turns tap mode off. Draws nothing. */
void receiving_leave(void);
```

```c
/* sending.h. Main loop only; only menu.c calls these functions. */
/** Seeds the RNG, reads the settings, sets the tone and prepares the engine (phase SELECT). No keyer. P3.2 stays with the menu. */
void sending_enter(void);
void sending_render(void);
/** Reads at most KEYER_QUEUE_SIZE + 1 keyer events, runs the engine and redraws the rows that change. */
void sending_poll(void);
bool sending_handle(button_event_t event);
/** In GAP, ITEM and RESULT: stops the keyer and gives P3.2 back. In SELECT and END no keyer runs (D-T40). Then stops the session. Draws nothing. */
void sending_leave(void);
```

### 5.12 `menu/menu.h` changes

```c
#define MENU_SCREEN_LIST 0U
#define MENU_SCREEN_EDIT 1U
/* 2 is unused (D-T8). */
#define MENU_SCREEN_DIALOG 3U
#define MENU_SCREEN_MESSAGE 4U
#define MENU_SCREEN_FREE_INPUT 5U
#define MENU_SCREEN_RECEIVING 6U
#define MENU_SCREEN_SENDING 7U
```

The header comment of `menu_handle()` changes: Free Input acts only on long events. Receiving and Sending get every
event except a long `menu/back` (section 12).

## 6. Level model

Level index `L` is `uint16_t`, 0..65535. Every function takes any `L`.

| Range of `L` | Kind | Learned count `m` | Items | Word length |
| --- | --- | --- | --- | --- |
| `L < KOCH_FINAL_LEVEL`, `L % 3 == 0` | CHAR | `2 + 2 * (L / 3)` | 50 | 0 |
| `L < KOCH_FINAL_LEVEL`, `L % 3 == 1` | CHAR | `3 + 2 * (L / 3)` | 50 | 0 |
| `L < KOCH_FINAL_LEVEL`, `L % 3 == 2` | WORD, word number `L / 3 + 1` | `3 + 2 * (L / 3)` | 10 | `min(2 + (L / 3) / 2, max)` |
| `L >= KOCH_FINAL_LEVEL` | WORD | `KOCH_CHAR_COUNT` | `L - F >= 90 ? 100 : 10 + (L - F)`, `F = KOCH_FINAL_LEVEL` | `max` |

- `max` = `Max Word Length`, clamped to `KOCH_WORD_LEN_MIN..KOCH_WORD_LEN_MAX`.
- The new character of a character level is `koch_char(m - 1)`. At `L = 0` it is M, and the item rule of section 7
  mixes K and M evenly.
- The word length `2 + (L / 3) / 2` equals `2 + (wordNo - 1) / 2` of the plan.
- For `L < KOCH_FINAL_LEVEL` the value fits `uint8_t`, and the code divides in 8 bits (`DIV AB`). From
  `KOCH_FINAL_LEVEL` on, the code compares first, so `L - F` never overflows and no 16-bit division runs.
- `KOCH_FINAL_LEVEL` = 63 for the 43 characters.
- Pass threshold (D-T33), in `uint16_t`. Character kind: `(9 * count + 9) / 10`, values 50 gives 45 (and 10 gives 9,
  100 gives 90 for the arithmetic). Word kind: `(4 * count + 4) / 5`, values 10 gives 8, 11 gives 9, 15 gives 12,
  50 gives 40, 100 gives 80. For any count 0..255 the products are at most 2304 and 1024, so 16 bits never overflow.
  Count 0 gives 0 in both rules.
- Advance: `if (L != 65535) { L = L + 1; }`. No wrap.

Reference values for `KOCH_CHAR_COUNT` = 43:

| `L` | Kind | `m` | New char / word number | Items | Length (max 8) |
| ---: | --- | ---: | --- | ---: | ---: |
| 0 | CHAR | 2 | M (with K) | 50 | - |
| 1 | CHAR | 3 | R | 50 | - |
| 2 | WORD | 3 | word 1 | 10 | 2 |
| 3 | CHAR | 4 | S | 50 | - |
| 5 | WORD | 5 | word 2 | 10 | 2 |
| 8 | WORD | 7 | word 3 | 10 | 3 |
| 59 | WORD | 41 | word 20 | 10 | 8 |
| 60 | CHAR | 42 | SK | 50 | - |
| 61 | CHAR | 43 | AR | 50 | - |
| 62 | WORD | 43 | word 21 | 10 | 8 |
| 63 | WORD (final) | 43 | - | 10 | 8 |
| 64 | WORD (final) | 43 | - | 11 | 8 |
| 152 | WORD (final) | 43 | - | 99 | 8 |
| 153 | WORD (final) | 43 | - | 100 | 8 |
| 65535 | WORD (final) | 43 | - | 100 | 8 |

## 7. Item generation

`koch_make_item(level, max_word_len, text)`, with `m = koch_learned_count(level)`:

Section 25 (D-T131) changes this section: every pick uses `rng_fair_below()`, and the word level uses the shared
word builder `koch_make_word()` (D-T130).

- CHAR level: `r = rng_fair_below(2)`. For `r == 0` the item is `koch_char(m - 1)`. Else the item is
  `koch_char(rng_fair_below(m - 1))`. Length 1. So the new character has a share of exactly 1/2, and the older
  characters share the other half with exactly equal chance. At `L = 0` this gives K and M with 1/2 each.
- WORD level: `n = koch_alphabet_count(level)` = `min(m, KOCH_WORD_ALPHABET_MAX)`,
  `len = koch_word_length(level, max_word_len)`. `koch_make_word(n, len, text)`: for each position in order, the
  character is `koch_char(rng_fair_below(n))`.
- Then `text[len] = '\0'`. The return value is `len`.

The call order of `rng_fair_below()` is part of the contract, so tests can predict items from a seed.

Seeding: `receiving_enter()` and `sending_enter()` call `rng_seed(tick_now())`. Each accepted button event in the
modes and each keyer DIT or DAH event in Sending calls `rng_mix(tick_now())`. On the selector screens (D-T38), only
the session start (`TRAINING_SELECT_START`) mixes. A level step does not mix.

## 8. Group keyboard

List: `keyboard_reset(a)` copies each `koch_keyboard_char(k)`, `k` = 0..`KOCH_CHAR_COUNT - 1`, whose Koch index
(`koch_index_of()`) is below `a`, into `keyboard_list[KOCH_CHAR_COUNT]`. The list is in keyboard order. `a` is
`training_alphabet_count()`: all learned characters in a character session, at most the first 40 Koch characters in
a word session (D-T4). Example: a word session with all 43 characters learned has 40 characters.

Range: `range_first` and `range_count`. After a reset or a pick: `0` and `keyboard_count()`.

Group sizes of a range of `c` characters (four runs, D-T27):

- Run `k` = 0..3 (`KEYBOARD_GROUP_MENU`, `_PREV`, `_NEXT`, `_ENTER`) has `s_k = (c + 3 - k) / 4` characters. The
  runs are contiguous from `range_first` in this order. `s0 >= s1 >= s2 >= s3 >= s0 - 1`, and the sum is `c`.
- Results: 2 gives 1/1/0/0, 3 gives 1/1/1/0, 4 gives 1/1/1/1, 5 gives 2/1/1/1, 9 gives 3/2/2/2, 13 gives 4/3/3/3,
  17 gives 5/4/4/4, 40 gives 10/10/10/10, 43 gives 11/11/11/10.
- Selects per pick: 1 for 2..4 characters, at most 2 for 5..16, at most 3 for 17..64.
- Example, character session with all 43 characters: A to K, L to V, W to 6, then `7 8 9 . , ? /` BT SK AR. The
  right run of 10 gives 3/3/2/2: `789`, `.,?`, `/` BT, SK AR. Word session with 40 characters: A to J, K to T,
  U to 3, 4 to `/`.
- Empty runs are on the right. With 2 or 3 characters, `enter` (and `next` for 2) selects nothing.
- `keyboard_group_first(g)` for `g >= KEYBOARD_GROUP_COUNT` returns `range_first + range_count` (D-T21 unchanged).

`keyboard_select(g)`:

1. Size 0 or `g >= KEYBOARD_GROUP_COUNT`: no change, return `KEYBOARD_NO_PICK`.
2. Size 1: return that character, then `keyboard_top()`.
3. Else push `(range_first, range_count)` on the history (depth + 1), set the range to the group, return
   `KEYBOARD_NO_PICK`.

`keyboard_back()`: with depth > 0, pop the range and return true. Else return false.

History: `keyboard_history_first[KEYBOARD_DEPTH_MAX]` and `keyboard_history_count[KEYBOARD_DEPTH_MAX]`. A
`_Static_assert` proves that `KEYBOARD_DEPTH_MAX` covers `KOCH_CHAR_COUNT` (four runs: 4^3 = 64 >= 43). The last
select picks, so at most `KEYBOARD_DEPTH_MAX - 1` = 2 narrowings go on the history. The arrays can have
`KEYBOARD_DEPTH_MAX - 1` entries. `keyboard_sizes[KEYBOARD_GROUP_COUNT]` grows to 4 entries.

## 9. CW player ISR design

### 9.1 `player_start()` (main loop)

1. `player_stop()`. From here the ISR returns at once for the player, so the shared values can change.
2. Reject `length == 0` or `length > PLAYER_TEXT_MAX`: return false.
3. For each character: `pattern = morse_encode(text[i])`. `MORSE_PATTERN_INVALID`: return false (the player stays
   stopped). Else write the play form (section 5.4) to `player_codes[i]`.
4. `cw_timing_compute(wpm, eff_wpm)`. Write `player_dit_ticks = dit`, `player_dah_ticks = 3 * dit`,
   `player_char_gap_ticks = 3 * unit`. Write `player_code_count = length`.
5. Set `player_is_start_requested` (one `SETB`), then `player_is_enabled` (one `SETB`). All shared values are
   `volatile`, so C keeps the stores of steps 3 and 4 before step 5.
6. Return true.

`player_stop()`: clear `player_is_enabled`, clear `player_is_start_requested`, then `sidetone_set_on(false)`.

`player_is_busy()`: return `player_is_enabled`.

### 9.2 `player_service()` (ISR, one call)

```
if player_is_enabled == 0: return                       (menu path: one bit test)
if player_is_start_requested:
    clear player_is_start_requested
    player_index = 0; player_code = player_codes[0]
    start mark; return
player_ticks = player_ticks - 1
if player_is_mark:
    if player_ticks == 0:                               (mark end)
        player_code = player_code >> 1
        if player_code != 1:  player_is_mark = 0; player_ticks = player_dit_ticks          (element gap)
        else:
            player_index = player_index + 1
            if player_index == player_code_count:  clear player_is_enabled; return        (done)
            player_code = player_codes[player_index]
            player_is_mark = 0; player_ticks = player_char_gap_ticks                       (character gap)
    else if player_ticks <= PLAYER_EARLY_RELEASE_TICKS:  PLAYER_SIDETONE_OFF()
else if player_ticks == 0:  start mark                   (gap end)

start mark: player_is_mark = 1; player_ticks = (player_code & 1) ? player_dah_ticks : player_dit_ticks;
            PLAYER_SIDETONE_ON()
```

Countdown rule (the same as section 6.4 of `keyer_spec.md`): the call that starts a mark or a gap loads N. The phase
lasts exactly N calls, the start call included. A mark that starts on call `s` covers calls `s`..`s + N - 1`. The
gap after it covers calls `s + N`..`s + N + G - 1`, and the next mark starts on call `s + N + G`.

Exact lengths, in calls:

| Part | Length |
| --- | --- |
| Dit mark | `dit` |
| Dah mark | `3 * dit` |
| Gap between elements of one character | `dit` |
| Gap between characters | `3 * unit`. Without Farnsworth, `unit` equals `dit`. |
| After the last mark | none: `player_is_enabled` clears on the call after the last mark call |

Early release (D-T51): the request goes off on the call where `player_ticks` becomes R = `sidetone_ramp_calls`
(4 x `Ramp` ms, 16 to 48). The sidetone runs after the player in the same ISR call, so the R-call fall enters
ZERO_WAIT (compare 0) on the last mark call. The mark keeps its full N calls. The shortest mark is 96 calls (dit at
50 WPM), at least two of the longest ramps (static check in `timing.h`). At 50 WPM with `Ramp` 12 ms the rise ends
at index 31 and the fall ends one call earlier (`keyer_spec.md` section 18.2, `sidetone_spec.md` D-RM5).

Reference values:

| WPM / eff | dit | dah | element gap | character gap |
| --- | ---: | ---: | ---: | ---: |
| 5 / 5 | 960 | 2880 | 960 | 2880 |
| 20 / 20 | 240 | 720 | 240 | 720 |
| 20 / 10 | 240 | 720 | 240 | 2616 |
| 20 / 5 | 240 | 720 | 240 | 6405 |
| 25 / 15 | 192 | 576 | 192 | 1587 |
| 50 / 50 | 96 | 288 | 96 | 288 |
| 50 / 5 | 96 | 288 | 96 | 7110 |

All values fit `uint16_t`. The ISR only compares, counts, shifts and copies. It never multiplies or divides.

### 9.3 Sharing the sidetone

- The keyer and the player write the same request bit through their macros. D-T12 keeps only one of them enabled.
- The Tone preview runs only in the Tone edit. No mode screen runs at that time.
- The tone: `receiving_enter()` and `sending_enter()` call `sidetone_set_tone_hz(settings_get(SETTINGS_ID_TONE_HZ))`.
- A stop during a mark gives the normal fall at the set `Ramp` (4 to 12 ms), so no click.
- The modes do not call `sidetone_set_ramp_ms()`. The sidetone already has the `Ramp` value (`sidetone_spec.md`
  D-RM6).

## 10. EEPROM progress record (page 1)

### 10.1 Layout

| Bytes | Content |
| --- | --- |
| 0 | `PROGRESS_MAGIC_0` (0x4B, 'K') |
| 1 | `PROGRESS_MAGIC_1` (0x50, 'P') |
| 2 | `PROGRESS_LAYOUT_VERSION` (1) |
| 3..94 | Receiving levels, WPM 5..50: level of `wpm` at `3 + 2 * (wpm - 5)`, low byte first |
| 95..186 | Sending levels, WPM 5..50: level of `wpm` at `95 + 2 * (wpm - 5)`, low byte first |
| 187 | CRC-8 (`crc8_compute`) of bytes 0..186 |

Total 188 bytes at IAP address 0x0200. Bytes 188..511 of page 1 stay erased. The code reads and writes the levels
byte by byte. It never reads a `uint16_t` through a cast pointer (alignment on the host).

### 10.2 Load (`progress_load`)

Read the 188 bytes into `progress_record` (xdata). Check in this order: read status, magic, version, CRC. The first
failure gives its status: `PROGRESS_READ_FAILED`, `PROGRESS_NO_RECORD`, `PROGRESS_BAD_VERSION` or
`PROGRESS_BAD_CRC`. On any failure every level byte becomes 0. Then, in all cases, bytes 0..2 get the magic and the
version. Load never writes the EEPROM.

### 10.3 Save (`progress_save`)

1. `eeprom_clear_low_supply()`.
2. Byte 187 = CRC of bytes 0..186.
3. `eeprom_erase_page(EEPROM_MAP_PROGRESS_PAGE)`.
4. `eeprom_write(0x0202, &progress_record[2], 186)`.
5. `eeprom_write(0x0200, progress_record, 2)`. The magic goes last, so an interrupted save never leaves a valid
   record.
6. Any status other than `EEPROM_OK` stops the sequence and returns `PROGRESS_SAVE_FAILED`. The levels in RAM stay.

### 10.4 Rules

- The engine saves only after a passed session that changed a level (section 11.4). Only a pass at the earned level
  changes a level (D-T36). A pass at another level calls neither `progress_advance()` nor `progress_save()`.
- `progress_reset()` sets every level byte to 0, then saves. Also with all levels already at 0, it saves.
- A failed save loses the stored record, because the erase came first. The next start then loads level 0 everywhere.
  Risk R-T1.
- An unknown mode returns level 0 and never advances. A WPM outside 5..50 is clamped.

## 11. Session engine

### 11.1 State (all `static MEM_XDATA` in `training.c`)

- Session: phase, mode, wpm, kind, level, learned count, max word length, the unlimited attempts value (`bool`,
  D-T53).
- Selection: the selected level (`uint16_t`, D-T36). The earned level has no copy.
- Counters: item number, item count, score, pass threshold, wrong attempts, last check, outcome, the skip flag
  (`bool`, D-T55).
- Time: phase start tick (`uint16_t`), phase duration (`uint16_t`), result hold flag (`bool`, D-T14, D-T44).
- Texts: item text and answer text (`TRAINING_TEXT_SIZE` each), item length, answer length.

### 11.2 Transitions

| From | Trigger | Actions | To | Event |
| --- | --- | --- | --- | --- |
| any | `training_prepare(mode, wpm, max, unlimited)` | Store the mode (unknown gives RECEIVING), wpm, max and the unlimited value (D-T53). Selected level = `progress_level(mode, wpm)` (D-T36). | SELECT | - |
| SELECT | `training_select_step(is_up)` | Up with selected < earned: selected + 1. Down with selected > 0: selected - 1. Else no change. A change returns true, no change returns false. END no longer steps (D-T46). | same | - |
| END | `training_reopen_select()` | Selected level unchanged (the preselection of 11.4). No tick read, no progress access. Returns true (D-T46). | SELECT | - |
| any | `training_start()` | Level = selected level. Set kind, learned count, item count, threshold (`koch_pass_threshold(koch_kind(level), item count)`, D-T33). Item number 0, score 0. Empty answer. Skip flag off (D-T55). Duration `TRAINING_START_MS`. | GAP | - |
| any | `training_stop()` | - | IDLE | - |
| GAP | duration passed (poll) | Item number + 1. Wrong attempts 0. Skip flag off (D-T55). `koch_make_item()`. Empty answer. | ITEM | ITEM |
| ITEM | `training_add_char()` gives CORRECT | First attempt (wrong attempts 0): score + 1. Duration `TRAINING_CORRECT_MS`. | RESULT | - |
| ITEM | gives WRONG | Wrong attempts + 1, stopped at `TRAINING_WRONG_MAX` (D-T53). Now 1 or 2 with 3 attempts, 1 to 255 with unlimited attempts. Duration `TRAINING_WRONG_MS`. | RESULT | - |
| ITEM | gives FAILED (3 attempts only) | Wrong attempts = 3. Duration `TRAINING_FAILED_MS`. Receiving sets the hold at once (12.2), so only Sending uses this delay. | RESULT | - |
| ITEM | `training_skip()` (D-T54) | Answer unchanged. Last check FAILED, skip flag on. Score and wrong attempts unchanged. Duration `TRAINING_FAILED_MS`. Returns FAILED. | RESULT | - |
| RESULT, last check WRONG | `training_skip()` (D-T54) | Remove the last answer character. Last check FAILED, skip flag on. Score and wrong attempts unchanged. Duration `TRAINING_FAILED_MS`, new phase start, hold off. Returns FAILED. | RESULT | - |
| IDLE, SELECT, GAP, END, RESULT after CORRECT or FAILED | `training_skip()` | No change, no tick read. Returns IGNORED. | same | - |
| RESULT | `training_hold_result(true)` | Hold on. The delay does not run. | RESULT | - |
| RESULT | `training_hold_result(false)` | Hold off. Duration 0. The phase start does not change. So the next poll ends the RESULT by the three rows below (D-T44). | RESULT | - |
| RESULT | duration passed with the hold off, last check WRONG | Empty answer. | ITEM | RETRY |
| RESULT | duration passed with the hold off, CORRECT or FAILED, item number < item count | Duration `TRAINING_RECEIVING_GAP_MS` or `TRAINING_SENDING_GAP_MS` by mode. | GAP | GAP |
| RESULT | duration passed with the hold off, CORRECT or FAILED, last item | Finish (11.4). No GAP after the last item. | END | END |
| SELECT, END, IDLE | poll | - | - | NONE |
| END, GAP, ITEM, RESULT, IDLE | `training_select_step()` | No change. Returns false. | same | - |
| IDLE, SELECT, GAP, ITEM, RESULT | `training_reopen_select()` | No change of phase, timing, hold or selection. Returns false. | same | - |

Time: `training_poll()` reads `tick_now()` once and compares `(uint16_t)(now - phase start) >= duration`. Each
phase change sets the phase start to the tick of the call that makes the change. So `training_start()` and a
`training_add_char()` that gives CORRECT, WRONG or FAILED also read the tick. A `training_skip()` that gives FAILED
also reads the tick. Each phase change clears the hold.

### 11.3 `training_add_char(c)`

1. Phase not ITEM: return IGNORED. Nothing changes.
2. Append `c` to the answer (the answer is shorter than the item in phase ITEM).
3. Sending: compare `c` with the item character at the same position. A mismatch is a wrong attempt. A match with the
   answer still shorter than the item gives PARTIAL. A match that completes the item gives CORRECT.
   `TRAINING_CHAR_WORD_SPACE` never matches, so it always gives a wrong attempt (D-T31). The answer then ends with it.
4. Receiving: with the answer shorter than the item, return PARTIAL. At full length, compare the whole answer. Equal
   gives CORRECT, else a wrong attempt.
5. A wrong attempt adds 1 to the wrong attempts, stopped at `TRAINING_WRONG_MAX` (D-T53). With 3 attempts, it
   gives WRONG for wrong attempts 1 and 2, and FAILED for the third. With unlimited attempts, it always gives WRONG.
6. CORRECT, WRONG and FAILED change the phase as in 11.2 and set the last check.

`training_undo_char()`: in phase ITEM with a non-empty answer, remove the last character and return true. Else false.

### 11.4 Finish

Revised by D-T36:

1. `passed = score >= pass threshold`.
2. Not passed: outcome FAIL. The stored level stays. Selected level = session level.
3. Passed, and the session level is not equal to `progress_level(mode, wpm)`: outcome PASS_REPLAY. No
   `progress_advance()`, no `progress_save()`. Selected level = `koch_shown_level(session level)` (level + 1,
   saturated).
4. Passed and `progress_advance(mode, wpm)` returns false (level 65535): outcome PASS_TOP. No save. Selected level =
   65535.
5. Passed and changed: `progress_save()`. OK gives PASS. SAVE_FAILED gives PASS_NOT_SAVED. The new level stays in
   RAM in both cases. Selected level = session level + 1, which equals the new earned level.
6. In steps 3 to 5 the selected level is `koch_shown_level(session level)`, so one assignment covers all passes.
   Then `training_new_shown_level()` = `koch_shown_level(selected level)`.

Example (D-T35): earned index 19 (L20), the user selects index 4 (L5) and passes. The outcome is PASS_REPLAY. The
EEPROM gets no erase and no write. The earned level stays 19. The selected level becomes 5 (L6), and
`training_select_step(true)` still reaches 19.

The save stops the CPU for the erase (4-6 ms). The keyer and the player are idle or near their end at that time. The
tick loses at most the stopped time, as with a settings save.

## 12. Modes and menu integration

### 12.1 Menu routing

| Screen | Event | Action |
| --- | --- | --- |
| LIST, EDIT, DIALOG, MESSAGE | as today | As today. DIALOG Yes uses the result of `stats_reset()` (D-T11). |
| FREE_INPUT | as today | as today |
| RECEIVING | long `menu/back` | `receiving_leave()`, then LIST |
| RECEIVING | every other event | `receiving_handle(event)`. A true result gives `receiving_leave()`, then LIST. |
| SENDING | long `menu/back` | `sending_leave()`, then LIST |
| SENDING | every other event | `sending_handle(event)`. A true result gives `sending_leave()`, then LIST. |

- `menu_enter_item()`: mode Receiving shows MENU_SCREEN_RECEIVING and calls `receiving_enter()`. Sending likewise.
- `menu_render()`: after the full clear, RECEIVING calls `receiving_render()` and SENDING calls `sending_render()`.
- `menu_poll()`: with no redraw pending, RECEIVING calls `receiving_poll()` and SENDING calls `sending_poll()`.
- `menu_show_message()`: on a mode screen it calls the leave function of that mode first. It keeps the menu stack
  (D-T19).
- A short or long `menu/back` that leaves a training screen shows the main menu with the cursor on the mode item. The
  stack did not change on entry, so LIST shows it.
- After the first `menu_render()`, the modes draw directly into `lcd_fb`. They redraw only the rows that change.

### 12.2 Receiving (`ui-ux.md` sections 5.12, 5.14, 6.8)

Entry (`receiving_enter()`), in this order (revised by D-T39): `rng_seed(tick_now())`. Read `RX Speed`,
`RX Eff. Speed`, `Tone`, `Max Word Length`, `Prosigns` and `RX Attempts` (`SETTINGS_ID_RX_UNLIMITED`, D-T60) once
into xdata (UX-49). `sidetone_set_tone_hz()`.
`training_prepare(TRAINING_MODE_RECEIVING, rx_wpm, max_word_len, rx_has_unlimited_attempts)`. No tap mode call, no session, no player, no
keyboard reset. `menu_render()` then calls `receiving_render()`, which draws the start screen.

Session start (`rx_start_session()`, from SELECT or END), in this order: `buttons_set_tap_mode(true)`,
`training_start()`, `keyboard_reset(training_alphabet_count())`. The caller then clears rows 1-7 and draws the
session rows 1-7 (status, item line, labels, key bars). From END it also redraws the header. From SELECT it does not
touch row 0: the start screen header already equals the header of the start pause (`ui-ux.md` 5.11.1 and the page
budget of 5.16.4).

Revised by D-T47: a session starts only from SELECT. So the caller never redraws row 0 at the start, and
`receiving_handle()` loses its `if (phase == TRAINING_PHASE_END)` header branch. On the end screen, an `enter` press
opens the start screen inside `training_screen_select_input()`, which returns NONE.

Tap mode (D-T39) is on in GAP, ITEM and RESULT only. In these phases `menu/back`, `prev`, `next` and `enter`
(button or tip) arrive at the release (D-T7, D-T28). On the start screen and on the end screen tap mode is off.
There `menu/back` and `enter` act at the press, and `prev` and `next` give press and repeat events. The `enter`
press that opens the mode gives no event at its release, because tap mode is off. The `enter` press that starts a
session gives no event at its release, because `buttons_set_tap_mode(true)` drops its long-pending state.

`receiving_render()`: SELECT draws the header and `training_screen_draw_start()`. END draws the header and
`training_screen_draw_end()`. Other phases as before.

| Phase | Event | Action |
| --- | --- | --- |
| SELECT, END | any event | `training_screen_select_input(event)`. START: `rng_mix(tick_now())`, `rx_start_session()`, then the redraw of the session start above. LEAVE: return true. NONE: return false. The repeat filter of the other phases does not apply here. START comes only in SELECT (D-T47). |
| ITEM | `menu/back`, `prev`, `next`, `enter` (button or tip) | `keyboard_select()` of `KEYBOARD_GROUP_MENU`, `_PREV`, `_NEXT`, `_ENTER`. A pick goes to `training_add_char()`. Redraw the labels and the item line. An empty run: ignored, no redraw. |
| ITEM | long `enter` (button or tip) | Replay: `player_start()` of the item. A running playback starts again. The picks and the current run stay. |
| ITEM | long `prev` | Undo one step: first `keyboard_back()`. If it returns false, `training_undo_char()`. Redraw. |
| RESULT, answer state (D-T44) | `enter` tap (button or short tip closure) | `player_stop()`, then `training_hold_result(false)`. No redraw: the next poll gives GAP or END. Allowed also during the answer playback. |
| RESULT, answer state (D-T44) | long `enter` (button or tip closure of 800 ms) | `player_start()` of the item. A running playback starts again. No redraw. |
| RESULT, answer state (D-T44) | `menu/back`, `prev`, `next` taps, long `prev`, long `next` | Ignored. No redraw. A long `next` calls `training_skip()`, which returns IGNORED here (D-T56 (2)). |
| ITEM, and RESULT with the last check WRONG | long `next` (D-T56) | `training_skip()`. FAILED: `keyboard_top()`, then the shared FAILED helper (`player_stop()`, `player_start()` of the item, `training_hold_result(true)`, `rx_draw_input()`), then `rng_mix(tick_now())`. The answer state of D-T44 follows. |
| GAP, RESULT after CORRECT | long `next` | `training_skip()` returns IGNORED. No redraw, no player call. |
| GAP, RESULT other than the answer state | other events | Ignored. No redraw. |
| GAP, ITEM, RESULT | repeats | Ignored. |

Button to run, left to right: MENU -> 0, PREV -> 1, NEXT -> 2, ENTER -> 3. `BUTTON_EVENT_MENU - code` does not
give the run for ENTER. `receiving.c` maps the code in any small form (a `MEM_CODE` table, a switch, or
`(uint8_t)(BUTTON_EVENT_MENU - code) & 3U`). A compile-time check (`#if` or `_Static_assert`) proves the mapping for
all four codes.

Labels of the four runs (D-T27). `ui-ux-embedded-designer` owns the field positions, the alignment and the label text
rule (task D1). The rule must stay inside these limits:

| ID | Limit |
| --- | --- |
| LC-1 | One label per run, left to right in the button order. An empty run has a blank label. |
| LC-2 | Labels use the 5 x 8 font in normal video, in row 7. If no one-row rule fits, a second label row is allowed in row 6 only. Then the key bar line moves, and rows 0-5 do not change. |
| LC-3 | A field has a fixed position and width per run (compile-time constants). A field can start at any pixel x (`gfx_draw_text()` takes a pixel x). Pixels with x = 0, 1 and 127 stay off (`ui-ux.md` V-121). |
| LC-4 | `receiving.c` builds the label text at run time. The inputs are `keyboard_group_first()`, `keyboard_group_size()` and `keyboard_char()`. The text comes from `morse_format()` in an existing style (`MORSE_STYLE_PUNCTUATION`, `_NAME`, `_BOTH`). It can derive a shorter text from that result (for example, drop `<` and `>`, or keep only the first text). No new `morse_format()` style and no label table in flash. A new style needs an `architector` decision, because `keyer_spec.md` section 17 owns `morse.h`. |
| LC-5 | A label is at most its field width and at most `TRAINING_SCREEN_COLUMNS` cells (it is built in `training_screen_text`). |
| LC-6 | The rule fits every run of every Koch prefix (2..43 characters, character and word sessions), for all three `Prosigns` values. D1 gives the script check result. Known hard cases: `7-<AR>` has 6 cells (whole set). For the run SK AR, the list `<SK><AR>` has 8 cells and the range `<SK>-<AR>` has 9. The full texts `<BT/=>` and `<AR/+>` have 6 cells. |
| LC-7 | A label redraw writes only the label rows (row 7, and row 6 under LC-2). The key bar segments are drawn only in a full render (D-T29). |

Each acted event calls `rng_mix(tick_now())`. Tap mode gives no repeat events.

Check results (the return value of `training_add_char()`):

| Result | Action |
| --- | --- |
| PARTIAL | Redraw the item line: the block moves to the next slot. |
| CORRECT, WRONG | `player_stop()`. Status and item line of `ui-ux.md` 5.14. |
| FAILED | `player_stop()`. Status `Wrong. The answer is:`, the item text on the item line. Row 7 of the answer state (D-T44 (5)). `player_start()` of the item. `training_hold_result(true)`. The hold stays on until an `enter` tap. One static helper holds these steps. `rx_pick()` and the skip call it (D-T56). |
| FAILED after a skip (`training_is_skipped()`) | As FAILED, after `keyboard_top()`. The status text comes from ui-ux.md (new UX decisions for unlimited attempts and skip). |

Answer state (D-T44): phase RESULT with `training_last_check() == TRAINING_CHECK_FAILED`. The helper
`rx_is_answer_shown()` gives it. `rx_draw_item_line()` and `rx_draw_labels()` use the helper. In the answer state,
`rx_draw_labels()` clears row 7 and draws only the `enter` field: `Next`, or `Finish` on the last item.
`receiving_handle()` sends events in the answer state to `rx_handle_answer()`, after the repeat filter. As
`rx_handle_item()`, it returns true for an acted event. For such an event, the caller calls `rng_mix()`.

Poll (`receiving_poll()`): `training_poll()`, then the reaction to its event. `receiving_poll()` does not call
`training_hold_result()`.

| Event | Action |
| --- | --- |
| ITEM | Empty slots, block on the first slot, labels of the whole set, header number. `player_start()` of the item. |
| RETRY | Status `Try 2 of 3` or `Try 3 of 3`. With unlimited attempts, the `Try N` text and its cap of ui-ux.md (D-T59). Empty slots, block on the first slot, labels of the whole set (`keyboard_top()`). `player_start()` of the item. |
| GAP | Blank moment: rows 1-5 off, header shows `training_shown_item_number()`. `rx_draw_labels()` draws the labels of the whole set in row 7, because row 7 can hold `Next` (D-T44 (6)). A pick already put the keyboard at the top. The key bar segments stay. |
| END | `buttons_set_tap_mode(false)` (D-T39), then `training_screen_draw_end()` and the header with `i` = `n`. A button held at this call gives no event until it is released and pressed again. |

### 12.3 Sending (`ui-ux.md` sections 5.13, 5.14, 6.9)

Entry (`sending_enter()`), in this order: `rng_seed(tick_now())`. Read `Key Type`, `Paddle`, `TX Speed`,
`TX Eff. Speed`, `Tone`, `Max Word Length`, `Show CW Code` and `Prosigns` once into xdata (UX-49). Also read
`TX Attempts` (`SETTINGS_ID_TX_UNLIMITED`, D-T60) and `TX Char Marker` (`SETTINGS_ID_TX_MARKER_HIDDEN`, D-T64) once.
`sidetone_set_tone_hz()`.
`training_prepare(TRAINING_MODE_SENDING, tx_wpm, max_word_len, tx_has_unlimited_attempts)`. Tap mode stays off.
Revised by D-T40: no `buttons_set_enter_enabled()` call and no `keyer_start()` at the entry. P3.2 stays with the
menu, so `enter` and the paddle tip act on the start screen.

Session start (`tx_start_session()`, from SELECT or END), in this order: `buttons_set_enter_enabled(false)`,
`keyer_start()` with the stored values, clear the drop flag, the armed flag and the pattern, `training_start()`. The
caller then clears rows 1-7 and draws the session rows 1-7. From END it also redraws the header. From SELECT it does
not touch row 0, as in Receiving.

Revised by D-T47: a session starts only from SELECT, as in Receiving. `sending_handle()` loses its
`if (phase == TRAINING_PHASE_END)` header branch.

The keyer owns P3.2 during the session, so `enter` never comes then. The keyer runs in GAP, ITEM and RESULT only.

`sending_render()`: SELECT draws the header and `training_screen_draw_start()`. END draws the header and
`training_screen_draw_end()`. Other phases as before.

`sending_poll()` needs no SELECT branch. `training_poll()` gives NONE in SELECT. No keyer runs, and any keyer event
left in the queue is dropped by the phase rules below. `tx_start_session()` clears the flags.

| Phase | Event | Action |
| --- | --- | --- |
| SELECT, END | any event | `training_screen_select_input(event)`. START: `rng_mix(tick_now())`, `tx_start_session()`, then the redraw of the session start above. LEAVE: return true. NONE: return false. START comes only in SELECT (D-T47). |
| GAP, ITEM, RESULT | short events, repeats | Ignored. No redraw. |
| GAP, ITEM, RESULT | long `prev` | Ignored. |
| GAP, ITEM, RESULT | long `next` (0x41, D-T57) | `training_skip()`. FAILED: if the pattern is not empty, set the drop flag. Empty the pattern, clear the armed flag, `tx_draw_input()`. IGNORED (GAP, RESULT after CORRECT or FAILED): nothing. No keyer call. Returns false. |

`sending_leave()` (D-T40): in GAP, ITEM and RESULT, `keyer_stop()` and `buttons_set_enter_enabled(true)`. In SELECT
and END, no keyer call and no buttons call. Then `training_stop()` in all phases.

Mode state (`static MEM_XDATA`): the pattern, the drop flag `sending_is_dropping` (D-T15), the armed flag
`tx_is_word_gap_armed` (D-T31), the code-row mark count (0..`TX_CODE_MAX_MARKS`) and the code-row x position.

`#define TX_CODE_MAX_MARKS 12U` (`ui-ux.md` 6.10), in `sending.c`.

Keyer events in `sending_poll()`, at most `KEYER_QUEUE_SIZE + 1` per call, in queue order. The drop flag comes first.
Every event that the mode reads clears the armed flag, in every row. Only the CHAR_GAP row with the result PARTIAL
sets it again. The WORD_GAP row reads the value that the flag had before this event.

| Drop flag | Phase | Event | Action |
| --- | --- | --- | --- |
| set | any | CHAR_GAP | Clear the flag. Nothing else. |
| set | any | other | Dropped. |
| clear | not ITEM | DIT, DAH | Set the flag. Dropped. No mark. |
| clear | not ITEM | other | Dropped. |
| clear | ITEM | DIT, DAH | `rng_mix(tick_now())`. On the first element of a character, clear row 7. `morse_add_element()`. With `Show CW Code` on and fewer than 12 marks: draw the mark with `training_screen_draw_code_mark()` (D-T47). |
| clear | ITEM | CHAR_GAP | Empty pattern: nothing. Else `training_add_char(morse_decode(pattern))`, then the pattern is empty. React to the result (below). PARTIAL sets the armed flag. |
| clear | ITEM | OVERFLOW | Empty the pattern, set the drop flag (D-T16). No check, no attempt, no status. |
| clear | ITEM | WORD_GAP | Armed flag was set: `training_add_char(TRAINING_CHAR_WORD_SPACE)` and react to the result (WRONG or FAILED, below). Armed flag was clear: nothing (D-T30). |

A pattern with more than 6 elements decodes as unknown (`*`), so it is a wrong character.

Check results:

| Result | Action |
| --- | --- |
| PARTIAL | Move the bar to the next character of the word. With `TX Char Marker` `Off`: no bar (D-T64, D-T70). |
| CORRECT | Status `Correct`. No bar. |
| WRONG | Keyed character: status `Wrong: ` and the `morse_format()` text of the keyed character. Word space (the last answer character is `TRAINING_CHAR_WORD_SPACE`): status `Wrong: pause too long` (`ui-ux.md` 5.14, UX-52), a `MEM_CODE` constant. Row 7 keeps its marks (the last correct character). The bar stays under the failed position, with each `TX Char Marker` value (D-T63 (3)). |
| FAILED | As WRONG. Row 5 shows the centered marks of the expected character (`morse_encode()` of the item character at the failed position), for every `Show CW Code` value. The draw is `training_screen_draw_code_group(pattern, MORSE_PATTERN_EMPTY)` (D-T47). For a word space, the failed position is the character that the user had to key next. |
| FAILED after a skip (`training_is_skipped()`) | The failed position is `training_answer_length()` (D-T54 (6), D-T59). The answer can be empty, so no code reads its last character. The status text, row 5 and row 7 come from ui-ux.md (new UX decisions for unlimited attempts and skip). The bar stays under the failed position (WS-4), with each `TX Char Marker` value (D-T63 (3)). |

`training_poll()` event reactions:

| Event | Action |
| --- | --- |
| ITEM | Draw the item in the 8 x 16 font. Word item: bar under the first character, with each `TX Char Marker` value (D-T69, D-T70). |
| RETRY | Status `Try 2 of 3` or `Try 3 of 3`. With unlimited attempts, the `Try N` text and its cap of ui-ux.md (D-T59). Bar back to the first character, with each `TX Char Marker` value (D-T69, D-T70). Rows 5 and 7 off (D-T30), as at ITEM. The next mark starts at x 2. |
| GAP | Blank moment: rows 1-7 off, header shows `training_shown_item_number()`. |
| END | `keyer_stop()`, `buttons_set_enter_enabled(true)`, `buttons_set_tap_mode(false)` (D-T43: drops a held `prev` or `next` and its repeat), `training_screen_draw_end()`. |

Each 8 x 16 draw selects `FONTS_ID_8X16` and selects `FONTS_ID_5X8` again before it returns.

Word-space edge cases (D-T30, D-T31). The keyer gives CHAR_GAP at 2 dits and WORD_GAP at 5 Farnsworth units after
the end of the last mark, once per space, and a new mark before the threshold cancels both (AC-K15). So the user must
start the next character of a word within 5 units of the end of the last mark. The standard space is 3 units.

| Case | Result |
| --- | --- |
| WORD_GAP before the first character of the item, also at a retry | Armed flag clear: nothing. The keyer gives no gap event before the first mark after a start. |
| WORD_GAP after the last character of the item | That CHAR_GAP gave CORRECT, WRONG or FAILED, so the phase is RESULT: dropped. |
| WORD_GAP after a wrong character | The phase is RESULT: dropped. |
| WORD_GAP in the start pause, RESULT or GAP | Dropped (phase not ITEM), also with the armed flag set. |
| CHAR_GAP (PARTIAL) and WORD_GAP in the same poll | Read in order: wrong attempt. |
| OVERFLOW, then WORD_GAP | OVERFLOW clears the armed flag. With the drop flag still set, the WORD_GAP is dropped. If a CHAR_GAP came first and cleared the drop flag, the armed flag is still clear: nothing. No attempt either way (D-T16). |
| A character dropped by D-T15, then WORD_GAP | The dropped events clear the armed flag: nothing. |
| DIT or DAH after the PARTIAL CHAR_GAP, then WORD_GAP | The real keyer cannot give this order. The DIT clears the armed flag: nothing. |
| Lost WORD_GAP (queue overflow) | OVERFLOW rule (D-T16): no attempt. |
| Late WORD_GAP of an earlier space | At a low `TX Eff. Speed`, 5 units can be longer than the delays (20/5 WPM: about 2669 ms, more than 600 + 300 ms or 1200 ms). The WORD_GAP of the space after the last character of an item, or after a wrong character, then comes in ITEM of the next item or of the retry. The CHAR_GAP of that space did not give PARTIAL, so the armed flag is clear: nothing. A mark before it cancels it. |
| Straight key | The keyer counts the space from the key release in the same way (AC-K15 covers straight and iambic). Same rule. |
| Farnsworth | The threshold is 5 units at `TX Eff. Speed`. 20/20 WPM: 1200 ticks, 300 ms after the mark end. 20/10 WPM: unit 872 ticks, threshold 4360 ticks, about 1090 ms. 50/50 WPM: 480 ticks, 120 ms. A lower effective speed gives more room. |
| Character session | The item is complete after one character, so no WORD_GAP is armed in ITEM. |

Limits for the word-space look. `ui-ux-embedded-designer` owns the text and the look (task D2), inside these limits:

| ID | Limit |
| --- | --- |
| WS-1 | The status text is in row 1 in the 5 x 8 font, centered like every status text, at most `TRAINING_SCREEN_COLUMNS` (25) cells, ASCII 0x20-0x7E only (`ui-ux.md` V-121). |
| WS-2 | The mode builds the text at run time from `training_answer_text()` (the accepted characters, then `TRAINING_CHAR_WORD_SPACE`) and `training_item_text()`, with `morse_format()` in the session `Prosigns` style, or uses a fixed text. No new `morse_format()` style. Word items hold no prosign (D-T4), so each word character is one cell. The worst case is 7 accepted characters. D2 result: the fixed text `Wrong: pause too long` (21 cells, column 2), chosen when the last answer character is `TRAINING_CHAR_WORD_SPACE`. |
| WS-3 | No new delay and no sound: `TRAINING_WRONG_MS` and `TRAINING_FAILED_MS` as for a wrong character. |
| WS-4 | The item line does not change: the same 8 x 16 text, and the bar under the failed position (the character expected next). A new glyph or another bar position on the item line needs an `architector` decision. |
| WS-5 | FAILED: row 5 shows the code of the expected next character (the rule above). During RESULT, row 7 keeps the marks of the last accepted character, unless D2 asks for row 7 off at a word-space error. D2 result: row 7 keeps the marks. |
| WS-6 | The retry screen is the ITEM screen plus the `Try 2 of 3` or `Try 3 of 3` status, for every kind of wrong attempt and every `Show CW Code` value (D-T30). |

### 12.4 `main.c`

`(void)progress_load();` right after `(void)settings_load();`. No other change.

### 12.5 Main menu level (D-T41)

`draw_item_row()` in `src/menu/menu_render.c`, for an item with `kind == MENU_KIND_MODE`:

| Target | Text |
| --- | --- |
| `MENU_MODE_RECEIVING` | `L` and `koch_shown_level(progress_level(PROGRESS_MODE_RECEIVING, settings_get(SETTINGS_ID_RX_WPM)))` |
| `MENU_MODE_SENDING` | `L` and `koch_shown_level(progress_level(PROGRESS_MODE_SENDING, settings_get(SETTINGS_ID_TX_WPM)))` |
| `MENU_MODE_FREE_INPUT` | nothing |

- The text has 2 to 6 cells (`L1` to `L65535`). Column and alignment: `ui-ux.md` (task D4). The label column 0 and
  the longest label `Free Input` (10 cells) leave room up to column 24.
- Color: the color of the label. On the selected row it is inverted inside the band.
- The text is built in the existing `value_text` buffer (12 bytes) with `gfx_format_u16()`. No new xdata.
- The level is read at each render. A session, a speed change or `Reset Statistics` shows at the next render of
  the main menu with no extra code.
- The new draw path is no deeper than the existing `draw_value()` path (`draw_item_row()` -> helper ->
  `draw_text()` -> `gfx_draw_text()`).
- A compile-time check (`#if` or `_Static_assert`) proves `MENU_MODE_RECEIVING == PROGRESS_MODE_RECEIVING` and
  `MENU_MODE_SENDING == PROGRESS_MODE_SENDING`. Then the target can go to `progress_level()` directly.

### 12.6 End screen, start screen and session start (D-T45 to D-T47)

Flow: END (end screen) -> `enter` -> SELECT (start screen, preselected level) -> `enter` -> GAP (session). The table
gives the button and keyer rules at each switch. The rules hold for the button and for the paddle tip, which is
`enter` while tap mode is off and the keyer does not run.

| ID | Rule |
| --- | --- |
| B-1 | END event (D-T39, D-T43, unchanged). Receiving: `buttons_set_tap_mode(false)`. Sending: `keyer_stop()`, `buttons_set_enter_enabled(true)`, `buttons_set_tap_mode(false)`. A button held from the last RESULT gives no event in END. It also gives no event in the SELECT that follows, until the user releases it and presses it again. |
| B-2 | `enter` in END acts at the press, because tap mode is off. Its release gives nothing. It has no long event (tap mode off) and no repeat (only `prev` and `next` repeat). So one press never opens the start screen and starts a session. The second `enter` must be a new press. |
| B-3 | The switch END to SELECT does not call a `buttons` function. A `prev` or `next` pressed in END does nothing there. If the user holds it and presses `enter`, its later repeats step the selector on the start screen. Accepted: the hold is a new user action after the session. |
| B-4 | Receiving. Tap mode stays off in END and in the SELECT that follows. `rx_start_session()` turns it on and drops the start press (D-T39). So the start press gives no tap at its release and no long `enter`. |
| B-5 | Sending. The keyer does not run in END or in the SELECT that follows, and P3.2 stays `enter` (D-T40). A leave from that SELECT calls no `keyer_stop()` and no `buttons_set_enter_enabled()`. `tx_start_session()` starts the keyer once and disables `enter`. A held contact at that time gives no DIT (keyer entry mask, AC-K3). |
| B-6 | Leave. In END and SELECT, a `menu/back` press gives LEAVE. The long event of the same hold then does nothing on the main menu (AC-T32 (5)). After a leave from END, the next mode entry preselects the earned level (`training_prepare()`), not the preselection of the end screen. |

## 13. ISR rules and `check_asm.sh`

### 13.1 Rules

- `keyer_service()`, `player_service()` and `sidetone_service()` are leaves: no `lcall`, no `acall`, no jump to a
  function, no library helper. All three use `#pragma nooverlay`.
- The ISR has no `P_SW2` access, no `EA` or `IE` byte write and no port write. The player touches no pin.
- The ISR frame does not grow. The three calls are at the same depth.
- ISR time: count the whole Timer 0 ISR from the `.asm` with the STC8H instruction timing. Report three paths: the
  disabled path (menu), the worst keyer path with the player disabled, the worst player path with the keyer
  disabled. Name each path. Budget in section 14.

### 13.2 `check_asm.sh` changes (developer task T5)

A function body starts at its label line (`_name:` at column 0). It ends before the next column-0 label that starts
with `_`, or at the end of the file.

- **R6 (new), ISR call list.**
  - Module `sidetone.c` has the label `_sidetone_timer0_isr:`. Without it, R6 reports a violation (fail closed).
  - The ISR body has exactly three calls (`lcall` or `acall`). The order is `_keyer_service`, `_player_service`,
    `_sidetone_service`.
  - The ISR body has no `ljmp`, `ajmp` or `sjmp` to a label that starts with `_`. It has a `reti`.
  - In any module, the bodies of `_keyer_service`, `_player_service` and `_sidetone_service` are leaves. They have
    no `lcall` and no `acall`. They have no `ljmp`, `ajmp` or `sjmp` to a label that starts with `_`.
  - R6 does not check other modules or other functions.
- **R7 (new), no atomics.** A line of any `.asm` file that contains `sdcc_atomic` (any case) is a violation.
- Update the header comment of the tool with R6 and R7.
- Built-in self-test cases (names binding, text free):
  - `accept_isr_three_calls` (sidetone.c, the three calls in order, `reti`, three leaf services).
  - `r6_isr_two_calls` (no `_player_service` call), `r6_isr_wrong_order`, `r6_isr_extra_call` (a fourth `lcall`),
    `r6_isr_tail_jump` (`ljmp _x`), `r6_isr_missing` (sidetone.c without the ISR label), `r6_service_calls`
    (`_player_service` body with `lcall __mulint`), `r6_keyer_service_calls` (in another module name).
  - `r7_sdcc_atomic` (a line with `sdcc_atomic_maybe_rollback`).
- R7 stays strict (D-T20). The fixture `Tests/tools/check_asm/accept/real_image` comes from commit `7bf1aa7`, before
  `--norestartseqatomics`. Its `main.c.asm` holds `sdcc_atomic_exchange_*` helper code. The developer regenerates
  the whole fixture from the current build: the same seven files (`delay.c.asm`, `lcd.c.asm`, `lcd_fb.c.asm`,
  `lcd_spi.c.asm`, `main.c.asm`, `tick.c.asm`, `tick_timer3.c.asm`), copied unchanged from one build. The commit
  message names the source commit of the copy.
- New accept fixture `Tests/tools/check_asm/accept/real_isr/sidetone.c.asm`: the unchanged `sidetone.c.asm` of the
  same build. It proves R6 and R7 on real SDCC output.
- R6 is fail-closed. So every built-in self-test case with the module name `sidetone.c` also holds the three leaf
  services and the three-call ISR. The R5 meaning of these cases does not change: each `r5_` case still reports R5,
  and each accept case stays clean.
- The firmware build runs the tool as today, so a wrong ISR now fails the build.

## 14. Memory placement and budget

### 14.1 Placement

| Variable | Qualifier | Writer | Readers |
| --- | --- | --- | --- |
| `player_is_enabled` | `volatile MEM_BIT`, `player.c` | Main sets and clears. ISR clears at the end. | both |
| `player_is_start_requested` | `volatile MEM_BIT`, `player.c` | Main sets. ISR clears. | ISR |
| `player_codes[8]`, `player_code_count` | `volatile MEM_XDATA uint8_t`, `player.c` | main, only while disabled | ISR |
| `player_dit_ticks`, `player_dah_ticks`, `player_char_gap_ticks` | `volatile MEM_XDATA uint16_t`, `player.c` | main, only while disabled | ISR |
| `player_is_mark` | `static MEM_BIT`, `player_service.h` | ISR | ISR (tests read it) |
| `player_ticks` | `static MEM_DATA uint16_t`, `player_service.h` | ISR | ISR (tests) |
| `player_code`, `player_index` | `static MEM_DATA uint8_t`, `player_service.h` | ISR | ISR (tests) |
| `cw_timing_dit_ticks`, `cw_timing_unit_ticks` | `MEM_XDATA uint16_t`, `timing.c` | main | main |
| Timing work values | `static MEM_XDATA`, `timing.c` (moved from `keyer.c`) | main | main |
| RNG state | `static MEM_XDATA uint16_t`, `rng.c` | main | main |
| `koch_order`, `koch_keyboard_order` | `static const MEM_CODE char[43]`, `koch.c` | - | main |
| Keyboard list, range, history, depth | `static MEM_XDATA`, `keyboard.c` | main | main |
| `progress_record[188]` | `static MEM_XDATA uint8_t`, `progress.c` | main | main |
| Engine state (11.1) | `static MEM_XDATA`, `training.c` | main | main |
| Mode state: pattern, settings read at entry, text buffers for `morse_format()` and `gfx_format_u16()` | `static MEM_XDATA`, mode files | main | main |
| `buttons_is_tap_mode` | `static MEM_XDATA bool`, `buttons.c` | main | main |
| Screen texts | `static const MEM_CODE char[]` | - | main |

No new main-loop `bool` in `MEM_DATA`. No `bool` for an ISR flag. Every shared access is one bit or one byte, and the
16-bit player values change only while the player is disabled.

### 14.2 Budget

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash added by the whole change | 19 055 B | at most 6144 B | 8192 B |
| xdata added | 1400 B | at most 384 B (estimate 330 B) | 512 B |
| New static internal RAM: DSEG + overlay + bit bytes | 52 B | at most 6 B (estimate 4 B DSEG, 3 bits) | 8 B |
| Deepest main-loop stack | 65 B | at most 100 B | stack margin rule |
| Stack margin: free stack minus (deepest main-loop use + largest ISR frame) | 112 B | | at least 64 B |
| Timer 0 ISR, disabled path (menu) | not measured | baseline + at most 12 clocks | - |
| Timer 0 ISR, worst path | keyer worst at most 420 clocks (`keyer_spec.md` 8) | at most 440 clocks | 800 clocks |

xdata estimate: player 18, timing 4 net, RNG 2, keyboard 54, progress 188, engine 42, modes 20, buttons 1.

Final (T10): flash 26 593 B (+7538), xdata 1811 B (+411), DSEG 47 B (+4). Stack: 191 B free, deepest main-loop
chain 65 B, ISR frame 18 B, margin 108 B. ISR worst paths: keyer 403, player 186, disabled 63 clocks. D-T23 accepts the
flash and xdata above target.

Change D-T27/D-T28 (task T11). It is small: no new file, no new module.

| Resource | Baseline (after T10) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 26 593 B | at most +300 B | +600 B |
| xdata | 1811 B | at most +4 B (estimate: press time +2, run size +1, history -2) | +8 B |
| DSEG | 47 B | +0 B | +0 B |
| Stack | 191 B free, margin 108 B | no deeper main-loop chain | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged (no ISR file changes) | - |

T11 measures the baseline again before the first change. It reports these values before and after, with the table
below: flash, xdata, DSEG, overlay, bit bytes, stack start, stack free and the deepest main-loop chain.

Change D-T30/D-T31 (task T12). It is small: no new file, no engine code, no ISR change.

| Resource | Baseline (after T11) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 26 642 B | at most +150 B | +300 B |
| xdata | 1810 B | at most +1 B (`tx_is_word_gap_armed`) | +2 B |
| DSEG, overlay, bit bytes | 47 B DSEG | +0 B | +0 B |
| Stack | 191 B free, margin 108 B | no deeper main-loop chain (the WORD_GAP path is the CHAR_GAP path) | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged (no ISR file changes) | - |

T12 measures the baseline again before the first change and reports the same values before and after.

Final (T12): flash 26 740 B (+98), xdata 1811 B (+1), DSEG, overlay and bit bytes unchanged, 191 B stack free,
summed-push bound 66 B (+1, D-T32), margin 107 B.

Change D-T33 (task T13). It is small: one function gets a parameter and a second rule.

| Resource | Baseline (after T12) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 26 740 B | at most +40 B | +100 B |
| xdata | 1811 B | at most +1 B (the second parameter `item_count` is `MEM_XDATA` per section 5; `kind` comes in a register) | +2 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | summed-push bound 66 B, margin 107 B | no deeper main-loop chain | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged | - |

T13 measures the baseline again before the first change and reports the 14.2 table before and after.

Final (T13): flash 26 781 B (+41, D-T34), xdata 1812 B (+1), DSEG, overlay and bit bytes unchanged, 191 B stack free,
margin 107 B.

Change D-T35 to D-T41 (task T14): level selection. No new file, no ISR change. Baseline measured by the coordinator
on the unchanged tree (2026-10-07), equal to the final T13 values.

| Resource | Baseline (after T13) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 26 781 B | at most +800 B | +1200 B |
| xdata | 1812 B | at most +2 B (the selected level) | +4 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | starts at 0x41, 191 B free, summed-push bound 66 B, margin 107 B | no deeper main-loop chain | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |
| Repeat cost (D-T39) | - | tap switches and repeat acceptance in the modes | +100 B, then the D-T35 (6) fallback decision |

Flash estimate: engine +150 B, selector screens and description +400 B, mode changes +60 B. The main menu level
adds about +100 B. `koch_shown_level()` adds about 0 B net, because it replaces `training_shown_of()`. The texts of the description and the
`Start` band are short `MEM_CODE` constants.

Stack candidates for T14, to compare with the 66 B bound:

- `menu_handle` -> `receiving_handle` -> `training_screen_select_input` -> `training_screen_draw_select` ->
  `training_screen_draw_centered` (or the selector draw) -> `training_screen_draw_text` -> `gfx_draw_text` -> ...
- `menu_handle` -> `sending_handle` -> `training_screen_select_input` -> ... (same tail).
- `menu_poll` -> `menu_render` -> `draw_list` -> `draw_item_row` -> level helper -> `draw_text` -> `gfx_draw_text`
  -> ...

T14 measures the baseline again before the first change. It reports the 14.2 table before and after. It also
reports the flash per changed file and the deepest chain by name.

Change D-T44 (task T15): Receiving waits for `enter` after the third wrong attempt. No new file, no ISR change. Later
commits (startup screen, About item, backlight) changed the build after T14. So T15 measures the baseline on the
unchanged tree before the first change.

| Resource | Baseline (measured by T15) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | T15 measures it | at most +120 B | +200 B |
| xdata | T15 measures it | +0 B (the hold flag exists) | +1 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | T15 measures it | no deeper main-loop chain: `rx_handle_answer()` -> `player_start()` is not deeper than `rx_handle_item()` -> `rx_pick()` -> `player_start()` | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |

Change D-T45 to D-T47 (task T16): start screen with a big level description, split end screen. No new file, no ISR
change. The coordinator measured the baseline on the unchanged tree (2026-10-15). It equals the final T15 values.
T16 measures it again before the first change.

| Resource | Baseline (after T15) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 28 209 of 61 440 B | Part A: at most +40 B. Whole T16: at most +250 B | +400 B |
| xdata | 1817 of 3072 B | +0 B: `tx_mark_x` and `tx_shift` go away, the code helpers use at most the same bytes | +2 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | starts at 0x41, 191 B free. At T14: summed-push bound 66 B, ISR frame 18 B, margin 107 B | deepest main-loop chain at most +6 B | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |
| Step redraw | pages 0, 4 and 5 | pages 0-5 (SL-4) | device check DC-T11 |

Flash estimate: the engine call about +15 B, the shorter step check about -8 B. The code helpers in
`training_screen.c` with the two-pattern group about +30 B net, because the `sending.c` copy goes away. Start screen
rows (label, big line, code group, three level kinds) about +100 B. The END branch of the selector input about +20 B.
The end screen and the two mode branches about -30 B. Net about +130 B.

Stack candidates for T16, to compare with the bound that T16 measures:

- `menu_handle` -> `receiving_handle` -> `training_screen_select_input` -> `training_screen_draw_start` -> (static
  rows 1-5 helper) -> `screen_draw_big_text` -> `gfx_draw_text` -> `font_u8g2_draw_glyph` -> `lcd_fb_set_pixel`.
- `menu_handle` -> `sending_handle` -> `training_screen_select_input` -> `training_screen_draw_select` -> (static
  rows 1-5 helper) -> `training_screen_draw_code_group` -> `training_screen_draw_code_mark` -> `gfx_fill_rect` -> ...
- `menu_poll` -> `sending_poll` -> `tx_draw_input` -> `tx_draw_item_line` -> `training_screen_draw_item_text` ->
  `screen_draw_big_text` -> `gfx_draw_text` -> ... (one level deeper than before).
- `menu_poll` -> `sending_poll` -> `tx_handle_keyer_event` -> `tx_add_element` -> `training_screen_draw_code_mark`
  -> `gfx_fill_rect` -> ...

T16 reports the 14.2 table before and after each part, the flash per changed file and the deepest chain by name.

Change D-T52 to D-T60 (task T17): unlimited attempts and the long `next` skip. No new file, no ISR change. The plan
gives a baseline from `build/putikeeg_cw_trainer.mem` before the work. T17 measures it again before the first change.

| Resource | Baseline (plan) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 29 105 of 61 440 B | Part A: at most +150 B. Part B: at most +100 B. Whole T17: at most +450 B | +700 B |
| xdata | 1823 of 3072 B | +6 B: settings record +1, baseline +1, engine flags +2, one `bool` per mode +2 | +8 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | 188 B free | deepest main-loop chain at most +2 B | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |

Flash estimate: settings tables and the load rule by version about +80 B. Menu node, items and texts about +70 B.
Engine (`training_skip()`, two getters, the stop at 255) about +80 B. Receiving and Sending skip paths about +100 B.
Status and failed position branches about +60 B.

Stack candidates for T17:

- `menu_handle` -> `receiving_handle` -> `rx_handle_item` -> `rx_pick` -> (shared FAILED helper) -> `rx_draw_input`
  -> `rx_draw_labels` -> `gfx_draw_text` -> ... The helper adds one level to the FAILED pick path.
- `menu_handle` -> `receiving_handle` -> (skip path) -> (shared FAILED helper) -> `rx_draw_input` -> ...
- `menu_handle` -> `sending_handle` -> `tx_draw_input` -> `tx_draw_item_line` -> `training_screen_draw_item_text`
  -> `screen_draw_big_text` -> `gfx_draw_text` -> ...

T17 reports the 14.2 table before and after each part, the flash per changed file and the deepest chain by name.

Change D-T63 to D-T65 (task T18): `TX Char Marker` setting. No new file, no ISR change. The baseline is the T17
result of section 22.7. T18 measures it again before the first change.

| Resource | Baseline (T17 result) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 29 664 of 61 440 B | Part A: at most +15 B. Part B: at most +30 B. Part C: at most +20 B. Whole T18: at most +60 B | +120 B |
| xdata | 1830 of 3072 B | +1 B: `tx_is_marker_shown`. Settings record and baseline +0 B (byte 14 is already in both). | +1 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | 188 B free | deepest main-loop chain +0 B: the new branch adds no call | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |

Flash estimate: settings tables 6 B and the mask. Menu item, text table and the texts `On` and `Off` about +25 B.
Sending: one xdata store pair at the entry and one test and branch in `tx_draw_item_line()` about +15 B.

T18 reports the 14.2 table before and after each part, the flash per changed file and the deepest chain by name.

Change D-T69 and D-T70 (task T19): the bar under the first character with `TX Char Marker` `Off`. No new file, no
ISR change. The baseline is the T18 result of section 22.8. T19 measures it again before the first change.

| Resource | Baseline (T18 result) | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash | 29 737 of 61 440 B, `sending.c` 0x42B B | at most +8 B | +16 B |
| xdata | 1831 of 3072 B | +0 B | +0 B |
| DSEG, overlay, bit bytes | unchanged | +0 B | +0 B |
| Stack | 188 B free | deepest main-loop chain +0 B: the change adds no call | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |

Flash estimate: one compare of `bar_slot` with 0 and one branch, about 4 to 6 B. D-T68 showed that SDCC can save a
register for a longer condition (+13 B). So T19 builds each allowed form of D-T70 (1) and keeps the smallest.

T19 reports the 14.2 table before and after, the `sending.c` size of each measured form, and the deepest chain by name.

Report table from `build.sh`, `.map` and `.mem`, before and after each task:

| Task | Flash B | DSEG B | Overlay B | Bit bytes | xdata B | Stack start | Stack free B | Deepest main-loop stack B | Largest ISR frame B | Margin B |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |

Also report the flash per new file, the newly linked library helpers and the deepest main-loop chain by name.
Candidates:

- `menu_handle` -> `receiving_handle` -> `training_add_char` -> ...
- `menu_poll` -> `receiving_poll` -> `training_poll` -> `progress_save` -> `eeprom_write` -> ...
- `menu_poll` -> `sending_poll` -> `gfx_draw_text` (8 x 16) -> `font_u8g2_draw_glyph` -> `lcd_fb_set_pixel`

## 15. Host test infrastructure

### 15.1 `Tests/CMakeLists.txt`

| Pattern | Group sources |
| --- | --- |
| `TIMING_TEST_PATTERN "^test_(qa_)?timing"` | `src/cw/timing.c`. `TARGET_DEFINITIONS`. |
| `PLAYER_TEST_PATTERN "^test_(qa_)?player"` | `src/cw/player.c`, `src/cw/timing.c`, `src/cw/morse.c`, `src/sidetone/sidetone.c`, `fakes/fake_sidetone_pwm.c`, `fakes/fake_tick.c`, `src/settings/settings.c`, `src/util/crc8.c`, EEPROM sources. `TARGET_DEFINITIONS`. |
| `RNG_TEST_PATTERN "^test_(qa_)?rng"` | `src/util/rng.c`. |
| `KOCH_TEST_PATTERN "^test_(qa_)?koch"` | `src/koch/koch.c`, `src/koch/koch_item.c`, `src/koch/keyboard.c`, `src/util/rng.c`, `src/cw/morse.c` (D-T21). |
| `PROGRESS_TEST_PATTERN "^test_(qa_)?progress"` | `src/progress/progress.c`, `src/util/crc8.c`, EEPROM sources. `TARGET_DEFINITIONS`. |
| `TRAINING_TEST_PATTERN "^test_(qa_)?training"` | `src/modes/training.c`, koch group sources, progress group sources, `fakes/fake_tick.c`. |
| `MODES_TEST_PATTERN "^test_(qa_)?(receiving\|sending)"` | The menu group sources, with `fakes/fake_koch_item.c` and `fakes/fake_player.c` (D-T25). The scenarios of `ui-ux.md` 9.4 start from the menu. |
| menu group (existing) | Adds the modes group sources except the duplicates, with `fakes/fake_koch_item.c` and `fakes/fake_player.c`. |
| keyer, sidetone, settings, free_input groups | Add `src/util/crc8.c` where they link `settings.c`. The keyer group adds `src/cw/timing.c`. |

Add the new patterns to `MODULE_TEST_PATTERNS`. All host flags stay. No warning suppression.

### 15.2 Fakes

`Tests/fakes/fake_player.c/.h` implements `player.h`. Minimum API (names binding):

```c
void fake_player_reset(void);
size_t fake_player_start_count(void);
size_t fake_player_stop_count(void);
bool fake_player_is_running(void);          /* after a successful start, before stop or finish */
void fake_player_finish(void);              /* the playback ends: busy becomes false */
void fake_player_set_start_result(bool is_accepted);
const char* fake_player_last_text(void);    /* copy of the last text, NUL-terminated */
uint8_t fake_player_last_wpm(void);
uint8_t fake_player_last_eff_wpm(void);
```

`fake_stats.c`: `stats_reset()` returns the value of `fake_stats_set_reset_result(bool)`, default true. The existing
counter API stays.

`Tests/fakes/fake_koch_item.c/.h` implements `koch_make_item()` (D-T18). It is the "fake training source" of
`ui-ux.md` section 9.4. Minimum API:

```c
void fake_koch_item_reset(void);
void fake_koch_item_push(const char* text);  /* FIFO of at least 128 items; overflow fails the test */
size_t fake_koch_item_count(void);           /* koch_make_item() calls so far */
```

`koch_make_item()` of the fake returns the next pushed item. After the last one it returns the last one again. With
no item pushed, it fails the test.

Owner of `Tests/support/` (`progress_fixture`, `training_harness.h`): `c-embedded-developer`. QA uses these files and
reports a needed change to `architector`. The four-field `KEYS` helper of `training_harness.h` (T11) follows
`ui-ux.md` 9.4 and is accepted by QA.

`Tests/support/progress_fixture.c/.h`:

```c
/** Writes a valid progress record to the fake IAP: all levels 0, then @p level for (@p mode, @p wpm). */
void progress_fixture_write(uint8_t mode, uint8_t wpm, uint16_t level);
```

Map from the `ui-ux.md` 9.4 notation to the level index (the real level model gives the set and the kind):

| Notation | Level index | Set | Kind |
| --- | ---: | --- | --- |
| `("KM", chars)` | 0 (empty EEPROM) | K, M | chars, 50 items |
| `("KMR", chars)` | 1 | K, M, R | chars |
| `("KMRSUAPTLOWI.", words)` | 17 | 13 characters | words of 4 |
| `(ALL, chars)` | 61 | 43 characters | chars |
| `(ALL, words)` | 62 | 40 characters (D-T4) | words of `Max Word Length` |
| V-109 | 65534, 65535 | 43 / 40 | final words, 100 |

Player tests define `PLAYER_SIDETONE_ON()` and `PLAYER_SIDETONE_OFF()`, include `cw/player_service.h` and call
`player_service()` once per tick. An integration test runs the real `sidetone_service()` after each call.

### 15.3 Allowed changes of existing tests

- `settings_crc.h` -> `util/crc8.h` and `settings_crc8` -> `crc8_compute` (D-T10). No other change in those lines.
- Placeholder tests (`test_menu.c`, `test_menu_preview.c`, `test_qa_menu.c`) change to the Receiving and Sending
  screens (D-T8).
- `stats_reset()` returns `bool` (D-T11).
- The `check_asm.sh` fixture `accept/real_image` is regenerated from the current build, and the built-in `sidetone.c`
  cases get the valid ISR and services (section 13.2, D-T20).
- D-T27/D-T28 (task T11): tests that expect three runs, the old run sizes, `KEYBOARD_GROUP_LEFT`, `_MIDDLE`,
  `_RIGHT`, `KEYBOARD_DEPTH_MAX` = 4, the old labels, `enter` at the press in tap mode, or an `enter` replay change
  to the new contract. This covers `test_koch_keyboard.c`, `test_buttons_tap.c`, `test_qa_buttons.c`,
  `test_receiving.c`, `test_qa_receiving.c` and any menu test with a Receiving `enter`. Each changed expected value
  traces to D-T27, D-T28 or a revised V-vector of `ui-ux.md` 9.4. Tests with tap mode off do not change.
- D-T30/D-T31 (task T12): Sending tests that expect row 7 (or row 5) to keep its content at RETRY, or a WORD_GAP to do
  nothing after an accepted character of an unfinished word, change to the new contract. This covers
  `test_sending.c`, `test_qa_sending.c` and any menu test with these steps. Each changed expected value traces to
  D-T30, D-T31 or a revised V-vector of `ui-ux.md` 9.4 (V-112, V-116 and the vectors of task D2).
- D-T33 (task T13): the `koch_pass_threshold()` calls in `test_koch.c` and `test_qa_koch*.c` get the kind
  argument. Expected thresholds and end-screen texts of word sessions change from `ceil(0.9 n)` to `ceil(0.8 n)`:
  `test_training.c` (10 words: 9 -> 8, 100 words: 90 -> 80), V-121 in `test_sending.c` (`Not passed, need 90` ->
  `need 80`), and every QA or menu test with a word-session threshold. Character-session values do not change.
- D-T35 to D-T41 (task T14): a call `training_start(mode, wpm, max)` becomes `training_prepare(mode, wpm, max)` and
  then `training_start()`. A scenario that expects a session right after the mode entry gets one `enter` press on the
  start screen first. The entry helper of `training_harness.h` can do this. Expected values of the end
  screen level row (`New level`, `Repeat level`, `Top level`) change to the selector of `ui-ux.md` (task D4).
  Receiving tests that expect tap mode on the end screen (an `enter` or `menu/back` at the release there) change to
  the press. Sending tests that expect `keyer_start()` at `sending_enter()` change to the start from the start
  screen. This covers `test_training.c`, `test_receiving.c`, `test_sending.c`, `test_menu_training.c`, the
  `test_qa_*` files of these groups and `Tests/support/`. Each changed expected value traces to D-T35 to D-T41 or to
  a revised V-vector of task D4.
- D-T44 (task T15): Receiving tests that expect the answer state to end by itself after the answer playback (with
  `fake_player_finish()` and a wait of `TRAINING_FAILED_MS`) get an `enter` tap to continue. Tests that expect a
  long `enter` in the answer state to do nothing change to the replay. Engine tests that expect
  `training_hold_result(false)` to start `TRAINING_FAILED_MS` change to the end at the next poll. The files:
  `test_training.c`, `test_receiving.c`, `test_qa_receiving.c` and any other `test_qa_*` file with a Receiving
  third wrong attempt. Known cases: the `test_receiving.c` session helper that calls `fake_player_finish()` after a
  third wrong attempt, and `test_long_enter_outside_item_and_long_next` in `test_qa_receiving.c`. Each file keeps its owner: `qa-embedded` changes the
  `test_qa_*` files (D-T43 (4)). Each changed expected value traces to D-T44 or to a V-vector of task D5. Sending
  tests with `TRAINING_FAILED_MS` do not change.
- D-T45 to D-T47 (task T16):
  - Engine tests that step the selection in END call `training_reopen_select()` first. Tests that expect a step in
    END to act change to "no step in END". Known cases: `test_select_step_phases` and `test_start_at_selected_level`
    in `test_training.c`, the random walk of AC-T31 (7), and `test_qa_training_select.c`.
  - Scenario tests that start the next session from END with one `enter` get a second `enter`. The first one opens
    the start screen. Tests that step on the end screen open the start screen first.
  - End screen expectations change to SL-7: rows 4-6 blank, the band with the D6 label. Start screen expectations
    change to SL-2a to SL-2c: the selector in row 1, the label in row 2, the big line, the code group in Sending.
  - `Tests/support/training_harness.h`: `lvl()` reads row 1. `desc()` and `start_button()` change to probes for the
    label, the big line, the code group and the band with its label. `end_screen_is()` follows SL-7. The probe names
    follow the 9.4 notation of task D6.
  - The pixel goldens of the start screen and the end screen in `test_qa_receiving_level_select.c` come again from
    the D6 layout.
  - Developer files: `test_training.c`, `test_receiving.c`, `test_sending.c`, `test_menu_training.c` and
    `Tests/support/training_harness.h`. QA files, changed by `qa-embedded` (D-T43 (4)): `test_qa_training_select.c`,
    `test_qa_receiving_level_select.c`, `test_qa_receiving.c`, `test_qa_sending.c`, `test_qa_sending_pass_rate.c`,
    `test_qa_sending_word_space.c` and `test_qa_menu.c`. Also every other `test_qa_*` file with an end screen or a
    next session.
  - In-session expectations do not change: the Sending code rows 5 and 7, the item line, the status and the
    Receiving labels. `test_qa_golden_capture.c` does not change: it decodes an LCD bus capture, not a training
    screen.
  - Each changed expected value traces to D-T45 to D-T47 or to a V-vector of task D6.
- D-T52 to D-T60 (task T17):
  - Every call `training_prepare(mode, wpm, max)` gets the fourth argument `false`. A test of unlimited attempts
    passes `true`.
  - Tests that expect a long `next` to do nothing in ITEM, or in RESULT after WRONG, change to the skip of D-T56 and
    D-T57. This covers `test_long_enter_outside_item_and_long_next` in `test_qa_receiving.c` and every Sending test
    with a long `next` in a session.
  - Menu tests that use the `Settings` item indexes change to the new order of `menu_subsystem_spec.md` section 19.
    `Show CW Code` and `Max Word Length` are in `Settings > Training`. `Display` and `Reset Statistics` move up by
    one. `Prosigns` keeps its index 2.
  - Settings tests that expect `SETTINGS_RECORD_SIZE` 15, layout version 3, the CRC at byte 14, 13 ids, or the old
    "version 4 gives `SETTINGS_LOAD_BAD_VERSION`" vector change to `menu_subsystem_spec.md` section 19.
  - Each file keeps its owner: `qa-embedded` changes the `test_qa_*` files (D-T43 (4)). Each changed expected value
    traces to D-T52 to D-T60, to `menu_subsystem_spec.md` section 19, or to a V-vector of task D7.
- D-T63 to D-T65 (task T18):
  - Settings tests that expect `SETTINGS_ID_COUNT` 15, id 15 as an unknown id, `RECORD_TRAINING_FLAGS_USED` 0x03,
    "bits 2-7 of byte 14 are 0 after a load", or the 19.4 load results of the vectors with byte 14 = 0xFF and 0xFC
    change to `menu_subsystem_spec.md` section 20. The unknown id becomes 16. Byte 14 in RAM after the 0xFF vector is
    0x07, and after the 0xFC vector 0x04. Known files: `test_settings_training.c`, `test_qa_settings_training.c`.
  - Menu tests that expect 4 items in `Settings > Training` change to 5. Known files: `test_menu_training.c`,
    `test_qa_menu_training.c`.
  - Existing Sending and Receiving tests keep their expected values: the default `On` gives the screens of 0.1.2.
    New tests are added, not changed.
  - Developer test files of T18. Changed and added cases: `test_settings_training.c` (AC-M22 to AC-M27),
    `test_menu_training.c` (AC-M28, AC-M29, V-207, V-208). Added cases only: `test_sending.c` (AC-T55, AC-T56,
    V-209 to V-213, the Sending part of V-212), `test_receiving.c` (the Receiving part of V-212). A `MARKER(v)`
    helper can go into `Tests/support/training_harness.h` as an addition. No new developer test file is needed.
    Added by D-T67 (1): `test_settings.c`, `test_settings_paddle.c`, `test_settings_prosign.c` and
    `test_settings_ramp.c`, only the id 15 table entries and `SETTINGS_ID_COUNT` 16. No other test file changes.
  - QA files of Q9 Part A: `test_qa_menu_training.c`, `test_qa_settings.c`, `test_qa_settings_prosign.c`,
    `test_qa_settings_ramp.c` and `test_qa_settings_training.c` (D-T67 (1)).
  - Each file keeps its owner: `qa-embedded` changes the `test_qa_*` files (D-T43 (4)). Each changed expected value
    traces to D-T63 to D-T65, to `menu_subsystem_spec.md` section 20 or to a V-vector of task D8.
- D-T69 and D-T70 (task T19):
  - Sending tests with `TX Char Marker` `Off` that expect no bar in ITEM at an answer length of 0 change. They
    expect the bar under the first character of a word item: at the start of the item, at RETRY after WRONG, and
    after a skip at the next item. At an answer length of 1 or more in ITEM, `Off` still expects no bar.
  - Tests with `On`, RESULT tests, character-item tests and Receiving tests keep their expected values.
  - Developer test file of T19: `test_sending.c` (AC-T55 (1) as amended, AC-T58, the changed V-vectors of task D9).
    `test_receiving.c` does not change and passes.
  - QA file of Q10: `test_qa_sending_marker.c`. Also every other `test_qa_*` file that fails only for the D-T70
    reason above. Each file keeps its owner (D-T43 (4)).
  - Each changed expected value traces to D-T69, D-T70 or a V-vector of task D9.
- No change removes a check or loosens an expected value.

## 16. Acceptance criteria

Developer test files: `test_morse_encode.c`, `test_timing.c`, `test_player.c`, `test_rng.c`, `test_koch.c`,
`test_koch_keyboard.c`, `test_progress.c`, `test_buttons_tap.c`, `test_training.c`, `test_receiving.c`,
`test_sending.c`, `test_menu_training.c`. QA test files: `test_qa_<group>*.c`.

| ID | Criterion |
| --- | --- |
| AC-T1 | Encode. For every index 2..127 with a table entry, `morse_encode(morse_decode(i)) == i`. Every other value 0..255 gives `MORSE_PATTERN_INVALID`, also `'\0'`, `' '`, `'*'` and lowercase letters. |
| AC-T2 | Timing. `cw_timing_compute()` gives the dit and unit of the formula for every pair 5 <= eff <= wpm <= 50 and the clamps of AC-K20. All AC-K tests pass with no change (AC-K9, AC-K16 prove the keyer values). |
| AC-T3 | RNG. Reference values of section 5.5. Period 65535 from seed 1. Never 0. Seed 0 and a mix to 0 give the fallback. `rng_below(n)` < n for n 1..255 over 65535 steps. `rng_below(0)` gives 0 and does not step. |
| AC-T4 | Tables. Both Koch tables have `KOCH_CHAR_COUNT` entries, the same set, no duplicate, and every entry has a Morse code (`morse_encode`). The Koch order equals the list of section 5.6. `koch_index_of()` is the inverse of `koch_char()`. |
| AC-T5 | Level model. For every `L` 0..`KOCH_FINAL_LEVEL + 1`: kind, learned count, new character, item count and word length for each `Max Word Length` 4..8 match section 6. Item count at `F`, `F + 1`, `F + 89`, `F + 90` and 65535: 10, 11, 99, 100, 100. Out-of-range `max_word_len` 0, 1, 9 and 255 clamp. |
| AC-T6 | Threshold (D-T33). `koch_pass_threshold(KOCH_KIND_CHAR, n) == ceil(0.9 n)` and `koch_pass_threshold(KOCH_KIND_WORD, n) == ceil(0.8 n)` for n 1..100, computed by an independent integer reference in the test. Char: 50 -> 45, 10 -> 9, 100 -> 90. Word: 10 -> 8, 11 -> 9, 15 -> 12, 50 -> 40, 100 -> 80. n = 0 gives 0 and n = 255 gives 230 (char) and 204 (word). An unknown kind (2 and 255) gives the char value. |
| AC-T7 | Item mix. The test makes 10 000 items for each of 5 seeds. At character levels 0, 1, 30 and 61, the new character share is 45..55 %. Each older character appears. Level 0 gives K and M at 45..55 % each. Word items have the level length. They use only the first `koch_alphabet_count()` Koch characters, so never BT, SK or AR. |
| AC-T8 | Keyboard, for every count 2..43 given to `keyboard_reset()`. With `training_alphabet_count()` of a word level, the list has no prosign. The list is the learned set in keyboard order. The four group sizes follow section 8 (D-T27) in every range, not only the whole list. Every character is reachable with at most 3 selects, and with exactly the select count of section 8. `keyboard_depth()` never passes `KEYBOARD_DEPTH_MAX - 1`. Group 4 and 255 are unknown: size 0, no change. An empty group changes nothing. `keyboard_back()` restores the ranges in reverse order and returns false at the top. A pick returns to the top. |
| AC-T9 | Progress load. An erased page, a wrong magic, version 0 and 2, a bad CRC and a read failure give their status and level 0 everywhere. A valid record gives its levels, including 0xFFFF. Load never writes. |
| AC-T10 | Progress save. The written page equals the layout of 10.1. The magic is programmed last. A failure in the erase, the first write or the second write gives SAVE_FAILED and keeps the RAM levels. A power loss after any operation never leaves a valid record with wrong data. |
| AC-T11 | Advance and reset. Advance at 65534 gives 65535 and true. At 65535 it gives false and no change. Each (mode, wpm) changes only its own two bytes. Reset sets all 92 levels to 0 and saves. Unknown mode: level 0, no advance. |
| AC-T12 | Player timing. Speeds: 5, 20 and 50 WPM, and 20/10 and 50/5 Farnsworth. Texts: `E`, `T`, `K`, `5`, `0`, `PARIS`, a prosign and an 8-character word. Every mark and gap has the exact length of section 9.2. The request goes off on the call where `sidetone_ramp_calls` mark calls remain, at ramps 4, 6, 8 and 12 ms (D-T51). The fall enters ZERO_WAIT on the last mark call, or one call earlier only at 50 WPM and 12 ms. Busy clears on the call after the last mark. |
| AC-T13 | Player envelope. With the real `sidetone_service()` after each call, compare 0 is written on the last mark call of every element, for the speaker and the headphones. |
| AC-T14 | Player control. `player_start()` rejects length 0, length 9 and a character without a code, and then plays nothing. A start during a playback restarts from the first element. `player_stop()` clears busy, and the next calls change no player state. A disabled service reads no shared value except `player_is_enabled`. |
| AC-T15 | Tap mode (D-T28). A tap of `menu/back`, `prev`, `next` or `enter` gives its event at the debounced release. A hold gives only the long event at `BUTTONS_LONG_PRESS_MS` (long `enter` = 0x44), and nothing at the release. The edge case of D-T22 holds for `enter` too. No repeat in tap mode. Long events due in one poll come in the order `menu/back`, `enter`, `prev`, `next`. A hold that started before the switch gives no event, also an `enter` hold (the entry from the menu). `buttons_set_enter_enabled(false)` and `(true)` drop a long-pending `enter`. Off: `enter` gives its event at the press and never a long event (AC-K45), and all existing tap-off button tests pass unchanged. |
| AC-T16 | Engine flow. Fake tick: start -> GAP -> ITEM after `TRAINING_START_MS` -> answers -> RESULT -> GAP or RETRY or END with the exact delays of 11.2. One event per poll. |
| AC-T17 | Engine checks. Receiving: PARTIAL until the last character, then one whole-word check. Sending: a wrong character ends the attempt at once. Three wrong attempts give FAILED. A correct item after a wrong attempt does not count in the score. Characters out of phase ITEM give IGNORED and change nothing. Undo works only in ITEM. A held RESULT never ends. `training_hold_result(false)` in RESULT ends it at the next poll (D-T44, AC-T37). A phase change clears the hold. Sending: `TRAINING_CHAR_WORD_SPACE` after k accepted characters (k = 1 and k = length - 1) gives WRONG for attempts 1 and 2 and FAILED for the third, with `TRAINING_WRONG_MS` and `TRAINING_FAILED_MS`. The answer ends with it, the answer length is k + 1, and the item does not count in the score (D-T31). |
| AC-T18 | Engine finish. `training_pass_threshold()` is 45 at a character level, 8 at the first word level (10 words) and 80 at a final level of 100 words (D-T33). Score at threshold - 1 fails and keeps the level. Score at threshold passes, advances and saves. A failed save gives PASS_NOT_SAVED and the new level stays in RAM. A pass at 65535 gives PASS_TOP with no save. Shown levels follow D-T5. |
| AC-T19 | Receiving scenarios. Basic steps: enter the mode, play, pick a character with each of the four buttons, undo, step out. Replay with a long `enter` and with a tip closure of 800 ms. A short tip closure selects the `enter` run. A long `enter` in GAP, RESULT and END does nothing, except in the answer state of D-T44 (AC-T38). The `enter` that opens the mode gives no pick at its release. Results: three wrong attempts, pass, fail. Next session with `enter`. Leave with a short `menu/back` at END, and with a long `menu/back` in each phase. The player stops on every leave. Tap mode is off after every leave. |
| AC-T20 | Sending scenarios. Keyed input: a correct character, a wrong character, an unknown pattern, an overflow, a word. Events in RESULT and GAP are dropped. A character that starts in a delay is dropped up to its CHAR_GAP, also after the delay ends (D-T15). An overflow uses no attempt (D-T16). The blank GAP shows also for a repeated item. END stops the keyer and gives P3.2 back. Next session with `enter`. Leave with a long `menu/back` in each phase. |
| AC-T21 | Exclusive sidetone users. In every menu scenario of AC-T19, AC-T20 and the QA random walk, the fake keyer and the fake player never run at the same time. |
| AC-T22 | Menu. Receiving and Sending items open their screens. `Reset Statistics` Yes: stored gives `Statistics reset`, failed gives `Not saved`. The placeholder screen is gone. `main.c` calls `progress_load()` after `settings_load()`. |
| AC-T23 | UI. V-90 to V-127 of `ui-ux.md` section 9.4 pass, with the fakes and the fixture of section 15.2. |
| AC-T24 | ISR. `check_asm.sh` R6 and R7 pass on the build. The self-test passes with the new cases. ISR times within section 14 with the named paths. |
| AC-T25 | Memory within section 14 with the full report. |
| AC-T27 | Change D-T27/D-T28. Memory within the T11 budget of section 14.2, with the before and after report. `check_asm.sh` passes. The revised and new V-vectors of task D1 pass. The labels meet LC-1 to LC-7 (section 12.2). A host test checks the button-to-run mapping for all four buttons. |
| AC-T28 | Change D-T30/D-T31, through the menu with the fake keyer. (1) Retry screen: after a wrong character, an unknown pattern (`*`) and a word-space error, with `Show CW Code` `On` and `Off`, a character item and a word item: at RETRY, rows 5 and 7 are off, the status is `Try 2 of 3` (then `Try 3 of 3`), a word item has the bar under its first character, a character item has no bar. The first DIT after the retry draws its mark at x 2. During RESULT, row 7 keeps the marks of the keyed character. (2) Word space: in a word item, a WORD_GAP right after the PARTIAL CHAR_GAP of character k (k = 1 and k = length - 1) gives the word-space result of `ui-ux.md` 5.14 with `TRAINING_WRONG_MS`. Three in a row give FAILED with row 5 showing the code of item character k + 1. The retry is the whole item and the score does not count it. (3) No effect, with no status, no attempt and no redraw: a WORD_GAP before the first character of the item (also after a retry), after the last character, after a wrong character, in the start pause, RESULT and GAP, after OVERFLOW (with the drop flag set, and after the CHAR_GAP that clears it), after a character dropped by D-T15, and after a DIT that follows the PARTIAL CHAR_GAP. A WORD_GAP in a character session. (4) CHAR_GAP (PARTIAL) and WORD_GAP in one poll give the wrong attempt. (5) The revised and new V-vectors of task D2 pass. (6) Memory within the T12 budget of section 14.2, with the before and after report. `check_asm.sh` passes, and no ISR file changes. |
| AC-T29 | Change D-T33. (1) AC-T6 and AC-T18 as revised. (2) Through the menu: a Receiving and a Sending word session of 10 items with 8 first-attempt correct pass (`Passed`, `New level`, progress saved), with 7 fail (`Not passed, need 8`, `Repeat level`, no EEPROM write). A character session with 44 of 50 still fails (`need 45`). A final level of 100 words with 79 fails (`need 80`) and with 80 passes. (3) The revised and new V-vectors of task D3 (`ui-ux.md` V-121, V-136 and any other) pass. (4) Memory within the T13 budget of section 14.2, with the before and after report. `check_asm.sh` passes. |
| AC-T30 | Selection engine (D-T36), `test_training.c`. (1) `training_prepare()` with stored levels 0, 1, 17, 62 and 65535 gives phase SELECT and selected = earned. An unknown mode (2, 255) acts as RECEIVING. Prepare does no IAP erase and no IAP write. In SELECT, `training_poll()` gives NONE at any tick, `training_add_char()` gives IGNORED and `training_undo_char()` gives false. (2) From earned E = 19: 19 down steps reach 0 and each returns true. The next down step returns false and changes nothing. Then 19 up steps reach 19, and the next up step returns false. With E = 0 both directions return false. With E = 65535 an up step at 65535 returns false. In GAP, ITEM, RESULT and IDLE a step returns false and keeps the selection. In END a step acts (revised by AC-T40 (1): no step in END). (3) `training_start()` from SELECT and from END runs at the selected level: `training_level()`, the kind, the item count and the threshold of that level (index 0: 50 items, threshold 45. Index 2: 10 words, threshold 8). (4) `training_new_shown_level()` equals `koch_shown_level(training_selected_level())`. `koch_shown_level()` gives 1 for 0, 65534 for 65533, and 65535 for 65534 and 65535. |
| AC-T31 | Finish and replay (D-T36), `test_training.c`. (1) Pass at the earned level E: outcome PASS, one save, stored level E + 1, selected E + 1. (2) Earned 19, pass at index 4: outcome PASS_REPLAY, no IAP erase, no IAP write, record bytes unchanged, earned 19, selected 5, and up steps reach 19. (3) Fail at index 4 with earned 19, and fail at the earned level: outcome FAIL, no IAP write, selected = session level. (4) Pass at 65535 with earned 65535: PASS_TOP, no write, selected 65535. (5) Pass at E with a failed save: PASS_NOT_SAVED, earned E + 1 in RAM, selected E + 1. (6) Pass at E - 1: PASS_REPLAY, selected = E. (7) Random walk of at least 1000 sessions: prepare, steps, start, pass or fail. After every call, 0 <= selected <= earned. The stored record changes only after a pass at the earned level. |
| AC-T32 | Receiving with the selector, through the menu. (1) The entry shows the start screen of `ui-ux.md` (task D4). No player start, no keyboard drawing. Tap mode is off: a `prev` hold gives one step at the press and steps at 400 ms and every 80 ms after it. The `enter` press that opened the mode gives no start at its release, and a hold of it gives nothing. (2) `prev` and `next`, press and repeat, step the level and redraw only the rows of `training_screen_draw_select()`. All other LCD pages stay bit-identical. At a limit a press or a repeat redraws nothing. Long `prev`, long `next` and long `enter` do nothing. (3) `enter` and a tip closure start a session at the selected level: the header level and the session kind follow the selection. In ITEM, tap mode is on (a `prev` tap selects its run at the release). (4) At END, tap mode is off. The preselection follows AC-T31. `prev` and `next` step with repeats. `enter` starts the next session at the selected level. A short `menu/back` leaves at the press. Revised by AC-T44: no step at END, and `enter` opens the start screen. (5) A `menu/back` press leaves from SELECT and from END. The long event of the same hold then does nothing on the main menu. After every leave, tap mode is off, the player is stopped, and the main menu shows the cursor on `Receiving`. (6) Hold a button through the END event. It gives no event. After a release and a new press, it acts. (7) A start from SELECT leaves page 0 clean. A start from END redraws it (revised by D-T47: no start from END). |
| AC-T33 | Sending with the selector, through the menu. (1) The entry shows the start screen. The fake keyer does not start, and `enter` stays enabled. (2) Steps as AC-T32 (2). (3) `enter` and a tip closure start the keyer once with the stored values and a session at the selected level. `enter` is disabled during the session. (4) At END: steps, `enter` starts the next session, `menu/back` leaves. Revised by AC-T44: no step at END, and `enter` opens the start screen. (5) A leave from SELECT or END calls no `keyer_stop()` and does not change the `enter` state. A long `menu/back` leave from GAP, ITEM or RESULT stops the keyer once and gives P3.2 back. (6) AC-T21 still holds: the fake keyer and the fake player never run at the same time. |
| AC-T34 | Main menu level (D-T41). The `Receiving` row shows `L<n>` of the stored level at `RX Speed`. The `Sending` row shows it at `TX Speed`. Column and video follow `ui-ux.md` (task D4), inverted on the selected row. Stored levels 0, 11, 65534 and 65535 show `L1`, `L12`, `L65535` and `L65535`. After a `RX Speed` change, the main menu shows the level of the new speed. After a pass at the earned level and a leave, the menu shows the new level. After a replay pass it does not change. `Free Input` and `Settings` rows are bit-identical to the baseline. |
| AC-T35 | UI vectors. The vectors of task D4 pass: V-01, V-19, V-105 to V-108, V-121, V-136 and V-137 to V-151. V-90 to V-136 use the new `RX()` and `TX()` entry through the start screen. QA golden LCD dumps cover three screens. Start screen: both modes, L1, a character level, a word level, a final level, the limits with and without `<` and `>`. End screen with the selector: each outcome, PASS_REPLAY included (revised by AC-T43: no selector). Main menu rows. |
| AC-T36 | Change D-T35 to D-T41: memory within the T14 budget of section 14.2, with the before and after report and the named deepest chain. `check_asm.sh` passes. No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c` or `firmware/drivers/`. |
| AC-T37 | Engine hold (D-T44), `test_training.c`. (1) Receiving item with three wrong attempts, then `training_hold_result(true)`. Poll at every 1000 ms step up to 70 000 ms after the check. This passes one 16-bit tick wrap. Each poll gives NONE, and the phase stays RESULT. (2) Then `training_hold_result(false)` at tick P. If items remain, the poll at P gives GAP, and the next item comes `TRAINING_RECEIVING_GAP_MS` after P. On the last item, the poll at P gives END with the outcome of 11.4, and the FAILED item does not count in the score. (3) `training_hold_result(false)` in RESULT with the hold off also ends the RESULT at the next poll: after CORRECT (GAP before `TRAINING_CORRECT_MS`) and after WRONG (RETRY before `TRAINING_WRONG_MS`). (4) In SELECT, GAP, ITEM, END and IDLE, both calls change nothing (phase, events and timing). (5) Hold on in one RESULT, then a phase change: the next RESULT runs its normal delay. (6) The Sending FAILED test stays unchanged: GAP exactly at `TRAINING_FAILED_MS`, not one tick before. |
| AC-T38 | Receiving answer state (D-T44), `test_receiving.c`, with V-170 and the revised V-99, V-121 and V-136 of task D5, through the menu with the fake player. (1) After the third wrong attempt: status `Wrong. The answer is:`, the answer on the item line, one new `player_start()` of the item. (2) After `fake_player_finish()` and also 70 000 ms later, the phase is RESULT and the screen is unchanged. (3) Row 7 shows only `Next` in the `enter` field (position of `ui-ux.md` UX-64). The other three label fields are blank. The key bar segments are unchanged. (4) `menu/back`, `prev` and `next` taps, long `prev` and long `next` change nothing: no phase change, no LCD page dirty, no player call, no answer change. (5) A long `enter` starts the player once more with the item. A tip closure of 800 ms does the same. Both act during the playback and after its end. The screen does not change. (6) An `enter` tap during the playback stops the player at the tap. The next poll gives the blank moment: rows 1-5 off, the header shows the next item number, row 7 shows the labels of the whole set. The next item comes after `TRAINING_RECEIVING_GAP_MS`. The same after the playback end, and with a short tip closure. (7) On the last item, row 7 shows `Finish`. An `enter` tap gives the end screen at the next poll, with tap mode off, and the score does not count the item. (8) A long `menu/back` in the answer state leaves: the player is stopped, tap mode is off, and the main menu shows. |
| AC-T39 | Change D-T44: memory within the T15 budget of section 14.2, with the before and after report and the deepest chain by name. `check_asm.sh` passes. No change in `sending.c`, `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c` or `firmware/drivers/`. All Sending tests pass with no change. |
| AC-T40 | Engine (D-T46), `test_training.c`. (1) In END after each outcome (FAIL, PASS, PASS_NOT_SAVED, PASS_TOP, PASS_REPLAY), `training_select_step(true)` and `training_select_step(false)` return false. The selected level, the phase and the outcome do not change. (2) Then `training_reopen_select()` returns true, and the phase is SELECT. The selected level is the preselection of 11.4. After a pass at the earned level E (also PASS_NOT_SAVED), it is E + 1. After a replay pass at index 4 with earned 19, it is 5. After a fail, it is the session level. After PASS_TOP, it is 65535. The earned level does not change. No IAP command comes. (3) After the call, the steps act inside 0..earned with the limits of AC-T30 (2). `training_start()` then starts at the selected level. In this SELECT, `training_poll()` gives NONE, `training_add_char()` gives IGNORED and `training_undo_char()` gives false. (4) A second call returns false. In IDLE, SELECT, GAP, ITEM and RESULT (hold on and hold off), the call returns false and changes nothing: the phase, the selected level, and the events and times of the next polls equal a run without the call. (5) The random walk of AC-T31 (7) calls `training_reopen_select()` after each session. It checks the invariant after every call, also after the reopen. The steps after the reopen act. |
| AC-T41 | Start screen (D-T45, SL-2a to SL-2c, SL-8, SL-9), through the menu, both modes. (1) The layout of `ui-ux.md` 5.16.1 (task D6). Row 0: the header of SL-6. Row 1: the selector with the markers of SL-1. Row 2: the label. Rows 3 and 4: the big line at y 24 in the 8 x 16 font. Row 5: see (3) and (4). Row 7: the `Start` band. Row 6 is blank. (2) Levels: L1, a character level (L20, `J`), the AR level with each `Prosigns` value, and the level of `,`. Also a word level, a final word level, and the limits with and without `<` and `>`. (3) Sending row 5: the centered code of the new character. L1: the codes of K and M as one group with the D6 gap. Word levels: blank. `Show CW Code` On and Off give the same pixels. (4) Receiving: row 5 is blank at every level of (2). (5) The widest cases of SL-9 keep the pixel limits. All texts are ASCII 0x20-0x7E. (6) A word session of 5 characters, then the start screen at a character level: the big character is centered at `x = 64 - 4 m`. A character session, then the start screen at L1: K and M at the D6 position. So the start screen does not use the item length of the last session (SL-8). (7) The revised and new V-vectors of task D6 for the start screen pass. |
| AC-T42 | Steps on the start screen (SL-4). (1) A step that changes the level makes pages 0-5 dirty. Pages 6 and 7 stay bit-identical. (2) Step from the earned level down to L1 and up again. After every step, rows 0-7 equal the start screen of a full `menu_render()` at the same level. The walk crosses a change of kind (L2 and L3). In Sending, it also crosses a change from a level with a code group to a word level. (3) A press or a repeat at a limit makes no page dirty. |
| AC-T43 | End screen (SL-7), both modes, for each outcome: PASS, PASS_NOT_SAVED, PASS_REPLAY, PASS_TOP and FAIL. Row 0 shows the header of the session that ended. Rows 1-3 follow SL-7. Rows 4-6 are blank. Row 7 shows the band with the D6 label. No selector, no description, no code group. The revised V-vectors of task D6 for the end screen pass. |
| AC-T44 | End screen controls (D-T45 (4), D-T47 (4), SL-10), through the menu, both modes. (1) `prev` and `next` presses, a hold of 2000 ms of each (repeats and the long event), and the ring do nothing: no dirty page, no change of phase or selected level. (2) An `enter` press, and also a tip closure, shows the start screen of AC-T41 at the preselected level. All pages 0-7 are redrawn. The header shows the selected level and `1/<n>`. Pass at the earned level: the new earned level, no `>`. Fail: the same level. Replay pass: the session level + 1, with `>`. PASS_TOP: `L65535 of 65535`. PASS_NOT_SAVED: the new level from RAM. (3) No session starts at that press. Receiving: no player start, and tap mode stays off. Sending: no keyer start, and `enter` stays enabled. The release of the press gives no event. A hold of 2000 ms gives no event. (4) A second `enter` press starts the session at the selected level, and page 0 is not redrawn. Receiving: tap mode is on. Sending: the keyer starts once, and `enter` is disabled. (5) A step on that start screen before the start changes the session level. (6) A `menu/back` press on the end screen and on that start screen opens the main menu with the cursor on the mode item. Sending calls no `keyer_stop()` at that leave. The next entry preselects the earned level. |
| AC-T45 | Buttons across the switches (section 12.6), both modes. (1) Hold `prev` or `next` from the last RESULT across END and across the `enter` that opens the start screen. No step and no dirty page come until the release. A new press then steps once (B-1). (2) Press and hold `next` in END, then press `enter`. On the start screen, the repeats step the selector (B-3). (3) Receiving: the start press from the reopened start screen gives no pick at its release and no replay at 800 ms (B-4). (4) Sending: the keyer runs only in GAP, ITEM and RESULT. A leave from the reopened start screen stops no keyer (B-5). AC-T21 holds. |
| AC-T46 | Code helpers (D-T47 (1) and (2)). (1) Every Sending test of rows 5 and 7 (V-110 to V-135, AC-T28) passes with no change of its expected values. (2) `sending.c` has no `tx_draw_mark()`, `tx_draw_answer_code()`, `tx_mark_x`, `tx_shift` and no mark width constant. `training_screen.c` holds the only mark drawing code. (3) For every Koch character, `training_screen_draw_code_group(morse_encode(c), MORSE_PATTERN_EMPTY)` draws the marks that the test computes from `ui-ux.md` 5.13.3. With a second pattern, the group is centered with the D6 gap. `training_screen_draw_code_mark()` returns x + 5 after a dit and x + 9 after a dah. (4) `training_screen_draw_item_text()` gives the same pixels as before for items of 1 to 8 characters, prosigns included. |
| AC-T47 | Change D-T45 to D-T47: memory within the T16 budget of section 14.2, with the before and after report of each part and the deepest chain by name. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c`, `koch.c`, `koch.h`, `progress.c`, `progress.h` or `firmware/drivers/`. In-session tests of both modes pass with no change of their expected values. |
| AC-T48 | Unlimited attempts (D-T53), `test_training.c`, both modes. (1) With `true`: 300 wrong answers in a row each give WRONG, and each RESULT ends with RETRY after `TRAINING_WRONG_MS`. `training_wrong_attempts()` reads 1, 2, ..., 255 and then stays 255. No FAILED comes. (2) Then a correct answer gives CORRECT, and the score does not change. (3) With `false`: AC-T17 holds with no change, and the counter never goes above 3. (4) `training_has_unlimited_attempts()` returns the value of `training_prepare()`. `training_start()` and `training_reopen_select()` keep it. |
| AC-T49 | Level logic (D-T58), `test_training.c`. For one scripted list of first-attempt results, run the same session with `false` and with `true`. Each item that is not correct on the first attempt gets a retry that is correct, or a skip. The score, the outcome, the stored level and the IAP erase and write counts are equal in both runs. Cases: a character level and a word level, at threshold - 1 (FAIL) and at threshold (PASS), and a replay below the earned level (PASS_REPLAY). |
| AC-T50 | Skip in the engine (D-T54, D-T55), `test_training.c`, both modes. (1) ITEM with an empty answer and with a partial answer: FAILED, phase RESULT, `training_last_check()` FAILED, `training_is_skipped()` true, answer unchanged, score and wrong attempts unchanged. The RESULT ends after `TRAINING_FAILED_MS` with GAP, or with END on the last item. (2) RESULT after WRONG (a wrong character, and in Sending a word space): the answer loses its last character, the rest as (1). The new RESULT starts at the tick of the skip. (3) IDLE, SELECT, GAP, END, RESULT after CORRECT and RESULT after FAILED (also a second skip): IGNORED. No accessor changes, and the fake tick shows no read. (4) The flag is false after the next ITEM, after `training_start()`, and after a FAILED from `training_add_char()`. (5) `training_hold_result(true)` after a skip holds the RESULT, and `false` ends it at the next poll (D-T44). (6) After every skip, `training_answer_length() < training_item_length()`. |
| AC-T51 | Receiving skip (D-T56), through the menu with the fake player, both attempt settings. (1) Long `next` in ITEM with no pick, with picks and inside an open group: `player_stop()`, then one `player_start()` of the item, the answer state, the status of ui-ux.md, row 7 with only the `enter` field. (2) Long `next` in RESULT after WRONG: the same. (3) An `enter` tap continues. The GAP shows the labels of the whole set. On the last item, row 7 shows `Finish`, and the tap shows the end screen. (4) Long `next` in GAP, in RESULT after CORRECT and in the answer state: no dirty page, no player call, no state change. (5) The V-vectors of task D7 for Receiving pass. |
| AC-T52 | Sending skip (D-T57), through the menu with the fake keyer, both attempt settings. (1) Cases: long `next` in ITEM with an empty answer and after accepted characters of a word. Also in RESULT after a wrong character and after a word space. Each case gives FAILED, the status and row 5 of ui-ux.md, and the bar under the failed position. (2) A half-keyed character at the skip: its later elements and its CHAR_GAP make no check, and the first character of the next item counts. (3) A skip with an empty pattern and no keying until the next item: the first character of the next item counts (the D-T57 refinement). (4) A `next` press and its repeats do nothing. Long `next` in GAP: nothing. (5) ASan and UBSan report no read outside the answer or item arrays. (6) The V-vectors of task D7 for Sending pass. |
| AC-T53 | Settings in the modes (D-T60), through the menu. `RX Attempts` set to unlimited changes only Receiving, and `TX Attempts` only Sending. Each mode reads its value once at the entry. The status line in ITEM after a wrong answer shows the `Try N` text of ui-ux.md with unlimited attempts, and `Try 2 of 3` or `Try 3 of 3` with 3 attempts. The cap of N follows ui-ux.md, also at a wrong counter of 255. |
| AC-T54 | Change D-T52 to D-T60: memory within the T17 budget of section 14.2, with the before and after report of each part and the deepest chain by name. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c`, `koch.c`, `koch.h`, `progress.c`, `progress.h` or `firmware/drivers/`. |
| AC-T55 | `TX Char Marker` in Sending (D-T63, D-T64), `test_sending.c`, through the menu with the fake keyer. (1) Amended by D-T69 (AC-T58): `Off`, word item: after each accepted character, the item rows (pages 3 and 4) hold the item text and no bar pixel. The text pixels are equal to those with `On`, without the bar. (2) `Off`, word item, RESULT after a wrong character, an unknown pattern (`*`), a word-space error, a third wrong attempt (3 attempts) and a skip in ITEM and in RESULT after WRONG: the item rows are equal to those with `On` in the same state, with the bar at the D-T59 (1) position. (3) `On` and `Off`: RESULT after CORRECT shows no bar. A character item shows no bar in every phase. (4) `On`: every existing Sending test passes with no change of its expected values. (5) Receiving screens are equal with `On` and `Off`. |
| AC-T56 | Setting read once (D-T64 (1), UX-49), through the menu. An edit of `TX Char Marker` in `Settings > Training` acts at the next entry to Sending. A `settings_set()` of id 15 during a session does not change the item rows until the next `sending_enter()`. A version 1 to 3 record gives the bar in ITEM. |
| AC-T57 | Change D-T63 to D-T65: memory within the T18 budget of section 14.2, with the before and after report of each part and the deepest chain by name. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. Only the files of 17.9.1 change, and the `tx_draw_item_line()` control flow matches the 17.9 sketch. |
| AC-T58 | Bar under the first character with `Off` (D-T69, D-T70), `test_sending.c`, through the menu with the fake keyer. (1) `Off`, word item, ITEM at an answer length of 0: the item rows (pages 3 and 4) are pixel-equal to those with `On` in the same state. This holds at the start of each item and at each RETRY. The RETRY cases are a wrong character, an unknown pattern, a word-space error and unlimited attempts. It also holds at the next item after a skip or a FAILED result. (2) `Off`: the first accepted character (PARTIAL) removes the bar, and no bar shows in ITEM until the next RETRY or item. (3) `Off`: elements of a half-keyed first character and an OVERFLOW at an answer length of 0 keep the bar under the first character. (4) The RESULT rows of AC-T55 (2) and (3) do not change. A character item shows no bar with `Off`, also at an answer length of 0. (5) `On`: every Sending test passes with no change of its expected values. Receiving screens are equal with `On` and `Off`. |
| AC-T59 | Change D-T69 and D-T70: memory within the T19 budget of section 14.2, with the before and after report and the size of each measured form. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. Only the files of 17.10.1 change. The `tx_draw_item_line()` control flow matches the 17.10 sketch or an allowed form of D-T70 (1). The comment above `tx_draw_item_line()` is the text of 17.10. |
| AC-T26 | `firmware/test.sh` and `firmware/build.sh` pass. All host tests pass under ASan and UBSan. No regression: existing tests change only as section 15.3 allows. |

## 17. Tasks

`c-embedded-developer` owns T0-T10. Each task ends with: `build.sh` passes with `check_asm.sh`, `test.sh` passes,
the memory table of section 14.2, the assumptions and the open device checks.

| Task | Content | Host tests | Depends on |
| --- | --- | --- | --- |
| T0 | Baseline. Measure section 4 again, with the deepest main-loop chain and the ISR frame and times from the `.asm`. | - | - |
| T1 | `morse_encode()`. | `test_morse_encode.c`: AC-T1. | T0 |
| T2 | `cw/timing` extraction, keyer change. | `test_timing.c`: AC-T2. All keyer tests unchanged. | T0 |
| T3 | `util/rng`, `koch/koch`, `koch/koch_item`, `koch/keyboard`. | `test_rng.c`, `test_koch.c`, `test_koch_keyboard.c`: AC-T3 to AC-T8. | T1 |
| T4 | `util/crc8` move, `progress`, EEPROM map, `stats_reset()` result, `fake_stats` change. | `test_progress.c`: AC-T9 to AC-T11. Changed settings tests (15.3). | T0 |
| T5 | Player, `player_service.h`, three-call ISR, `check_asm.sh` R6 and R7 with self-test cases, `llm.md` check (already updated by `architector`). | `test_player.c`: AC-T12 to AC-T14. Self-test: AC-T24. ISR times. | T1, T2 |
| T6 | Button tap mode. | `test_buttons_tap.c`: AC-T15. | T0 |
| T7 | Session engine. | `test_training.c`: AC-T16 to AC-T18. | T3, T4 |
| T8 | `training_screen`, Receiving mode, `fake_player`, `fake_koch_item`, `progress_fixture`. | `test_receiving.c`: AC-T19, V-90 to V-109 and V-120 of AC-T23. | T5, T6, T7 |
| T9 | Sending mode. | `test_sending.c`: AC-T20, V-110 to V-119 and V-121 of AC-T23. | T7, T8 (shared screen and fakes) |
| T10 | Menu wiring, placeholder removal, `main.c`, close-out report. | `test_menu_training.c`: AC-T21, AC-T22. Changed placeholder tests. AC-T25, AC-T26. | T8, T9 |

Then `qa-embedded` (Q1) verifies independently, `architector` reviews, and `technical-writer` writes the user manual
section for the two modes.

### 17.1 Change D-T27/D-T28: four-button Receiving keyboard

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D1 | `ui-ux-embedded-designer` | `ui-ux.md` changes: the four-run keyboard and the label rule within LC-1 to LC-7. The `enter` tap, the long `enter`, the end screen and the shared tip. Revised and new V-vectors. A new UX decision. | - |
| T11 | `c-embedded-developer` | Part A (done): `buttons` (D-T28), `keyboard` (section 8), the button-to-run mapping and the ITEM events, with their tests. Part B: labels and key bar segments of D-T29 and `ui-ux.md` 5.12.1, the end screen events, and the V-tests of AC-T23 for Receiving. Memory report. | Part A: -. Part B: D1, Part A |
| Q2 | `qa-embedded` | Independent verification of AC-T8, AC-T15, AC-T19, AC-T23 and AC-T27. Mutation and fault cases on tap `enter`, long `enter`, the mapping and the four-run split. | T11 |
| W2 | `technical-writer` | User manual: Receiving keyboard, replay, end screen, tip behavior. Tell the user to insert the plug before opening Receiving (R-T7). | `architector` approval |

### 17.2 Change D-T30/D-T31: Sending retry screen and word space

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D2 | `ui-ux-embedded-designer` | Delivered as UX-52, V-128 to V-134 and D-34. Review fixes F-1 to F-3 are open (below). `ui-ux.md` changes: the retry screen (5.13.1, 5.14), the word-space rule in 5.13.1 and 5.13.2 (WORD_GAP row), the word-space status text and RESULT look within WS-1 to WS-6, the revisions of UX-45 and UX-46, a new UX decision. Revised V-112, V-115 (state that its WORD_GAP comes before the first character of item 2, so nothing still happens) and V-116 (rows 5 and 7 off at the retry). New V-vectors from V-128: a word-space error at k = 1 and at k = length - 1, three word-space errors to FAILED, a WORD_GAP before the first character and after the last character, OVERFLOW then WORD_GAP, the retry screen with `Show CW Code` = `On`. | - |
| T12 | `c-embedded-developer` | Part A (can start now): `TRAINING_CHAR_WORD_SPACE` in `modes/training.h`. In `src/modes/sending.c`: the armed flag and the WORD_GAP row of section 12.3, the clear in `tx_start_session()`, and rows 5 and 7 off at RETRY. The engine case of AC-T17 in `test_training.c`. The behavior cases of AC-T28 (1), (3) and (4) in `test_sending.c`. Part B: in `training_screen_draw_status()` (`src/modes/training_screen.c`), the Sending RESULT branch shows `Wrong: pause too long` when the last answer character is `TRAINING_CHAR_WORD_SPACE`, else the current `Wrong: <text>`. No other RESULT change: the bar and row 5 already use the failed position (answer length - 1), and row 7 keeps its marks. Tests: V-112, V-113, V-115, V-116, V-121 (revised) and V-128 to V-132, V-134 and V-135 (after fix F-2) in `test_sending.c`. V-133 part A in `test_sending.c`, part B (real `keyer_service()`, 1199 and 1200 calls at 20/20, 4359 and 4360 calls at 20/10) in `test_keyer.c`, with no keyer code change. AC-T28 (2) and (5), and the existing tests that 15.3 lets change. Memory report (AC-T28 (6)). No change in `training.c`, the keyer, `keyer_service.h`, `sidetone.c` or Free Input. | Part A: -. Part B: D2, Part A |
| Q3 | `qa-embedded` | Independent verification of AC-T17 (Sending word space), AC-T20, AC-T23 and AC-T28. Mutation and fault cases: the armed flag replaced by an answer-length test (must fail the OVERFLOW case), the armed flag not cleared by a dropped event or a DIT, the WORD_GAP acting in RESULT, GAP or before the first character, row 7 cleared at RESULT instead of RETRY, row 5 or row 7 kept at RETRY, the status of a word space shown as a keyed character, a random walk of keyer events that checks the attempt count. | T12 |
| W3 | `technical-writer` | User manual, Sending: start the next character of a word within 5 units (a word space ends the attempt), a lower `TX Eff. Speed` gives more room, the retry screen. | `architector` approval |

Review of D2 (2026-10-07). The retry screen, the status text, the bar, row 5, row 7, the timing table of 5.13.1,
V-112, V-113, V-116, V-121 and V-128 to V-134 match D-T30 and D-T31. Open points of the designer: (1) yes, the
status code chooses `Wrong: pause too long` when the last answer character is `TRAINING_CHAR_WORD_SPACE`. (2) Yes,
row 5 shows the item character at answer length - 1, which is the character under the bar. (4) D-T31 stays: after
OVERFLOW, a WORD_GAP never counts (D-T16). (5) Yes, a WORD_GAP after the retry or in the next item does nothing.
(6) Accepted within the T12 flash budget.

The arming rule of D-T31 and the D2 rule "the attempt has a correct character and the item is not complete" differ
only after OVERFLOW. With the real keyer, CHAR_GAP comes at 2 dits and WORD_GAP at 5 units or more of the same
space, and a mark cancels both. So no DIT or DAH can come between a CHAR_GAP and the WORD_GAP of the same space, and
the last event before a WORD_GAP is always the CHAR_GAP of that space, or OVERFLOW. Fixes for `ui-ux.md`:

| ID | Fix |
| --- | --- |
| F-1 | Arming condition, in the same words in 5.13.1 (bullet "Pause too long" and bullet "A WORD_GAP does nothing"), 5.13.2 (WORD_GAP row) and UX-52 item (2): a WORD_GAP in Item counts when it ends the space right after a correct character that is not the last one of the item. Add to the "does nothing" list: after OVERFLOW (a lost event is a device fault, D-T16). |
| F-2 | 5.13.2, last bullet: remove "the dropped-character rule never drops it" and the "Proposed" text. Replace them with the decision: if the lost events held the CHAR_GAP, the drop flag is still set at the WORD_GAP, and the WORD_GAP is dropped with the rest of the character. If the CHAR_GAP came after OVERFLOW, the WORD_GAP of that space does nothing: the pause follows a lost character. New vector V-135, `TX("KMRSUAPTLOWI.", words, "KMRS")`. Run 1: `KEY("K")`, DIT, OVERFLOW, CHAR_GAP, WORD_GAP, then `KEY("MRS")`. Run 2: `KEY("K")`, DIT, OVERFLOW, WORD_GAP, then `KEY("M")` (dropped up to its CHAR_GAP), then `KEY("MRS")`. Both runs: `STATUS()` and `BAR(52)` up to the M that counts, no attempt, then `STATUS("Correct")`, and the score counts the item as first-attempt correct. Extend the global rule to V-135. |
| F-3 | 5.13.1, bullet "A WORD_GAP does nothing": "a later WORD_GAP falls in the result delay" is not always true. At a low `TX Eff. Speed` (20/5: 5 units are about 2669 ms), the WORD_GAP of the last space can come in the next item or in the retry, before its first character. Say: in the result delay, the blank moment, or the next attempt before its first correct character, it does nothing. |

### 17.3 Change D-T33: word pass rate 80 %

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D3 | `ui-ux-embedded-designer` | `ui-ux.md`: the 80 % rule for word sessions (5.15 and every 90 % statement), the end-screen example, the longest text (`Not passed, need 80` and `need 45`, 19 cells: `need 90` can no longer show), V-121 and a new word-session pass/fail vector (V-136). | - |
| T13 | `c-embedded-developer` | `inc/koch/koch.h` and `src/koch/koch.c`: `koch_pass_threshold(koch_kind_t kind, MEM_XDATA uint8_t item_count)` as section 5.6 and the rule of section 6. `src/modes/training.c` `training_start()`: `koch_pass_threshold(koch_kind(training_level_value), training_item_count_value)`. No other production change: the end screen already prints `training_pass_threshold()`. Tests: `test_koch.c` (AC-T6), `test_training.c` (AC-T18), `test_receiving.c` or `test_sending.c` (AC-T29 (2), V-136), the 15.3 changes. The clang-tidy finding `bugprone-easily-swappable-parameters` on the new signature, if any, stays as in D-T21: no suppression. Memory report. | D3 for the V-vectors only |
| Q4 | `qa-embedded` | Independent verification of AC-T6, AC-T18 and AC-T29. Mutation cases: the kind ignored, the kinds swapped, 0.8 rounded down, an unknown kind on the word rule, the old rule at final levels. | T13 |
| W4 | `technical-writer` | User manual: the pass rule (`docs/user_manual.md` line ~415: 45 of 50 characters, 8 of 10 words, 80 of 100 words, 80 % rounded up for words), and every other 90 % statement for words. | `architector` approval |

### 17.4 Change D-T35 to D-T41: level selection

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D4 | `ui-ux-embedded-designer` | Done, review `approved` (D-T42). `ui-ux.md` gets a new section after 5.15 for the start screen and the end screen with the selector. It gives the rows, the columns, the selector line and the `<` and `>` markers. It also gives the description texts, the `Start` band, the header in SELECT and END, and the PASS_REPLAY text. Main menu level column (5.2, 5.3). Control rows in 6.1, 6.8 and 6.9 (tap mode off on both selector screens, repeats). Revision of 5.15 (tap mode on the end screen, the level row) and of U-11. New UX decisions from UX-53. Revised and new V-vectors in 9.4, with the global rule for the entry (the start screen comes first). Device checks. All within SL-1 to SL-7 (section 5.11) and D-T41. | - |
| T14 | `c-embedded-developer` | Part A (can start now): `koch_shown_level()` in `koch.h` and `koch.c` (D-T37). `modes/training.h` and `src/modes/training.c` as section 5.10 and 11 (D-T36). In `receiving.c` and `sending.c`, only the call sites change: `training_prepare()` then `training_start()` at the places of the old `training_start()`. So the mode behavior stays as today and all existing scenario tests pass. Tests: AC-T30 and AC-T31 in `test_training.c`, `koch_shown_level()` cases in `test_koch.c`. Part B: the scope of section 17.4.1. Tests: AC-T32 to AC-T35 in `test_receiving.c`, `test_sending.c` and `test_menu_training.c`. Memory report (AC-T36), with the repeat cost of D-T39 named. No change in the ISR files, `buttons.c`, `keyer.c`, `player.c` or `firmware/drivers/`. | Part A: -. Part B: D4, Part A |
| Q5 | `qa-embedded` | Independent verification of AC-T30 to AC-T36 and AC-T26. Golden LCD dumps of AC-T35. Mutation and fault cases for the engine: a replay pass that saves or that advances the RAM level. `<` in place of `!=` in the finish test. Preselect = level after a pass, or level + 1 after a fail. A step that wraps, that passes the earned level, or that acts in GAP or ITEM. PASS_TOP not saturated. Cases for the modes: tap mode left on at END (no repeat), or off in ITEM. A stray event after the END switch. A held button across a phase switch. The keyer started at `sending_enter()`. `keyer_stop()` called by `sending_leave()` in SELECT. Cases for the menu: the level read at the effective speed or at the speed of the other mode. | T14 |
| W5 | `technical-writer` | Ready (T14 `approved`). `docs/user_manual.md`: remove "You cannot choose a level". Describe the start screen, the selector with auto-repeat and the description line. Describe the replay rule: a pass below the earned level keeps the stored level. Describe the preselection after a session, the end screen and the level in the main menu. Check every text that says a session starts at the mode entry. `docs/release_notes.md`: one entry for the change. | `architector` approval of T14 |

T14 Part A runs. T14 Part B can start (D4 `approved`, D-T42). It builds on Part A. If Part A changes an interface
of section 5, Part B stops and reports to `architector`.

#### 17.4.1 Scope of T14 Part B

| Area | Files | Content |
| --- | --- | --- |
| Shared screens | `inc/modes/training_screen.h`, `src/modes/training_screen.c` | `training_select_action_t` and `TRAINING_SELECT_*`. `training_screen_draw_start()`: rows 1-3 and 6 blank, selector row 4, description row 5, `Start` band row 7 (`ui-ux.md` 5.16.1). `training_screen_draw_select()`: rows 4 and 5 in full, and row 0 in SELECT only (SL-4, D-T42 (4)). `training_screen_select_input()` (D-T38, `ui-ux.md` 5.16.4). Selector line: `<`, two blanks, `L<s> of <e>`, two blanks, `>`, from column `floor((19 - len) / 2)`, markers by index (5.16.2). Description (5.16.3, SL-2). Header in SELECT (SL-6). End screen rows of SL-7, with one `Start` band helper for both screens. The texts `Next`, `New level L`, `Repeat level L` and `Top level L` go away. |
| Receiving | `src/modes/receiving.c` | Section 12.2 and D-T39: entry with `training_prepare()`, no tap mode call. `rx_start_session()` turns tap mode on. The END event turns it off. SELECT and END events go to `training_screen_select_input()`, also repeats. START from SELECT redraws rows 1-7 only, START from END also row 0. `receiving_render()` for SELECT and END. |
| Sending | `src/modes/sending.c` | Section 12.3 and D-T40: entry with `training_prepare()`, no keyer, no `buttons_set_enter_enabled()`. `tx_start_session()` unchanged apart from `training_start()`. SELECT and END events go to `training_screen_select_input()`. The same START redraw rule. `sending_render()` for SELECT and END. `sending_leave()` stops the keyer only in GAP, ITEM and RESULT. |
| Main menu | `src/menu/menu_render.c` | Section 12.5 and D-T41: `L<n>` right-aligned with its last character in column 22, in the label color, built in `value_text`. The compile-time mode check. |
| Test support | `Tests/support/training_harness.h` and helpers | `RX()`, `TX()`, `EARN()` and `OPEN()` of `ui-ux.md` 9.4: the entry passes the start screen with an `enter` press. Probes `LVL`, `DESC`, `STARTBTN`, `DIRTY`. |
| Tests | `test_receiving.c`, `test_sending.c`, `test_menu_training.c`, `test_menu.c` (V-01, V-19) | V-01, V-19, V-105 to V-108, V-121, V-136, V-137 to V-151. All of V-90 to V-136 through the new entry. The 15.3 changes. AC-T32 to AC-T35. |
| Report | - | AC-T36: the 14.2 table before and after, the flash per changed file, the repeat cost of D-T39, the deepest chain by name, `check_asm.sh` result. |

Not in Part B: any change of `training.h`, `training.c`, `koch.h` or `koch.c` beyond Part A, the ISR files,
`buttons.c`, `keyer.c`, `player.c` and `firmware/drivers/`. A need for such a change goes to `architector` first.

### 17.5 Change D-T44: Receiving waits for `enter` after the third wrong attempt

User decision 2026-10-15. Plan approved by the user. D5 done, review `approved` on 2026-10-15 (U-32). T15 Part A
runs. After Part A, T15 Part B can start.

Review of D5 (2026-10-15). `ui-ux.md` UX-64, 5.12.2, 5.14, 6.1, 6.4, 6.8, 6.10, 7, F-20, V-170, the revised V-99,
V-121 and V-136, and D-41 match D-T44. Notes for T15 Part B:

| ID | Note |
| --- | --- |
| N1 | V-170 has five runs. Run 1: the answer state and its no-op events. Run 2: a tap during the first playback. Run 3: the last item with `Finish`. Run 4: tip closures of 900 ms and 100 ms. Run 5: a long `menu/back` exit. AC-T38 also asks for a wait of 70 000 ms (one tick wrap). V-170 waits 10 s. Test both. |
| N2 | The blank moment and the end screen come at the tap tick. `harness_event()` runs `menu_handle()` and then `menu_poll()` at the same tick, so `training_hold_result(false)` must not change the phase start: duration 0 is enough. The GAP then starts at the tap tick, and the next item comes exactly 500 ms later (V-170: still blank at w + 499, item at w + 500). |
| N3 | Row 7 positions: `Next` at x 107 and `Finish` at x 97 are the existing right-alignment rule of the `enter` field (x = 127 - 5n). Use the code path of the `enter` label. No new position constant. |
| N4 | In the answer state, `rx_draw_labels()` runs only from the FAILED check (through `rx_draw_input()`). The GAP event draws the labels of the whole set again. Long `enter` and the no-op events draw nothing (V-170: no dirty page). |
| N5 | Three existing vectors change. In V-99, an `E` at w closes the answer state. In V-136, an `E` closes each Receiving answer state. V-121 also renders the answer state with `Next` and `Finish`. These are 15.3 changes, traced to D5. |
| N6 | V-170 Run 1 checks `stop()` in `PLOG` at the tap. Every `enter` tap in the answer state calls `player_stop()`. This includes a tap with the player idle (Run 3). |

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D5 | `ui-ux-embedded-designer` | Done, review `approved` (U-32). `ui-ux.md`: new decision UX-64. 5.12.2: a new state "Answer, waiting". 5.14: the row "Wrong, attempt 3, Receiving", the delay table, the timeline and the answer playback text. 6.8: the event column of the answer state. 7: the feedback rows. 6.10: the `TRAINING_FAILED_MS` row applies to Sending only. Row 7 of the answer state: the `enter` field position and alignment for `Next` and `Finish`, the other fields blank. New and revised V-vectors in 9.4 and a device check. All within D-T44. | - |
| T15 | `c-embedded-developer` | Done, final review `approved` (section 22.5). Part A: `src/modes/training.c` and the doc comments in `inc/modes/training.h` (D-T44 (2), section 5.10): `training_hold_result(false)` in RESULT clears the hold and sets the duration to 0. The `TRAINING_FAILED_MS` comment says Sending only. AC-T37 in `test_training.c`. Part B: `src/modes/receiving.c` as section 12.2 and D-T44: `rx_is_answer_shown()`, used also by `rx_draw_item_line()`. The poll call of `training_hold_result()` goes away. The GAP event calls `rx_draw_labels()`. `rx_draw_labels()` in the answer state. `rx_handle_answer()`. AC-T38 in `test_receiving.c`, the V-vectors of D5 and the 15.3 changes of developer files. Build with `build.sh`, run `test.sh` and `pre-commit run --files <changed files>`. Report AC-T39. | Part A: -. Part B: D5, Part A |
| Q6 | `qa-embedded` | Done, `approved`. Independent verification of AC-T17, AC-T19, AC-T26 and AC-T37 to AC-T39, and the 15.3 changes of the `test_qa_*` files. New cases in `test_qa_receiving.c`. Fault cases: (F1) An `enter` tap in the same poll as the playback end. (F2) A long `menu/back` in the answer state. (F3) A tip closure from a plug insertion in the answer state: it continues, as a tap. (F4) The `enter` tap that makes the third wrong pick does not also continue. (F5) A second `enter` tap in the blank moment does nothing. Mutation cases: (M1) `training_hold_result(false)` restarts `TRAINING_FAILED_MS`. (M2) The per-poll `training_hold_result(player_is_busy())` stays. (M3) The answer state has no FAILED test, so it acts after CORRECT or WRONG. (M4) The `enter` tap does not call `player_stop()`. (M5) No label redraw at GAP. (M6) `Next` and `Finish` swapped, or the last-item test off by one. (M7) Another event acts in the answer state. (M8) A long `enter` does nothing. | T15 |
| W6 | `technical-writer` | Manual and quick guide done, review `approved` (section 22.5). Release notes open. `docs/user_manual.md`: the result table row of the third wrong attempt, and the Receiving button text. Tell the user that `enter` continues and long `enter` plays the answer again. Describe `Next` and `Finish`. `docs/release_notes.md`: the new version section, after the user decides the version. | `architector` approval of T15 |

If Part A changes an interface of section 5, Part B stops and reports to `architector`. Not in T15: a change of
`sending.c`, `training_screen.c` (unless D5 needs it, then `architector` decides first), the ISR files,
`buttons.c`, `keyer.c`, `player.c` and `firmware/drivers/`.

### 17.6 Change D-T45 to D-T47: start screen with a big level description, split end screen

User decisions 2026-10-15. Plan `lucky-seeking-locket.md` approved by the user. D6 done, review `approved` on
2026-10-15 (D-T48). T16 Part A runs. T16 Part B is released: it builds on Part A. Q7 Part A (the QA test files) can
start now. The change is a MINOR behavior change: after the work, the coordinator asks
the user about the version (AGENTS.md).

Review of D6 (2026-10-15): `approved` (D-T48). Notes for T16 Part B:

| ID | Note |
| --- | --- |
| P1 | L1 code group. The private constant `SCREEN_CODE_CHAR_GAP` is 9 px. The first mark of M starts 9 px after the end of the last mark of K. `training_screen_draw_code_mark()` returns the end + 3, so the group code adds 6 to that value. V-137: dash 42-47, dot 51-52, dash 56-61, dash 71-76, dash 80-85. |
| P2 | Labels. `New chars` and `New char` go through `training_screen_draw_centered(2)`, so both start in column 8. One `MEM_CODE` text and an append of `s` is allowed. A word level clears row 2. |
| P3 | Probes in `Tests/support/training_harness.h`, as `ui-ux.md` 9.4 defines them: `LVL` in row 1, `LABEL`, `DESC(l, s)` and `CODE(p)`. In `CODE(p)`, a space is the 9 px gap. Also `OKBTN`, `STARTBTN`, `BLANK(r)` and `DIRTY`. |
| P4 | Developer tests: every V-vector that D6 revised, and V-171. Among them V-105 to V-108, V-118, V-121, V-136 and V-137 to V-151. V-151 walks every start screen from L1 to L65. |
| P5 | Revised by D-T49 (1): the `enter` on the end screen dirties only the pages that change. The next `enter` starts the session, and page 0 stays clean (V-105, V-146). |
| P6 | Revised by D-T49 (1): a step dirties only the pages that change, inside pages 0-5. A Receiving step never dirties page 5. |

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D6 | `ui-ux-embedded-designer` | Done, review `approved` (D-T48). `ui-ux.md` 5.15, 5.16.1 to 5.16.4, 6.1, 6.8, 6.9, 6.10 and 9.4, new decisions from UX-65. Start screen of D-T45: the selector in row 1 and the label texts of row 2 for each level kind. Also the big line for each level kind (L1 position of K and M), the Sending code row 5 and the L1 code gap. End screen: rows 1-3, rows 4-6 blank, the band label and its position. Controls of the end screen (D-T45 (4), section 12.6). The redraw budget of SL-4 and SL-10. Revised V-vectors: V-01, V-19, V-105 to V-108, V-121, V-136 and V-137 to V-151. Also every other vector with an end screen or a start screen. New V-vectors from V-171. Device checks. All within SL-1 to SL-10 and B-1 to B-6. A need outside these limits goes to `architector`. | - |
| T16 | `c-embedded-developer` | Done, final review `approved` after C1 and C6 (section 22.6). Part A: the engine and the helper move, with no visible change. Part B: the screens and the modes (section 17.6.1). | Part A: -. Part B: D6 review, Part A |
| Q7 | `qa-embedded` | Done, `approved` after C3 and C5 (section 22.6). Part A: update the `test_qa_*` files of section 15.3 to the contract, after the D6 review. Part B: independent verification of AC-T26 and AC-T40 to AC-T47 after T16 Part B. Golden pixel dumps of the new start screen and end screen in `test_qa_receiving_level_select.c`. Fault and mutation cases below. Verdict `approved`, `changes_requested` or `blocked`. | Part A: D6 review. Part B: T16 |
| W7 | `technical-writer` | Ready (T16 `approved`). `docs/user_manual.md` and `docs/quick_guide.md`. The start screen: the selector at the top, the big level text, and in Sending the CW code of the new character for every `Show CW Code` value. The end screen: score and result only. The two presses from the end screen: `enter` opens the start screen at the preselected level, and a second `enter` starts. Every text that says the end screen has a selector, or that `enter` there starts the next session. `docs/release_notes.md`: one entry, after the user decides the version. | `architector` approval of T16 |

Q7 fault cases:

| ID | Case |
| --- | --- |
| F1 | A tip closure on the end screen (paddle and straight key), and a plug insertion there: the start screen shows, no session starts. A second closure starts the session (R-T10). |
| F2 | `next` held in END, then `enter`: the repeats step on the start screen (B-3). |
| F3 | `prev` or `next` held from the last RESULT across END and across the reopen (B-1). |
| F4 | A long `menu/back` on the end screen and on the reopened start screen. |
| F5 | Sending: a leave from the reopened start screen. No `keyer_stop()`, the `enter` state stays. |
| F6 | PASS_NOT_SAVED: the end screen shows `Not saved`. The reopened start screen shows the new level from RAM. |
| F7 | PASS_TOP at index 65535: the reopened start screen shows `L65535 of 65535` with no `>`. |
| F8 | A leave from END and a new entry: the start screen shows the earned level, not the preselection. |
| F9 | Auto-repeat from L1 to the earned level and back on the start screen in Sending: every frame equals a full render (AC-T42). |

Q7 mutation cases:

| ID | Mutant |
| --- | --- |
| M1 | `training_select_step()` still acts in END. |
| M2 | `training_reopen_select()` resets the selected level to the earned level, or to the session level. |
| M3 | `training_reopen_select()` returns true in SELECT, so `enter` never starts. |
| M4 | The END `enter` returns START (the old behavior). |
| M5 | The reopen does not redraw row 0, so the header keeps the session that ended. |
| M6 | `training_screen_draw_end()` still calls `training_screen_draw_start()`. |
| M7 | The start screen big line uses `training_item_length()` of the last session. |
| M8 | The Sending code row follows `Show CW Code`. |
| M9 | Receiving shows the code row. |
| M10 | The L1 code group has no character gap, or it is not centered. |
| M11 | The code group centering is off by one pixel, so the Sending row 5 of FAILED changes. |
| M12 | The live mark of row 7 does not start at x 2, or its gap changes. |
| M13 | A step from a character level to a word level in Sending leaves the old code group in row 5. |
| M14 | A step redraws page 6 or 7. |

#### 17.6.1 Scope of T16

| Part | Area | Files | Content |
| --- | --- | --- | --- |
| A | Engine | `inc/modes/training.h`, `src/modes/training.c` | `bool training_reopen_select(void)` as section 5.10 and 11.2 (D-T46). `training_select_step()` keeps its END case in Part A, so every existing test passes. Tests: AC-T40 (2) to (4) in `test_training.c`. |
| A | Code helpers | `src/modes/training_screen_internal.h`, `src/modes/training_screen.c`, `src/modes/sending.c` | `training_screen_draw_code_mark()`, `training_screen_draw_code_group()` and `TRAINING_SCREEN_CODE_GROUP_ROW` (section 5.11). The mark code and constants leave `sending.c`. The static `screen_draw_big_text()`, used by `training_screen_draw_item_text()`. No pixel changes. Tests: AC-T46. All existing tests pass with no change. |
| A | Report | - | The 14.2 table before and after Part A. Part A target: at most +40 B flash, +0 B xdata. |
| B | Engine | `inc/modes/training.h`, `src/modes/training.c` | `training_select_step()` acts only in SELECT. The comments of `TRAINING_PHASE_END`, `training_start()` and `training_select_step()` as section 5.10. Tests: AC-T40 (1) and (5), and the 15.3 changes of `test_training.c`. |
| B | Shared screens | `inc/modes/training_screen.h`, `src/modes/training_screen.c` | `training_screen_draw_start()`, `training_screen_draw_select()`, `training_screen_draw_end()` and `training_screen_select_input()` as section 5.11, SL-1 to SL-10 and `ui-ux.md` (task D6). One static function for rows 1-5 of the start screen. One band helper with a label parameter. The doc comments of section 5.11. |
| B | Modes | `src/modes/receiving.c`, `src/modes/sending.c` | `receiving_handle()` and `sending_handle()` lose the `if (phase == TRAINING_PHASE_END)` header branch at START (D-T47 (4)). No other mode change: the END events, the leave paths and the render functions stay. |
| B | Test support | `Tests/support/training_harness.h` | The probes of 15.3 and of the D6 notation in `ui-ux.md` 9.4. |
| B | Tests | `test_training.c`, `test_receiving.c`, `test_sending.c`, `test_menu_training.c` | AC-T41 to AC-T45, the D6 V-vectors, and the 15.3 changes of developer files. |
| B | Report | - | AC-T47: the 14.2 table before and after, the flash per changed file, the deepest chain by name, the `check_asm.sh` result, the `pre-commit` result. A list of the `test_qa_*` tests that fail only for a 15.3 reason, each with its reason. |

Not in T16: a change of the ISR files, `buttons.c`, `keyer.c`, `player.c`, `koch`, `progress`, `menu` or
`firmware/drivers/`. T16 does not change `test_qa_*` files (D-T43 (4)). If Part A changes an interface of section 5,
Part B stops and reports to `architector`. If D6 needs a behavior outside SL-1 to SL-10 or B-1 to B-6, the designer
reports to `architector` first.

Exit rule. T16 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that the 15.3 changes cover can fail. Q7 Part A updates them. Q7 ends with `test.sh` passing in full.

### 17.7 Change D-T51: player early release follows the `Ramp` setting

User decision 2026-10-16 (plan `noble-bubbling-dahl.md`). The task split is in `sidetone_spec.md` section 24.5:
task R3 covers `player_shared.h`, the `player_service.h` comment, the `timing.h` checks of section 5.3 and the
revised AC-T12 in `test_player.c`. QA check 4 of `sidetone_spec.md` section 24.6 covers the player. No change in
`player.c`, `receiving.c`, `sending.c`, `training.c` or the session engine.

### 17.8 Change D-T52 to D-T60: unlimited attempts and the long `next` skip

User decisions 2026-11-02 (D-T52). Plan `harmonic-doodling-dragonfly.md` approved by the user. The settings and menu
part is in `menu_subsystem_spec.md` section 19. The level logic does not change (D-T58). This is a MINOR change (a
new function). After the work, the coordinator asks the user about the version (AGENTS.md). Proposal: MINOR.

D7 ran at the same time as this specification. Where this document needs a UI value of D7, it names "ui-ux.md (new
UX decisions for unlimited attempts and skip)". These values are UX-74 to UX-78 of `ui-ux.md` sections 5.19 and 5.20.

Review of D7 (2026-11-02): `approved` (D-T61). Notes for T17 Part C:

| ID | Note |
| --- | --- |
| N1 | Status after a skip (`training_screen_draw_status()`): in RESULT with FAILED and `training_is_skipped()`, Receiving shows `Skipped. The answer is:` and Sending shows `Skipped`. Two `MEM_CODE` texts. The existing centering gives columns 1 and 9. Test the skip flag before any read of `training_answer_text()[training_answer_length() - 1]`. |
| N2 | Retry status (ITEM, wrong attempts > 0): with `training_has_unlimited_attempts()`, `Try ` and then the number wrong + 1 for wrong attempts up to 98, else `Try 99+`. Use `training_screen_append_u16()` and a `MEM_CODE` text for `99+`. No new buffer. With 3 attempts, `Try N of 3` does not change. |
| N3 | `tx_draw_item_line()` (E-3): in RESULT, the bar moves back one slot only for WRONG and for a FAILED that is not a skip. After a skip, the bar slot is `training_answer_length()`. A character item has no bar, as before. |
| N4 | `tx_draw_input()`: after a skip, row 5 is `training_screen_draw_code_group(morse_encode(training_item_text()[training_answer_length()]), MORSE_PATTERN_EMPTY)`, for each `Show CW Code` value. The skip path does not clear row 7. |
| N5 | Receiving: in V-200 Run 1, the `PLOG` at the skip has `stop()` and then `play("K")`. The player was already stopped at the WRONG check, but the shared FAILED helper calls `player_stop()` first (D-T56). The vector lists only `play("K")`. The extra `stop()` follows the contract and is accepted. |
| N6 | Menu (`menu_subsystem_spec.md` 19.5): `menu_attempt_texts[2] = {"3", "Unlimited"}`. Items `{"RX Attempts", NULL, menu_attempt_texts, MENU_KIND_CHOICE, SETTINGS_ID_RX_UNLIMITED, 9U}` and the same for `TX Attempts` with `SETTINGS_ID_TX_UNLIMITED`. `Max Word Length` keeps fw 1 and `Show CW Code` keeps fw 3. `Unlimited` fits `VALUE_TEXT_SIZE` (12). |
| N7 | V-119: the setup has no long `next`. Implement the vector as its setup says. The skip is V-202 (editorial note E-1 of D-T61). |
| N8 | Developer vectors of Part C: V-192 to V-206 and the changed V-02, V-20, V-21, V-80, V-96, V-119 and V-182. Q8 Part A changes the `test_qa_*` files. |

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D7 | `ui-ux-embedded-designer` | Runs. `ui-ux.md`: new UX decisions for unlimited attempts and skip. (1) The `Training` item in `Settings`, and the labels, choice texts and field widths of the `Settings > Training` list (5.3). (2) The status text of a skip in Receiving and in Sending. (3) Sending row 5 after a skip: the code of the next expected character or of the rest of the word. Also row 7 after a skip. (4) The `Try N` text and the cap of N with unlimited attempts. (5) Control tables 6.8 and 6.9: the long `next` (revises U-18 and U-20). (6) Feedback rows (7), new and revised V-vectors (9.4) for both modes and the menu, and device checks. All within D-T53 to D-T59. A need outside these limits goes to `architector`. | - |
| T17 | `c-embedded-developer` | Part A: settings (`menu_subsystem_spec.md` 19.2 to 19.4). Part B: the engine and the two `training_prepare()` calls (5.10, 11, D-T53 to D-T55, D-T60). Part C: the menu node, the two mode skips and the screen (`menu_subsystem_spec.md` 19.5, 12.2, 12.3, D-T56, D-T57, D-T59). Scope: 17.8.1. | Part A: -. Part B: Part A. Part C: D7 review, Part B |
| Q8 | `qa-embedded` | Part A: update the `test_qa_*` files of 15.3 to the contract, after T17 Part B (signature) and after the D7 review (texts and menu indexes). Part B: independent verification of AC-T26, AC-T48 to AC-T54 and `menu_subsystem_spec.md` AC-M13 to AC-M21 after T17 Part C. Fault and mutation cases below. Verdict `approved`, `changes_requested` or `blocked`. | Part A: T17 Part B, D7 review. Part B: T17 Part C |
| W8 | `technical-writer` | `docs/user_manual.md` and `docs/quick_guide.md`. Describe the `Settings > Training` list with `RX Attempts` and `TX Attempts`. Give the new place of `Max Word Length` and `Show CW Code`. Describe the retries with unlimited attempts, and the long `next` skip in both modes with its result. Say that a retry or a skip gives no point, so a level still needs answers that are correct on the first attempt. `docs/release_notes.md`: one entry, after the user decides the version. | `architector` approval of T17 |

Q8 fault cases:

| ID | Case |
| --- | --- |
| F1 | Both modes: a `next` press that starts in RESULT after CORRECT and reaches 800 ms in the next ITEM. The next item is skipped (D-T54 (7)). |
| F2 | Sending: a skip while the paddle keys a character, with the CHAR_GAP before, at and after the skip in the same poll. |
| F3 | Both modes: a skip on the last item. The end screen shows the score without that item. |
| F4 | Both modes: a skip, then a long `menu/back`. The mode leaves with the normal leave calls. No level changes. |
| F5 | Unlimited attempts: 300 wrong attempts, then a correct answer. No point. The `Try N` text stays at its cap. |
| F6 | Receiving: a long `next` at the tick where the WRONG delay ends. The skip acts on the phase that the engine has at the call. One playback of the answer only. |
| F7 | Sending: a long `next` and a keyer CHAR_GAP in the same main loop pass, in both orders. The state after both is valid, and no attempt is lost or added. |
| F8 | Settings: a version 3 record with every flag value loads with both training flags 0. A Settings exit with no edit step writes nothing. |
| F9 | Settings: a power loss after each operation of a version 4 save never leaves a valid record with wrong data. |

Q8 mutation cases:

| ID | Mutant |
| --- | --- |
| M1 | The wrong counter wraps at 255. |
| M2 | Unlimited attempts still give FAILED at the third wrong attempt. |
| M3 | A skip adds to the score, or adds to the wrong counter. |
| M4 | The skip flag is not cleared at a new item, or at `training_start()`. |
| M5 | A skip after WRONG keeps the rejected character, so Sending row 5 shows the wrong position. |
| M6 | A skip acts in GAP, or in RESULT after CORRECT or FAILED. |
| M7 | Sending sets the drop flag at each skip. |
| M8 | Sending does not empty the pattern at a skip. |
| M9 | The Receiving skip does not call `keyboard_top()`. |
| M10 | `training_start()` resets the unlimited value, or a mode reads the setting of the other mode. |
| M11 | The CRC position of versions 1 to 3 and of version 4 are swapped. |
| M12 | Bits 2-7 of the training flags byte stay after a load. |
| M13 | An item of `Settings > Training` edits the wrong id. |
| M14 | An IGNORED skip reads the tick or changes a state. |

#### 17.8.1 Scope of T17

| Part | Area | Files | Content |
| --- | --- | --- | --- |
| A | Settings | `inc/settings/settings.h`, `src/settings/settings.c` | `menu_subsystem_spec.md` 19.2 to 19.4. Tests: AC-M13 to AC-M18 in the settings test files. Part A target: at most +150 B flash, +2 B xdata. |
| B | Engine | `inc/modes/training.h`, `src/modes/training.c` | 5.10, 11.1 to 11.3, D-T53 to D-T55. The comments of `TRAINING_CHECK_WRONG`, `TRAINING_CHECK_FAILED`, `TRAINING_CHECK_IGNORED`, `training_prepare()` and `training_wrong_attempts()` as 5.10. Tests: AC-T48 to AC-T50 in `test_training.c`. |
| B | Mode entry | `src/modes/receiving.c`, `src/modes/sending.c` | Read the attempt setting once, store it with plain stores in a `static MEM_XDATA bool`, give it to `training_prepare()` (D-T60). No other mode change in Part B. Tests: the 15.3 signature changes of developer files. |
| C | Menu | `src/menu/menu_tree.c`, `src/menu/menu_internal.h`, `inc/menu/menu.h` | `menu_subsystem_spec.md` 19.5, with the labels, texts and widths of D7. Tests: AC-M19 and AC-M20. |
| C | Modes | `src/modes/receiving.c`, `src/modes/sending.c` | 12.2, 12.3, D-T56, D-T57. One static FAILED helper in `receiving.c`. |
| C | Shared screen | `src/modes/training_screen.c` | The skip status and the `Try N` text of D7 (D-T59 (2)). The Sending failed position rule of D-T59 (1) in `training_screen_draw_status()`, `tx_draw_input()` and `tx_draw_item_line()`. |
| C | Tests | `test_receiving.c`, `test_sending.c`, `test_menu_training.c`, the menu test files, `Tests/support/training_harness.h` | AC-T51 to AC-T53, the D7 V-vectors, the 15.3 changes of developer files. |
| C | Report | - | AC-T54 and `menu_subsystem_spec.md` AC-M21: the 14.2 table before and after each part, the flash per changed file, the deepest chain by name, the `check_asm.sh` result, the `pre-commit` result. A list of the `test_qa_*` tests that fail only for a 15.3 reason, each with its reason. |

Not in T17: a change of the ISR files, `buttons.c`, `keyer.c`, `player.c`, `koch`, `progress`, `eeprom` or
`firmware/drivers/`. T17 does not change `test_qa_*` files (D-T43 (4)). If Part B changes an interface of section
5.10, Part C stops and reports to `architector`. If D7 needs a behavior outside D-T53 to D-T59, the designer reports
to `architector` first.

Exit rule. T17 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that the 15.3 changes cover can fail. Q8 Part A updates them. Q8 ends with `test.sh` passing in full.

### 17.9 Change D-T63 to D-T65: `TX Char Marker` setting

User decisions 2026-11-03 (D-T63). Plan `glowing-inventing-horizon.md` approved by the user. The settings and menu
part is in `menu_subsystem_spec.md` section 20. Receiving, the engine and the level logic do not change. This is a
new function in the open version 0.1.3. After the work, the coordinator asks the user about the version
(AGENTS.md). Proposal: keep 0.1.3, because 0.1.3 is not released.

Amended by D-T69 and D-T70 (2026-11-04): the ITEM row of the behavior table below and the ITEM branch of the
sketch. Section 17.10 holds the current table and sketch.

D8 ran at the same time as this specification. `ui-ux.md` UX-79 to UX-81 (sections 5.3, 5.13.5, 5.19 and 5.20.4)
win for the label, the choice texts and the field width. The behavior of D-T63 is a user decision and does not
change.

Review of D8 (2026-11-03): `approved` (D-T66). Notes for T18:

| ID | Note |
| --- | --- |
| N9 | Menu (Part B): `menu_tx_marker_texts[2] = {"On", "Off"}` and the item of `menu_subsystem_spec.md` 20.5. The edit order `On`, then `Off` is the user answer to Q-17. Vectors V-207 and V-208. |
| N10 | Sending (Part C): vectors V-209 to V-213 of `ui-ux.md` 9.8. `MARKER(v)` is a valid version 4 record in the fake EEPROM with bit 2 of byte 14 = 1 for `Off`, 0 for `On`, before the power-on. V-212 runs existing vectors again with `MARKER(On)` and `MARKER(Off)`: V-101 and V-199 are Receiving vectors. |
| N11 | V-209 "no pixel of y 24-39 changes" after a correct character means the pixel values. `training_screen_draw_item_text()` clears and draws the rows again, so the test does not ask for a clean page. |
| N12 | Decisions on the T18 report (D-T67): the four extra developer test files of 15.3 are in scope, and flash +73 B is accepted with D-T64 (1) unchanged. |

Behavior (D-T63, D-T64). "Bar" is the 2-pixel bar under one character of the item line.

| Phase and state | `On` (default) | `Off` |
| --- | --- | --- |
| ITEM, word item: at the start, after each accepted character, after a RETRY | bar under the next character | no bar |
| RESULT after WRONG: a wrong character or an unknown pattern (`*`) | bar under the failed character | bar under the failed character |
| RESULT after WRONG: a word-space error (`Wrong: pause too long`) | bar under the expected next character | bar under the expected next character |
| RESULT after FAILED: the third wrong attempt, of each kind above | bar under the failed character | bar under the failed character |
| RESULT after FAILED: a skip in ITEM or in RESULT after WRONG | bar at `training_answer_length()` (D-T59 (1)) | bar at `training_answer_length()` |
| RESULT after CORRECT | no bar | no bar |
| Character item (length 1), every phase | no bar | no bar |
| SELECT (start screen), GAP, END | no change | no change |

The failed position follows D-T59 (1) for each value. Each mode visit reads the setting once, at
`sending_enter()` (UX-49). A change in the menu acts at the next entry to Sending.

Implementation sketch of `tx_draw_item_line()` in `src/modes/sending.c` (binding for the control flow, not for the
comment text):

```c
  training_screen_draw_item_text(training_item_text(), tx_prosign_style);
  bar_slot = training_answer_length();
  if (phase == TRAINING_PHASE_RESULT) {
    if (training_last_check() == TRAINING_CHECK_CORRECT) {
      return;
    }
    /* After an error, the bar stays under the failed character, also with TX Char Marker Off. */
    bar_slot = tx_result_slot();
  } else if (!tx_is_marker_shown) {
    return;
  }
  if (length > 1U) {
    training_screen_draw_mark(bar_slot, length, false);
  }
```

D-T68 keeps this form for flash size. A single draw condition was measured 13 B larger.

`sending_enter()`, after the `Show CW Code` read:

```c
  tx_is_marker_shown = false;
  if (settings_get(SETTINGS_ID_TX_MARKER_HIDDEN) == 0U) {
    tx_is_marker_shown = true;
  }
```

The comment above `tx_draw_item_line()` stays true for both values. The comment in the RESULT branch names an error,
not only a wrong character (open note of section 22.7).

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D8 | `ui-ux-embedded-designer` | Done, review `approved` (D-T66). `ui-ux.md` UX-79 to UX-81: the label `TX Char Marker`, the choice texts `Off` and `On`, field width 3, the fifth item of the 5.19 list, and the Sending item-line rule of 5.13 and 5.14 (the behavior table above). Also the V-vectors of 9.7 for the menu and for Sending, and a device check row. All within D-T63 and D-T64. A need outside these limits goes to `architector`. `architector` reviews D8 and records the result as a new decision. | - |
| T18 | `c-embedded-developer` | Part A: settings (`menu_subsystem_spec.md` 20.2 to 20.4). Part B: the menu item (`menu_subsystem_spec.md` 20.5) with the texts of D8. Part C: Sending (D-T64, the sketch above). Scope: 17.9.1. | Part A: -. Part B: Part A, D8 review (done). Part C: Part A |
| Q9 | `qa-embedded` | Part A: update the `test_qa_*` files of 15.3 to the contract after T18 Part A and Part B. Part B: independent verification of AC-T26, AC-T55 to AC-T57 and `menu_subsystem_spec.md` AC-M22 to AC-M30 after T18 Part C. Fault and mutation cases below. LCD page diffs of the item rows (pages 3 and 4, y 24-39) for each row of the behavior table, with `On` and `Off`. Files: `test_qa_settings_training.c`, `test_qa_menu_training.c` and `test_qa_sending*.c` (a new `test_qa_sending_marker.c` is allowed). Verdict `approved`, `changes_requested` or `blocked`. | Part A: T18 Part B. Part B: T18 Part C |
| W9 | `technical-writer` | `docs/user_manual.md`: the `TX Char Marker` item in `Settings > Training` (`On` default, `Off`), and in the Sending section, what `Off` hides and that the bar still shows under the failed character after an error, a word-space error and a skip. `docs/quick_guide.md` if it lists the `Settings > Training` items. `docs/release_notes.md`: one entry in the 0.1.3 section. `Settings > Training` now has five items. Texts from `ui-ux.md` UX-79 and later. | `architector` approval of T18 |

Q9 fault cases:

| ID | Case |
| --- | --- |
| F10 | `Off`: a skip while a character is half keyed. The RESULT shows the bar at the D-T59 (1) position. The next ITEM shows no bar, and the first character of the next item counts (D-T57). |
| F11 | `Off`: a word-space error after the second-to-last character of a word. The bar shows under the expected next character. At RETRY, the bar goes away. |
| F12 | `Off`, `TX Attempts` unlimited: five wrong answers in a row. Each RESULT shows the bar, and each RETRY removes it. |
| F13 | `settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, ...)` during a session, not through the menu. The screen keeps the value of the entry until the next `sending_enter()`. |
| F14 | A version 3 record and a version 4 record with byte 14 = 0x03: Sending shows the bar in ITEM (`On`). A version 4 record with byte 14 = 0xFC: no bar in ITEM. |

Q9 mutation cases:

| ID | Mutant |
| --- | --- |
| M15 | The ITEM test is inverted: a bar with `Off`, no bar with `On`. |
| M16 | The menu text table is `{"Off", "On"}`, so the row shows `Off` for the stored value 0. |
| M17 | The RESULT branch also returns with `Off`, so an error shows no bar. |
| M18 | `RECORD_TRAINING_FLAGS_USED` stays 0x03, so bit 2 does not survive a load. |
| M19 | Id 15 uses mask 0x04 with shift 0, or offset `RECORD_FLAGS` (byte 10). |
| M20 | The default of id 15 is 1. |
| M21 | `tx_draw_item_line()` reads `settings_get()` at each draw, not the value of the entry. |

#### 17.9.1 Scope of T18

| Part | Area | Files | Content |
| --- | --- | --- | --- |
| A | Settings | `inc/settings/settings.h`, `src/settings/settings.c` | `menu_subsystem_spec.md` 20.2 to 20.4. Tests: AC-M22 to AC-M27 in `test_settings_training.c`, with the new vectors and the changed results of the 0xFF and 0xFC vectors. |
| B | Menu | `src/menu/menu_tree.c` | `menu_subsystem_spec.md` 20.5, with the label, texts and width of D8. Tests: AC-M28 and AC-M29 and V-207 and V-208 in `test_menu_training.c`. |
| C | Sending | `src/modes/sending.c` | D-T64 and the sketch above. Tests: AC-T55, AC-T56 and V-209 to V-213 in `test_sending.c`, the Receiving part of V-212 (V-101, V-199 with `MARKER(Off)`) in `test_receiving.c`. |
| C | Report | - | AC-T57 and `menu_subsystem_spec.md` AC-M30: the 14.2 table before and after each part, the flash per changed file, the deepest chain by name, the `check_asm.sh` result, the `pre-commit` result. A list of the `test_qa_*` tests that fail only for a 15.3 reason, each with its reason. |

Not in T18: a change of `training.c`, `training.h`, `training_screen.c`, `receiving.c`, `menu.c`,
`menu_render.c`, `menu.h`, `menu_internal.h`, the ISR files, `buttons.c`, `keyer.c`, `player.c`, `koch`,
`progress`, `eeprom` or `firmware/drivers/`. T18 does not change `test_qa_*` files (D-T43 (4)). If T18 needs a
change outside this scope, the developer reports to `architector` first.

Exit rule. T18 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that the 15.3 changes cover can fail. Q9 Part A updates them. Q9 ends with `test.sh` passing in full.

### 17.10 Change D-T69 and D-T70: the bar under the first character with `TX Char Marker` `Off`

User decision 2026-11-04 after a device test of T18 (D-T69). Only the ITEM rule of `Off` changes. Settings, menu,
Receiving, the engine and the level logic do not change. The change is part of the open version 0.1.3, and the
`TX Char Marker` setting is not released. After the work, the coordinator asks the user about the version
(AGENTS.md). Proposal: keep 0.1.3.

D9 runs at the same time as this specification. `ui-ux-embedded-designer` records a new UX decision after UX-81 in
`ui-ux.md`. The behavior of D-T69 is a user decision and does not change. `architector` reviews D9 and records the
result as a new decision.

Behavior (D-T63, D-T69). This table replaces the 17.9 table. "Bar" is the 2-pixel bar under one character of the
item line.

| Phase and state | `On` (default) | `Off` |
| --- | --- | --- |
| ITEM, word item, answer length 0: the start of an item, the start of each RETRY | bar under the first character | bar under the first character |
| ITEM, word item, answer length 1 or more: after each accepted character | bar under the next character | no bar |
| RESULT after WRONG: a wrong character or an unknown pattern (`*`) | bar under the failed character | bar under the failed character |
| RESULT after WRONG: a word-space error (`Wrong: pause too long`) | bar under the expected next character | bar under the expected next character |
| RESULT after FAILED: the third wrong attempt, of each kind above | bar under the failed character | bar under the failed character |
| RESULT after FAILED: a skip in ITEM or in RESULT after WRONG | bar at `training_answer_length()` (D-T59 (1)) | bar at `training_answer_length()` |
| RESULT after CORRECT | no bar | no bar |
| Character item (length 1), every phase | no bar | no bar |
| SELECT (start screen), GAP, END | no change | no change |

With `Off`, the screen of an attempt is equal to the screen with `On` until the first accepted character. Elements of
a half-keyed first character do not redraw the item line, so the bar stays under the first character.

Implementation sketch of `tx_draw_item_line()` in `src/modes/sending.c` (binding for the control flow, not for the
RESULT comment text, which does not change):

```c
/*
 * The item in the 8 x 16 font. A word item has the bar under the next character or under the failed one. With
 * marker Off, ITEM shows the bar only before the first accepted character of an attempt.
 */
static void tx_draw_item_line(void) {
  ...
  training_screen_draw_item_text(training_item_text(), tx_prosign_style);
  bar_slot = training_answer_length();
  if (phase == TRAINING_PHASE_RESULT) {
    if (training_last_check() == TRAINING_CHECK_CORRECT) {
      return;
    }
    /* After an error, the bar stays under the failed character, also with TX Char Marker Off. */
    bar_slot = tx_result_slot();
  } else if (!tx_is_marker_shown && (bar_slot != 0U)) {
    return;
  }
  if (length > 1U) {
    training_screen_draw_mark(bar_slot, length, false);
  }
}
```

The function comment above is binding text: it replaces the C7 line of section 22.8, which says that the bar shows
only with marker On.

Allowed forms of the ITEM branch (D-T70 (1)). Each form has the same behavior. T19 builds each form, reports the
`sending.c` size of each, and keeps the smallest. At an equal size, T19 keeps form A.

| Form | ITEM branch |
| --- | --- |
| A | `} else if (!tx_is_marker_shown && (bar_slot != 0U)) { return; }` |
| B | `} else if ((bar_slot != 0U) && !tx_is_marker_shown) { return; }` |
| C | `} else if (!tx_is_marker_shown) { if (bar_slot != 0U) { return; } }` |

Notes for T19:

| ID | Note |
| --- | --- |
| N13 | The redraw paths already exist (D-T70 (2)). T19 adds no draw call. If a test shows a missing redraw, the developer reports to `architector` and adds no call. |
| N14 | D9 can change V-209 to V-213 of `ui-ux.md` 9.8, or add vectors. The 17.10 table is binding now. T19 writes its tests from the table and AC-T58. After the D9 review, T19 names the D9 vector ids in the test comments. A D9 vector that differs from the table goes to `architector`. |
| N15 | The `TX Char Marker` comment of `sending_enter()` and the `tx_is_marker_shown` name do not change. In `Off`, the flag still means "the bar of ITEM shows after the first character". |
| N16 | D-T72: the item line has a pixel contract, not a dirty-page contract. At PARTIAL, pages 3 and 4 are both dirty. Tests check the pixels of pages 3 and 4. |

Required changes of D9 (D-T71). The owner is `ui-ux-embedded-designer`.

| ID | Place in `ui-ux.md` | Old text | New text |
| --- | --- | --- | --- |
| C8 | V-214, column "Expected result" | "At t: `STATUS()`, no bar, page 4 is dirty, page 3 is not dirty, `MARKS(7,2,"-.-")`." | "At t: `STATUS()`, no bar, `MARKS(7,2,"-.-")`. No pixel of page 3 changes. In page 4, only the pixels of `BAR(36)` go off. No dirty-page rule applies at t: the item-line redraw draws pages 3 and 4 again, as at every correct character with `On` (`training_spec.md` D-T72)." |
| C9 | 5.13.5, the bullet "With `Off`, the check of the first correct character" | "In the item line, this redraw changes only page 4." | "In the item line, this redraw changes only the bar pixels in page 4. It draws pages 3 and 4 again, so both pages go to the LCD (`training_spec.md` D-T72)." |

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D9 | `ui-ux-embedded-designer` | Done, review `approved` after C8 and C9 of the table above (D-T71). A new UX decision after UX-81 in `ui-ux.md` (expected UX-82): the `Off` rule of 5.13.5 and the bar rows of 5.3, 5.14 and the item-line rows (the behavior table above). Also the changed V-vectors of 9.8 and a device check row. All within D-T69. A need outside these limits goes to `architector`. | - |
| T19 | `c-embedded-developer` | Sending: D-T70 and the sketch above. Scope: 17.10.1. | D9 review for the vector ids only (N14) |
| Q10 | `qa-embedded` | Independent verification of AC-T55 (as amended), AC-T58, AC-T59 and DC-T14 preparation. Update `test_qa_sending_marker.c` to D-T70 (15.3). Fault and mutation cases below. LCD page diffs of the item rows (pages 3 and 4, y 24-39) with `On` and `Off`. Verdict `approved`, `changes_requested` or `blocked`. | T19 |
| W10 | `technical-writer` | `docs/user_manual.md`, `docs/quick_guide.md` and `docs/release_notes.md` (0.1.3 section): with `TX Char Marker` = `Off`, the bar shows under the first character of a word at the start of each item and of each retry. It goes off after the first correct character. After an error, the bar still shows under the failed character. Texts from the D9 UX decision. | `architector` approval of T19, D9 review |

Q10 fault cases:

| ID | Case |
| --- | --- |
| F15 | `Off`: a wrong first character. The RESULT shows the bar at slot 0, and the RETRY shows the bar at slot 0. Both item-row frames equal the `On` frames. |
| F16 | `Off`: a word-space error after the second-to-last character of a word (the F11 setup). The RESULT shows the bar under the expected next character. At RETRY, the bar moves to slot 0. |
| F17 | `Off`, `TX Attempts` unlimited: five wrong answers in a row at different slots. Each RESULT shows the bar at the failed slot. Each RETRY shows the bar at slot 0. The first accepted character after each RETRY removes it. |
| F18 | `Off`: the elements of a half-keyed first character, then an OVERFLOW, at an answer length of 0. The bar stays at slot 0 and the item rows do not change. The next accepted character removes the bar. |
| F19 | `Off`: a skip in ITEM with nothing keyed, and a skip while a character is half keyed (the F10 setup). The RESULT shows the bar at the D-T59 (1) slot. The next item shows the bar at slot 0. Its first character counts (D-T57) and removes the bar. |
| F20 | `Off`, character items: ITEM at an answer length of 0 shows no bar, also at RETRY and after a skip. |
| F21 | `settings_set(SETTINGS_ID_TX_MARKER_HIDDEN, ...)` during a session (the F13 setup). The screen keeps the value of the entry. With both values, slot 0 shows the bar. Only an answer length of 1 or more shows the difference. |
| F22 | A version 4 record with byte 14 = 0xFC (the F14 setup): ITEM shows the bar at slot 0 and no bar at slot 1 or more. |

Q10 mutation cases:

| ID | Mutant |
| --- | --- |
| M22 | The T18 code: `} else if (!tx_is_marker_shown) {` with no slot term. `Off` shows no bar at slot 0. |
| M23 | The slot term is inverted: `(bar_slot == 0U)`. `Off` shows no bar at slot 0 and a bar at slot 1 or more. |
| M24 | The ITEM branch never returns. `Off` shows the bar at every slot, as `On`. |
| M25 | The slot 0 bar shows only at the start of an item, not at RETRY. For example, the term also tests `training_wrong_attempts() == 0U`, or the RETRY path does not redraw the item line. |
| M26 | The slot 0 bar shows only at RETRY, not at the start of an item. |
| M27 | The `Off` slot 0 path draws the bar with no `length > 1U` check, so a character item shows the bar with `Off`. |
| M28 | The slot term reads `tx_result_slot()` in ITEM, in place of `training_answer_length()`. |

#### 17.10.1 Scope of T19

| Area | Files | Content |
| --- | --- | --- |
| Sending | `firmware/src/modes/sending.c` | D-T70 and the sketch above: the ITEM branch of `tx_draw_item_line()` and the function comment of 17.10. No other line changes. |
| Tests | `firmware/Tests/test_sending.c` | The 15.3 changes for D-T70, AC-T58, and the D9 vector ids after the D9 review (N14). `test_receiving.c` passes with no change. |
| Report | - | AC-T59. The 14.2 table before and after, and the `sending.c` size of forms A, B and C. Also the deepest chain by name and the `check_asm.sh` and `pre-commit` results. A list of the `test_qa_*` tests that fail only for the 15.3 D-T70 reason, each with its reason. |

Not in T19: a change of `training.c`, `training.h`, `training_screen.c`, `training_screen.h`, `receiving.c`,
settings, menu, the ISR files, `buttons.c`, `keyer.c`, `player.c`, `koch`, `progress`, `eeprom`,
`Tests/support/` or `firmware/drivers/`. T19 does not change `test_qa_*` files (D-T43 (4)). If T19 needs a change
outside this scope, the developer reports to `architector` first.

Exit rule. T19 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that the 15.3 D-T70 change covers can fail. Q10 updates them. Q10 ends with `test.sh` passing in full.

## 18. Device checks (unverified until the user tests on the device)

| ID | Check |
| --- | --- |
| DC-T1 | Record the Receiving playback at 20/20 and 50/50 WPM and at 20/10 Farnsworth. Element and gap lengths match section 9.2 within the oscillator trim. No click at mark edges. Repeat 50/50 with `Ramp` 4 and 12 ms (`sidetone_spec.md` DC-14). |
| DC-T2 | Sending: the blank before the next item is visible, also for a repeated character. The 8 x 16 text is readable. |
| DC-T3 | Receiving: the four group labels sit above `menu/back`, `prev`, `next` and `enter` in this order (D-T27). |
| DC-T4 | Tap mode. A tap feels prompt. A long `prev` undoes with no visible group change first. A long `enter` replays with no pick first. |
| DC-T7 | Receiving with a paddle and a straight key on the tip: a short closure selects the `enter` run, a closure of 800 ms replays. Record whether a plug insertion selects a run. |
| DC-T5 | Progress survives a power cycle. `Reset Statistics` gives level 1 after a power cycle. |
| DC-T6 | The main loop keeps up: no keyer queue overflow during the Sending redraw at 50 WPM. |
| DC-T8 | `ui-ux.md` D-34. Sending word session with a paddle and with a straight key, at 20/20, 13/13 and 20/10 WPM: words keyed with the normal 3-unit space pass. A pause of about 6 units after a character gives `Wrong: pause too long`, a pause of about 4 units does not. At the retry, rows 5 and 7 are blank. |
| DC-T9 | D-T35 to D-T41. In both modes: the selector steps feel right with auto-repeat (400 ms, then every 80 ms), from L1 to an earned level above L50. `enter` and the paddle tip start a session from the start screen and from the end screen. Record whether a plug insertion on a selector screen starts a session (R-T10). The main menu shows the level next to `Receiving` and `Sending`. |
| DC-T10 | D-T44. Receiving: after the third wrong attempt, wait 10 s. The answer stays on the screen, and row 7 shows only `Next`. A long `enter` and a tip closure of 800 ms play the answer again. An `enter` tap and a short tip closure go on to the blank moment. On the last item, row 7 shows `Finish`, and an `enter` tap shows the end screen. Record whether a plug insertion in the answer state goes on (R-T12). |
| DC-T11 | D-T45 to D-T47, both modes, `ui-ux.md` D-42 to D-44. On the start screen, the 8 x 16 level text and the Sending code marks are clear on the glass: L1, a character level, the AR level with `<AR/+>`, the level of `,`, and a word level. During auto-repeat, a step redraws pages 0-5. The last level shows within 100 ms after the release (`ui-ux.md` UX-16, D-35). Record the time of one step redraw and of the full redraw from the end screen to the start screen. On the end screen, `enter` and a tip closure show the start screen, and a second press starts the session. |
| DC-T12 | D-T52 to D-T60, both modes. With `RX Attempts` and `TX Attempts` set to unlimited, five wrong answers in a row: the item comes again each time, and the status shows the `Try N` text of ui-ux.md. A long `next` in an item and right after a wrong answer: the answer shows as after a third wrong attempt. In Sending, skip while a character is half keyed: the first character of the next item counts. A settings upgrade from a 0.1.2 record: all values stay, and both attempt settings show 3. Record whether a `next` hold skips the next item by mistake (R-T16). |
| DC-T13 | D-T63 to D-T65, Sending word session. With `TX Char Marker` `Off`: no bar after each accepted character (the start of an item and a retry: DC-T14). A wrong character, a word-space error (a pause of about 6 units), a third wrong attempt and a long `next` skip each show the bar under the failed character, and the retry moves it to the first character (DC-T14). A correct word shows no bar. With `On`, the screen is as in 0.1.2. A settings upgrade from a 0.1.2 record (layout version 3) and from a 0.1.3 development record shows `TX Char Marker` = `On`, and all other values stay. Receiving does not change. |
| DC-T14 | D-T69 and D-T70, Sending word session with `TX Char Marker` `Off`. The bar shows under the first character at the start of each word item and at each retry: after a wrong character, after a word-space error, and with `TX Attempts` unlimited. The first correct character removes the bar. A wrong character, a word-space error and a skip still show the bar under the failed character. A character item shows no bar. The user records whether the start of a retry is now clear (D-T69 feedback). With `On`, the screen is as in DC-T13. |

## 19. Risks

| Risk | Mitigation |
| --- | --- |
| R-T1: a power loss or a write failure during a progress save loses all stored levels (one page, erase first). | Magic last, so the next start sees no record and starts at level 1, never with wrong levels. The result screen shows `Not saved`. If the user wants it, a two-page scheme is a follow-up. |
| R-T2: the third ISR call pushes the worst ISR path over 440 clocks. | The keyer and the player never run together. Report the three paths. Above 440 clocks, stop and report. |
| R-T3: the 8 x 16 font draw is slow or deeper on the stack. | Stack report of section 14 and DC-T6. |
| R-T4: SDCC turns the player shifts or the 16-bit compares into a helper call. | R6 rejects any call in a service. |
| R-T6: tap mode adds the press duration to every Receiving answer. | U-11 and DC-T4. |
| R-T7: the paddle tip shares P3.2 with `enter`. In Receiving, a short closure selects the `enter` run. A plug insertion can do the same (D-T27). When that run has one character and the pick fills the last slot, the check comes at once and uses an attempt. Long `prev` cannot undo a check. | Accepted by the user. A narrowing or a pick in an earlier slot can be undone with long `prev`. The user manual (W2) tells the user to insert the plug before opening Receiving. DC-T7. |
| R-T8: the four labels do not fit one row for every run (LC-6). | D1 runs the script check over all Koch prefixes. LC-2 allows a second row. |
| R-T10: on the start screen and the end screen, tap mode is off, so `enter` acts at the press. A tip closure or a plug insertion there starts a session (D-T39, D-T40). | A session that the user leaves changes no level. A long `menu/back` leaves in every phase. W5 tells the user to insert the plug before opening a mode. DC-T9. Revised by D-T45: on the end screen, a closure only opens the start screen. Only a closure on the start screen starts a session. |
| R-T11: at 12.5 steps per second, a far level takes time. From L1 to L150 takes about 12 s. | The selector opens at the earned level, so a replay is usually a few steps down. D-T35 (6) keeps the fallback (long `prev` or `next` steps by 10) for an `architector` decision after DC-T9. |
| R-T12: in the answer state of D-T44, a short tip closure or a plug insertion continues to the next item. | The answer was already on the screen, and the item already counts as wrong. W6 and the existing R-T7 text tell the user to insert the plug before opening Receiving. DC-T10. |
| R-T13: in the answer state, row 7 shows `Next` above `enter`. A user can read it as the name of the `next` button and press `next`. | A `next` tap does nothing there, so no wrong action and no lost point follow. The `enter` label position is the same as in phase ITEM. W6 says "tap `enter`". DC-T10 and `ui-ux.md` D-41 record whether users press `next`. If they do, `ui-ux-embedded-designer` proposes a new text and `architector` decides. |
| R-T14: a step on the start screen redraws pages 0-5 (before: pages 0, 4 and 5), with an 8 x 16 text and code marks. During auto-repeat (80 ms), the screen can skip more levels. | No step is lost: the engine steps at each event, and the last level shows after the release. DC-T11 measures the time. Fallback order, decided by `architector` with `ui-ux-embedded-designer` after D-43 (D-T48 (7)). (a) The last level shows within 100 ms after the release (UX-16): no change. (b) and (c) come with D-T49 (1): unchanged pages, such as page 5 of Receiving or an unchanged label, are not sent. (d) Else the D-T35 (6) fallback: a long `prev` or `next` steps by 10. |
| R-T9: a slow or uneven fist gets word-space errors at equal character and effective speeds (5 units leave 2 units above the normal space). | User decision (5 units, D-T30). The user can lower `TX Eff. Speed`. W3 tells the user. DC-T8. |
| R-T15: with unlimited attempts, an item never ends while the user answers wrong and does not skip. | The status shows the try number. A long `next` skips, and a long `menu/back` leaves with no level change. W8 tells the user. |
| R-T16: a `next` hold that starts near the end of one item reaches 800 ms in the next item and skips it (D-T54 (7)). | A hold of 800 ms is a deliberate action, and a skip changes no level: the item gives no point, as a wrong item. DC-T12 records whether users hit this case. |
| R-T17: in Sending, the user takes a hand off the paddle to hold `next`. A half-keyed character can stay in the keyer. | D-T57 drops the rest of that character. The first character of the next item still counts. AC-T52 (2) and (3). |
| R-T18: with `TX Char Marker` `Off`, a user who loses the place in a long word gets no position help until an error. | User decision (D-T63). The default is `On`. The bar shows at every error, so the user sees where the error is. With D-T69, the bar also shows at the start of each attempt, so the user sees where a retry starts. W9 and W10 tell the user. |

## 20. Answered questions

| ID | Question | User answer |
| --- | --- | --- |
| Q-T1 | The list has 43 entries, the plan says 44. | 43 is correct. The 44 was a counting error. `KOCH_CHAR_COUNT` = 43, final word phase from L = 63 (D-T3). |
| Q-T2 | Prosigns in random words? | No. BT, SK and AR appear only in character sessions. Words and the word keyboard use the first 40 Koch characters. With fewer learned characters, they use the learned ones (D-T4). |
| Q-T3 | Prefix list (section 23.2): Russia and Belarus are among the most active entities in contests. Do they go in the list? | No. Russia (`UA` to `UI`, `R`) and Belarus (`EU` to `EW`) stay out. The user approved the list as it is and keeps `UU` (D-T99, 2026-11-03). |

No open question remains for this contract.

## 21. UI reconciliation (`ui-ux.md`, final)

All dependencies are resolved. T12 Part B can start. Fixes F-1 to F-3 of D2 change only wording and add V-135.

Level selection (U-26 to U-31): resolved by D4, review `approved` (D-T42). T14 Part B can start.

Unlimited attempts and the long `next` skip (U-34): resolved by D7, review `approved` (D-T61). T17 Part C can start
after Part B.

`TX Char Marker` (U-35): resolved by D8, review `approved` (D-T66). T18 Parts A, B and C can start.

Bar under the first character with `Off` (U-36): resolved by D9 (UX-82), review `approved` after C8 and C9
(D-T71). The vector ids of D9 are final: V-209 to V-215.

Free Training and the Callsigns program (U-37 to U-44): resolved by D10 (UX-83 to UX-91, `ui-ux.md` 5.21). Gate G2
passed on 2026-11-04 (D-T100). T20 Part B can start after Part A.

| ID | Item | Resolution | Source in `ui-ux.md` |
| --- | --- | --- | --- |
| U-1 | `TRAINING_START_MS` | 1000 ms | 5.14, 6.10 |
| U-2 | `TRAINING_RECEIVING_GAP_MS` | 500 ms | 5.14, 6.10 |
| U-3 | `TRAINING_SENDING_GAP_MS` | 300 ms | 5.14, 6.10 |
| U-4 | `TRAINING_CORRECT_MS` | 600 ms | 5.14, 6.10 |
| U-5 | `TRAINING_WRONG_MS` | 1200 ms | 5.14, 6.10 |
| U-6 | `TRAINING_FAILED_MS` | 2500 ms, Sending only. Receiving has no delay after the third wrong attempt: the answer stays until an `enter` tap (D-T44). | 5.14, 6.10, Q-14, UX-64 |
| U-7 | Header | Tag, speed from column 3, level from column 9, item right-aligned to column 24. No short form. In a gap the header shows the next item number (`training_shown_item_number()`). | 5.11.1 |
| U-8 | Receiving layout | Block and bar marks, slot x `68 - 8n + 16k`, key bar segments at y 55 (D-T29), label fields and label texts. | 5.11.1, 5.11.2, 5.12, 5.12.1 |
| U-9 | Sending layout | Item line, bar under the next word character, status `Wrong: <text>`, code row 7, answer code row 5. `TX_CODE_MAX_MARKS` = 12. | 5.13, 5.13.3 |
| U-10 | End screen | Revised by U-28 (D-T42). Before: score, `Passed` or `Not passed, need t`, `New level`, `Repeat level` or `Top level` (D-T17), `Not saved`, focused `Next`. | 5.15 |
| U-11 | Tap mode | Adopted for the whole Receiving screen, end screen included. | 6.8 |
| U-12 | Long `prev` | One step: step out one level, else undo the last pick, else nothing. | 6.8 |
| U-13 | Replay on RETRY | At once, with empty slots. | 5.12.2 |
| U-14 | Picks during playback | Allowed. A check stops the playback. | 5.12.2 |
| U-15 | Sending retry | The whole item again (D-T6). | 5.13.1 |
| U-16 | Score | First-attempt answers only (user decision). | 5.15, 12 |
| U-17 | Failed reset | `Not saved` over Settings. `OK` returns to Settings (D-T11, D-T19). | 5.7, F-23 |
| U-18 | Long `next`, repeats | Nothing on both training screens. | 6.8, 6.9 | Revised by D-T52, D-T56 and D-T57: a long `next` skips in ITEM and in RESULT after WRONG. Repeats still do nothing.
| U-19 | Shown level | `L + 1`, saturated at 65535 (D-T5). | 5.11.1 |
| U-20 | Sending long `prev`, long `next` | Nothing. | 6.9 | Revised by D-T52 and D-T57: a long `next` skips. A long `prev` still does nothing.
| U-21 | Sending keyer events in delays | Dropped-character rule (D-T15). OVERFLOW uses no attempt (D-T16). | 5.13.2, Q-15 |
| U-22 | Word keyboard | No prosign (D-T4, `keyboard_reset(training_alphabet_count())`). | 5.12.1, V-102 |
| U-23 | Four-run keyboard, tap `enter`, long `enter` replay, labels (D-T27, D-T28) | Resolved by D1 (UX-51) and D-T29. | 3.1, 5.12, 5.15, 6.1, 6.2, 6.4, 6.6, 6.8, 9.4 |
| U-24 | Sending retry screen (D-T30) | Rows 5 and 7 off, `Try N of 3` kept, bar at the first character (WS-6). Resolved by D2 (UX-52). | 5.13.1, 5.13.3, 5.14 |
| U-26 | Start screen layout (D-T35, D-T38) | Resolved by D4 (UX-53): selector in row 4, description in row 5, rows 1-3 and 6 blank, `Start` band in row 7 (cells 9-15, x 47-81). Meets SL-1 to SL-5. | 5.16.1 |
| U-27 | Header in SELECT and END (SL-6) | Resolved by D4: in SELECT the level field shows the selected level and the item field shows `1/<n>`, `n` = `koch_item_count(training_selected_level())`. A step redraws row 0. In END the header of the session that ended stays, also while the selection changes. A start from SELECT leaves row 0 as it is (section 12.2). | 5.11.1, 5.16.1, 5.16.4 |
| U-28 | End screen with the selector, PASS_REPLAY text (SL-7) | Resolved by D4 (UX-56). Row 1: `Not saved`. Row 2: the score. Row 3: `Passed, new level` (PASS, PASS_NOT_SAVED), `Passed` (PASS_REPLAY, PASS_TOP) or `Not passed, need <t>` (FAIL). Row 4: the selector. Row 5: the description. Row 7: the `Start` band. | 5.15 |
| U-29 | Description texts (SL-2, SL-3) | Resolved by D4 (UX-54): `K and M`, `New char <full text>` in the `Prosigns` style (longest 15 cells), `Words of <len>` also for the final word phase. | 5.16.3 |
| U-30 | Controls on the selector screens (D-T38, D-T39, D-T40) | Resolved by D4 (UX-55), matches D-T38 to D-T40. `next` up, `prev` down, press and repeat, no wrap. `enter` and the tip start at the press. `menu/back` leaves at the press. Long events do nothing. | 6.1, 6.8, 6.9, 5.16.4 |
| U-31 | Main menu level column (D-T41) | Resolved by D4 (UX-57): right-aligned, last character in column 22, the video of a value. | 5.2, 5.16.6 |
| U-32 | Receiving answer state (D-T44) | Resolved by D5 (UX-64), review `approved` on 2026-10-15. Row 7: only the `enter` field, right-aligned as every `enter` label: `Next` at x 107, or `Finish` at x 97 on the last item. The other three fields are blank, and the key bars stay. Events of 6.1 and 6.8 match D-T44 (4). New vector V-170, revised V-99, V-121 and V-136. Device check D-41 (DC-T10). | 5.12.2, 5.14, 6.1, 6.8, 6.10, 7, 8 (F-20), 9.4 |
| U-33 | Start screen with a big level description, split end screen (D-T45 to D-T47) | Resolved by D6 (UX-65 to UX-70), review `approved` on 2026-10-15 (D-T48). Labels `New chars` and `New char` (column 8). Big line at `x = 64 - 4 m`. L1 code gap 9 px. End screen band `OK`, x 52-71. Steps redraw pages 0-5 in both modes. New vector V-171, device checks D-42 to D-44. | 5.15, 5.16, 6.1, 6.8, 6.9, 6.10, 9.4, UX-65 and up |
| U-25 | Sending word-space result (D-T30, D-T31) | `Wrong: pause too long`, bar under the next character, row 5 at FAILED the code of that character, row 7 kept (WS-1 to WS-5). Resolved by D2 (UX-52). The arming condition text waits for fix F-1. | 5.13.1, 5.13.2, 5.14, 9.4 |
| U-34 | Unlimited attempts and the long `next` skip (D-T52 to D-T59) | Resolved by D7 (UX-74 to UX-78), review `approved` on 2026-11-02 (D-T61). Settings order `CW`, `Training`, `Prosigns`, `Display`, `Reset Statistics`. Training list `RX Attempts`, `TX Attempts` (choices `3`, `Unlimited`, fw 9), `Max Word Length`, `Show CW Code`. Skip status `Skipped. The answer is:` (Receiving) and `Skipped` (Sending). Sending row 5: one code at the failed position, row 7 unchanged, bar unchanged. Retry status `Try <N>`, N 2 to 99, then `Try 99+`. | 5.3, 5.14, 5.19, 5.20, 6.1, 6.8, 6.9, 9.7 |
| U-35 | `TX Char Marker` setting (D-T63 to D-T65) | Resolved by D8 (UX-79 to UX-81), review `approved` on 2026-11-03 (D-T66). Label `TX Char Marker`, choices `On`, `Off` in this order (user answer to Q-17), fw 3, default `On`, last item of `Settings > Training`. The behavior table of 17.9 and 5.13.5. | 5.3, 5.13.5, 5.14, 5.19, 5.20.4, 9.8 |
| U-36 | Bar under the first character with `TX Char Marker` `Off` (D-T69, D-T70) | Resolved by D9 (UX-82), review `approved` on 2026-11-04 after C8 and C9 (D-T71). Item-line redraw rule: pixels only (D-T72). The behavior is the 17.10 table. | 5.3, 5.11.2, 5.13, 5.13.5, 5.14, 5.19, 5.20.4, 9.8 |

## 22. Final review (2026-10-06)

Verdict: `approved`. QA verdict: `approved` (host level).

| Item | Result |
| --- | --- |
| `test.sh` | 70 of 70 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes. `check_asm.sh` reports no violation. |
| ISR | `sidetone_timer0_isr` has exactly `lcall _keyer_service`, `lcall _player_service`, `lcall _sidetone_service`, then `reti`. `_player_service` has no call. No `sdcc_atomic` text in the build. `accept/real_isr/sidetone.c.asm` equals the build output. |
| Memory | Flash 19 055 -> 26 593 B, xdata 1400 -> 1811 B, DSEG 43 -> 47 B, stack 191 B free, margin 108 B. Above target and below the hard limits, accepted (D-T23). |
| ISR time | Worst paths: keyer 403, player 186, disabled 63 clocks. |
| Contract | Engine, player, keyboard, progress, tap mode, Receiving, Sending and menu wiring match sections 5 to 12 and D-T14 to D-T26. |
| QA | 70 mutants: 55 killed, 9 equivalent, 6 gaps closed by `test_qa_receiving.c`, `test_qa_sending.c` and `test_qa_player.c`. No product defect. |

Open: device checks DC-T1 to DC-T6 and D-26 to D-33 of `ui-ux.md`. They stay unverified until the user tests on the
device. Risk R-T1 stays accepted. Next: `technical-writer` writes the user manual section for the two modes.

### 22.1 Final review of D-T27 to D-T29 (2026-10-06)

Verdict: `approved`. QA verdict (Q2): `approved` (host level).

| Item | Result |
| --- | --- |
| `build.sh` | Passes. Run again by `architector`. `check_asm.sh` reports no violation. The Timer 0 ISR still has exactly the three calls of D-T1. |
| `test.sh` | 71 of 71 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| Memory | Flash 26 593 -> 26 642 B (+49, target +300). xdata 1811 -> 1810 B (-1). DSEG 47 B. Stack 191 B free, deepest main-loop chain 65 B, ISR frame 18 B, margin 108 B. Within the T11 budget. |
| Contract | `keyboard` matches section 8 (closed form, history of 2). `buttons` matches D-T28. Tap mode covers four buttons, and long `enter` (0x44) comes in tap mode only. One order table gives MENU, ENTER, PREV, NEXT. Both `buttons_set_enter_enabled()` values clear the long-pending ENTER. `receiving.c` matches 12.2, LC-1 to LC-7 and D-T29. `RX_GROUP_OF()` has a `_Static_assert` for all four codes. The fields start at x 2, 30, 58 and 87. Every label uses the short text. The key bars come only in a full render. |
| Tests | AC-T8, AC-T15, AC-T19, AC-T23 (V-90 to V-127) and AC-T27 have tests. Tap-off button tests are unchanged. QA added `test_qa_koch_keyboard.c` and tap `enter` cases, and rewrote `test_qa_receiving.c` (label fit walk, R-T7 glitch cases). 17 mutants killed. |

Open, not blocking:

- Mutant M12 (undo the last pick before stepping out of a group) survives `test_receiving.c`, because V-94 cannot tell the two orders apart. `test_qa_receiving.c` kills it, so the suite covers the rule. A developer case is optional.
- Device checks DC-T3, DC-T4 and DC-T7 stay unverified until the user tests on the device.
- W2: the user manual (R-T7: insert the plug before you open Receiving).

### 22.2 Final review of D-T30 to D-T32 (2026-10-07)

Verdict: `approved`. QA verdict (Q3): `approved` (host level).

| Item | Result |
| --- | --- |
| `build.sh` | Passes. Run again by `architector`. Flash 26 740 B, xdata 1811 B, 191 B stack free. `check_asm.sh` reports no violation. |
| `test.sh` | 72 of 72 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| Memory | Flash +98 B (target +150), xdata +1 B (target +1), DSEG, overlay and bit bytes +0. Stack bound 65 -> 66 B, margin 107 B, accepted (D-T32). |
| Contract | `TRAINING_CHAR_WORD_SPACE` in `training.h`. `sending.c`: every event clears the armed flag, only a PARTIAL CHAR_GAP sets it, a WORD_GAP with the flag set in ITEM gives `training_add_char(' ')`, `tx_start_session()` clears it. The armed flag implies a clear drop flag, so the early WORD_GAP branch skips no needed drop step. RETRY clears rows 5 to 7. `training_screen.c` shows `Wrong: pause too long` for a last answer character `' '`. Bar and row 5 use answer length - 1. No change in `training.c`, the keyer or the ISR. |
| Tests | AC-T17 (word space), AC-T28 (1) to (6), V-112, V-113, V-115, V-116, V-121, V-128 to V-135, V-133 part B in `test_keyer.c`. QA: `test_qa_sending_word_space.c`, 21 mutants, 17 killed, 4 equivalent (the phase check and the second row 5 clear), the armed-flag versus answer-length mutant killed. |
| `ui-ux.md` | UX-52 with fixes F-1 to F-3 and V-135 in place. |
| User manual (W3) | `approved`. The pause limit, the no-effect cases, the timing table, the retry screen and the trouble row match D-T30, D-T31 and UX-52. |

Open, not blocking: device checks DC-T8 (`ui-ux.md` D-34) and DC-T6 (the extra page flush at ITEM and RETRY). They
stay unverified until the user tests on the device. R-T9 stays accepted.

### 22.3 Final review of D-T33 and D-T34 (2026-10-07)

Verdict T13: `approved`. Verdict W4: `approved`. QA verdict (Q4): `approved` (host level).

| Item | Result |
| --- | --- |
| `build.sh` | Passes. Run again by `architector`. Flash 26 781 B, xdata 1812 B, 191 B stack free. No `check_asm.sh` violation. |
| `test.sh` | 73 of 73 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| Memory | Flash +41 B (target +40, hard limit +100, accepted by D-T34). xdata +1 B (target +1). DSEG, overlay and bit bytes +0. Margin 107 B. |
| Contract | `koch_pass_threshold(koch_kind_t kind, MEM_XDATA uint8_t item_count)` as section 5.6. Word kind 4/5, every other kind 9/10, `(p n + p) / q` in `uint16_t`. `training_start()` passes `koch_kind(level)`. No other production change. |
| Tests | AC-T6 (n 0..255 against a counting reference), AC-T18 (`test_finish_thresholds`, a final level of 50 words gives 40), AC-T29 (V-121 `need 80`, V-136 in both modes). QA: `test_qa_sending_pass_rate.c`, levels 0..170 and 65533..65535, menu boundaries at 10, 11, 50 and 100 words and 50 characters, EEPROM write only on a pass, 14 of 14 mutants killed. |
| `ui-ux.md` (D3) | Line 1180 and the user decision record state 80 % for word sessions, 45 of 50 for characters. |
| User manual (W4) | The pass rules in `docs/user_manual.md` state 45 of 50 characters (90 %) and 8 of 10, 80 of 100 words (80 %, rounded up), for every word session. No other text states a word rule. |

Open, not blocking: the rounding rule for the final levels is an assumption that the coordinator confirms with the
user. Device checks from earlier changes stay open.

### 22.4 Final review of D-T35 to D-T43, task T14 (2026-10-07)

Verdict T14: `approved` on 2026-10-07, after fix F1. The first pass gave `changes_requested` for F1. QA verdict
(Q5): `approved` (host level), also for F1.

| Item | Result |
| --- | --- |
| `test.sh` | 75 of 75 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes. Run again by `architector`. `check_asm.sh` reports no violation. |
| Memory | Flash 26 781 -> 27 570 B (+789, target +800, hard limit +1200). xdata 1812 -> 1814 B (+2, target +2). DSEG, overlay and bit bytes unchanged. Stack starts at 0x41, 191 B free. Summed-push bound 66 B, ISR frame 18 B, margin 107 B. |
| ISR and protected files | No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c` or `firmware/drivers/`. |
| Engine | `training_prepare()`, `training_start(void)`, `training_select_step()`, `training_selected_level()`, `training_earned_level()` and the finish rule match section 5.10, 11.2 and 11.4. The finish test is `!=`. `koch_shown_level()` replaces `training_shown_of()` (D-T37). The fail branch leaves the selected level as it is (D-T43 (3)). |
| Screens | `training_screen_select_input()` ignores long events and acts on repeats of `prev` and `next` only. The selector line and the description match `ui-ux.md` 5.16.2 and 5.16.3. A step redraws rows 4 and 5, and row 0 in SELECT only. The end screen has the rows of SL-7 and one `Start` band. The old end screen texts are gone. |
| Modes | Receiving: tap mode on in `rx_start_session()` and off at the END event. Sending: no keyer at the entry, and `sending_leave()` stops it only in GAP, ITEM and RESULT. A start from SELECT does not redraw row 0. |
| Main menu | `L<n>` right-aligned to column 22, in the label video, from the speed of the mode. The compile-time checks of D-T41 are present. |
| Tests | AC-T30 to AC-T35. QA: `test_qa_training_select.c`, `test_qa_receiving_level_select.c` (pixel goldens), 36 mutants, 34 killed, M33 and M34 equivalent. |

Change request for `c-embedded-developer`:

| ID | Change |
| --- | --- |
| F1 | `src/modes/sending.c`, END branch of `sending_poll()`: call `buttons_set_tap_mode(false)` (D-T43 (1)). Test in `test_sending.c`, the Sending form of V-144: a `TX(...)` session, `next` pressed 100 ms after the last keyed character and held for 2000 ms across END. At the end screen: no step, no repeat and no long event act, `DIRTY()`. After the release, a new `M` steps once. The same with `prev`. Run `test.sh` and `build.sh`. Report the flash: up to +820 B is accepted for this change. No other change. |

F1 result. `sending_poll()` END branch: `keyer_stop()`, `buttons_set_enter_enabled(true)`,
`buttons_set_tap_mode(false)`, then the end screen. `test_v144_held_through_end` in `test_sending.c` covers `next`
and `prev`: the hold through END gives no step and no dirty page, and a new press steps once (pages 4 and 5). QA
killed the mutants "call removed" and "tap mode true". The three order mutants are equivalent: the three calls
commute, and no `buttons_poll()` runs between them. Run again by `architector`: `test.sh` 75 of 75, `build.sh`
passes with no `check_asm.sh` violation. Flash 27 576 B (+795, inside the +820 B allowance of F1). xdata 1814 B.
Stack 191 B free, margin 107 B. No protected file changed.

T14 is closed. W5 (`technical-writer`) can start with the scope of section 17.4. Open, not blocking: device check DC-T9 (`ui-ux.md` D-35 to D-37). `ui-ux.md` V-143 can say "no playback
starts" in its next edit (D-T43 (2), owner `ui-ux-embedded-designer`).

### 22.5 Final review of D-T44, task T15 (2026-10-15)

Verdict T15: `approved` on 2026-10-15, after the test fixes R1 and R2. The first pass gave `changes_requested`
for the test file `test_receiving.c` only. QA verdict (Q6): `approved` (host level).

| Item | Result |
| --- | --- |
| `test.sh` | 80 of 80 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes, with the `check_asm.sh` post-build step. Run again by `architector`. |
| Memory | Flash 28 090 -> 28 209 B (+119, target +120, hard limit +200). xdata 1817 B (+0). Stack starts at 0x41, 191 B free. |
| `pre-commit` | `reuse lint-file` and `clang-format` pass on the seven changed files. |
| ISR and protected files | No change in `sending.c`, `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c` or `firmware/drivers/`. |
| Engine | `training_hold_result()` sets the hold from the argument. False sets the duration to 0 and keeps the phase start (D-T44 (2), N2). The phase guard stays. |
| Receiving | `rx_is_answer_shown()` serves `rx_draw_item_line()`, `rx_build_label()` and `receiving_handle()`. `receiving_poll()` has no hold call. GAP redraws the labels. `rx_handle_answer()` acts only on `enter`: long replays, tap stops the player and releases the hold. `Next` and `Finish` are `MEM_CODE` texts on the `enter` label path (N3). The `\|\|` in `receiving_handle()` cannot act twice: an ITEM event that gives FAILED returns true first. |
| Tests | AC-T37 in `test_training.c`. V-170 runs 1-5, revised V-99, V-121 and V-136 in `test_receiving.c`. QA: F1-F5 and extra cases in `test_qa_receiving.c`, M1-M8 (14 variants) killed. The change in `test_qa_sending_pass_rate.c` is in the Receiving branch of a shared helper (15.3). |

Change requests for `c-embedded-developer` (tests only, no production change):

| ID | Change |
| --- | --- |
| R1 | `test_v170_answer_state_waits`: read the player call count before the no-op taps (`L`, `M`, `R`, long `M`, long `R`). Assert the same count after them (AC-T38 (4)). `expect_answer_state_quiet_to()` reads the count after the taps, so a stray player call is not seen. Also check `Next` on item 49 of 50 in `test_receiving.c`. Then the developer file tests both sides of the last-item rule of D-T44 (5). |
| R2 | `run_word_session()`: the inner RESULT/GAP loop checks `guard` but does not increase it. With the new `enter` tap in the loop, a fault that keeps RESULT makes the test loop with no time step (QA mutant M1). Give the inner loop its own bound. At that bound, the test fails with an assertion. The `while (training_phase() == TRAINING_PHASE_ITEM)` loop before it gets the same bound. |

R1 and R2 result. Only `test_receiving.c` changed. The production diff is the one of the first pass.
`test_v170_answer_state_waits` reads the player call count before the no-op taps and asserts it after them. The new
`test_answer_state_next_on_item_49` checks `Next` on item 49 of 50 and the blank moment after the tap, with header
`50/50`. Both inner loops of `run_word_session()` stop at 5000 steps with an assertion. With M1, `test_receiving`
fails by that assertion in about 1 s, with no hang (developer evidence). No new QA run is necessary: the change adds
checks to a developer test file and removes none. Run again by `architector`: `test.sh` passes 80 of 80. The
`check_asm.sh` self-test passes 168 of 168. `build.sh` passes with no `check_asm.sh` violation. Flash 28 209 B,
xdata 1817 B, 191 B stack free. `pre-commit` passes.

T15 is closed. Open, not blocking: DC-T10 and `ui-ux.md` D-41 (R-T13).

Review of W6 (2026-10-15): `approved`. `docs/user_manual.md` and `docs/quick_guide.md` match D-T44 and UX-64.

| Item | Result |
| --- | --- |
| Behavior | The answer shows and plays one time, with no time limit. An `enter` tap continues, also during the playback. A hold of `enter` plays the answer again. A long `menu/back` leaves. The other buttons do nothing. `Next`, or `Finish` on the last item. The end screen comes at the tap after the last item. Sending keeps 2.5 s. |
| Places | The manual: the hold table, the Receiving steps, the replay rules and the tip closures. Also the results table and the troubleshooting table. A new section "After the third wrong attempt" has the screen example of `ui-ux.md` 5.14. The quick guide: the steps and the button table. |
| R-T12 | The plug-insertion note says that a closure in the answer state goes on, and that this costs no point. The troubleshooting row names it. |
| R-T13 | The manual says that `Next` is the label of `enter`, not the name of the `next` button, and that `next` does nothing there. The quick guide says the same. |
| Version | `docs/release_notes.md` and `firmware/VERSION` do not change until the user decides the version. |

Note for the next edit of the manual, not blocking: in the results bullet about the last item, put the action first.
Write: "tap `enter` to show the session end screen."

Next: the version decision of the user (plan: MINOR, 0.1.0 to 0.2.0). Then W6 adds the release notes section.

### 22.6 Final review of D-T45 to D-T48, task T16 (2026-10-15)

Verdict T16: `changes_requested` (C1 to C3). QA verdict (Q7): `approved` (host level).

| Item | Result |
| --- | --- |
| `test.sh` | 81 of 81 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes. Run again by `architector`. `check_asm.sh` reports no violation. |
| Memory | Flash 28 209 -> 28 548 B (+339, target +250, hard limit +400). xdata 1817 -> 1818 B (+1, target +0, hard limit +2). Stack starts at 0x41, 191 B free. Deepest chain 71 B, margin 102 B (developer figure, checked in part by `architector`). Accepted by D-T49 (2) to (4). |
| ISR and protected files | No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c`, `koch`, `progress`, `menu` or `firmware/drivers/`. |
| Engine | `training_select_step()` acts only in SELECT. `training_reopen_select()` acts only in END, keeps the selection and reads no tick. It matches D-T46. |
| Screens | `screen_draw_big_text()` is the one 8 x 16 path. The code group formula gives `x = (128 - w) / 2` for one and two patterns, with the 9 px gap. The band derives its cells from the label length (SL-5). The end screen no longer calls the start screen. START comes only from SELECT. The forced dirty pages break D-T49 (1). |
| Modes | `receiving_handle()` and `sending_handle()` lost the END header branch. `sending.c` uses the shared code helpers, and its own mark code is gone. |
| Tests | AC-T40 to AC-T47 have tests. QA: `test_qa_sending_code_group.c`, `qa/qa_training_screens.h`, golden pixel dumps, 19 mutants killed. |

Change requests:

| ID | Owner | Change |
| --- | --- | --- |
| C1 | `c-embedded-developer` | `src/modes/training_screen.c`: remove the `lcd_fb_mark_dirty()` loop from `training_screen_draw_select()` and the `lcd_fb_mark_all_dirty()` call from the END branch of `training_screen_select_input()`. With no other use, the `lcd/lcd_fb.h` include goes too. Developer tests: a step and the switch from END to SELECT expect the pages whose bytes change. The test computes them from a copy of the frame before the event. A step must never dirty page 6 or 7. A Receiving step must never dirty page 5. Run `build.sh`, `test.sh` and `pre-commit`. Report the flash. |
| C2 | `ui-ux-embedded-designer` | Change `ui-ux.md` UX-70 and the redraw budget table of 5.16.4. Also change every vector with `DIRTY(0,1,2,3,4,5)` or "all pages dirty" for a step or for the switch, for example V-105, V-108, V-138, V-142 and V-145. The new rule: a step dirties only the pages that change, inside pages 0-5. The switch dirties only the pages that change. Give the expected masks, or the rule "the changed pages" with a bound. |
| C3 | `qa-embedded` | The `test_qa_*` files: the same change of the dirty expectations as C1. A mutant that marks a page dirty by hand must fail. Then the Q7 verdict again. |

C2 comes first, because C1 and C3 test against its vectors. `architector` updates SL-4, SL-10 and the notes P5 and P6.

C1 to C3 result (2026-10-15). C2: `ui-ux.md` UX-70, 5.16.4 and the vectors give the changed pages. C1: no page is
marked dirty by hand. The label and the big line are byte-stable (D-T50 (2)). C3: QA golden frames match every page
set of the designer, and 23 mutants are killed, 5 of them hand-marking mutants. One expectation fails: the step
between indexes 65534 and 65535 gives `DIRTY(0,1)`. D-T50 (1) accepts it. Flash 28 561 B, xdata 1818 B, stack
starts at 0x41 with 191 B free.

Follow-ups of D-T50:

| ID | Owner | Change |
| --- | --- | --- |
| C4 | `ui-ux-embedded-designer` | UX-70 and the 5.16.4 table: one note for the exception of D-T50 (1). Page 0 is dirty at every step, also at the step between L65535 (index 65534) and L65535 (index 65535). |
| C5 | `qa-embedded` | The one expectation of the saturation step changes from `DIRTY(1)` to `DIRTY(0,1)`, with a reference to D-T50 (1). Then the Q7 verdict again. |
| C6 | `c-embedded-developer` | No code change. Deliver the C1 report: the flash and xdata before and after C1, and the place of `screen_big_length` in xdata. Also the reason for the +13 B, and the `build.sh`, `test.sh` and `pre-commit` results. |

After C4 to C6, `architector` gives the final verdict.

C4 to C6 result (2026-10-15). C4: `ui-ux.md` UX-70 and the 5.16.4 table note the page 0 exception, and V-148 run 2
expects `DIRTY(0,1)`. C5: QA `approved` (host level). The helper `saturation_step()` cites D-T50 (1), and every other
step check stays strict. 23 mutants are killed on the current code. C6: no code change after C1. The cache byte
`screen_big_length` replaces `screen_is_receiving`, so xdata stays at 1818 B. A byte-stable header cost 35 B and was
reverted, as D-T50 (1) asks.

Verdict T16: `approved` on 2026-10-15. Run again by `architector`: `build.sh` passes, and `check_asm.sh` reports no
violation. `test.sh` passes 81 of 81, and the `check_asm.sh` self-test passes 168 of 168. Flash 28 561 B (+352, hard
limit +400, D-T49 (2), D-T50 (2)). xdata 1818 B (+1, hard limit +2). The stack starts at 0x41 with 191 B free. The
deepest chain is 71 B and the margin is 102 B. No protected file changed.

T16 is closed. W7 (`technical-writer`) can start with the scope of section 17.6. The release notes entry waits for
the version decision of the user (proposal: MINOR). Open, not blocking: the device checks DC-T11 and `ui-ux.md` D-42
to D-44, the ring on the end screen, and B-5 on the device. Do not commit `firmware/Tests/tools/__pycache__/`.

### 22.7 Final review of D-T52 to D-T61, task T17 (2026-11-02)

Verdict T17: `approved`. QA verdict (Q8): `approved` (host level). D7 review `approved` (D-T61).

| Item | Result |
| --- | --- |
| `test.sh` | 94 of 94 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes. Run again by `architector`. `check_asm.sh` on `build/CMakeFiles/putikeeg_cw_trainer.dir/src` reports no violation. |
| `pre-commit` | `reuse lint-file` and `clang-format` pass on every changed and new firmware file. Run again by `architector`. |
| Memory | Flash 29 105 -> 29 664 B (+559, target +450, hard limit +700). xdata 1823 -> 1830 B (+7, target +6, hard limit +8). Stack starts at 0x44 with 188 B free, as before. DSEG, overlay and bit bytes do not change. Deepest chain +1 B (QA estimate). ISR frame 18 B. Accepted by D-T62 (1) and (2). |
| ISR and protected files | No change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `buttons.c`, `koch`, `progress`, `eeprom` or `firmware/drivers/`. |
| Engine | `training_skip()` acts in ITEM and in RESULT after WRONG. After WRONG it removes the rejected character. It sets FAILED and the skip flag. An IGNORED call reads no tick. The wrong counter stops at 255. With unlimited attempts, FAILED comes only from a skip. `training_start()` and the GAP to ITEM step clear the flag. It matches D-T53 to D-T55. |
| Settings | Layout version 4 with the CRC position by version. Byte 14 becomes 0 for versions 1 to 3 and on a failed load. Version 4 clears its bits 2-7. Two `_Static_assert`s guard the masks and the CRC position. The vectors of `menu_subsystem_spec.md` 19.4 are in `test_settings_training.c`. |
| Menu | `Settings` and `Settings > Training` follow `menu_subsystem_spec.md` 6.1 and note N6. |
| Modes | Receiving: the long `next` goes to `training_skip()` first, `keyboard_top()` comes before the answer path, and IGNORED does nothing (D-T56, D-T62 (3)). Sending: only event 0x41 calls the skip. The drop flag is set only for a pattern that is not empty, then the pattern and the armed flag are cleared (D-T57). Both modes read their attempt setting once with plain stores (D-T60). |
| Screens | `tx_result_slot()` gives the failed position of D-T59 (1) for the bar and row 5. The status tests the skip flag before it reads the last answer character. `Try <N>` stops at `Try 99+`. The Receiving texts share `. The answer is:`. |
| Tests | AC-T48 to AC-T54 and AC-M13 to AC-M21 have tests. The developer added `test_settings_training.c` and new cases in five test files. QA added five `test_qa_*` files, changed seven, and killed M1 to M14 and X1 to X8. |
| Comments | Short, and they give the reason. No task-status text and no `TODO`. |

Optional, not blocking (no new review needed): `firmware/src/modes/sending.c:86` says "A wrong character: the bar
stays under it." After a skip in ITEM, no wrong character exists. A better text is "The bar stays under the
expected character." Change it only together with a later change of this code.

T17 is closed. W8 (`technical-writer`) can start with the scope of section 17.8. The release notes entry waits for the
version decision of the user (proposal: MINOR). Open, not blocking: the device checks DC-T12 and `ui-ux.md` D-48 to
D-52, and the editorial note E-1 of D-T61 for `ui-ux.md` V-119. Do not commit `firmware/Tests/tools/__pycache__/`.

### 22.8 Final review of D-T63 to D-T67, task T18 (2026-11-03)

Verdict T18: `approved` on 2026-11-03 after C7. The first verdict was `changes_requested` (C7, one comment line).
QA verdict (Q9): `approved` (host level). D8 review `approved` (D-T66).

| Area | Evidence checked by `architector` |
| --- | --- |
| Contract | `settings.h`: id 15, `SETTINGS_ID_COUNT` 16. `settings.c`: mask 0x04, `RECORD_TRAINING_FLAGS_USED` 0x07, the `_Static_assert` over three masks, one row per table for id 15 (0, 1, 1, 0, shift 2). `settings_load()` and `settings_check_record()` have no diff. `menu_tree.c`: `{"On", "Off"}` and the fifth item with fw 3. `sending.c`: the plain-store `bool` and the `else if` branch of the 17.9 sketch. |
| Build | `build.sh` passes with the post-build `check_asm.sh`. Flash 29 664 -> 29 737 B (+73, accepted by D-T67 (2)). xdata 1830 -> 1831 B. Stack starts at 0x44 with 188 B free, as before. |
| Tests | `test.sh`: 95 of 95 pass. The developer test changes stay inside 15.3 and D-T67 (1). The rewritten training flag checks cover three flags, and no check is removed without a stronger one. New vectors with CRC `C8`, `C1`, `32` and `3B` are in `test_settings_training.c`. V-209 to V-213 are in `test_sending.c`. QA added `test_qa_sending_marker.c` and killed M15 to M21. |
| Format | `pre-commit` passes on every changed file. |

| ID | Finding | Required change |
| --- | --- | --- |
| C7 | `firmware/src/modes/sending.c:71`: the comment says the word item has the bar under the next character. With `TX Char Marker` `Off`, this is wrong in ITEM. The coding convention asks for a fix of a wrong comment. | The developer replaces the line with: `/* The item in the 8 x 16 font; in a word item, the bar under the next character (marker On) or the failed one. */` |

C7 check: `sending.c:71` has the required line, and no other line changed. After the approval, the user reviewed the
draw condition and kept the `else if` form for flash size (D-T68). The code is the approved code. `architector`
checks that `sending.c` equals the approved diff before the commit. `build.sh` passes (flash 29 737 B, xdata
1831 B, stack start 0x44, 188 B free). `test.sh` passes 95 of 95. `pre-commit` passes on `sending.c`. T18 is closed.
Open, not blocking: device check DC-T13 and `ui-ux.md` D-48 and D-53 stay unverified until the user tests on the
device. W9 (`technical-writer`) can start with the scope of section 17.9. The version stays 0.1.3 if the user agrees
(proposal of 17.9). Do not commit `firmware/Tests/tools/__pycache__/` or the `.sr` and `.pvs` captures.

### 22.9 Final review of D-T69 to D-T72, task T19 (2026-11-04)

Verdict T19: `approved`. QA verdict (Q10): `approved` (host level). D9 review: `approved` after C8 and C9 (D-T71).

| Area | Evidence checked by `architector` |
| --- | --- |
| Contract | `git diff firmware/src/`: only `sending.c` changes. The ITEM branch is form A of 17.10 (`!tx_is_marker_shown && (bar_slot != 0U)`). The comment above `tx_draw_item_line()` is the 17.10 text. No other production line changes. |
| Build | `build.sh` run by `architector` passes with the post-build `check_asm.sh`. Flash 29 737 -> 29 740 B (+3, target +8). xdata 1831 B. Stack starts at 0x44 with 188 B free, as before. QA measured `sending.c` 0x42B -> 0x42E and forms A, B and C of equal size, so form A stays. DSEG, overlay and bit bytes do not change. |
| Tests | `test.sh` run by `architector`: 95 of 95 pass. `test_sending.c`: the `Off` slot 0 checks follow 15.3. AC-T58 (1) compares the `Off` and `On` frames at each answer length of 0. V-214 checks the pixels (`harness_changed_pages()` gives page 4), as D-T72 says. QA changed only `test_qa_sending_marker.c`: F10 to F14 updated, F15 to F22 added, M22 to M28 killed, M25 in two variants. |
| Format | `pre-commit` passes on `sending.c`, `test_sending.c` and `test_qa_sending_marker.c`. |
| UI | `ui-ux.md` V-214 holds the C8 text, and 5.13.5 holds the C9 text. Editorial, not blocking: the C9 line in 5.13.5 is longer than the lines around it. |

Open, not blocking: device check DC-T14 and `ui-ux.md` D-54 stay unverified until the user tests on the device.
W10 (`technical-writer`) can start with the scope of section 17.10. If the user agrees, the version stays 0.1.3
(proposal of 17.10). Do not commit `firmware/Tests/tools/__pycache__/`, `ann.txt` or the `.sr` and `.pvs` captures.
## 23. Free Training and the Callsigns program

User decisions 2026-11-03 (grilling session Q1 to Q16, plan `fluffy-rolling-gadget.md`). The terms are those of
`GLOSSARY.md` in the repository root: Free Training, program, character set, callsign, prefix, area digit, suffix,
prefix list, learning progress, learned characters, mode. This is a MINOR change (a new function). After the work,
the coordinator asks the user about the version (AGENTS.md). Proposal: MINOR.

Status: specification published on 2026-11-03. Gate G1 passed on 2026-11-03: the user approved the prefix list of 23.2
as it is (D-T99). Gate G2 passed on 2026-11-04: the user approved the screen specification of D10 (D-T100). T20 done on
2026-11-04, and D-T103 rules on its deviations. Q11 done. Final review `approved` on 2026-11-04 (23.13). W11 can
start.

This section adds to sections 5.10, 5.11, 5.12, 11, 12 and 14 to 17. For a free session, this section wins where
they differ. For a Koch session (Receiving or Sending from the main menu), nothing in sections 1 to 22 changes.

### 23.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T73 | User decisions (2026-11-03, plan `fluffy-rolling-gadget.md`, Q1 to Q16). A new menu section, Free Training, holds programs that never change the learning progress. Each program has a configuration screen before the session. The first and only program is Callsigns: sessions of semi-real callsigns in Receiving (RX) or Sending (TX). D-T74 to D-T92 record one agreed behavior each. D-T93 to D-T98 are the architecture of this document. | User decisions. They do not reopen any decision of sections 2 to 22. |
| D-T74 | Menu placement (Q1). Main menu order: `Receiving`, `Sending`, `Free Training`, `Free Input`, `Settings`, `About`. `Free Training` is a submenu with one item, `Callsigns`. So the main menu index of `Free Input` goes from 2 to 3, of `Settings` from 3 to 4, and of `About` from 4 to 5. Six items fit `MENU_VISIBLE_ROWS` (7), so the main menu gets no `i/n` mark. | User decision. |
| D-T75 | Configuration rows and memory (Q2, Q3). The configuration screen of Callsigns has the rows `Mode` and `Chars` and a start action. `Mode` has the values RX and TX (default RX). `Chars` has the values Learned and Full (default Learned). The values stay in RAM (`static MEM_XDATA` in `free_training.c`) until a power-off. A leave and a new entry keep them. The C start-up value 0 gives the defaults: RX is `TRAINING_MODE_RECEIVING` (0), and Learned is `false` of `free_training_is_full`. No EEPROM change, no new settings id, no settings layout change. | User decision. Zero values for the defaults need no init code. |
| D-T76 | Learned (Q4). Learned is the learned characters of the selected mode at the speed of that mode: `koch_learned_count(progress_level(mode, speed))`, `speed` = `RX Speed` for RX and `TX Speed` for TX. This is the earned level, the level that the start screen of Receiving or Sending preselects. The character count of the set is that count, capped at `KOCH_WORD_ALPHABET_MAX` (40), so no prosign is in the set. Full is `KOCH_WORD_ALPHABET_MAX` (40): all 26 letters, all 10 digits, and `.`, `,`, `/`, `?`. The count is read at the start action. | User decision. The cap matters at level indexes 60 and 61, where the learned count is 42 and 43. |
| D-T77 | No digit learned blocks the start (Q5). If `callsign_is_possible(count)` returns false, the start action does not start a session. The screen shows a message (text and place: D10, U-39). Mode and Chars do not change. With the prefix list of 23.2, the first digit `0` is Koch character index 17. So Learned blocks the start at each level index below 24 (shown L1 to L24). It allows the start from index 24 (shown L25, learned count 18). Full never blocks. | User decision. One function gives the rule, so the screen and the engine cannot disagree. |
| D-T78 | Callsign shape (Q6, Q7). A callsign is a prefix, then an area digit, then a suffix of 1 to 3 letters. The suffix length has the weights 1:2:2 (1 letter 20 %, 2 letters 40 %, 3 letters 40 %). Each suffix letter is a letter of the character set with equal chance. A callsign holds only the letters A to Z and the digits 0 to 9. It holds no `/` and no portable form. | User decision. |
| D-T79 | Prefix pick (Q8). If every character of a prefix is in the character set, the prefix is allowed. The prefix is one of the allowed prefixes of the list, each with equal chance. The pick uses the fair pick of D-T94, not `rng_below()`. Since D-T132, the pick is `rng_fair_below()` of `util/rng.h`, with the same results. | User decision. `rng_below(100)` gives 3 of 256 high-byte values to 56 results and 2 of 256 to 44 results. That is a ratio of 3:2, not an equal chance. |
| D-T80 | Area digit (Q11). The area digit is one of the digits of the character set, each with equal chance. With Full, it is 0 to 9 with equal chance. | User decision. |
| D-T81 | Own-digit prefixes (Q10). A prefix that holds its own area digit (for example `KH6`) gets no extra digit. The list holds at most 10 such prefixes. Rule of the code table: a prefix of 3 characters holds its own area digit. A prefix of 1 or 2 characters does not. A host test proves that each 3-character entry ends with a digit. | User decision. The length rule needs no flag bit and no mask in the code. A user change of the list that breaks the rule goes to `architector` first. |
| D-T82 | Length limit (Q11). A callsign has at most 8 characters. With prefixes of at most 3 characters, a callsign has 3 to 6 characters: a 1- or 2-character prefix gives at most 2 + 1 + 3, and a 3-character prefix gives at most 3 + 3. A `_Static_assert` proves `CALLSIGN_LENGTH_MAX <= KOCH_WORD_LEN_MAX`. | User decision. The item buffer (`TRAINING_TEXT_SIZE`, 9 bytes) and the player (`PLAYER_TEXT_MAX`, 8) hold every callsign. |
| D-T83 | `Max Word Length` does not apply (Q12). The engine takes no word length from it in a free session. The modes still pass their read value to `training_prepare()`, and the engine ignores it for a free session. | User decision. |
| D-T84 | Session length (Q13). A free session has 20 items: `TRAINING_FREE_ITEMS`. | User decision. |
| D-T85 | Reuse of the training settings (Q14). A free session follows `RX Attempts` or `TX Attempts` (D-T53, D-T60), the long `next` skip (D-T54 to D-T57) and, in TX, `Show CW Code`. The retry status, the skip status and the answer state are those of a Koch word session. | User decision. The engine and the modes run the same code. |
| D-T86 | RX keyboard (Q15). RX uses the keyboard of a word session: `keyboard_reset()` with the character count of the set. The keyboard holds every character of the set in keyboard order. If the set holds `.`, `,`, `/` or `?`, the keyboard holds them too. Callsigns never hold these four characters. | User decision. The keyboard code does not change. |
| D-T87 | TX check (Q15). TX checks each callsign as one word, by the Sending rules: each character at once, the word-space error and the pause limit of D-T30 and D-T31. | User decision. |
| D-T88 | Speeds and other settings (Q15). RX plays at `RX Speed` and `RX Eff. Speed`. TX keys at `TX Speed` and `TX Eff. Speed`. `Tone`, `Ramp`, `Key Type`, `Paddle` and `Prosigns` apply as in the modes. Each mode reads its settings once at the session start (UX-49). | User decision. |
| D-T89 | Free outcome (Q16). A free session has no pass and no fail. At the end, the outcome is `TRAINING_OUTCOME_FREE`, and the end screen shows the score (layout: D10, U-42). An `enter` press on the end screen opens the configuration screen with the same Mode and Chars. A `menu/back` press on the configuration screen opens the Free Training list with the cursor on `Callsigns`. | User decision. |
| D-T90 | No progress write (Q16). Nothing in Free Training calls `progress_advance()`, `progress_save()` or `progress_reset()`. The EEPROM gets no erase and no write. The levels in RAM, the main menu levels and the selected levels of Receiving and Sending do not change. | User decision. Free Training never changes the learning progress (`GLOSSARY.md`). |
| D-T91 | `Reset Statistics` does not touch Free Training (Q16). It resets the progress record only, as before. Mode and Chars are not statistics and do not change. | User decision. No code change in `stats` or `progress`. |
| D-T92 | Prefix list (Q8, Q10). The list holds about 100 prefixes. It holds the most active entities on the air (high log counts in big contests). It holds all Ukrainian prefixes (`UR` to `UZ`, `EM` to `EO`). It holds at most 10 prefixes with their own area digit. It holds no prefix of an entity in political dispute. 23.2 gives the list. Gate G1 passed: the user approved the list as it is (D-T99). If D-T81 still holds, a change of the list after G1 changes only the table content and the test reference. | User decision. The user approved the content at G1. The rule and the format are fixed here. |
| D-T93 | Engine free state (section 23.4). `training_set_free(char_count)` comes right after `training_prepare()`. It sets the free flag and stores the character count. `training_prepare()` clears the flag. With the flag, `training_start()` sets 20 items, and the GAP to ITEM step calls `callsign_make()`. `training_alphabet_count()` returns the stored count. The finish gives `TRAINING_OUTCOME_FREE` with no progress call. All other engine rules do not change. | `training_prepare()` keeps its signature, so no test of section 15.3 changes. The single parameter comes in a register: no new xdata parameter bytes. A Koch mode entry always calls `training_prepare()`, so the free state cannot leak into a Koch session. |
| D-T94 | Fair pick (section 23.3). `callsign.c` has a static helper that gives 0..n-1 with exactly equal chance. It reads the high byte of `rng_next()` until the byte is below `n * (255 / n)`, then returns the byte modulo n. All picks of the generator use it, the suffix length steps too. `rng_below()` does not change. Changed by D-T132: `callsign.c` has no static helper and calls `rng_fair_below()` (D-T119), the same algorithm. | `rng_below()` stays as it is, because its values are part of AC-T3 and of the item tests (section 7). The limit is a multiple of n, so each result gets the same count of byte values. The limit is at least 128, so a pick needs at most 2 reads on average. The RNG passes all 65 535 non-zero states, the high byte 0 is among them, and 0 is below every limit. So the loop always ends. 8-bit `DIV AB` and `MUL AB` only: no library helper. |
| D-T95 | Free Training mode module (section 23.5). `free_training.c` owns the menu screen `MENU_SCREEN_FREE_TRAINING`, the configuration screen, Mode and Chars. Engine phase IDLE is the configuration screen. The start action calls `receiving_start_free()` or `sending_start_free()`. During GAP, ITEM and RESULT, `free_training.c` passes polls and events to the Receiving or Sending code. In END, `free_training.c` handles the events itself. The free flow never uses phase SELECT for input, `training_select_step()`, `training_reopen_select()` or `training_screen_select_input()`. | `menu.c` knows one screen for the program. Receiving and Sending keep their session code and get only one entry function each. A new prepare at each start lets the user change Mode between sessions. The Koch start screen and its selector never show in a free session. |
| D-T96 | Main menu levels. `draw_item_row()` in `menu_render.c` shows `L<n>` only for `MENU_MODE_RECEIVING` and `MENU_MODE_SENDING`. The test changes from `target != MENU_MODE_FREE_INPUT` to `target <= MENU_MODE_SENDING`, with the existing compile-time check of D-T41 (0 and 1). The `Free Training` row (a submenu) shows `>`. The `Callsigns` row shows no value. | Without this change, the new mode id shows a level that does not exist. |
| D-T97 | Long `menu/back`. In every state of Callsigns, a long `menu/back` stops the session and opens the Free Training list with the cursor on `Callsigns`. The states are the configuration screen, the start pause, the item, the result, the blank moment and the end screen. `menu.c` does this as for every mode screen (section 12.1, `ui-ux.md` 6.1). If D10 needs another target, the designer reports to `architector` first. | The existing rule and code apply with no change. The user can always leave with one action. |
| D-T98 | Test seams (section 23.8). The tests use two seams. The session seam is the engine API and the free entries of the modes. The menu seam is `menu_handle()`, `menu_poll()`, `menu_render()` and the LCD frame. The generator has no seam of its own. Its tests run through the session seam, with the real RNG and the real `callsign.c`. | The user decision of the plan. The generator has one caller, the engine. Tests at the session seam prove what the user sees: the items of a session. |
| D-T99 | User decisions of gate G1 (2026-11-03). (1) The user approved the prefix list of 23.2 as it is: 100 prefixes, 10 with their own area digit, 12 Ukrainian. (2) The list keeps `UU`. (3) Q-T3: Russia (`UA` to `UI`, `R`) and Belarus (`EU` to `EW`) stay out of the list. | User decisions. T20 Part A can start. |
| D-T100 | Gate G2 (2026-11-04): the user approved the screen specification of D10, `ui-ux.md` section 5.21. Accepted UI values: UX-83 to UX-91, V-216 to V-234, device checks D-55 to D-58, and the contract facts C-1 to C-7 of 5.21.7. (1) `Chars` shows `Learned L<n>`, the shown level of the mode at its speed (U-40, UX-86). (2) A `menu/back` press on the free end screen opens the Free Training list (U-43, UX-90). So `free_training_handle()` returns true for it. (3) The header shows `Callsigns` in columns 9-17 (UX-88). (4) The free end screen shows `Score <c>/20` in row 2 and the `OK` band in row 7, and rows 1 and 3-6 stay blank (UX-89). (5) The configuration screen draws the whole screen at each change. Only the pages whose bytes change get dirty (UX-91). U-37 to U-44 are closed (23.11). | Every value fits D-T73 to D-T99 and FT-1 to FT-10. No interface of 23.3 to 23.6 changes. |
| D-T101 | The focused `Start` band of the configuration screen. `screen_draw_band()` in `training_screen.c` becomes `void training_screen_draw_band(const char* label)`, declared in `training_screen_internal.h`. The body and the pixels do not change. The start screen and the end screen call it as before. `free_training.c` calls it for `Start` with the focus. Without the focus, it draws `Start` with `training_screen_compose()`, `training_screen_append()` and `training_screen_draw_centered(TRAINING_SCREEN_LAST_ROW)`. | One copy of the band code, so the band of 5.21.2 equals the `Start` band of 5.16.1 by construction. The change costs about 0 B flash. A second copy in `free_training.c` costs about 40 B and can drift from SL-5. |
| D-T102 | The rows `Mode` and `Chars`. `free_training.c` draws the row band and the edit field of `ui-ux.md` 5.2 and 5.4 itself, with `gfx` and the `training_screen` helpers (C-6). One static helper draws one row: the label, the value right-aligned to column 22, and for the state the band or the edit field with its markers. After inverted text, it sets the gap line y 8r off across the band, as `finish_band()` does in `menu_render.c`. The row helpers of `menu_render.c` stay as they are. Only D-T96 changes that file. The `Learned L<n>` text is built in `training_screen_text`. | The `menu_render.c` helpers are `static` and read the menu state: `render_row`, `render_index`, the menu stack, `menu_item_t` and `settings_get()`. A shared version needs a new interface out of the private menu code and a change in a file with many pixel tests. The own helper costs about 150 B inside the flash estimate of 23.7. The QA golden frames of V-216 to V-234 prove the pixels. |
| D-T103 | Rulings on the T20 deviations (2026-11-04), before Q11. `architector` read the code and built it again. (1) Accepted: the redraw of the configuration screen. `lcd_fb` sets a page dirty at each byte change and keeps it dirty for the rest of the redraw. So a clear and a redraw of the same pixels makes a page dirty. C-1 of `ui-ux.md` 5.21.7 does not hold for a full redraw. `free_training.c` draws the title only at an opening. A part without the focus writes its final pixels once, as a full row of 25 cells. A focus step clears only the row that loses the focus. A blocked start draws only rows 4 and 5. FT-11 is revised: the binding result is the pixels and the dirty pages of V-216 to V-234, not a full redraw at each change. (2) Accepted: `Start` without the focus is a `MEM_CODE` row of 25 cells, drawn with `training_screen_draw_text()`. `training_screen_draw_centered()` clears the row first and so makes page 7 dirty. The pixels equal the centered text of D-T101. `Start` with the focus uses `training_screen_draw_band()`, as D-T101 says. (3) Accepted: the band of a row comes from `LCD_PIXEL_INVERT` over normal text on a cleared row, then `LCD_PIXEL_OFF` on the gap line. The pixels equal the inverted text on a filled band of `menu_render.c`. Q11 proves it against the frames of 5.21.2. (4) Accepted: the last step of V-223 (a power-on gives RX and Learned) has no host form, because a test process cannot reset the static values. The first entry of a fresh test process is the power-on case. The power cycle itself is a device check. (5) Accepted: `receiving_start_free()` and `sending_start_free()` call `receiving_enter()` and `sending_enter()` in place of a new static helper. The read order, the values and the `training_prepare()` call are the same as 23.5 asks, and the code is smaller. The count waits in `rx_count` and `tx_mark_count`. `rx_draw_item_line()` sets `rx_count` again before it reads it, and the first element of a character sets `tx_mark_count` to 0. (6) Accepted: the generator keeps the family (digits or letters) in bit 7 of its scan index, so it stays at 6 B xdata. Past the list, the prefix scan reads NUL, so a call against the precondition stays in bounds (+12 B). D-T81 has no direct table check, because the table is `static`. The 23.2 table meets D-T81 (checked by `architector` with a script on 2026-11-03), and AC-T60 (4) proves that the code table equals the 23.2 table. (7) Accepted: `free_training.c` includes `lcd/lcd_fb.h` for `LCD_WIDTH` and the `LCD_PIXEL_*` values only. It calls no `lcd_fb_*` function. FT-10 is extended with this include. (8) Memory, measured again by `architector`: flash 29 664 -> 32 223 B (+2559, target +2000, hard limit +2600). xdata 1830 -> 1844 B (+14, target +18). DSEG, OSEG and bit bytes +0. Stack 188 B free. `callsign.c` has 926 B flash: 626 B code and the 300 B table. Its target is 700 B, and the user limit is 1024 B. It has 6 B xdata and no DSEG, OSEG or BSEG bytes. Part A +1013 B (target +800 B). All accepted: each value is below its hard limit and the user limits hold. Only 41 B of flash remain below the hard limit. A later change that passes +2600 B goes to `architector` first. (9) The baseline of 23.7 came from a stale build. The measured baseline of this branch is flash 29 664 B and xdata 1830 B, the final T17 values of D-T62. 23.7 is corrected. | (1) to (3) The vectors are the observable contract, and they pass. The code meets them with fewer dirty pages. (4) A host process has no power cycle. (5) and (6) The behavior and the RNG order equal 23.3 and 23.5. (8) The image uses 32 223 of 61 440 B. No internal RAM changed. |
| D-T104 | Rulings of the final review (2026-11-04) on the Q11 findings. (1) AC-T60 (2) is corrected. `rng_below(100)` gives the shares 1.172 % and 0.781 %, and both are inside the old bound of 0.75-1.25 %. So that bound does not catch mutant M1. The new rule compares two groups of prefix positions, and the exact model of AC-T60 (4) stays the main proof. (2) Stack: the summed-push bound goes from 75 B to 82 B (+7 B, target +6 B). `architector` measured it again with the QA script on the baseline and the new build. The deepest chain is `menu_handle` -> `free_training_handle` -> `ft_handle_config` -> `ft_start` -> `free_training_render` -> `sending_render` -> `tx_draw_input` -> ... -> `lcd_fb_set_pixel`. The margin is 188 - (82 + 16) = 90 B, above 64 B. Accepted. The developer figure of +1 B was wrong. (3) M17 is an equivalent mutant, so Q11 does not have to kill it. Only a blocked start sets the message flag. Only a value step or an opening clears it. A start that succeeds needs a state with no message, focus on `Start` and no edit mode. So after a session, `ft_open()` on the `enter` path of the end screen changes no state that a test can see. The call stays, because C-7 asks for it, and a later change of the start rule can make it visible. (4) Accepted: `HB` with the area digit 0 gives the same text as `HB0`. The same holds for `OH` and 0, `EA` and 6 or 8, and `CT` and 3. Callsigns are semi-real (`GLOSSARY.md`), and D-T80 gives each digit of the set the same chance. Each such text has the shape of a real callsign. No code change. | (1) A test bound must fail on the mutant that it is for. (2) and (4) are inside the limits. (3) No input sequence can show the mutant. |

### 23.2 Prefix list (approved at gate G1)

Status: approved by the user on 2026-11-03, with no change (D-T99).

Rule (D-T92). The list takes the entities with high log counts in big contests (CQ WW, CQ WPX, IARU HF). It takes all
12 Ukrainian prefixes and the 10 own-digit prefixes that are most common on the air. Some entities with a large
amount of activity get more than one prefix: United States 5, Germany 4, England 2, Italy 3, Japan 3, Canada 2,
Spain 2, Poland 2, Brazil 2. With the equal chance of D-T79, an entity with more prefixes comes more often.

The list leaves out these entities, because they are in political dispute:

- Taiwan (`BV`), Kosovo (`Z6`), Western Sahara (`S0`) and Palestine (`E4`).
- Northern Cyprus (`1B`), Falkland Islands (`VP8`), Gibraltar (`ZB2`) and Ceuta and Melilla (`EA9`).
- Chagos and Diego Garcia (`VQ9`), Guantanamo Bay (`KG4`), Spratly Islands (`1S`) and Scarborough Reef (`BS7`).
- The Sovereign Military Order of Malta (`1A`), which is not a state.

Russia (`UA` to `UI`, `R`) and Belarus (`EU` to `EW`) are among the most active entities in big contests. The list
leaves them out. This is the user answer to Q-T3 (section 20, D-T99). The list keeps `UU` by the user decision.

The order of the table is the order of the code table. The pick of D-T79 counts in this order, so the test reference
uses the same order. "Own digit" = the prefix holds its own area digit (D-T81): the callsign is the prefix and the
suffix, with no extra digit.

| No. | Prefix | Entity | Own digit |
| ---: | --- | --- | --- |
| 1 | `UR` | Ukraine | No |
| 2 | `US` | Ukraine | No |
| 3 | `UT` | Ukraine | No |
| 4 | `UU` | Ukraine | No |
| 5 | `UV` | Ukraine | No |
| 6 | `UW` | Ukraine | No |
| 7 | `UX` | Ukraine | No |
| 8 | `UY` | Ukraine | No |
| 9 | `UZ` | Ukraine | No |
| 10 | `EM` | Ukraine | No |
| 11 | `EN` | Ukraine | No |
| 12 | `EO` | Ukraine | No |
| 13 | `K` | United States | No |
| 14 | `W` | United States | No |
| 15 | `N` | United States | No |
| 16 | `AA` | United States | No |
| 17 | `KB` | United States | No |
| 18 | `KH6` | Hawaii | Yes |
| 19 | `KL7` | Alaska | Yes |
| 20 | `KP4` | Puerto Rico | Yes |
| 21 | `KH2` | Guam | Yes |
| 22 | `VE` | Canada | No |
| 23 | `VA` | Canada | No |
| 24 | `XE` | Mexico | No |
| 25 | `CO` | Cuba | No |
| 26 | `P4` | Aruba | No |
| 27 | `HK` | Colombia | No |
| 28 | `PY` | Brazil | No |
| 29 | `PU` | Brazil | No |
| 30 | `LU` | Argentina | No |
| 31 | `CE` | Chile | No |
| 32 | `CX` | Uruguay | No |
| 33 | `DL` | Germany | No |
| 34 | `DK` | Germany | No |
| 35 | `DJ` | Germany | No |
| 36 | `DO` | Germany | No |
| 37 | `SP` | Poland | No |
| 38 | `SQ` | Poland | No |
| 39 | `OK` | Czech Republic | No |
| 40 | `OM` | Slovakia | No |
| 41 | `HA` | Hungary | No |
| 42 | `YO` | Romania | No |
| 43 | `LZ` | Bulgaria | No |
| 44 | `YU` | Serbia | No |
| 45 | `9A` | Croatia | No |
| 46 | `S5` | Slovenia | No |
| 47 | `E7` | Bosnia and Herzegovina | No |
| 48 | `Z3` | North Macedonia | No |
| 49 | `SV` | Greece | No |
| 50 | `5B` | Cyprus | No |
| 51 | `TA` | Turkey | No |
| 52 | `ER` | Moldova | No |
| 53 | `OE` | Austria | No |
| 54 | `HB` | Switzerland | No |
| 55 | `HB0` | Liechtenstein | Yes |
| 56 | `I` | Italy | No |
| 57 | `IK` | Italy | No |
| 58 | `IZ` | Italy | No |
| 59 | `IS0` | Sardinia | Yes |
| 60 | `9H` | Malta | No |
| 61 | `F` | France | No |
| 62 | `ON` | Belgium | No |
| 63 | `PA` | Netherlands | No |
| 64 | `LX` | Luxembourg | No |
| 65 | `G` | England | No |
| 66 | `M` | England | No |
| 67 | `GM` | Scotland | No |
| 68 | `GW` | Wales | No |
| 69 | `EI` | Ireland | No |
| 70 | `EA` | Spain | No |
| 71 | `EC` | Spain | No |
| 72 | `EA6` | Balearic Islands | Yes |
| 73 | `EA8` | Canary Islands | Yes |
| 74 | `CT` | Portugal | No |
| 75 | `CT3` | Madeira Islands | Yes |
| 76 | `OZ` | Denmark | No |
| 77 | `SM` | Sweden | No |
| 78 | `LA` | Norway | No |
| 79 | `OH` | Finland | No |
| 80 | `OH0` | Aland Islands | Yes |
| 81 | `TF` | Iceland | No |
| 82 | `ES` | Estonia | No |
| 83 | `YL` | Latvia | No |
| 84 | `LY` | Lithuania | No |
| 85 | `4X` | Israel | No |
| 86 | `A6` | United Arab Emirates | No |
| 87 | `UN` | Kazakhstan | No |
| 88 | `VU` | India | No |
| 89 | `BY` | China | No |
| 90 | `HL` | South Korea | No |
| 91 | `JA` | Japan | No |
| 92 | `JH` | Japan | No |
| 93 | `JR` | Japan | No |
| 94 | `DU` | Philippines | No |
| 95 | `YB` | Indonesia | No |
| 96 | `VK` | Australia | No |
| 97 | `ZL` | New Zealand | No |
| 98 | `ZS` | South Africa | No |
| 99 | `CN` | Morocco | No |
| 100 | `D4` | Cape Verde | No |

Totals: 100 prefixes, 10 with their own digit, 12 Ukrainian. The longest prefix has 3 characters.

Facts for the tests, from this list and the Koch order of section 5.6:

| Count | Characters of the set | Allowed prefixes | Area digits |
| ---: | --- | --- | --- |
| 17 | `KMRSUAPTLOWI.NJEF` | 35 (no digit: not possible) | none |
| 18 | `KMRSUAPTLOWI.NJEF0` | 36, list below | `0` |
| 40 | all letters, all digits, `.`, `,`, `/`, `?` | all 100 | `0` to `9` |

The 36 allowed prefixes at count 18, in table order:

```text
UR US UT UU UW EM EN EO K W N AA PU LU SP OK OM TA ER OE I IK IS0 F ON PA M EI EA SM LA TF ES UN JA JR
```

`qa-embedded` computes these sets again from the table, so a wrong fact here shows as a test failure, not as a wrong
oracle.

### 23.3 Callsign generator: `callsign/callsign.h` (new)

Files: `firmware/inc/callsign/callsign.h`, `firmware/src/callsign/callsign.c`. Main loop only. No ISR reads or
writes its state.

```c
#include <stdbool.h>
#include <stdint.h>
#include "mcu/compiler.h"

#define CALLSIGN_PREFIX_SIZE 3U  /* characters of the longest prefix; a 3-character prefix holds its own area digit (D-T81) */
#define CALLSIGN_SUFFIX_MAX 3U
#define CALLSIGN_LENGTH_MIN 3U
#define CALLSIGN_LENGTH_MAX (CALLSIGN_PREFIX_SIZE + CALLSIGN_SUFFIX_MAX)  /* 6, D-T82 */

/**
 * True when the first @p char_count Koch characters hold at least one digit, at least one letter and every character
 * of at least one prefix of the list (D-T77). Uses no RNG.
 */
bool callsign_is_possible(uint8_t char_count);
/**
 * Writes one callsign from the first @p char_count Koch characters, then a NUL, to @p text (at least
 * CALLSIGN_LENGTH_MAX + 1 bytes). Returns its length, CALLSIGN_LENGTH_MIN..CALLSIGN_LENGTH_MAX. Uses the RNG in the
 * order of section 23.3. Call it only when callsign_is_possible(@p char_count) is true.
 */
uint8_t callsign_make(uint8_t char_count, char MEM_XDATA* MEM_XDATA text);
```

Definitions:

- If `koch_index_of(c) < char_count`, the character `c` is in the set. A count above 40 gives the same set as 40 for
  callsigns, because the Koch characters 40 to 42 are prosigns.
- The digits of the set are the Koch characters `koch_char(i)`, `i < char_count` and `i < KOCH_CHAR_COUNT`, with a
  value from `'0'` to `'9'`, in Koch order. The letters of the set are the same with a value from `'A'` to `'Z'`.
- The prefix list is `static const MEM_CODE char[CALLSIGN_PREFIX_COUNT][CALLSIGN_PREFIX_SIZE]` in the order of 23.2.
  A prefix of 1 or 2 characters has `'\0'` in the unused bytes. `CALLSIGN_PREFIX_COUNT` is private to
  `callsign.c`, and a `_Static_assert` proves that it is at most 255.
- Fair pick of n (D-T94): for n = 0, the result is 0 and the RNG does not step. Else
  `limit = n * (255 / n)` in 8 bits. Read `r = (uint8_t)(rng_next() >> 8)` again until `r < limit`. The result is
  `r % n`. Since D-T132, the pick is `rng_fair_below(n)` of `util/rng.h`, not a static helper.
- The k-th allowed item is the item with k allowed items before it, in list order or Koch order.

`callsign_make()` steps, with the RNG order binding (tests can predict each callsign from a seed):

1. Prefix. n = the count of allowed prefixes. k = fair pick of n. Copy the k-th allowed prefix to `text`.
2. Area digit, only after a prefix of 1 or 2 characters. n = the count of digits of the set. k = fair pick of n.
   Append the k-th digit.
3. First suffix letter. n = the count of letters of the set. k = fair pick of n. Append the k-th letter.
4. Fair pick of 5. A result of 0 ends the suffix (1 letter). Else append a second letter as in step 3.
5. After a second letter: fair pick of 2. A result of 0 ends the suffix (2 letters). Else append a third letter as in
   step 3.
6. Write the NUL. Return the length.

So the suffix length has the chances 1/5, 4/5 x 1/2 = 2/5 and 2/5: exactly 1:2:2 (D-T78).

`callsign_is_possible()`: the count of digits of the set, the count of letters of the set and the count of allowed
prefixes are all above 0. With the list of 23.2, the result is false for 0 to 17 and true for 18 to 255.

Rules for the code:

- The module includes `koch/koch.h` and `util/rng.h`. It calls `koch_char()`, `koch_index_of()` and
  `rng_fair_below()` (D-T132). It does not call `rng_below()` or `rng_next()`.
- Memory: at most 6 B xdata for the whole module, parameters included. No `MEM_DATA`, no `MEM_BIT`, no overlay bytes,
  no `bool` from a compare. One layout fits in 6 B. The count takes 1 B, and the `text` parameter takes 2 B. The
  write position takes 1 B. Two work values, the loop index and the pick, take 1 B each. The fair pick takes the shared work value
  and its result goes back to it (`callsign_work = rng_fair_below(callsign_work)`, D-T132). The step order above needs no
  byte for the suffix length. Another layout is allowed inside the same limits.
- Flash: below 1024 B for the module, the 300 B table included (user limit). Target: at most 700 B.
- Time: about 4,400 loop steps of `koch_index_of()` for the first pass with Full. The estimate at 24 MHz is below 5 ms
  for each callsign. It runs once per item, in the GAP to ITEM step. Device check DC-T15.

### 23.4 Session engine: free sessions (`modes/training.h`, `modes/training.c`)

Additions to section 5.10:

```c
#define TRAINING_FREE_ITEMS 20U  /* items of a free session (D-T84) */

#define TRAINING_OUTCOME_FREE 5U /* a free session ended: no pass or fail, no level change, no save (D-T89, D-T90) */

/**
 * Right after training_prepare(): the next sessions are free sessions (D-T93). Each item is
 * callsign_make(@p char_count, ...). training_prepare() ends the free state. No phase check.
 */
void training_set_free(uint8_t char_count);
/** True from training_set_free() to the next training_prepare(). */
bool training_is_free(void);
```

The comment of `training_alphabet_count()` changes to: "Free session: the count of training_set_free(). Else
`koch_alphabet_count()` of the session level."

State (section 11.1), two new `static MEM_XDATA` values in `training.c`: the free flag (`bool`, set with plain
stores) and the character count (`uint8_t`).

Changes of the transitions of section 11.2 for a free session:

| From | Trigger | Actions | To | Event |
| --- | --- | --- | --- | --- |
| any | `training_prepare(...)` | As before. Also: free flag off. | SELECT | - |
| any | `training_set_free(count)` | Free flag on. Store the count. Nothing else changes. | same | - |
| any | `training_start()`, free | As before, then item count = `TRAINING_FREE_ITEMS`. | GAP | - |
| GAP | duration passed (poll), free | As before, but `callsign_make(count, item)` in place of `koch_make_item()`. | ITEM | ITEM |
| RESULT | duration passed, last item, free | Finish: outcome `TRAINING_OUTCOME_FREE`. No `progress_level()` compare, no `progress_advance()`, no `progress_save()`. The selected level does not change. | END | END |

All other rows of 11.2 and all of 11.3 hold with no change: checks, wrong counter, unlimited attempts, skip, hold,
delays, score and events.

In a free session, these accessors have no meaning, and no screen reads them:

- `training_level()`, `training_shown_level()` and `training_new_shown_level()`.
- `training_selected_level()` and `training_earned_level()`.
- `training_learned_count()`, `training_kind()` and `training_pass_threshold()`.

 `training_select_step()` and
`training_reopen_select()` keep their behavior, and the free flow never calls them (D-T95).

Implementation limits: no change of the signature of any existing function. `training.c` includes
`callsign/callsign.h`. Target: at most +80 B flash and +2 B xdata.

### 23.5 Free Training mode and the hand-off

New files: `firmware/inc/modes/free_training.h`, `firmware/src/modes/free_training.c`. Main loop only. Only `menu.c`
calls the functions of `free_training.h`.

```c
/* free_training.h */
#include <stdbool.h>
#include "buttons/buttons.h"

/** Opens the configuration screen of Callsigns with Mode and Chars from RAM (D-T75). training_stop(). Draws nothing. */
void free_training_enter(void);
/** Draws the whole screen for the current state. menu_render() calls it after the clear. */
void free_training_render(void);
/** In a session (engine phase not IDLE): receiving_poll() or sending_poll() of the session mode. Else nothing. */
void free_training_poll(void);
/**
 * Applies @p event (never a long menu/back, section 23.6). Returns true when the user leaves to the Free Training
 * list. Configuration screen and end screen: the controls of D10. GAP, ITEM and RESULT: receiving_handle() or
 * sending_handle().
 */
bool free_training_handle(button_event_t event);
/** Stops a running session with receiving_leave() or sending_leave(). Keeps Mode and Chars. Draws nothing. */
void free_training_leave(void);
```

Additions to `modes/receiving.h` and `modes/sending.h`:

```c
/**
 * Free session entry (D-T95). As receiving_enter(): rng_seed(tick_now()), the settings read once, the tone. Then
 * training_prepare(TRAINING_MODE_RECEIVING, ...), training_set_free(@p char_count) and the session start of
 * rx_start_session(): tap mode on, training_start(), keyboard_reset(training_alphabet_count()). Phase GAP. Draws nothing.
 */
void receiving_start_free(uint8_t char_count);
/**
 * Free session entry (D-T95). As sending_enter(): rng_seed(tick_now()), the settings read once, the tone. Then
 * training_prepare(TRAINING_MODE_SENDING, ...), training_set_free(@p char_count) and tx_start_session(): enter
 * disabled, keyer started, flags cleared, training_start(). Phase GAP. Draws nothing.
 */
void sending_start_free(uint8_t char_count);
```

Rules of the mode files:

- One static helper in each mode file reads the settings and sets the tone. `receiving_enter()` and
  `receiving_start_free()` both call it (the same in Sending). The read order and the values do not change.
- `char_count` arrives in a register. It must live across the settings reads, so it goes to xdata at once: a new
  `static MEM_XDATA` byte, or an existing work value with no nested use in that call. No internal RAM.
- `receiving_render()`, `receiving_poll()`, `receiving_handle()` and `receiving_leave()` do not change, and the same
  for Sending. The END event of the poll draws the header and `training_screen_draw_end()`, as before.

Rules of `free_training.c`:

| ID | Rule |
| --- | --- |
| FT-1 | State: Mode (`static MEM_XDATA uint8_t free_training_mode`, a `TRAINING_MODE_*` value) and Chars (`static MEM_XDATA bool free_training_is_full`). Plain stores only. Screen state of D10 (C-3): the focus (`Mode`, `Chars` or `Start`), the edit flag and the message flag, in at most 2 B of xdata. Each opening of the configuration screen sets the focus to `Start` and clears the edit flag and the message flag. It keeps Mode and Chars (C-7). The two openings are `free_training_enter()` and the `enter` press on the free end screen (FT-6). |
| FT-2 | The configuration screen is engine phase IDLE. A session runs in every other phase. No extra flag. |
| FT-3 | Character count at the start action (D-T76): Full gives `KOCH_WORD_ALPHABET_MAX`. Learned gives `koch_learned_count(progress_level(mode, (uint8_t)settings_get(speed id)))`, capped at `KOCH_WORD_ALPHABET_MAX`. The speed id is `SETTINGS_ID_RX_WPM` for RX and `SETTINGS_ID_TX_WPM` for TX. A compile-time check proves the mode values and the speed ids, as D-T41 does in `menu_render.c`. |
| FT-4 | Start action (control of D10): compute the count. If `callsign_is_possible(count)` is false: the message of D10, no session (D-T77). Else `receiving_start_free(count)` or `sending_start_free(count)`, then clear rows 0-7 with pixel writes and call `receiving_render()` or `sending_render()`. No `rng_mix()` at the start: the entry already seeds the RNG with the tick of the press. A mix with the same tick gives the state 0 and so the fixed `RNG_SEED_FALLBACK`. |
| FT-5 | GAP, ITEM and RESULT: each event goes to `receiving_handle()` or `sending_handle()`. In these phases they return false. `free_training_handle()` returns false. |
| FT-6 | END: `free_training.c` handles the event itself. It never passes an END event to `receiving_handle()`, `sending_handle()` or `training_screen_select_input()`. An `enter` press (whole-event compare, so no repeat): `receiving_leave()` or `sending_leave()`, then the opening of FT-1 and a full draw of the configuration screen (D-T89, C-7). A `menu/back` press: return true, so `menu.c` opens the Free Training list (D-T100 (2)). Every other event: nothing, no redraw. |
| FT-11 | Every clear of the screen in `free_training.c` uses pixel writes: `training_screen_clear_rows()` or `gfx_fill_rect()` with `LCD_PIXEL_OFF`. It never calls `lcd_fb_clear()`, because that marks every page dirty and breaks UX-91 (C-7). Revised by D-T103 (1). If a redraw changes a byte, the page stays dirty, also when the final byte is the same. So the code writes each part without the focus once, with its final pixels. The pixels and the dirty pages of V-216 to V-234 are binding. |
| FT-7 | Leave: if the phase is not IDLE, `free_training_leave()` calls `receiving_leave()` or `sending_leave()`. Both stop the player or the keyer, give P3.2 back, turn tap mode off and set IDLE in every phase. |
| FT-8 | The mode of the session comes from `free_training_mode`. It cannot change during a session. |
| FT-9 | Button rules across the switches: B-1 to B-6 of section 12.6 hold, with the configuration screen in place of the start screen. The END event turns tap mode off (RX) or stops the keyer and enables `enter` (TX). So `enter` acts at the press on the end screen and on the configuration screen. The press that starts a session gives no event at its release. |
| FT-10 | Allowed includes of the mode code: `modes/receiving.h`, `modes/sending.h`, `modes/training.h` and `training_screen_internal.h`. Other allowed includes: `callsign/callsign.h`, `koch/koch.h`, `progress/progress.h` and `settings/settings.h`. Also `gfx/gfx.h`, `util/rng.h` and `tick/tick.h`. Added by D-T103 (7): `lcd/lcd_fb.h`, for `LCD_WIDTH` and the `LCD_PIXEL_*` values only, with no call of an `lcd_fb_*` function. |

Shared screen code (`training_screen.c`):

- `training_screen_draw_header()`: if `training_is_free()`, the level field shows `Callsigns` in columns 9-17 (UX-88)
  in place of `L<level>`. The item field shows `training_shown_item_number()` and `training_item_count()`, as in a
  session. The SELECT branch is not reached in a free session.
- `training_screen_draw_end()`: if `training_outcome() == TRAINING_OUTCOME_FREE`, it draws the free end screen of UX-89.
  Row 2 shows `Score <c>/20` from `training_score()` and `training_item_count()`. Rows 1 and 3-6 stay blank. Row 7
  shows the `OK` band with the band helper (SL-5).
- `screen_draw_band()` becomes `training_screen_draw_band()` in `training_screen_internal.h` (D-T101).
- No other change in `training_screen.c`. Texts are `MEM_CODE` constants or are built in `training_screen_text`
  (SL-3).

Data of the configuration screen, with no new engine function (C-2): Mode, Chars, the count of FT-3, the shown level
`koch_shown_level(progress_level(mode, speed))` for `Learned L<n>`, and the result of `callsign_is_possible()`. The
rows `Mode` and `Chars`: D-T102.

### 23.6 Menu node and mode

| File | Change |
| --- | --- |
| `inc/menu/menu.h` | `#define MENU_SCREEN_FREE_TRAINING 9U`. `#define MENU_NODE_FREE_TRAINING 5U`. The file comment and the comment of `menu_handle()` name Free Training: it gets every event except a long `menu/back`. |
| `src/menu/menu_internal.h` | `#define MENU_MODE_CALLSIGNS 3U`. `MENU_NODE_COUNT` = 6. |
| `src/menu/menu_tree.c` | Main items in the order of D-T74. The `Free Training` item: `{"Free Training", NULL, NULL, MENU_KIND_SUBMENU, MENU_NODE_FREE_TRAINING, 0U}`. New items `{"Callsigns", NULL, NULL, MENU_KIND_MODE, MENU_MODE_CALLSIGNS, 0U}`. Node 5: `{"Free Training", <items>, 1, false}`. The list title text is D10 (U-37). |
| `src/menu/menu.c` | The compile-time check of the mode screen numbers covers `MENU_SCREEN_FREE_TRAINING`. `menu_enter_item()`: `MENU_MODE_CALLSIGNS` shows `MENU_SCREEN_FREE_TRAINING` and calls `free_training_enter()`. `menu_leave_mode()`: `free_training_leave()`. `menu_handle_mode_screen()`: after the long `menu/back` test, `is_leaving = free_training_handle(event)` for this screen. `menu_poll()`: `free_training_poll()` for this screen, with no redraw pending. |
| `src/menu/menu_render.c` | `menu_render()`: `free_training_render()` for this screen. `draw_item_row()`: D-T96. |

Facts that follow with no extra code:

- The Free Training list is at stack depth 2, and the mode screen opens from it. A leave (long `menu/back`, or a true
  return of `free_training_handle()`) shows LIST with the Free Training list on top and the cursor on `Callsigns`.
- A `menu/back` press in the Free Training list opens the main menu with the cursor on `Free Training`. The node has
  `is_save_on_exit` false, so no settings save.
- `menu_show_message()` on this screen calls `free_training_leave()` through `menu_leave_mode()`.
- `MENU_STACK_DEPTH` (3) does not change.

### 23.7 Memory budget

Baseline, corrected by D-T103 (9): flash 29 664 of 61 440 B, xdata 1830 of 3072 B, stack starts at 0x44 with 188 B
free, OSEG 5 B. These are the final T17 values (D-T62), measured again by T20 on this branch. The first figures of
this section (29 737 B, 1831 B) came from a stale build.

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, `callsign.c` | - | at most 700 B (table 300 B, code 400 B) | below 1024 B (user limit) |
| Flash, whole change | 29 664 of 61 440 B | Part A at most +800 B. Whole T20 at most +2000 B | +2600 B |
| xdata, `callsign.c` | - | at most 6 B, parameters included | 6 B (user limit) |
| xdata, whole change | 1830 of 3072 B | +18 B: callsign 6, engine 2, `free_training.c` 10 (state 4, draw parameters and work values 6) | +24 B |
| DSEG, OSEG, bit bytes | OSEG 5 B | +0 B | +0 B (user limit: no internal RAM) |
| Stack | 188 B free | deepest main-loop chain at most +6 B | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` or `player.c` | - |

Flash estimate: `callsign.c` about 650 B. Engine about +60 B. Mode entries and the settings helpers about +60 B.
Header and end screen branches about +100 B. `free_training.c` with the configuration screen about +800 B, the row helper of
D-T102 (about 150 B) included. The band export of D-T101 about 0 B. Menu node, items, texts and dispatch about +100 B.
Total about +1770 B, inside the +2000 B target.

Final (T20, measured again by `architector`): flash 32 223 B (+2559) and xdata 1844 B (+14). DSEG, OSEG and bit
bytes do not change. The stack has 188 B free, and the deepest main-loop chain is +1 B (developer figure).
`callsign.c` has 926 B and 6 B xdata. D-T103 (8) accepts these values.

Stack candidates for T20:

- `menu_handle` -> `menu_handle_mode_screen` -> `free_training_handle` -> `receiving_handle` -> (skip path) ->
  `rx_draw_input` -> ... One level deeper than the same Receiving chain.
- `menu_poll` -> `free_training_poll` -> `sending_poll` -> `tx_draw_input` -> `tx_draw_item_line` ->
  `training_screen_draw_item_text` -> `screen_draw_big_text` -> `gfx_draw_text` -> ...
- `menu_poll` -> `free_training_poll` -> `receiving_poll` -> `training_poll` -> `callsign_make` -> (pick helper) ->
  `koch_index_of` or `rng_next`.
- `menu_handle` -> ... -> `free_training_handle` -> `receiving_start_free` -> `rx_start_session` ->
  `keyboard_reset` -> ...

T20 reports the 14.2 table before and after each part. It reports the flash and xdata of each new and changed file.
It reports the `.sym` segments of `callsign.c`, which must have no DSEG, OSEG or BSEG bytes. It also reports the newly
linked library helpers (none expected) and the deepest chain by name.

### 23.8 Test seams (D-T98)

| Seam | Entry points | Group | Files |
| --- | --- | --- | --- |
| Session | Engine API: `training_prepare()`, `training_set_free()`, `training_start()`, `training_poll()`, `training_add_char()`, `training_skip()`, `training_hold_result()` and the accessors. Fake tick, progress fixture, real RNG, real `koch` and `callsign`. | `training_group` | Developer: `test_training_free.c`. QA: `test_qa_training_free*.c`. |
| Session, through the modes | `receiving_start_free()`, `sending_start_free()` and the existing poll, handle and leave functions, with the helpers of `Tests/support/training_harness.h`. Fake player and fake keyer, real `callsign` and RNG. Prior art: `test_qa_receiving*.c`, `test_qa_sending*.c`. | `menu_group` | QA: `test_qa_receiving_free*.c`, `test_qa_sending_free*.c`. |
| Menu | `menu_handle()`, `menu_poll()`, `menu_render()`, the LCD frame and the fakes. Prior art: `test_menu_training.c`, `test_qa_menu_training.c`. | `menu_group` | Developer: `test_menu_free_training.c`. QA: `test_qa_menu_free_training*.c`. |

Rules:

- No `test_callsign*.c` and no fake of `callsign_make()` (D-T98). A file name must match an existing pattern of
  `Tests/CMakeLists.txt`. A name such as `test_free_training.c` matches no module group and builds as an LCD test.
- `Tests/CMakeLists.txt`: `training_group` and `menu_group` link `src/callsign/callsign.c`. `menu_group` links
  `src/modes/free_training.c`. Owner: T20.
- In `menu_group`, `fake_koch_item.c` still gives the Koch items. Free items come from the real `callsign.c`. A free
  session must never call `koch_make_item()`: `fake_koch_item_count()` does not change during it.
- The statistics of AC-T60 run at the session seam, so that they prove the items of real sessions.
- Each statistical test uses fixed seeds, so it is deterministic. The oracle is a reference model in the test, built
  from 23.2 and 23.3: the list in table order, the fair pick and the RNG order.

### 23.9 Acceptance criteria

| ID | Criterion |
| --- | --- |
| AC-T60 | Generator through the session seam (D-T78 to D-T82, D-T94). (1) For 5 seeds, make at least 10 000 callsigns each with Full. Each callsign starts with a list prefix. A 1- or 2-character prefix has one digit after it, and a 3-character prefix has none. Then come 1 to 3 letters A to Z. Length 3 to 6, with a NUL after the last character. (2) Over all 50 000: suffix lengths 1, 2 and 3 at 18-22 %, 38-42 % and 38-42 %. Each of the 100 prefixes at 0.75-1.25 %, as a range check only. Equal chance (D-T104 (1)): `rng_below(100)` gives 3 of 256 byte values to 56 pick results and 2 of 256 to the other 44. The mean share of the prefixes at the 56 positions, divided by the mean share at the other 44, is 0.9 to 1.1. A fair pick gives about 1.0, and `rng_below()` gives about 1.5. Each area digit at 8.5-11.5 % of the callsigns with a digit. Each letter at 0.75 to 1.25 times 1/26 of the suffix letters. (3) For each count 18 to 40, 2000 callsigns: no character with `koch_index_of() >= count`, and each allowed prefix of that count appears at least once. (4) The reference model predicts every callsign of (1) from the seed. Its table is the 23.2 table, typed from this document. The run reaches all 100 prefixes, and each of the 10 own-digit prefixes appears with letters right after it (D-T81, D-T103 (6)). (5) `callsign_is_possible()` is false for 0 to 17 and true for 18 to 40 and 255. |
| AC-T61 | Engine free session (D-T83, D-T84, D-T89, D-T90, D-T93), `test_training_free.c`, both modes. (1) `training_set_free(c)` gives `training_is_free()` true and `training_alphabet_count()` c. `training_prepare()` gives false. `training_stop()` and `training_start()` keep the flag. (2) `training_start()` gives 20 items. 20 ITEM events, then END. Each item is a callsign of the count. `max_word_len` 2 and 8 give the same items for the same seed. (3) Checks, retries, unlimited attempts and skips follow AC-T17, AC-T48 and AC-T50 with callsign items. (4) Scores 0, 10 and 20 all give `TRAINING_OUTCOME_FREE`. No IAP erase and no IAP write. The progress record bytes and `progress_level()` of both modes at every speed are unchanged. The selected level is unchanged. (5) A Koch session after a free session (prepare, start) gets Koch items and the Koch item count. |
| AC-T62 | Receiving free session, through the modes and the menu. (1) After the start, tap mode is on. The keyboard holds the first count Koch characters in keyboard order, and row 7 shows the labels of the whole set. Each item gives one `player_start()` with `RX Speed` and `RX Eff. Speed`. (2) Answers, retries (`RX Attempts` both values), the long `next` skip and the answer state act as in a Koch word session. (3) After item 20, the end screen of D10 with tap mode off. (4) An `enter` press shows the configuration screen with the same Mode and Chars. No player call after the leave. (5) The V-vectors of D10 for RX pass. |
| AC-T63 | Sending free session, through the modes and the menu. (1) The keyer starts once with `TX Speed`, `TX Eff. Speed`, `Key Type` and `Paddle`. `enter` is disabled in the session. (2) A callsign keyed with normal spaces gives CORRECT. A pause of more than 5 units inside it gives the word-space error (D-T31). (3) `TX Attempts`, the skip and `Show CW Code` act as in a Koch word session. (4) END stops the keyer and enables `enter`. An `enter` press shows the configuration screen. (5) The V-vectors of D10 for TX pass. |
| AC-T64 | Menu (D-T74, D-T75, D-T77, D-T89, D-T96, D-T97). (1) Main menu order of D-T74. `Free Training` shows `>`. Its list holds `Callsigns` with no value. `Receiving` and `Sending` keep their levels. (2) After power-on: Mode RX, Chars Learned. Changed values stay after a leave and a new entry. (3) Learned with the mode level at index 23 blocks the start and shows the D10 message. At index 24 it starts. Full starts at index 0. RX and TX use the level of their own speed: RX level 30 at `RX Speed` and TX level 0 at `TX Speed` start in RX and block in TX. (4) A `menu/back` press on the configuration screen opens the Free Training list with the cursor on `Callsigns`. (5) A long `menu/back` in the configuration screen, the start pause, ITEM, RESULT, the blank moment and END opens the same list. The player or the keyer stops, tap mode is off and `enter` is enabled. (6) The V-vectors of D10 for the menu and the configuration screen pass (V-216 to V-234). (7) Both openings of the configuration screen (C-7): the focus is on `Start`, edit mode is off, no message shows, and Mode and Chars keep their values. Only the pages of UX-91 get dirty. |
| AC-T65 | No progress change (D-T90, D-T91). After free sessions in both modes with every outcome path (all correct, all wrong, skips), the fake IAP shows no erase and no write. The main menu levels are bit-identical. `Reset Statistics` then works as AC-T22 and does not change Mode or Chars. |
| AC-T66 | Change D-T73 to D-T98: memory within 23.7, with the report of 23.7. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. New files start with the SPDX lines. No change in the ISR files `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c` and `player.c`. No change in `buttons.c`, `koch.c`, `koch.h`, `koch_item.c`, `keyboard.c`, `rng.c` and `rng.h`. No change in `progress.c`, `progress.h`, `settings`, `eeprom`, `stats` and `firmware/drivers/`. |
| AC-T67 | Regression. All existing tests pass. Existing tests change only for three reasons. (1) The main menu indexes of D-T74: `Free Input` 3, `Settings` 4, `About` 5. (2) The main menu frame and the vectors that D10 revises. (3) `MENU_NODE_COUNT`. T20 lists each `test_qa_*` test that fails only for one of these reasons, with its reason. |

### 23.10 Tasks

Order: G1 (prefix list, passed on 2026-11-03) -> T20 Part A. D10 done, G2 (screen specification) passed on 2026-11-04
(D-T100) -> T20 Part B after Part A. Then Q11 Part B, the final review by `architector`, and W11.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D10 | `ui-ux-embedded-designer` | Done: `ui-ux.md` 5.21, UX-83 to UX-91, approved at G2 on 2026-11-04 (D-T100). Scope: `ui-ux.md`: new UX decisions (from UX-83) for the open items U-37 to U-44 of 23.11. Also the control tables of 6.1 and the feedback rows. Also new and revised V-vectors: new ones from V-216, and the main menu vectors that D-T74 changes. Also device checks from D-55. All inside D-T73 to D-T98 and FT-1 to FT-10. A need outside these limits goes to `architector` first. | - |
| T20 | `c-embedded-developer` | Part A: `callsign` module, engine free state, `Tests/CMakeLists.txt` group changes, `test_training_free.c` (AC-T60 (5), AC-T61). Part B: mode entries, `free_training.c`, `training_screen.c` free header and end screen, menu wiring, `test_menu_free_training.c` and the developer test changes of AC-T67 (AC-T62 to AC-T67). Scope: 23.10.1. | Part A: G1 (passed). Part B: Part A. D10 and G2 passed (D-T100). |
| Q11 | `qa-embedded` | Part A: `test_qa_training_free*.c` at the session seam: AC-T60 and AC-T61 with the reference model of 23.8. Part B: update the `test_qa_*` files of AC-T67, then `test_qa_receiving_free*.c`, `test_qa_sending_free*.c` and `test_qa_menu_free_training*.c`: AC-T62 to AC-T67, the fault and mutation cases below. Verdict `approved`, `changes_requested` or `blocked`. | Part A: T20 Part A. Part B: T20 Part B. |
| W11 | `technical-writer` | `docs/user_manual.md` and `docs/quick_guide.md`. Describe the Free Training menu and the new main menu order. Describe the Callsigns configuration: Mode, Chars, Learned and Full, and the values kept until power-off. Describe the "no digit learned" message and the level that removes it (shown L25 at the speed of the mode). Describe a session of 20 callsigns with the same attempts, skip and `Show CW Code` as the training. Describe the end screen with no pass or fail. Say that Free Training never changes the level. Use the screen texts of `ui-ux.md` 5.21: the value `Learned L<n>`, and the message `No digit learned yet` and `Use Full or reach L25`. `docs/release_notes.md`: one entry after the user decides the version. | `architector` approval of T20 |

#### 23.10.1 Scope of T20

| Part | Area | Files | Content |
| --- | --- | --- | --- |
| A | Generator | `inc/callsign/callsign.h`, `src/callsign/callsign.c` | 23.3 with the list of 23.2 as approved at G1. |
| A | Engine | `inc/modes/training.h`, `src/modes/training.c` | 23.4. |
| A | Tests | `Tests/CMakeLists.txt`, `test_training_free.c` | 23.8 group changes. AC-T60 (5), AC-T61. |
| A | Report | - | 23.7 table for Part A, `callsign.c` flash, xdata and segments. |
| B | Modes | `inc/modes/receiving.h`, `src/modes/receiving.c`, `inc/modes/sending.h`, `src/modes/sending.c` | The free entries and the settings helpers of 23.5. |
| B | Program | `inc/modes/free_training.h`, `src/modes/free_training.c` | FT-1 to FT-11, D-T102, with the screen of `ui-ux.md` 5.21. |
| B | Shared screen | `src/modes/training_screen.c`, `src/modes/training_screen_internal.h` | The free header and the free end screen of 23.5. The band export of D-T101. |
| B | Menu | `inc/menu/menu.h`, `src/menu/menu_internal.h`, `src/menu/menu_tree.c`, `src/menu/menu.c`, `src/menu/menu_render.c` | 23.6. |
| B | Tests | `test_menu_free_training.c`, the developer files of AC-T67 | AC-T62 to AC-T65 at developer level, the D10 V-vectors. |
| B | Report | - | AC-T66: the 23.7 table before and after each part, flash and xdata per file, the deepest chain by name, `check_asm.sh`, `pre-commit`. The list of AC-T67. |

Not in T20: a change of the files that AC-T66 protects. T20 does not change `test_qa_*` files (D-T43 (4)). If Part A
changes an interface of 23.3 or 23.4, Part B stops and reports to `architector`. If the list of G1 breaks D-T81 or
gives a prefix of more than 3 characters, T20 stops and reports to `architector`.

Exit rule. T20 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests of the AC-T67 list can fail. Q11 Part B updates them. Q11 ends with `test.sh` passing in full.

Q11 fault cases:

| ID | Case |
| --- | --- |
| F1 | Learned at the edge: mode level index 23 and 24, at `RX Speed` and `TX Speed` with different values and different levels. |
| F2 | Level 65535 (learned count 43): the count is 40 and no prosign shows in a callsign or on the keyboard. |
| F3 | Both modes: a skip on item 20. The end screen score does not count it. |
| F4 | Both modes: a long `menu/back` in every phase, then a new entry: the configuration screen with the kept values, no session. |
| F5 | A free session, then Receiving and Sending from the main menu: Koch items, Koch item count, the start screen with the selector, and a pass that saves. |
| F6 | A Koch session that passes, then a free session: the main menu level after the free session equals the level after the Koch session. |
| F7 | Unlimited attempts in a free session: 300 wrong answers, then a correct one. No point, and the item count stays 20. |
| F8 | A random walk of at least 500 free sessions over Mode, Chars and seeds: 20 items each, outcome FREE, no IAP write, every item valid for its count. |
| F9 | `enter` held from the last RESULT across END: no configuration screen until a new press (B-1). |

Q11 mutation cases:

| ID | Mutant |
| --- | --- |
| M1 | The prefix pick uses `rng_below()` in place of the fair pick. |
| M2 | A 3-character prefix gets an extra digit. |
| M3 | The suffix weights are 1:1:1, or the third letter pick uses a pick of 5. |
| M4 | The allowed test uses `<=` in place of `<`. |
| M5 | Learned is not capped at 40, or TX uses `RX Speed`. |
| M6 | The free finish calls `progress_advance()` or `progress_save()`. |
| M7 | `training_prepare()` does not clear the free flag. |
| M8 | A free session uses `koch_item_count()` or `koch_make_item()`. |
| M9 | `training_alphabet_count()` ignores the free count. |
| M10 | The `Callsigns` row shows a level. |
| M11 | `free_training_enter()` resets Mode or Chars. |
| M12 | `callsign_is_possible()` does not test the digits. |
| M13 | An END event goes to `training_screen_select_input()`, so `enter` shows the Koch start screen. |
| M14 | The area digit comes from all ten digits, also with Learned. |
| M16 | An opening of the configuration screen calls `lcd_fb_clear()`, so pages 3-6 get dirty. |
| M17 | The `enter` press on the free end screen keeps the message flag or the focus of the last visit. Equivalent mutant, no kill needed (D-T104 (3)). |
| M15 | The start calls `rng_mix(tick_now())` after the seed of the same tick, so every session gets the items of `RNG_SEED_FALLBACK`. Test: two sessions that start at different ticks give different first callsigns. |

Q11 checks from D-T103:

| ID | Check |
| --- | --- |
| Q-C1 | Check the dirty pages of every step of UX-91 against V-216 to V-234, as the designer corrects them. Include the focus wrap from `Start` to `Mode` and the second blocked start. Include a `Mode` step with Learned and two equal levels, and a value step that clears the message. |
| Q-C2 | Pixels of the rows `Mode` and `Chars` in browse and edit mode, against the frames of 5.21.2. Check x 0, x 1, x 127 and the gap line y 8r. After a focus step away from a row, no band pixel stays. |
| Q-C3 | `Start` without the focus gives the same pixels as the centered text of D-T101, and no band pixel stays after the focus leaves it. |
| Q-C4 | AC-T60 (4) with all 100 prefixes reached and the own-digit cases of D-T81. A call of `callsign_make()` with a count of 0 to 17 stays in bounds under ASan and UBSan. |
| Q-C5 | TX, first item of a free session: the first DIT draws at x 2, and the cap of 12 marks counts from 0. Before the start, `tx_mark_count` held the character count. RX: the slots and the block of the first item follow the callsign length, although `rx_count` held the character count. |
| Q-C6 | V-223: the defaults RX and Learned in the first entry of a fresh test process. |
| Q-C7 | The five `test_qa_*` files of AC-T67: only the menu row shift and the random walk that reaches screen 9 change. The walk covers the free mode screen with its own invariants: no IAP write, and after each leave no player, no keyer, tap mode off and `enter` enabled. |
| Q-C8 | Koch sessions in both modes: the header, the end screen and both band labels are bit-identical to the baseline goldens after the band export. |

### 23.11 UX items (owner `ui-ux-embedded-designer`, task D10): closed

D10 closed every item inside the limits of 23.1 to 23.6. The user approved the result at gate G2 on 2026-11-04
(D-T100). The "Closed by" column names the decision of `ui-ux.md`.

| ID | Item | Limits from this document | Closed by |
| --- | --- | --- | --- |
| U-37 | Free Training list: title, the `Free Training` row in the main menu, the `Callsigns` row. The main menu vectors that D-T74 changes. | Labels `Free Training` and `Callsigns` (D-T74). The submenu row shows `>`, the mode row shows no value (D-T96). | UX-83 (5.21.1) |
| U-38 | Configuration screen: layout, title row, the `Mode` and `Chars` rows and the value texts. The focus and the controls that change a value. The start action: which button, at the press. The redraw budget of a value change. | Rows `Mode` (RX, TX) and `Chars` (Learned, Full), defaults RX and Learned (D-T75). Tap mode off, keyer off: `enter` and the tip act at the press (FT-9). `menu/back` press leaves to the Free Training list (D-T89). Long `menu/back` leaves (D-T97). At most 2 B xdata of screen state (FT-1). 25 columns of 5 x 8 cells, ASCII 0x20-0x7E. | UX-84, UX-85, UX-91 (5.21.2, 5.21.6) |
| U-39 | "No digit learned" message: text, place, how long it shows, and what clears it. | No session starts. Mode and Chars stay (D-T77). | UX-87 (5.21.3) |
| U-40 | Does `Chars: Learned` show the learned count or the shown level of the mode? | Data of 23.5. The value follows Mode at once. | UX-86: `Learned L<n>` (5.21.2) |
| U-41 | Session header: the program text in place of `L<level>`, and the item field. | Row 0 layout of `ui-ux.md` 5.11.1. Item field from `training_shown_item_number()` and `training_item_count()` (20). | UX-88 (5.21.4) |
| U-42 | End screen of a free session: the score text, no pass or fail, the band label. | Score of `training_score()` of 20, no `Not saved` (D-T89, D-T90). Band helper of SL-5. | UX-89 (5.21.5) |
| U-43 | `menu/back` press on the end screen: the configuration screen or the Free Training list. | FT-6 supports both. | UX-90: the Free Training list (5.21.5) |
| U-44 | The control tables of 6.1 for the configuration screen and the free end screen, feedback rows, new V-vectors, and device checks. | Session screens and controls in GAP, ITEM and RESULT are those of Receiving and Sending (D-T85 to D-T87). | UX-83 to UX-91, V-216 to V-234, D-55 to D-58 |

### 23.12 Device checks and risks

| ID | Check |
| --- | --- |
| DC-T15 | D-T73 to D-T98. RX: a free session at 20/20, 30/30 and 50/50 WPM: the callsigns sound right and no item comes late. TX: key callsigns with a paddle and with a straight key at 20/20: correct callsigns pass, and the normal space inside a callsign gives no word-space error. At 50 WPM in TX, start keying at once at each new item: no keyer queue overflow at the item change (R-T19). If a scope pin is free, record the time of one `callsign_make()` with Full. |

| Risk | Mitigation |
| --- | --- |
| R-T19: `callsign_make()` blocks the main loop for some ms at each new item (two passes with `koch_index_of()`). | Estimate below 5 ms at 24 MHz. It runs at the end of the GAP delay. At that time, the user does not key yet. DC-T15. If it is too slow, a 36-byte `MEM_CODE` table of Koch indexes for A-Z and 0-9 removes the inner loop. `architector` decides. |
| R-T20: with Learned, users below shown L25 cannot start, and they can think that the program is broken. | The message of D10 (U-39). W11 names the level that removes it. Full always starts. |
| R-T21: the prefix list has a wrong entry or a sensitive entity. | Gate G1 passed: the user approved the list, and Q-T3 keeps Russia and Belarus out (D-T99). A list change after G1 changes only data and the test reference (D-T92). |
| R-T22: the main menu order changes for existing users and existing tests. | User decision (D-T74). AC-T67 limits the test changes. W11 shows the new order. |
| R-T23: the RX keyboard holds `.`, `,`, `/` and `?`, which callsigns never use. So some picks need more selects. | User decision (D-T86). No code change. |

### 23.13 Final review of D-T73 to D-T104, task T20 (2026-11-04)

Verdict T20: `approved`. QA verdict (Q11): `approved` (host level).

| Item | Result |
| --- | --- |
| `test.sh` | 100 of 100 host tests pass with ASan and UBSan. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes. Run again by `architector`. `check_asm.sh` reports no violation. |
| `pre-commit` | `reuse lint-file` and `clang-format` pass on the 40 changed and new files. Run again by `architector`. |
| Memory | Flash 29 664 -> 32 223 B (+2559, hard limit +2600). xdata 1830 -> 1844 B (+14, target +18). DSEG, OSEG and bit bytes do not change. Stack starts at 0x44 with 188 B free. Summed-push bound 75 -> 82 B, ISR frame 16 B, margin 90 B. No new library helper: the image links `_divuint`, `_divulong`, `_moduint`, `_mulint` and `_mullong`, as the baseline does. Accepted by D-T103 (8) and D-T104 (2). |
| Protected files | No change in the ISR files, `buttons.c`, `koch`, `keyboard.c`, `rng`, `progress`, `settings`, `eeprom`, `stats` or `firmware/drivers/` (AC-T66). |
| Generator | `callsign.c` follows 23.3: the fair pick, the RNG order, the own-digit rule by length, and the cap at 40. 926 B flash, 6 B xdata, no internal RAM. |
| Engine | `training_set_free()`, `training_is_free()`, 20 items, `callsign_make()` at the GAP to ITEM step, `training_alphabet_count()` from the free count, and `TRAINING_OUTCOME_FREE` with no progress call. `training_prepare()` clears the free state. It matches 23.4. |
| Modes and screens | The free entries of Receiving and Sending (D-T103 (5)). `free_training.c` matches FT-1 to FT-11 and D-T101 to D-T103. The header shows `Callsigns`, and the free end screen shows only the score and `OK`. |
| Menu | Main menu order of D-T74, the Free Training node, `MENU_MODE_CALLSIGNS`, the level only on Receiving and Sending (D-T96), and the routing of 23.6. |
| Tests | AC-T60 to AC-T67 have tests. Developer: `test_training_free.c`, `test_menu_free_training.c` and the row shift of the menu tests. QA: `test_qa_training_free.c`, `test_qa_menu_free_training.c`, `test_qa_receiving_free.c`, `test_qa_sending_free.c`, and five older `test_qa_*` files for the row shift and the walk over screen 9. Mutants M1 to M16 killed. M17 is equivalent (D-T104 (3)). |

Open, not blocking:

- Device checks DC-T15 and `ui-ux.md` D-55 to D-59 stay unverified until the user tests on the device. This
  includes the real stack depth, the time of `callsign_make()` and the keyer queue at 50 WPM in TX.
- `ui-ux.md` 5.21.7 C-1 says that a full redraw makes only the changed pages dirty. D-T103 (1) shows that this is not
  true for `lcd_fb`. A later pass of `ui-ux-embedded-designer` changes the text. The vectors are correct.
- `menu_subsystem_spec.md` does not show the Free Training node, `MENU_SCREEN_FREE_TRAINING` and
  `MENU_MODE_CALLSIGNS`. Section 23.6 holds that contract. `architector` adds a pointer in the next edit of that
  document.

T20 is closed. W11 (`technical-writer`) can start with the scope of 23.10. The release notes entry waits for the
version decision of the user (proposal: MINOR). Do not commit `firmware/Tests/tools/__pycache__/`.

## 24. Free Training: the Vary Speed program

User decisions 2026-11-11 (grilling session). The terms are those of `GLOSSARY.md`: Free Training, program, item,
content type, Vary Speed, item speed, character set, mode, learned characters. This is a MINOR change (a new
function). After the work, the coordinator asks the user about the version (AGENTS.md). `firmware/VERSION` does not
change in this work.

Status: specification published on 2026-11-11. D11 accepted (D-T127). T21 done, Q12 `approved`. Final review `approved` on 2026-11-11 (24.14). W12 can start.

This section adds to section 23. For a Vary Speed session, this section wins where they differ. For a Callsigns
session and for a Koch session, nothing in sections 1 to 23 changes: the items, the RNG order, the speeds, the
screens and the pixels stay the same.

### 24.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T105 | User decisions (2026-11-11). Free Training gets a second program, Vary Speed. Each item gets its own item speed. D-T106 to D-T118 record one agreed behavior each. D-T119 to D-T125 are the architecture of this document. | User decisions. They do not reopen any decision of sections 2 to 23. |
| D-T106 | Menu placement. The Free Training list holds `Callsigns`, then `Vary Speed`. The list does not scroll (2 items). `Vary Speed` is a mode item with no value and no level (D-T96). | User decision. |
| D-T107 | Configuration rows, in this order: `Mode` (`RX`, `TX`, default `RX`), `Chars` (`Learned L<n>`, `Full`, default Learned: the row and the character-set rule of Callsigns, D-T76, FT-3), `Content Type` (`Random`, `Callsigns`, default `Random`), `Length` (`3` to `8`, step 1), `Vary Length` (`On`, `Off` in this order, default `On`, the pattern of `TX Char Marker`, UX-79). Then `Start`. The values stay in RAM until a power-off. They are separate from the values of the Callsigns program (D-T75). No EEPROM change, no new settings id. | User decision. |
| D-T108 | Default `Length` = max(`koch_word_length(progress_level(mode, speed), Max Word Length)`, 3). `mode` is the `Mode` value of Vary Speed, and `speed` is `RX Speed` or `TX Speed` of that mode. So a level of the character kind (word length 0) gives 3 (replaced by D-T155, section 27). Each `Mode` value step sets `Length` to the default of the new mode. The first opening of the Vary Speed screen after a power-on sets `Length` to the default of the current mode (FT-14). | User decision. The first-opening rule follows from it: the RAM start-up value 0 is not a valid length. |
| D-T109 | With `Content Type` `Callsigns`, the rows `Length` and `Vary Length` show `-`, and the focus skips them. Their values stay in RAM, and a `Mode` step still resets `Length` (D-T108). With `Random`, they show their values again. | User decision. |
| D-T110 | Character set. The character count is the rule of FT-3 with the `Mode` and `Chars` of Vary Speed: Full gives 40. Learned gives `koch_learned_count(progress_level(mode, speed))`, capped at 40, with the speed setting of the mode (`RX Speed` or `TX Speed`), never with an item speed. The count is read at the start action. | User decision. |
| D-T111 | Random content. Each character of a word is one of the `count` characters of the set, with equal chance (fair pick, D-T119). With `Vary Length` `Off`, each word has exactly `Length` characters. With `On`, each word gets a length from 3 to `Length`, with equal chance. With `Length` 3, `On` and `Off` give the same lengths. `Max Word Length` only shapes the default `Length` (D-T108). It sets no other limit. | User decision. |
| D-T112 | Callsigns content. Each item is `callsign_make(count, ...)` of section 23.3, with no change. With Learned and `callsign_is_possible(count)` false, the start action does not start a session and shows the "no digit learned" message (D-T77, UX-87, place from D11). Random content never blocks. | User decision. One function gives the rule for both programs. |
| D-T113 | Item speed. Each item gets a whole WPM value from 5 to the top speed, with equal chance (fair pick, D-T119). The top speed is `RX Speed` or `TX Speed` of the session mode, as the session read it at its start (UX-49). Two items in a row can have the same speed. With a top speed of 5, every item has 5 WPM, and no message shows. | User decision. |
| D-T114 | An item keeps its speed. A replay (long `enter`), the replay of the answer (D-T44), a retry after a wrong attempt and the skip result all use the speed of their item. A new speed comes only with a new item. | User decision. |
| D-T115 | Effective speed. The effective speed of an item is min(`RX Eff. Speed` or `TX Eff. Speed` setting, item speed). The player and the keyer get the item speed and the effective speed setting. `cw_timing_compute()` clamps the effective speed to the character speed (section 9, `keyer.h`, `player.h`), so the timing uses the minimum with no new code. The header shows the minimum (24.6). | User decision. The clamp is part of the existing contract and has tests. |
| D-T116 | TX keyer. The keyer runs at the item speed. At the start of the pause before each item, `sending.c` starts the keyer again with the new item speed (24.4). The keyer start resets the keyer queue and the contact state (`keyer_start()`). The mode also clears its drop flag, its armed flag and its pattern, as at the session start. A retry does not start the keyer again. | User decision ("restart the keyer at each item start"). The new item speed exists from the start of the pause before the item (D-T120), so the restart happens in that pause, before the user can key the item. |
| D-T117 | Session. A Vary Speed session is a free session (section 23): 20 items, `RX Attempts` or `TX Attempts`, the long `next` skip, `Show CW Code`, the word-space error, outcome `TRAINING_OUTCOME_FREE`, the free end screen with the score only, no progress write (D-T84 to D-T91). `enter` on the end screen opens the Vary Speed configuration screen with the same values. `menu/back` on the end screen or on the configuration screen, and a long `menu/back` in every state, open the Free Training list with the cursor on `Vary Speed` (D-T97, D-T100 (2)). | User decision. |
| D-T118 | The Callsigns program does not change: its screen, its values, its sessions, its items, its RNG order, its speeds and its pixels stay as section 23 and `ui-ux.md` 5.21 give them. | User decision. |
| D-T119 | Fair pick in the RNG module. `util/rng.h` gets `rng_fair_below(n)`: the algorithm of D-T94. Every pick of a Vary Speed session uses it: the item speed, the Random length and the Random characters. `callsign.c` keeps its own static pick with no change (D-T118). `rng_below()` does not change. | `rng_below()` is biased up to 3:2 (D-T79), and the user asked for an equal chance. A public function lets the engine use the pick with no copy in `training.c`. The copy in `callsign.c` costs about 40 B. A change of `callsign.c` to share it needs a user decision first. The user gave it on 2026-11-12 (D-T129, D-T132). |
| D-T120 | Engine Vary Speed state (24.2). `training_set_vary_speed(shape)` comes right after `training_set_free()`. `training_prepare()` sets the shape to `TRAINING_VARY_OFF`. At the start of the pause (GAP) before an item, the engine draws the item speed of that item: in `training_start()` for item 1, and in the RESULT to GAP step for items 2 to 20. The content of the item is drawn at the GAP to ITEM step, as before. So the header of the pause shows the number and the speed of the same item. | One flag source, the same leak protection as D-T93. The draw in GAP lets the TX keyer start again before the item shows (D-T116). |
| D-T121 | The mode entries get the shape: `receiving_start_free(char_count, vary_shape)` and `sending_start_free(char_count, vary_shape)`. They call `training_set_vary_speed(vary_shape)` after `training_set_free()`. The Callsigns program passes `TRAINING_VARY_OFF`. | The shape must come between `training_prepare()` (inside the entry) and `training_start()`. One new parameter is the smallest change. Existing calls in the tests add `TRAINING_VARY_OFF` (AC-T74). |
| D-T122 | One module for both programs. `free_training.c` keeps `MENU_SCREEN_FREE_TRAINING` and gets the program at `free_training_enter(program)`. The title, the rows, the focus places, the start action and the values follow the program. | `menu.c` keeps one screen and one dispatch. The row, band, focus and edit code of D-T102 serves both programs, so the second program costs only its data and its rules. |
| D-T123 | Session RNG use. Vary Speed sessions use the RNG in this order: the speed of item 1 at `training_start()`, then for each item n: its content at GAP to ITEM, and the speed of item n + 1 at RESULT to GAP (not after item 20). A retry and a replay use no RNG. Inside a Random item: the length pick (only with `Vary Length` `On`), then one character pick per character, left to right. Callsigns content uses the order of 23.3. | Tests can predict every item and every speed from the seed (AC-T68 (4)). |
| D-T124 | The label `Content Type` has 12 characters. With fw 9 (`Callsigns`), the fit rule of `ui-ux.md` 5.3 (`len(label) <= 20 - fw`) allows 11. The label is a user decision, so it stays. D11 specifies the pixels of this row in browse and edit mode with this label. If D11 finds no readable layout, it reports to `architector` before any other change of the label or the values. Q-T4 (section 24.12) reports the deviation to the user. | A user decision wins over an internal layout rule. The user sees the result and can still change the label. |
| D-T125 | Header. The speed field of the header shows `training_item_wpm()` and min(effective speed setting, `training_item_wpm()`). For a Koch or a Callsigns session, `training_item_wpm()` equals `training_wpm()`, and the settings keep the effective speed at or below the speed. So their header stays bit-identical. The program field shows `Vary Speed` in a Vary Speed session (place: D11). | The same function draws every header. The minimum is the effective speed of D-T115. |
| D-T126 | Rulings on T21 Part A (2026-11-11). `architector` read the diff. (1) Accepted: the engine has +3 B xdata, not +2 B. The Random word keeps its write position in xdata across the RNG calls. `rng_fair_below()` uses 1 B, not 2 B, so the Part A total stays at +6 B of the planned +6 B. (2) Accepted: `training.c` +239 B against the +200 B target. Part A is +382 B, inside the whole-change target. (3) AC-T68 (3) is corrected. The old bound of 0.8 to 1.2 does not catch mutant M18, the same flaw as D-T104 (1). The group ratio of AC-T68 (3) now catches it. (4) Accepted: in every Sending session, `training_start()` now runs before `keyer_start()`. So the start pause includes the timing computation of `keyer_start()`. The estimate is a few ms at most of the 1000 ms pause. It is not measured on the device (DC-T16). AC-T75 (6) allows the order change. | (1), (2) and (4) are inside the limits of 24.8. (3) A test bound must fail on the mutant that it is for. |
| D-T127 | D11 accepted (2026-11-11). `architector` read `ui-ux.md` 5.22: UX-92 to UX-100, V-235 to V-254, D-60 to D-64, the revised list frame and V-216. (1) The message uses rows 4 and 5 in place of the `-` rows (UX-97). (2) The header puts `Vary Speed` in columns 9-18 (UX-98). (3) The `Content Type` row uses the marker column 13 and the band from x 66 (UX-95). So the row helper of FT-19 takes a marker column per row (C-10). (4) C-1 of 5.21.7 is corrected, so the open item of 23.13 on C-1 is closed. Every value fits D-T105 to D-T125 and FT-12 to FT-20. | No interface of 24.2 to 24.7 changes. |
| D-T128 | Rulings on T21 Part B (2026-11-11). `architector` read the diff. (1) Accepted: `settings_min()` reads a table at run time, so the compile-time check of 24.2 compares `TRAINING_VARY_WPM_MIN` with `PROGRESS_WPM_MIN`, and a host test checks `settings_min()` of both speeds. (2) Accepted: every value step clears the message flag. FT-16 keeps it for `Length` and `Vary Length` steps, but the message needs Content Type `Callsigns`, where those rows are not focus places. So no input can show the difference (an equivalent mutant). (3) Accepted: `test_menu_vary_speed.c` uses `fork()` for the power-on vectors, a host-only test technique with no production seam. (4) Memory: flash 32 299 -> 33 371 B (+1072, target +1300), xdata 1845 -> 1857 B (+12, hard limit +20), internal RAM layout unchanged, stack 188 B free, deepest chain unchanged, no new library helper. (5) V-250 (a 50/50 header at item 20) has no seed-based test yet. Q12 adds it. | (1) to (3) keep the behavior of 24.5. (4) Inside 24.8. |

### 24.2 Session engine: Vary Speed (`modes/training.h`, `modes/training.c`)

Additions to 23.4:

```c
#define TRAINING_VARY_WPM_MIN 5U        /* the lowest item speed (D-T113); equal to CW_TIMING_WPM_MIN */
#define TRAINING_VARY_LENGTH_MIN 3U     /* the shortest Random word (D-T111) */
#define TRAINING_VARY_LENGTH_MASK 0x0FU /* bits 0-3 of a Random shape: the Length value */

/* Shapes of training_set_vary_speed() (D-T120). */
#define TRAINING_VARY_OFF 0x00U         /* not a Vary Speed session */
#define TRAINING_VARY_CALLSIGNS 0x40U   /* Vary Speed with callsign items */
#define TRAINING_VARY_LENGTH_FLAG 0x80U /* Random: each word gets a length of TRAINING_VARY_LENGTH_MIN..Length */
/* Every other value: Vary Speed with Random words; bits 0-3 hold Length, bit 7 is the Vary Length flag. */

/**
 * Right after training_set_free(): sets the Vary Speed shape of the next sessions (D-T120). TRAINING_VARY_OFF: the
 * items of training_set_free() at training_wpm(). TRAINING_VARY_CALLSIGNS: callsign items, each with its own item
 * speed. Else Random words of the free count, each with its own item speed. training_prepare() sets
 * TRAINING_VARY_OFF. No phase check.
 */
void training_set_vary_speed(uint8_t shape);
/** True when the shape is not TRAINING_VARY_OFF. */
bool training_is_vary_speed(void);
/**
 * Character speed of the current item. Vary Speed: the item speed, TRAINING_VARY_WPM_MIN..training_wpm(), drawn
 * when the GAP before the item started. Else training_wpm().
 */
uint8_t training_item_wpm(void);
```

`_Static_assert`s: `TRAINING_VARY_WPM_MIN == CW_TIMING_WPM_MIN`. `KOCH_WORD_LEN_MAX <= TRAINING_VARY_LENGTH_MASK`.
`(TRAINING_VARY_CALLSIGNS & TRAINING_VARY_LENGTH_MASK) == 0`. `training.c` does not include `settings/settings.h`.
So the check against the settings minimum of `SETTINGS_ID_RX_WPM` and `SETTINGS_ID_TX_WPM` goes into
`free_training.c`.

State (`static MEM_XDATA`, plain stores): the shape (1 B) and the item speed (1 B). No new flag byte: the shape
is the flag.

Transitions of 11.2 and 23.4 for a Vary Speed session (free flag on and shape not OFF):

| From | Trigger | Actions | To | Event |
| --- | --- | --- | --- | --- |
| any | `training_prepare(...)` | As before. Also: shape OFF. | SELECT | - |
| any | `training_set_vary_speed(shape)` | Store the shape. Nothing else changes. | same | - |
| any | `training_start()`, Vary Speed | As 23.4 (20 items), then draw the item speed of item 1. | GAP | - |
| GAP | duration passed, Vary Speed | As before, but the item is the content of the shape: `callsign_make(count, item)` for `TRAINING_VARY_CALLSIGNS`, else a Random word (below). | ITEM | ITEM |
| RESULT | duration passed, not WRONG, not the last item, Vary Speed | As before, then draw the item speed of the next item. | GAP | GAP |

All other rows hold with no change. A RETRY (RESULT after WRONG to ITEM) draws nothing.

Item speed draw: top = `training_wpm()`. If top >= `TRAINING_VARY_WPM_MIN`: speed = `TRAINING_VARY_WPM_MIN +
rng_fair_below(top + 1 - TRAINING_VARY_WPM_MIN)`. A top of 5 gives a pick of 1: the RNG steps, and the speed is 5.
Else (not possible with valid settings): speed = `TRAINING_VARY_WPM_MIN` and no RNG step.

Random word: L = `shape & TRAINING_VARY_LENGTH_MASK`, clamped to `TRAINING_VARY_LENGTH_MIN..KOCH_WORD_LEN_MAX`
(a guard: the item buffer has `TRAINING_TEXT_SIZE` bytes). If `shape & TRAINING_VARY_LENGTH_FLAG`: length =
`TRAINING_VARY_LENGTH_MIN + rng_fair_below(L + 1 - TRAINING_VARY_LENGTH_MIN)`. Else length = L. Then for each
position, left to right: `koch_char(rng_fair_below(count))`, count = the free count. Then the NUL.

`training_item_wpm()` outside a Vary Speed session returns `training_wpm()`. In a Vary Speed session before the
first `training_start()`, its value has no meaning, and no screen reads it.

Rules: no change of the signature of any existing engine function. `training.c` includes `util/rng.h`. It does not
call `rng_below()` for Vary Speed. `koch.c`, `koch_item.c` and `callsign.c` do not change. Target: at most +200 B
flash and +2 B xdata.

### 24.3 Fair pick: `util/rng.h`, `util/rng.c`

```c
/**
 * Returns 0..n-1, each with the same chance (D-T94, D-T119): reads the high byte of rng_next() again until it is
 * below n * (255 / n), then returns it modulo n. Returns 0 and does not step for n = 0.
 */
uint8_t rng_fair_below(uint8_t n);
```

- 8-bit `DIV AB` and `MUL AB` only: no library helper. Main loop only.
- The value `n` and the limit live across `rng_next()`: they go to `static MEM_XDATA` bytes (at most 2 B), never to
  internal RAM. No DSEG, OSEG or BSEG bytes.
- The loop ends: the RNG passes all non-zero states, and the high byte 0 is below every limit (D-T94).
- `rng_seed()`, `rng_mix()`, `rng_next()` and `rng_below()` do not change. Their tests do not change.
- For the same RNG state and the same n, `rng_fair_below(n)` gives the same result and the same number of RNG steps
  as the static pick of `callsign.c`. A host test proves it for n = 1 to 46 against a model in the test.

### 24.4 Mode entries and the item speed in the modes

Changes of 23.5 in `modes/receiving.h` and `modes/sending.h`:

```c
/**
 * Free session entry (D-T95, D-T121). As receiving_enter(). Then training_prepare(TRAINING_MODE_RECEIVING, ...),
 * training_set_free(@p char_count), training_set_vary_speed(@p vary_shape) and the session start. Draws nothing.
 */
void receiving_start_free(uint8_t char_count, MEM_XDATA uint8_t vary_shape);
/** As receiving_start_free(), for Sending: the keyer starts after training_start(), at training_item_wpm(). */
void sending_start_free(uint8_t char_count, MEM_XDATA uint8_t vary_shape);
```

`vary_shape` must live across the settings reads, as `char_count` does (23.5): an xdata parameter byte or an
existing work value with no nested use. No internal RAM.

Receiving (`receiving.c`):

- Every `player_start()` of an item uses `training_item_wpm()` as the speed and `rx_eff_wpm` as the effective speed
  (D-T115). This is the one call in `rx_play_item()`, so the item, the replay, the answer replay and the retry all use
  it (D-T114). In a Koch or a Callsigns session, `training_item_wpm()` is `rx_wpm`, so the call does not change.
- No other change in `receiving.c`.

Sending (`sending.c`):

- One static helper starts the keyer: `keyer_start(tx_key_type, tx_is_swapped, training_item_wpm(), tx_eff_wpm)`,
  then the drop flag off, the armed flag off and the pattern empty.
- `tx_start_session()`: `buttons_set_enter_enabled(false)`, then `training_start()`, then the helper. So the keyer of
  item 1 runs at the item speed. For a Koch or a Callsigns session, the keyer gets the same values as before.
- `sending_poll()`, GAP event: if `training_is_vary_speed()`, the helper runs first. Then the clear and the header,
  as before. A Koch or a Callsigns session never starts the keyer in a GAP (D-T118).
- No other change in `sending.c`. The keyer events of the queue are read before `training_poll()` in each poll, as
  before, so the restart drops no event of the item that ended.

No change in the ISR files: `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `timing.c`.
`keyer_start()` and `player_start()` are main-loop functions that stop the ISR part first. The three-call Timer 0
ISR does not change (`llm.md`, `check_asm.sh` R6 and R7).

### 24.5 Free Training module: two programs (`modes/free_training.h`, `modes/free_training.c`)

Changes of `free_training.h`:

```c
#define FREE_TRAINING_PROGRAM_CALLSIGNS 0U
#define FREE_TRAINING_PROGRAM_VARY_SPEED 1U

/**
 * Opens the configuration screen of @p program (another value gives Callsigns) with its values from RAM (D-T75,
 * D-T107). training_stop(). Draws nothing.
 */
void free_training_enter(uint8_t program);
```

`free_training_render()`, `free_training_poll()`, `free_training_handle()` and `free_training_leave()` keep their
signatures and act for the program of the last `free_training_enter()`. The file comment names both programs.

Rules (FT-1 to FT-11 of 23.5 hold for both programs, with "Mode and Chars" read as "the values of the program"):

| ID | Rule |
| --- | --- |
| FT-12 | Program: `free_training_enter(program)` stores the program in one `static MEM_XDATA` byte. The title row shows the program name: `Callsigns` or `Vary Speed`. The program cannot change on the screen or in a session. |
| FT-13 | Vary Speed state, separate from the Callsigns state: Mode, Chars, Content Type, Length, Vary Length, in `static MEM_XDATA` bytes, plain stores. The start-up value 0 of each byte gives RX, Learned, Random, "Length not set" and Vary Length `On`. The Callsigns state of FT-1 does not change. One table for the values of both programs is allowed. The behavior of each program stays separate. |
| FT-14 | Length default (D-T108; at a character level, D-T155 of section 27 replaces the formula): `koch_word_length(progress_level(mode, (uint8_t)settings_get(speed id)), (uint8_t)settings_get(SETTINGS_ID_MAX_WORD_LEN))`. A result below 3 gives 3. `free_training.c` sets `Length` to it (1) at an opening of the Vary Speed screen while `Length` is 0, and (2) at each `Mode` value step of Vary Speed, also with Content Type `Callsigns`. At no other time. |
| FT-15 | Focus places of Vary Speed: `Mode`, `Chars`, `Content Type`, `Length`, `Vary Length`, `Start`. With Content Type `Callsigns`, `Length` and `Vary Length` are not focus places. The focus rules of UX-84 apply over the places that remain: a press wraps, a repeat stops at `Mode` or `Start`. Each opening sets the focus to `Start`. The Callsigns places stay `Mode`, `Chars`, `Start`. Screen state stays at most 2 B of xdata (FT-1). |
| FT-16 | Value steps of Vary Speed (edit mode, UX-85): no wrap. `Length` steps by 1 inside 3..8. The two-value rows step between their two values. The markers follow UX-4. If prev can change the value, `<` shows. If next can change it, `>` shows. A step of `Mode`, `Chars` or `Content Type` clears the message flag (the reason of the message can change). A step of `Length` or `Vary Length` keeps it. |
| FT-17 | Start action of Vary Speed: count of FT-3 with the Vary Speed Mode and Chars. Content Type `Callsigns` and `callsign_is_possible(count)` false: the message of D11, no session (D-T112). Else `receiving_start_free(count, shape)` or `sending_start_free(count, shape)`, then the clear and the render of FT-4. Shape: `TRAINING_VARY_CALLSIGNS` for Content Type `Callsigns`. For `Random`: `Length`. If Vary Length is `On`, add `TRAINING_VARY_LENGTH_FLAG`. The Callsigns program passes `TRAINING_VARY_OFF` (D-T118). |
| FT-18 | End screen and leave: FT-5 to FT-7 and FT-9 for both programs. The `enter` press on the end screen opens the screen of the same program with its values. `Length` is not 0 then, so FT-14 (1) does not act. |
| FT-19 | Draw: the row helper of D-T102 draws every row of both programs, with the edit band and the markers of `ui-ux.md` 5.4 for any value count. The `-` of D-T109, the row places, the message place, the `Content Type` layout (D-T124) and the redraw budget come from D11. FT-11 holds: pixel clears only, no `lcd_fb_clear()`. The pixels and the dirty pages of the D11 vectors are binding. |
| FT-20 | Allowed includes: FT-10 does not change. |

Data of the Vary Speed screen, with no new engine function: the values of FT-13, the count of FT-3, the shown level
for `Learned L<n>`, the Length default of FT-14, and `callsign_is_possible()`.

### 24.6 Shared screen code (`training_screen.c`)

- `training_screen_draw_header()`: the speed field shows `training_item_wpm()`, `/` and min(effective speed setting
  of the session mode, `training_item_wpm()`) (D-T125). If `training_is_vary_speed()`, the free
  program field shows `Vary Speed`. Else it shows `Callsigns`. Columns, padding and the item field: D11 (U-47). In the SELECT branch
  (Koch only), the speed field does not change.
- `training_screen_draw_end()`: no change. The free end screen is the same for both programs (UX-89).
- No other change. Texts are `MEM_CODE` constants or built in `training_screen_text`.

### 24.7 Menu

| File | Change |
| --- | --- |
| `src/menu/menu_internal.h` | `#define MENU_MODE_VARY_SPEED 4U`. |
| `src/menu/menu_tree.c` | Free Training items: `Callsigns`, then `{"Vary Speed", NULL, NULL, MENU_KIND_MODE, MENU_MODE_VARY_SPEED, 0U}`. |
| `src/menu/menu.c` | `menu_enter_item()`: `MENU_MODE_CALLSIGNS` and `MENU_MODE_VARY_SPEED` show `MENU_SCREEN_FREE_TRAINING` and call `free_training_enter()` with `FREE_TRAINING_PROGRAM_CALLSIGNS` or `FREE_TRAINING_PROGRAM_VARY_SPEED`. A form such as `free_training_enter((uint8_t)(target - MENU_MODE_CALLSIGNS))` is allowed with a compile-time check of both values. No other change: leave, handle, poll and the long `menu/back` already route to `free_training.c` by screen. |
| `src/menu/menu_render.c` | No change. `draw_item_row()` shows a level only for targets up to `MENU_MODE_SENDING` (D-T96). |
| `inc/menu/menu.h` | The file comment names the Free Training programs. No new constant. |

Facts with no extra code: the list cursor stays on the item that opened the screen, so a leave shows the list with
the cursor on `Vary Speed` (menu stack, 23.6). `MENU_STACK_DEPTH`, `MENU_NODE_COUNT` and the screen numbers do not
change.

### 24.8 Memory budget

Baseline, measured by `architector` on 2026-11-11 with `firmware/build.sh` at commit `f0b054b`: flash 32 299 of
61 440 B, xdata 1845 of 3072 B, stack starts at 0x44 with 188 B free, OSEG 5 B. The host tests and the `check_asm.sh`
self-test (168 of 168) pass.

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, whole change | 32 299 B | at most +1300 B | +1800 B |
| xdata, whole change | 1845 B | +14 B: engine 2, `rng_fair_below()` 2, entry parameters 2, `free_training.c` 8 (program 1, Vary Speed values 5, work 2) | +20 B |
| DSEG, OSEG, bit bytes | OSEG 5 B | +0 B | +0 B (user rule: no internal RAM) |
| Stack | 188 B free | deepest main-loop chain at most +6 B | margin at least 64 B |
| Timer 0 ISR | keyer 403, player 186, disabled 63 clocks | unchanged: no change in the ISR files | - |

Flash estimate: engine (Random word, speed draw, accessors) about +180 B. `rng_fair_below()` about +45 B. Mode
changes about +60 B. Header about +50 B. `free_training.c` (program switch, three new rows, focus skip, Length
default, `-` values) about +800 B. Menu about +40 B. Total about +1175 B.

Stack candidates: `menu_poll` -> `free_training_poll` -> `sending_poll` -> (keyer helper) -> `keyer_start` ->
`cw_timing_compute` -> library division. `menu_poll` -> `free_training_poll` -> `receiving_poll` -> `training_poll`
-> (Random word) -> `rng_fair_below` -> `rng_next`. And the chains of 23.7.

T21 reports the 14.2 table before and after each part, the flash and xdata of each changed file, the `.sym` segments
of `rng.c`, `training.c` and `free_training.c` (no new DSEG, OSEG or BSEG bytes), newly linked library helpers (none
expected) and the deepest chain by name, with the summed-push bound of D-T104 (2).

### 24.9 Test seams

The seams of 23.8 hold (D-T98).

| Seam | Entry points | Group | Files |
| --- | --- | --- | --- |
| RNG | `rng_fair_below()`, `rng_seed()`, `rng_next()`. | `rng_group` | Developer: `test_rng.c` (extend). QA: `test_qa_rng*.c`. |
| Session | Engine API with `training_set_vary_speed()` and `training_item_wpm()`. Fake tick, progress fixture, real RNG, real `koch` and `callsign`. | `training_group` | Developer: `test_training_vary.c`. QA: `test_qa_training_vary*.c`. |
| Session, through the modes | `receiving_start_free()`, `sending_start_free()` with both shapes, the poll, handle and leave functions, fake player, fake keyer. | `menu_group` | QA: `test_qa_receiving_vary*.c`, `test_qa_sending_vary*.c`. |
| Menu | `menu_handle()`, `menu_poll()`, `menu_render()`, the LCD frame, the fakes. | `menu_group` | Developer: `test_menu_vary_speed.c`. QA: `test_qa_menu_vary_speed*.c`. |

Rules: the file names match the patterns of `Tests/CMakeLists.txt` (`^test_(qa_)?(rng|training|menu|receiving|sending)`).
No fake of `rng_fair_below()`. Each statistical test uses fixed seeds. The oracle is a reference model in the test,
built from 24.2, 24.3 and D-T123, with the 23.3 model for callsign items.

### 24.10 Acceptance criteria

| ID | Criterion |
| --- | --- |
| AC-T68 | Engine Vary Speed (D-T111, D-T113, D-T114, D-T119, D-T120, D-T123), `test_training_vary.c` and QA. (1) `training_set_vary_speed(s)` with s not OFF gives `training_is_vary_speed()` true. `training_prepare()` gives false. Without it, `training_item_wpm()` equals `training_wpm()`. (2) For tops 5, 6, 20 and 50 and 5 seeds: every item speed is in 5..top, and it does not change from the GAP before the item to the next RESULT to GAP step (retries included). Top 5: every item is 5. (3) Over at least 20 000 items at top 50: each speed 5..50 at 0.8 to 1.2 times 1/46, as a range check only. Equal chance (D-T126 (3)): `rng_below(46)` gives 6 of 256 high bytes to 26 speeds and 5 of 256 to the other 20. The mean share of the 26 speeds, divided by the mean share of the other 20, is 0.95 to 1.05. A fair pick gives about 1.0, and a model of `rng_below()` gives about 1.2, so the test proves that the model fails (mutant M18). (4) The reference model predicts every item text and every item speed of 20-item sessions from the seed, for both content types and both Vary Length values, and for Lengths 3 and 8. (5) Random, Vary Length Off: each word has exactly Length characters. On: each length 3..Length at 0.85 to 1.15 times its equal share over at least 10 000 words. Each character of the set at 0.85 to 1.15 times 1/count, for counts 2, 18 and 40. No character with `koch_index_of() >= count`. No prosign. (6) Callsigns content: the items equal the 23.3 model with the item speed draws in between (D-T123). (7) A Callsigns program session (shape OFF) after a Vary Speed session gives the items and the RNG order of section 23 and `training_item_wpm() == training_wpm()`. A Koch session after it gives Koch items at `training_wpm()`. (8) Outcome FREE, 20 items, no IAP erase or write, as AC-T61 (4). |
| AC-T69 | `rng_fair_below()` (D-T119). n = 0 gives 0 with no step. For n = 1 to 255 and many states: the result is below n. For n = 1 to 46: the result and the step count equal the callsign pick model of 23.3. Over 65 535 states for n = 46: each result gets exactly 5 accepted high bytes per 255 (exact count, not a sample). `rng_below()` results do not change. |
| AC-T70 | Receiving Vary Speed, through the modes and the menu. (1) Each item gives `player_start()` with `training_item_wpm()` and `RX Eff. Speed`. A long `enter` replay, the answer replay and a retry give the same speed as the item. (2) The header of each pause and each item shows the item speed pair of 24.6 and D11. (3) Answers, retries, skips and the answer state act as in a Callsigns session. (4) After item 20, the free end screen. `enter` shows the Vary Speed screen with the same values. |
| AC-T71 | Sending Vary Speed, through the modes and the menu. (1) `keyer_start()` gets the item speed of item 1 at the session start, and the speed of item n at the start of the GAP before item n. A retry gives no `keyer_start()`. A Koch session and a Callsigns session give exactly one `keyer_start()` per session, with `TX Speed`, as before. (2) A character keyed during RESULT, with its CHAR_GAP lost by the restart, does not drop the first character of the next item. (3) A word keyed with normal spaces gives CORRECT at the item speed, and a pause above 5 Farnsworth units of the item gives the word-space error. (4) `TX Attempts`, the skip and `Show CW Code` act as in a Callsigns session. END stops the keyer and enables `enter`. |
| AC-T72 | Configuration screen (D-T106 to D-T110, D-T112, D-T117). (1) The Free Training list shows `Callsigns`, then `Vary Speed`, with no value. Enter on `Vary Speed` opens its screen. (2) Power-on values: RX, Learned, Random, Length = default of RX, Vary Length `On`. Changed values stay after a leave and a new entry, and they never change the Callsigns values (and the reverse). (3) Length default (replaced by AC-T88 to AC-T90, section 27): a character-kind level gives 3. A word level gives the Koch word length with `Max Word Length` 2 to 8, and a result below 3 gives 3. Each `Mode` step resets `Length` to the default of the new mode, also with Content Type `Callsigns`. (4) Content Type `Callsigns`: `Length` and `Vary Length` show `-`, and the focus skips them in both directions, with press and repeat. (5) Learned with no digit: Callsigns content blocks with the message. Random starts. Full never blocks. (6) `menu/back` on the screen and on the end screen opens the Free Training list with the cursor on `Vary Speed`. A long `menu/back` in every state does the same. (7) The D11 vectors pass: pixels and dirty pages. |
| AC-T73 | No progress change (D-T117). As AC-T65 for Vary Speed sessions in both modes and both content types. |
| AC-T74 | Change D-T105 to D-T125: memory within 24.8, with its report. `check_asm.sh` passes. `pre-commit run --files <changed files>` passes. New files start with the SPDX lines. No change in the ISR files of 24.4, `buttons.c`, `koch.c`, `koch.h`, `koch_item.c`, `keyboard.c`, `callsign.c`, `callsign.h`, `progress`, `settings`, `eeprom`, `stats` and `firmware/drivers/`. `firmware/VERSION` does not change. |
| AC-T75 | Regression. All existing tests pass. Existing tests change only for these reasons. (1) The calls of `receiving_start_free()` and `sending_start_free()` add `TRAINING_VARY_OFF` (D-T121). (2) The calls of `free_training_enter()` add the program. (3) D11 revises the Free Training list frame and its vectors (a second item). (4) The item count of the Free Training node. (5) The walk tests that reach the Free Training list now also reach `Vary Speed`. (6) The order of `training_start()` and `keyer_start()` in `tx_start_session()`, only where a test checks the call order. T21 lists each changed existing test with its reason. The Callsigns goldens (V-216 to V-234) and the Koch goldens stay bit-identical. |

### 24.11 Tasks

Order: D11 and T21 Part A in parallel. T21 Part B after D11 and Part A. Q12 after T21 Part B. Then the final review
by `architector`, then W12.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D11 | `ui-ux-embedded-designer` | `ui-ux.md`: a new section 5.22 for Vary Speed with new UX decisions from UX-92 for U-45 to U-50 (24.12), inside D-T105 to D-T125 and FT-12 to FT-20. The control tables of 6.1 and the feedback rows. New V-vectors from V-235 and the revised Free Training list vectors. Device checks from D-60. The 5.3 table rows for the new labels. Also the open item of 23.13: correct C-1 of 5.21.7 (a full redraw does not keep pages clean, D-T103 (1)). A need outside these limits goes to `architector` first. | - |
| T21 | `c-embedded-developer` | Part A: `rng_fair_below()`, the engine of 24.2, the mode changes of 24.4, the header speed field of 24.6 (the min rule only), `test_rng.c` additions and `test_training_vary.c` (AC-T68 (1) to (3), (7), AC-T69 developer level), the AC-T75 (1) and (6) test updates. Part B: `free_training.c` and `.h` (24.5) with the D11 screen, the header program field, the menu (24.7), `test_menu_vary_speed.c`, the AC-T75 developer test updates. Scope: 24.11.1. | Part A: none. Part B: Part A and D11. |
| Q12 | `qa-embedded` | AC-T68 to AC-T75 with the reference model of 24.9, the `test_qa_*` updates of AC-T75, the fault and mutation cases below. Verdict `approved`, `changes_requested` or `blocked`. | T21 Part B |
| W12 | `technical-writer` | `docs/user_manual.md` and `docs/quick_guide.md`: the Vary Speed program, its rows and values, the default Length, the `-` rows, the item speed (5 to the speed setting, kept for replays and retries), the header, the "no digit learned" rule for Callsigns content only. `docs/release_notes.md` waits for the version decision of the user. | `architector` approval of T21 |

#### 24.11.1 Scope of T21

| Part | Area | Files | Content |
| --- | --- | --- | --- |
| A | RNG | `inc/util/rng.h`, `src/util/rng.c` | 24.3. |
| A | Engine | `inc/modes/training.h`, `src/modes/training.c` | 24.2. |
| A | Modes | `inc/modes/receiving.h`, `src/modes/receiving.c`, `inc/modes/sending.h`, `src/modes/sending.c` | 24.4. |
| A | Shared screen | `src/modes/training_screen.c` | The speed field of 24.6. |
| A | Program, interim | `src/modes/free_training.c` | Only the new parameter `TRAINING_VARY_OFF` of the entries, so Part A builds and the Callsigns program stays as it is. |
| A | Tests | `test_rng.c`, `test_training_vary.c`, developer tests that call the entries | AC-T68 (1) to (3) and (7), AC-T69, AC-T75 (1) and (6). |
| B | Program | `inc/modes/free_training.h`, `src/modes/free_training.c` | 24.5 with `ui-ux.md` 5.22. |
| B | Shared screen | `src/modes/training_screen.c` | The program field of 24.6 with the D11 layout. |
| B | Menu | `src/menu/menu_internal.h`, `src/menu/menu_tree.c`, `src/menu/menu.c`, `inc/menu/menu.h` | 24.7. |
| B | Tests | `test_menu_vary_speed.c`, developer test updates of AC-T75 | AC-T70 to AC-T73 at developer level, the D11 V-vectors. |
| A, B | Report | - | AC-T74: the 24.8 table before and after each part, per-file flash and xdata, segments, deepest chain, `check_asm.sh`, `pre-commit`, the AC-T75 list. |

Not in T21: a change of the files that AC-T74 protects, and a change of `test_qa_*` files (D-T43 (4)). If Part A
must change an interface of 24.2 to 24.4, it stops and reports to `architector`.

Exit rule. T21 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests of the AC-T75 list can fail. Q12 updates them. Q12 ends with `test.sh` passing in full.

Q12 fault cases:

| ID | Case |
| --- | --- |
| F10 | Top speed 5 in RX and in TX: 20 items at 5 WPM, no message, header `5/5`. |
| F11 | Top speed 50 with effective speed 10: items above 10 show the pair `<s>/10`, items at or below 10 show `<s>/<s>`. |
| F12 | Learned at level index 0 (count 2) with Random: only `K` and `M`. Level 65535 (count 43, capped 40) with Random: no prosign in an item or on the RX keyboard. |
| F13 | Learned below shown L25 with Content Type `Callsigns`: blocked with the message. A step to `Random` clears the message, and the start works. |
| F14 | Both modes: a long `menu/back` in every phase of a Vary Speed session, then a new entry: the screen with the kept values, no session, keyer and player off, tap mode off, `enter` enabled. |
| F15 | A Vary Speed session, then the Callsigns program, then Receiving and Sending from the main menu: fixed speeds, the `Callsigns` header and the Koch start screen. |
| F16 | TX: a paddle held closed across the GAP restart: no element and no character from the held contact until it opens (keyer reseed), and the first character of the item is not dropped. |
| F17 | A random walk of at least 500 sessions over the program, Mode, Chars, Content Type, Length, Vary Length, the settings speeds and seeds: 20 items each, outcome FREE, no IAP write, every item valid for its shape and count, every item speed in 5..top. |
| F18 | `Length` at 3 and 8 with `Vary Length` On and Off. A `Mode` step at a level that changes the default from 8 to 3 and back. |
| F19 | `enter` held from the last RESULT across END: no configuration screen until a new press (B-1). |

Q12 mutation cases:

| ID | Mutant |
| --- | --- |
| M18 | The item speed uses `rng_below()`. |
| M19 | The speed range is 5..top-1, 6..top or 5..top+1. |
| M20 | A retry or a replay draws a new item speed. |
| M21 | The header shows the speed setting in place of the item speed, or the effective setting in place of the minimum. |
| M22 | TX does not start the keyer again at the GAP, or starts it at the setting speed. |
| M23 | The keyer restart keeps the drop flag. |
| M24 | `Vary Length` Off draws a length, or On uses 2..Length or 3..Length-1. |
| M25 | Random content is blocked by `callsign_is_possible()`. |
| M26 | A `Mode` step does not reset `Length`, or resets it only with Content Type `Random`. |
| M27 | The Length default has no floor of 3, or ignores `Max Word Length`. |
| M28 | The Callsigns program passes a Vary Speed shape. |
| M29 | Vary Speed and Callsigns share one Mode or Chars value. |
| M30 | The focus stops on `Length` or `Vary Length` with Content Type `Callsigns`. |
| M31 | Learned uses the level at the item speed. |
| M32 | `training_prepare()` keeps the shape, so a Koch session after Vary Speed has item speeds. |
| M33 | The Random characters use `rng_below()`. |

### 24.12 UX items (owner `ui-ux-embedded-designer`, task D11) and user questions

| ID | Item | Limits from this document |
| --- | --- | --- |
| U-45 | Free Training list with two items: the frame and the vectors. | D-T106. |
| U-46 | Vary Speed configuration screen: row places (title row 0, `Start` in row 7), the value texts, the `-` of D-T109, the fw of each row, the edit fields and markers, the focus band, the `Content Type` layout (D-T124), the focus skip. | D-T107 to D-T109, FT-12 to FT-19. Labels and values as D-T107. 25 columns of 5 x 8 cells. |
| U-47 | The "no digit learned" message on the Vary Speed screen: place, and what clears it. The text stays the two lines of UX-87. If the place cannot hold them, report to `architector`. | D-T112, FT-16. |
| U-48 | Session header with `Vary Speed` (10 characters) and the item speed pair: columns, padding, the longest header. | D-T125, 24.6. The item field ends in column 24. |
| U-49 | Redraw budget of the Vary Speed screen, in the style of UX-91: each step and its dirty pages, with the rule of D-T103 (1). | FT-11, FT-19. |
| U-50 | Control tables, feedback rows, V-vectors from V-235 and device checks from D-60. | D-T113 to D-T117. |

User questions, reported by the coordinator:

| ID | Question | Default until the user answers |
| --- | --- | --- |
| Q-T4 | The label `Content Type` (12 characters) does not meet the fit rule of `ui-ux.md` 5.3 for fw 9 (11 allowed). UX-95 keeps a blank column after the label, so in edit mode `<` stands next to `Callsigns` with no blank cell. Keep the label, or use a label of at most 11 characters? | Keep `Content Type` with the layout of UX-95 (D-T124). |

### 24.13 Device checks and risks

| ID | Check |
| --- | --- |
| DC-T16 | D-T113 to D-T116. RX: a Vary Speed session at `RX Speed` 40: each item sounds at its header speed, a replay and the answer replay sound at the same speed. TX: key items at different item speeds with a paddle and with a straight key. The keyer follows the header speed from the first element of each item. The restart in the pause gives no click and no stuck tone. A paddle held across the pause gives no element. Top speed 5: every item at 5 WPM. |

| Risk | Mitigation |
| --- | --- |
| R-T24: `keyer_start()` in the GAP computes the timing with 32-bit division in the main loop. | The same call runs at every session start. The pause is 300 ms. DC-T16. |
| R-T25: a user who keys during the pause loses that keying at the restart. | Keying in the pause is dropped in every session (D-T15). The restart only removes a half-keyed character earlier. AC-T71 (2) and F16. |
| R-T26: the `Content Type` label breaks the fit rule. | D-T124, Q-T4. |
| R-T27: the stored `Length` does not follow a later level change until the next `Mode` step. | User decision D-T108: only a `Mode` step resets it. W12 says so. |

### 24.14 Final review of D-T105 to D-T128, task T21 (2026-11-11)

Verdict T21: `approved`. QA verdict (Q12): `approved` (host level). D11: accepted (D-T127).

| Item | Result |
| --- | --- |
| `test.sh` | 109 of 109 host tests pass. `check_asm.sh` self-test: 168 of 168. Run again by `architector`. |
| `build.sh` | Passes, no `check_asm.sh` violation. Run again by `architector`. |
| `pre-commit` | `reuse lint-file` and `clang-format` pass on the 35 changed and new files. Run again by `architector`. |
| Memory | Flash 32 299 -> 33 371 B (+1072, target +1300). xdata 1845 -> 1857 B (+12, hard limit +20). The internal RAM layout of the `.mem` file does not change, and the stack starts at 0x44 with 188 B free. No new library helper. Developer summed-push bound: the deepest chain does not change. The Sending start chain is one call deeper (`tx_start_keyer()`), and it is not the deepest chain. |
| Protected files | No change in the files of AC-T74, and `firmware/VERSION` does not change. Checked by `architector` with `git diff`. |
| Engine and RNG | `rng_fair_below()`, the shape, the item speed draw at the start of each GAP, the Random word and the RNG order match 24.2, 24.3 and D-T123. |
| Modes, screen, menu | The entries with the shape, the item speed of the player, the keyer restart in the pause, the header pair, two programs in `free_training.c` and the `Vary Speed` menu item match 24.4 to 24.7 and `ui-ux.md` 5.22. |
| Tests | Developer: `test_rng.c`, `test_training_vary.c`, `test_menu_vary_speed.c`, `test_menu_free_training.c`. QA: `test_qa_rng_fair.c`, `test_qa_training_vary.c`, `test_qa_receiving_vary.c`, `test_qa_sending_vary.c`, `test_qa_menu_vary_speed.c`, `test_qa_keyer_restart.c`, the helpers `Tests/qa/qa_vary_model.h` and `Tests/qa/qa_vary_nav.h`, and four `test_qa_*` files changed for AC-T75 reasons (3) and (5). Mutants M18 to M33 and 7 extra mutants are killed. The only survivor is the equivalent mutant of D-T128 (2). |

Open, not blocking:

- Device checks DC-T16 and `ui-ux.md` D-60 to D-64 stay unverified until the user tests on the device: the sound at the
  item speed, the keyer feel and the restart in the pause, the header readability with one blank cell, and the redraw
  time.
- Q-T4 waits for the user: keep the label `Content Type` with the layout of UX-95, or choose a label of at most 11
  characters.
- Only `test_qa_sending_vary.c` kills M23. A later change of the restart helper must keep that test.
- W12 (`technical-writer`) can start. The release notes entry waits for the version decision of the user (proposal:
  MINOR).

## 25. One random word builder and the fair pick for every item pick

User decision 2026-11-12: the firmware has one random word builder for Koch training and Vary Speed, and every
pick uses the fair pick `rng_fair_below()` (D-T119). This is a refactor with one intended change of behavior: Koch
items for a given seed change, and the Koch character mix becomes exactly even. No screen, sound or control
changes, so no UX task. `firmware/VERSION` does not change (0.2.0 is open and not released).

Status: done on 2026-11-12. T22 done (25.7), Q13 `approved`, final review by `architector` `approved` (25.9). The
device is not checked.

This section adds to sections 7, 23 and 24. Where they differ, this section wins.

### 25.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T129 | User decision (2026-11-12). One random word builder serves Koch word items and Vary Speed Random words. Every pick of the item generators uses `rng_fair_below()`: Koch character items, Koch word items, Vary Speed (speed, length, characters) and callsigns. | User decision. `rng_below()` is biased up to 3:2 (D-T79). One builder removes the copy of the character loop. |
| D-T130 | Shared builder `koch_make_word()` (25.2) in `src/koch/koch.c`, declared in `inc/koch/koch.h`. Not in `koch_item.c`. | `menu_group` replaces `koch_item.c` with `fake_koch_item.c` (D-T18), and the Vary Speed tests of that group need the real builder. `koch.c` is in `KOCH_SOURCES`, which every group that links Koch code uses, together with `rng.c`. So no build file changes. |
| D-T131 | Koch item RNG order (replaces the `rng_below()` order of section 7). CHAR level, m = learned count: `r = rng_fair_below(2)`. `r == 0` gives `koch_char(m - 1)`. Else `koch_char(rng_fair_below(m - 1))`. WORD level: `koch_make_word(koch_alphabet_count(level), koch_word_length(level, max_word_len), text)`. The new character has exactly 1/2, and each older character exactly 1/(2 (m - 1)). Items for a given seed change. Score, level, item count, word length, pass rate, progress and the use of `max_word_len` do not change. | User decision. The order stays fixed, so tests can predict items from a seed. At L = 0, m - 1 = 1: `rng_fair_below(1)` gives 0. Its limit is 255, so it rejects the high byte 0xFF and steps the RNG again. Most picks step once. About 1 pick in 256 steps more often. `rng_below(1)` always steps once. |
| D-T132 | `callsign.c` drops its static pick (D-T94). Each pick is `callsign_work = rng_fair_below(callsign_work)` at the same place in the step order of 23.3. | `rng_fair_below()` is the same algorithm: limit `n * (255 / n)`, high byte of `rng_next()`, result modulo n, and no step for n = 0. So the RNG reads and the callsigns stay the same for every seed. The existing callsign tests prove it with no change. |
| D-T133 | Vary Speed. `training_make_random_word()` keeps the Length clamp and the length pick (Vary Length `On` only), then calls `koch_make_word(training_free_count, length, training_item)`. D-T111 and D-T123 do not change. `training_word_position` goes away. | The same RNG reads in the same order. The Vary Speed tests prove it with no change. |
| D-T134 | AC-T74 protection lifted for this change only, for `koch.c`, `koch.h`, `koch_item.c` and `callsign.c`. Every other file of AC-T74 stays protected (25.6). | D-T129 needs changes in these files. The user asked for it. The protection of AC-T74 was for change D-T105 to D-T125 only. |
| D-T135 | `rng_below()` stays in `util/rng.c` and `util/rng.h` with its tests (AC-T3), although no firmware code calls it after this change. SDCC links the whole `rng.c`, so it stays in flash. | Its removal changes AC-T3, `test_rng.c` and `test_training_vary.c` (the M18 model), and the Vary Speed tests must pass with no change here. User question Q-T5. |

### 25.2 Interface: `koch/koch.h`

```c
/**
 * Writes @p length characters and a NUL to @p text, left to right (D-T130). Each character is
 * koch_char(rng_fair_below(@p count)): one of the first @p count Koch characters, each with the same chance.
 * @p text holds @p length + 1 bytes. Main loop only.
 */
void koch_make_word(uint8_t count, MEM_XDATA uint8_t length, char MEM_XDATA* MEM_XDATA text);
```

- No return value. The callers already hold the length.
- `length` 0 writes only the NUL and does not step the RNG. `count` 0 gives `koch_char(0)` with no step, because
  `rng_fair_below(0)` gives 0 with no step. No caller passes 0: `koch_alphabet_count()` is at least 2, and the free
  count is at least 2 (Learned at L1) when a Random session starts.
- The builder does not clamp `count`. The callers keep it at or below 40 (D-T4, D-T110), so it never gives a
  prosign.
- `koch_make_item()` keeps its signature. Its doc comment names `rng_fair_below()` in place of `rng_below()`.
- `koch.c` includes `util/rng.h`.
- The developer may also build the older-character path of a CHAR item with `koch_make_word(m - 1, 1, text)`, if it
  saves flash. The RNG reads are the same.
- The parameter placement is the choice of the developer inside 25.4: values that live across `rng_fair_below()` stay
  out of internal RAM data segments. If the signature above cannot meet 25.4, stop and report to `architector`.

### 25.3 Changes per file

| File | Change |
| --- | --- |
| `inc/koch/koch.h` | Declare `koch_make_word()` (25.2). The doc comment of `koch_make_item()` names `rng_fair_below()`. |
| `src/koch/koch.c` | Define `koch_make_word()`. |
| `src/koch/koch_item.c` | D-T131. No call of `rng_below()`. The word loop goes to `koch_make_word()`. Drop work bytes that the builder makes unused. |
| `src/callsign/callsign.c` | D-T132. No `callsign_pick()`, no call of `rng_next()`. |
| `src/modes/training.c` | D-T133. No per-character loop of its own. |

No other production file changes. `callsign.h`, `rng.h` and `rng.c` do not change.

### 25.4 Memory budget

Baseline, measured by `architector` on 2026-11-12 with `firmware/build.sh` at commit `3ec33dc`: flash 33 371 of
61 440 B, xdata 1857 of 3072 B, stack starts at 0x44 with 188 B free, OSEG 5 B. Per file (CSEG / XSEG): `koch.c`
395 / 3 B, `koch_item.c` 248 / 6 B, `callsign.c` 626 / 6 B, `training.c` 1773 / 54 B, `rng.c` 204 / 3 B. No DSEG,
OSEG or BSEG bytes in these five files.

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, whole change | 33 371 B | at most +0 B (a smaller image is expected) | +32 B |
| xdata, whole change | 1857 B | at most +2 B | +4 B |
| DSEG, OSEG, bit bytes | OSEG 5 B | +0 B | +0 B (user rule: no internal RAM) |
| Stack | 188 B free | deepest main-loop chain unchanged; a chain through `koch_make_word()` at most +4 B over its old form | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in the ISR files | - |

Estimate: `callsign_pick()` about -40 B, the two old character loops about -50 B, `koch_make_word()` and its calls
about +60 B. xdata: the builder parameters about +3 B, `training_word_position` and the `koch_item.c` loop byte
-2 B.

### 25.5 Acceptance criteria

| ID | Criterion |
| --- | --- |
| AC-T76 | Builder (D-T130). (1) For counts 1, 2, 18, 40 and lengths 0 to `KOCH_WORD_LEN_MAX`, over many seeds: the text equals a model that copies the RNG state and draws `koch_char(rng_fair_below(count))` left to right, the NUL is at `length`, the byte after the NUL does not change, and the RNG state after the call equals the model state. Length 0: only the NUL, no RNG step. Count 0: `koch_char(0)` at each position, no step. (2) For count 40 over at least 400 000 characters: each character at 0.95 to 1.05 times 1/40. Group check: `rng_below(40)` gives 7 of 256 high bytes to 16 indexes and 6 to 24. The mean share of the 16, divided by the mean share of the 24, is 0.97 to 1.03 (an `rng_below()` model gives about 1.17). (3) The production code has one per-character loop over `koch_char(rng_fair_below(...))`: in `koch_make_word()` (code review). |
| AC-T77 | Koch items (D-T131). (1) For at least 500 seeds each, at CHAR levels 0, 1, 30 and 61 and WORD levels 2, 17, 62, `KOCH_FINAL_LEVEL` and 65535 with `max_word_len` 2 to 8: the item text, the length and the RNG state after the call equal a model of D-T131 in the test. (2) AC-T7 still passes. (3) Level 61 (m = 43, 42 older characters) over at least 200 000 items: the new character at 49 to 51 %. Group check on the older characters: `rng_below(42)` gives 7 of 256 high bytes to 4 indexes and 6 to 38. The mean share of the 4, divided by the mean share of the 38, is 0.95 to 1.05 (an `rng_below()` model gives about 1.17). (4) Word items never hold a prosign, also at level 65535. (5) `koch_make_item()` and `training.c` call no `rng_below()`. |
| AC-T78 | Callsigns (D-T132). Every existing callsign test passes with no change to the test file: `test_training_free.c`, `test_qa_training_free.c`, `test_qa_receiving_free.c`, `test_qa_sending_free.c`, `test_menu_free_training.c`, `test_qa_menu_free_training.c`, and the callsign parts of the Vary Speed tests. `callsign.c` calls `rng_fair_below()` and no `rng_next()`. |
| AC-T79 | Vary Speed (D-T133). Every Vary Speed test passes with no change to the test file: `test_rng.c`, `test_training_vary.c`, `test_menu_vary_speed.c`, `test_qa_rng_fair.c`, `test_qa_training_vary.c`, `test_qa_receiving_vary.c`, `test_qa_sending_vary.c`, `test_qa_menu_vary_speed.c`, `test_qa_keyer_restart.c`. |
| AC-T80 | Regression and gates. `firmware/test.sh` passes in full. `firmware/build.sh` passes with no `check_asm.sh` violation. Memory within 25.4, with the report of 25.7. `pre-commit run --files <changed files>` passes. Existing tests change only because a Koch item for a given seed changed (D-T131). Each changed existing test is listed with that reason. The Koch and Callsigns LCD goldens stay bit-identical (the menu group uses fake Koch items). |
| AC-T81 | Protected files (D-T134). No change in: the ISR files of 24.4, `buttons.c`, `keyboard.c`, `callsign.h`, `util/rng.h`, `util/rng.c`, `progress`, `settings`, `eeprom`, `stats`, `free_training.c`, `receiving.c`, `sending.c`, `training_screen.c`, `training.h`, `firmware/drivers/`, `firmware/VERSION`, `Tests/CMakeLists.txt`, `Tests/fakes/`. |

### 25.6 Tasks

Order: T22, then Q13, then the final review by `architector`. No D task (no UX change). No W task: the user manual
says "about half" for the new character and "equally" for the older ones, which stays true. The release notes wait
for the version decision of the user.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| T22 | `c-embedded-developer` | 25.2 and 25.3. Developer tests in `test_koch.c`: AC-T76 (1), AC-T77 (1) and (5), and the update of `test_rng_call_order` to the D-T131 model. The report of 25.7. | - |
| Q13 | `qa-embedded` | AC-T76 to AC-T81 with independent models, the fault and mutation cases below, QA tests in `test_qa_koch_*.c`. Any `test_qa_*` file that encodes a Koch item from a seed is updated by QA with reason D-T131. Verdict `approved`, `changes_requested` or `blocked`. | T22 |

Not in T22: a change of `test_qa_*` files (D-T43 (4)), and of the files of AC-T81. If T22 must change an interface
of 25.2 or a file of AC-T81, it stops and reports to `architector`.

Exit rule. T22 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that encode a Koch item from a seed may fail. Q13 updates them. Q13 ends with `test.sh` passing in full.

Q13 fault cases:

| ID | Case |
| --- | --- |
| F20 | `koch_make_word()` with length 0, length `KOCH_WORD_LEN_MAX`, count 1 and count 0. Count 1 always gives `K`. Each character steps the RNG once, and one more time for each rejected high byte 0xFF. Count 0 gives no step. |
| F21 | CHAR level 0 (m = 2): the older pick is `rng_fair_below(1)` and gives `K`. It steps the RNG once, and one more time for each rejected high byte 0xFF (about 1 pick in 256). |
| F22 | Level 65535 and `KOCH_FINAL_LEVEL` word items: no prosign, length as `koch_word_length()`. |
| F23 | A Koch session, then a Vary Speed session, then a Callsigns session in the training group from fixed seeds: each item equals its model (D-T131, D-T133, 23.3). |

Q13 mutation cases:

| ID | Mutant |
| --- | --- |
| M34 | The older-character pick uses `rng_below()`. |
| M35 | The new or old choice uses `rng_below(2)`. Same shares, other items per seed: only the seed model kills it. |
| M36 | `koch_make_word()` uses `rng_below()`. |
| M37 | `koch_make_word()` writes right to left, writes no NUL, or writes the NUL at `length + 1`. |
| M38 | The older-character pick uses `rng_fair_below(m)`, so it can give the new character. |
| M39 | The Koch word level passes `koch_learned_count()` in place of `koch_alphabet_count()`. |
| M40 | Vary Speed calls the builder before the length pick. |
| M41 | `callsign.c` picks with `rng_fair_below(callsign_work + 1)` or reads one extra RNG value. |

### 25.7 T22 report

The 25.4 table before and after, with the flash and xdata of each changed file, the `.sym` segments of `koch.c`,
`koch_item.c`, `callsign.c` and `training.c` (no DSEG, OSEG or BSEG bytes), the `.mem` stack line, newly linked
library helpers (none expected), the stack of the chains through `koch_make_word()` and the deepest chain by name,
`check_asm.sh`, `pre-commit`, and the list of changed existing tests with the reason.

Report by `c-embedded-developer`, 2026-11-12. The baseline is commit `3ec33dc`, built again with
`firmware/build.sh` in a separate worktree. It gives the numbers of 25.4. "T22" is the working tree with the T22
change. A QA mutation run used the shared working tree at the same time. So a clean copy of the T22 tree was built
and tested again in a separate directory. Both builds give the same numbers.

Memory (25.4):

| Resource | Baseline | T22 | Change | Target / hard limit | Result |
| --- | --- | --- | --- | --- | --- |
| Flash | 33 371 B | 33 317 B | -54 B | +0 B / +32 B | Inside the target |
| xdata | 1857 B | 1859 B | +2 B | +2 B / +4 B | At the target |
| DSEG, OSEG, bit bytes | OSEG 5 B | OSEG 5 B | 0 B | +0 B | The internal RAM layout of the `.mem` file is identical |
| Stack | 0x44, 188 B free | 0x44, 188 B free | 0 B | margin at least 64 B | Margin 128 B (see below) |
| Timer 0 ISR | 16 B | 16 B | 0 B | no change in the ISR files | No ISR file changed |

Per file (CSEG / XSEG, from the `.sym` files):

| File | Baseline | T22 | Change |
| --- | --- | --- | --- |
| `koch.c` | 395 / 3 B | 464 / 7 B | +69 / +4 B |
| `koch_item.c` | 248 / 6 B | 178 / 5 B | -70 / -1 B |
| `callsign.c` | 626 / 6 B | 616 / 6 B | -10 / 0 B |
| `training.c` | 1773 / 54 B | 1730 / 53 B | -43 / -1 B |
| `rng.c` | 204 / 3 B | 204 / 3 B | 0 / 0 B |
| Sum | | | -54 / +2 B |

- The xdata of `koch.c` grows by 4 B: `koch_word_count` (1 B) and the parameters `length` (1 B) and `text` (2 B)
  of `koch_make_word()`. `item_position` and `training_word_position` go away (-2 B).
- `.sym` segments: in `koch.c`, `koch_item.c`, `callsign.c`, `training.c` and `rng.c`, DSEG, OSEG, ISEG and BSEG
  have size 0. `koch_item.c` has no OSEG area. The `CONST` areas do not change (`koch.c` 86 B, `callsign.c` 300 B).
- `.mem` line, the same before and after: `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`
- Library helpers: the "Libraries Linked" list of the `.map` file is identical before and after (`_divuint`,
  `_divulong`, `_gptrput`, `_gptrget`, `_mulint`, `_mullong`, `_moduint` and the start-up modules). No new helper.
  `koch_make_word()` calls only `rng_fair_below()` and `koch_char()`.

Stack. A developer script reads the generated `.asm` files. Each function counts its largest number of pushes, and
each call adds 2 B (summed-push bound, D-T104 (2)). The script counts library helpers as 0 B, so its figures are not
comparable with the 82 B of D-T104. The before and after figures use the same script.

| Chain | Baseline | T22 | Change |
| --- | --- | --- | --- |
| `main` -> `menu_poll` -> `sending_poll` -> `training_poll` -> `koch_make_item` -> ... (deepest path of the Koch item) | 23 B (to `koch_alphabet_count` -> `koch_learned_count` -> `koch_split`) | 22 B (to `koch_make_word` -> `rng_fair_below` -> `rng_next`) | -1 B |
| `main` -> `menu_poll` -> `sending_poll` -> `training_poll` -> `training_make_random_word` -> ... (Vary Speed Random word) | 15 B (to `rng_fair_below` -> `rng_next`) | 18 B (to `koch_make_word` -> `rng_fair_below` -> `rng_next`) | +3 B (limit +4 B) |
| Deepest main-loop chain | 44 B | 44 B | 0 B |

- `koch_make_word()` keeps `length` and `text` in `R5` to `R7` and pushes these 3 B around each
  `rng_fair_below()` call. No value goes to an internal RAM data segment.
- The Receiving chains through `koch_make_word()` are 1 B to 5 B shorter than the Sending chains above.
- The deepest main-loop chain does not change. The largest ISR frame is `sidetone_timer0_isr` -> `keyer_service`,
  16 B. Margin: 188 - (44 + 16) = 128 B. The deepest chain, before and after:

```text
main -> menu_handle -> menu_handle_mode_screen -> free_training_handle -> ft_handle_config -> ft_start
  -> free_training_render -> receiving_render -> rx_draw_session -> rx_draw_input -> rx_draw_item_line
  -> training_screen_draw_item_text -> screen_draw_big_text -> gfx_draw_text -> font_u8g2_draw_glyph
  -> font_put_pixels -> lcd_fb_set_pixel
```

Checks:

| Check | Result |
| --- | --- |
| `build.sh` | Passes. Flash 33 317 B, xdata 1859 B. |
| `check_asm.sh` | No violations (the post-build step and a direct run). |
| `test.sh` | 112 of 112 host tests pass, also `test_qa_koch_item`, `test_qa_koch_word` and `test_qa_training_rng_chain`. `check_asm.sh` self-test: 168 of 168. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on `koch.h`, `koch.c`, `koch_item.c`, `callsign.c`, `training.c` and `test_koch.c`. |
| Protected files (AC-T81) | `git diff` shows changes in the five production files of 25.3 and in `test_koch.c` only. No `test_qa_*` file changed. |
| `rng_below()` calls | No firmware file outside `rng.c` calls `rng_below()`. `callsign.c` calls no `rng_next()`. |

Changed existing tests (D-T131):

| Test | Change | Reason |
| --- | --- | --- |
| `test_koch.c`: `test_rng_call_order` | The model draws with `rng_fair_below()` in place of `rng_below()` for the CHAR item (level 30) and the WORD item (level 62). | D-T131: a Koch item for a given seed changed. |

No other existing test changed. The file comment of `test_koch.c` names section 25.

New tests in `test_koch.c`:

| Test | Criterion | Cases |
| --- | --- | --- |
| `test_make_word_model` | AC-T76 (1) | Counts 0, 1, 2, 18 and 40, lengths 0 to 8, 500 seeds each. |
| `test_make_word_no_step` | AC-T76 (1) | Length 0 and count 0: no RNG step. |
| `test_item_model` | AC-T77 (1) | The 9 levels of AC-T77, `max_word_len` 2 to 8, 500 seeds each. |
| `test_no_rng_below_call` | AC-T77 (5) | `koch_item.c` and `training.c` have no `rng_below`. |

A mutant of `koch_make_word()` with `rng_below()` makes `test_koch` fail (565 failed checks).

Not verified: the device. The change has no new hardware behavior, but the items on the device were not checked.

### 25.8 User questions

| ID | Question | Default until the user answers |
| --- | --- | --- |
| Q-T5 | After this change, no firmware code calls `rng_below()`, but it stays in flash (D-T135). Remove it in a follow-up change? That changes AC-T3, `test_rng.c` and the `rng_below()` models of the Vary Speed and Callsigns tests (the M1, M18 and M33 group checks would keep a model in the test). | Keep `rng_below()`. |

User answer to Q-T5 (2026-11-12): remove `rng_below()` in a later, separate follow-up change. Until that change,
D-T135 holds and `rng_below()` stays. Section 26 does not remove it (D-T147).

### 25.9 Final review (2026-11-12)

Verdict: `approved`.

Evidence that `architector` checked again on the working tree:

| Check | Result |
| --- | --- |
| `firmware/test.sh` | 112 of 112 host tests pass. `check_asm.sh` self-test: 168 of 168. |
| `firmware/build.sh` | Passes. Flash 33 317 B (-54 B), xdata 1859 B (+2 B), `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.` These are the numbers of 25.7. |
| `check_asm.sh` on the firmware objects | No violations. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on the five production files, `test_koch.c` and the four QA files. |
| AC-T81 | `git status` shows changes only in the five files of 25.3, `test_koch.c`, this document and `llm.md`, and the new QA files. `Tests/CMakeLists.txt` finds the new tests by its glob. |

Code review against 25.1 to 25.3:

- `koch_make_word()` matches 25.2: left to right, NUL at `length`, no step for length 0 or count 0. It is the only
  per-character loop over `koch_char(rng_fair_below(...))` (AC-T76 (3)).
- `koch_make_item()` matches D-T131. The CHAR path writes its NUL and returns 1. The WORD path passes
  `koch_alphabet_count()`.
- `callsign.c` replaces each `callsign_pick()` call with `rng_fair_below()` at the same place. `CALLSIGN_SCAN_ALL`
  is 0xFF, the same limit base as `rng_fair_below()`, so the RNG reads do not change (D-T132). No `rng_next()` call
  is left.
- `training_make_random_word()` keeps the clamp and the length pick before the builder call (D-T133).
- Values that live across `rng_fair_below()` stay in xdata or in pushed registers. No DSEG, OSEG or bit bytes.

QA findings:

| ID | Severity | Outcome |
| --- | --- | --- |
| F1 | Low | Fixed in this document: D-T131, F20 and F21 now say that `rng_fair_below(1)` steps again on the high byte 0xFF. The code and the tests were already correct (`test_qa_koch_item.c` counts these items). |
| F2 | Info | The level 61 older-character group ratio is about 0.970 against the lower limit 0.95 of AC-T77 (3). The seed is fixed, so the test is not flaky. The 240 000 items read the RNG period of 65 535 states about 5 times. So the ratio shows the pair pattern of the xorshift, not sampling noise. Accepted: the pick algorithm is exactly even, and the limit holds. |
| F3 | Info | `firmware/Tests/tools/__pycache__/` is untracked and not in `.gitignore`. It is not part of this change. Do not commit it. |

Open items:

- The device is not checked. The change adds no hardware behavior.
- Q-T5 is answered (25.8): a later, separate change removes `rng_below()`.
- `firmware/VERSION` stays at 0.2.0 (open, not released). The release notes entry waits for the version decision of
  the user.

## 26. Vary Speed: the speed band under the item

User request (2026-11-12, verbatim): "Speed is quite hard to track in `Vary Speed` mode. My suggestion is to
duplicate the speed / effective speed under the word with black background. As for me it should be quite visible to
the user especially when each next word goes with a different speed."

The terms are those of `GLOSSARY.md` and section 24: Vary Speed, item, item speed. The **speed pair** is the text
`<w>/<e>` of the header speed field (`ui-ux.md` 5.22.5): `w` = `training_item_wpm()`, `e` = min(effective speed
setting of the session mode, `w`). The **speed band** is the new element of this section: the speed pair under the
item line, in inverted video.

Status: done on 2026-11-12. D12 done (`ui-ux.md` 5.22.9, UX-101 to UX-105). Gate G3 passed (D-T148 to D-T152).
T23 done (26.8.2). Q14 `approved` after the rulings D-T153 and D-T154. Final review by `architector` `approved`
(26.11). W13 can start. The device is not checked.

This section adds to section 24. For a Vary Speed session, this section wins where they differ. For a Koch session
and a Callsigns session, nothing in sections 1 to 25 changes.

### 26.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T136 | User request (2026-11-12). A Vary Speed session shows the speed band: the speed pair under the item, on a black (inverted) background. | User request. The pair changes from item to item, and the header text is small. |
| D-T137 | Scope. The band shows only in Vary Speed sessions (`training_is_vary_speed()` true), in Receiving and Sending, for both content types (`Random`, `Callsigns`). Koch sessions, Callsigns program sessions, the Koch start screen, the configuration screens and the Free Training list do not change, pixel for pixel. | User decision (2026-11-12). |
| D-T138 | The header keeps its speed pair. UX-98 does not change. The band is a second view of the same pair. | User decision (2026-11-12). |
| D-T139 | One pair. Whenever the band is visible, it shows the same two numbers as the header, both always (UX-39: `20/20`, never `20`). One helper of `training_screen.c` composes the pair text for the header and the band, so the min rule of D-T125 has one copy. The band changes only in the redraw where the header pair changes: at the start of the pause before an item (D-T120, `ui-ux.md` C-12). It does not change in ITEM, in a result, at a retry, at a replay, in the answer state or at a skip (D-T114). | The header and the band must never disagree. One copy of the rule costs less flash and cannot drift. |
| D-T140 | Place. The band is under the item line ("under the word"): all its pixels have y 40 or more. The block and bar marks end at y 39. These elements stay where they are: the header (page 0) and the status row 1. The item line y 24-39 and its marks stay. The Receiving key bars at y 55 stay. Row 7 stays (labels, `Next`, `Finish`, keyed code). The row, the x range and the visibility in each state come from D12. | User request. The fixed elements carry the session. A move of them changes learned screens. |
| D-T141 | Sending answer code. In Sending, row 5 holds the answer code after the last wrong attempt and after a skip (`ui-ux.md` 5.14, 5.20.4). `ui-ux-embedded-designer` decides where the band goes and what it does in that state, and records it in `ui-ux.md` (D12, U-55). If D12 moves the answer code, the move applies only in Vary Speed sessions. The code keeps the rule of 5.13.3 (centered marks, one character). | User decision (2026-11-12): the designer decides. D-T137 keeps the Koch and Callsigns screens. |
| D-T142 | No engine change. The band uses `training_item_wpm()`, `training_is_vary_speed()` and the effective speed setting, which the header already reads (C-11). `training.h` and `training.c` do not change. No new engine state. | All data exist. |
| D-T143 | Draw ownership. `training_screen.c` draws the band, as it draws the header. `receiving.c` and `sending.c` call it at the moments of D12. When they clear rows, they keep the band. `free_training.c` does not change: the session start draws through the render functions of the modes. The interface is 26.4, completed at G3. | The header pattern: shared screen code, mode code decides when. |
| D-T144 | Redraw. The byte rule holds: only a byte change makes a page dirty, and no screen code marks a page dirty by hand (D-T49 (1)). A clear and a redraw of the same bytes in one step keep the page dirty (D-T103 (1)). The band adds at most one dirty page to the session start and to the GAP step. It adds no dirty page to any other step. The only exceptions are the steps that the TX answer-state rule of D12 lists. Two items in a row can have the same speed pair. For that case, D12 says whether the band page stays clean. | Each page goes over the software SPI in the main loop. A page with no change carries no information (UX-70). |
| D-T145 | Memory. No new internal RAM: DSEG, OSEG, ISEG and bit bytes do not grow. Budget 26.5. | User rule (AGENTS.md, `llm.md`). |
| D-T146 | Version. `firmware/VERSION` does not change in this work. After the work, the coordinator asks the user (AGENTS.md). Proposal: keep 0.2.0, which is open and not released and holds Vary Speed. The release notes entry goes into 0.2.0. | User rule: the user picks the version. |
| D-T147 | Q-T5 answered (2026-11-12): a later, separate change removes `rng_below()`. It is not part of section 26 (25.8). | User decision. |
| D-T148 | Ruling on `ui-ux.md` Q-18 and C-22 (gate G3). D-T144 is extended. The band page can also change at END, when the free end screen opens. It can also change at the leave to the Free Training list: a long `menu/back`, or `menu/back` on the end screen. Both steps remove the band. No other step gets a page from the band. The steps of UX-104 add no page. | Both steps already change 6 to 8 pages. The band must go away there. A skip of the band page costs code for at most one page transfer at a screen change. |
| D-T149 | Ruling on `ui-ux.md` C-20 (gate G3): the clear ranges. (1) Sending, ITEM and RETRY event: clear row 7 only (`TX_CODE_ROW`), for every session kind. `tx_draw_input()` already clears row 5 first. (2) Sending, GAP event: rows 1-7, as now, then the header, then the band. (3) Receiving, GAP event: rows 1-5, as now, then the header, the labels, then the band. (4) No other clear range changes. | (1) Row 6 is always off in Koch and Callsigns sessions, so their pixels and dirty pages do not change. One clear less saves flash, and no session-kind branch is needed. (2), (3) The band page is dirty at each GAP (UX-105, the same-pair rule). |
| D-T150 | D12 accepted (gate G3). `architector` read `ui-ux.md` 5.22.9: UX-101 to UX-105, C-14 to C-22, V-255 to V-264 (9.11), the updated V-247 to V-249, D-65 to D-68. (1) RX row 5 (y 41-47, gap line y 40) and TX row 6 (y 49-55, gap line y 48) fit D-T140. Nothing moves or hides in the TX answer state (UX-104), which fits D-T141. (2) The text `<w>/<e> WPM` fits D-T139. (3) The free end screen keeps UX-100. (4) The same-pair rule accepted: the band page is dirty at every GAP, because a stored copy of the pair costs xdata against the +0 B target. (5) C-16 is met in effect: the band function itself returns outside a Vary Speed session (26.4), so the modes call it with no check. The frames are the same. | Every value fits D-T136 to D-T147 and 26.5. |
| D-T151 | Band geometry. The speed band and the `Start` and `OK` bands share one `static` row form in `training_screen.c`. `training_screen_draw_band()` keeps its signature and its pixels and uses the row form with row 7. `free_training.c` does not change. | `ui-ux.md` 5.22.9.2: the geometry equals a row form of `training_screen_draw_band()`. One copy of the band code. |
| D-T152 | AC-T87 list of changed vectors: V-247, V-248 and V-249 now show the band. V-252 does not change (`FTLIST2` checks `BODYOFF(3,7)`). | `ui-ux.md` 9.11, last paragraph. |
| D-T153 | Ruling on the T23 deviation (2026-11-12). Accepted: `receiving_render()` and `sending_render()` draw the header first, then the branch of the phase. 26.4 is changed to match. | The header writes only page 0, and no branch writes page 0. So the frames and the dirty pages do not change (QA golden hashes for Koch, Callsigns, Vary Speed and END). The band chain is then +0 B against the header chain (target +2 B), the deepest chain is 1 B shorter, and flash is 8 B smaller. |
| D-T154 | Ruling on V-263 and F26 (2026-11-12). A whole-screen render of a session state equals the frame after the step, with two exceptions that the band does not cause. (1) Pages 3 and 4 in the Receiving blank moment. The engine clears the answer at ITEM, not at GAP, so the render draws the last answer. (2) Row 7 in Sending with `Show CW Code` `On`. The render draws no keyed marks. The band page and every other page must match. The two exceptions are a latent defect, recorded as R-T31. No fix in this change. | Both exist at the baseline and in Koch and Callsigns sessions. `architector` checked the callers: When `menu_show_screen()` opens a mode (`menu.c`), `menu_render()` renders it, in phase SELECT or IDLE. `ft_start()` renders at the session start. No other caller renders a mode. Then the answer and the marks are empty. No user step reaches the exceptions. A fix touches `rx_draw_item_line()` and needs stored xdata for the marks. |

### 26.2 Scope

In scope:

- The speed band in every state of a Vary Speed session that D12 lists, in Receiving and Sending.
- The TX answer-state rule of D-T141.
- The shared pair helper of D-T139.
- Host tests, QA tests, V-vectors, the redraw budget, device checks, the user manual and the quick guide.

Out of scope:

- Any change of the header, of Koch sessions, of Callsigns program sessions, of the configuration screens and of the
  Free Training list.
- Any change of the engine, the RNG, the player, the keyer, the ISR files, the LCD driver and `gfx`.
- A new setting to turn the band on or off. The user did not ask for one.
- The removal of `rng_below()` (D-T147).
- The free end screen. UX-100 does not change (D-T150 (3)). The header keeps the pair of item 20.

### 26.3 UX task D12 (owner `ui-ux-embedded-designer`)

D12 writes a new subsection of `ui-ux.md` 5.22 for the speed band and closes U-51 to U-58. It stays inside D-T136 to
D-T146. A need outside these limits goes to `architector` first.

Closed by `ui-ux.md` 5.22.9 (D-T150).

| ID | Item | Limits from this document |
| --- | --- | --- |
| U-51 | Place: the row and the pixel ranges of the band in Receiving and in Sending. Free pixels under the item line: Receiving row 5 (y 40-47) and row 6 above the key bars (y 48-54). Sending: row 5 outside the answer-code states, and row 6. In Sending, y 40-55 holds no element other than the answer code. Reconcile the band with UX-2: a screen has one highlight band, and that band is the focus mark. Also reconcile it with 5.11: the training screens have no highlight band, rows 2 and 6 hold no text, and Receiving row 5 is blank. Record why the user does not read the speed band as a focus mark. | D-T140. The band stays inside one LCD page (4.1). A two-page layout needs a reason and an `architector` decision first. Pixels x 0, 1 and 127 stay off in rows 1-7 (5.11), unless the decision records the exception. |
| U-52 | Video and shape: inverted ("black background"). The x range: full width, a fixed width, or the text plus a margin. The pair has 3 to 5 cells (`5/5` to `50/50`). Say if the shape follows the width of the pair. The gap line rule of 4.2 for this band. | D-T136. |
| U-53 | Text: the pair `<w>/<e>` with both numbers always. Optional fixed text (for example the unit `WPM`): your choice, with the reason. The position rule (centered or a fixed column), the longest text, the font. | D-T139. ASCII 0x20-0x7E only. Fixed text is a `MEM_CODE` constant. The 5 x 8 font fits one page. |
| U-54 | Visibility in each state of a Vary Speed session: start pause, Item (playing, waiting), `Correct`, `Wrong` (Receiving, Sending wrong character, pause too long), the retry, a replay, the Receiving answer state (third wrong attempt, skip), the Sending results with the answer code, the blank moment, and the free end screen. With `RX Attempts` and `TX Attempts` both 3 and `Unlimited`, `Show CW Code` `On` and `Off`, `TX Char Marker` `On` and `Off`. | D-T139: whenever visible, the band shows the header pair. The pair changes only at the start of a pause. Recommended: the band shows in the pause, so the user sees the new speed before the item, as in the header. Free end screen: unchanged (26.2) unless you give a reason. |
| U-55 | The TX answer-state rule (D-T141): where the band goes and what it does while row 5 holds the answer code. Options include: the band hides in that state, the band moves, the band uses another row in all of Sending, or the code moves in Vary Speed only. Record the reason and the rejected options. | The answer code stays readable, also with `Show CW Code` `Off`. The Koch and Callsigns screens do not change (D-T137). |
| U-56 | Redraw budget, in the style of UX-99: each step of a Vary Speed session and its dirty pages, both modes. At least: session start, the start of a pause with a new pair and with the same pair as the item before, a pick, a keyed mark, a result, a retry, a replay, the answer state, a skip, END. | D-T144. Only the session start and the GAP step can get one more dirty page from the band, plus the steps of the U-55 rule. |
| U-57 | LCD transfer time. The number of page transfers of each step with the band, against the same step without it. A device check that measures the pause redraw on a logic analyzer (P2.0-P2.4) in both modes, with the band. The limit: the band and the header show the new pair within 100 ms of the start of the pause (UX-16). If a step exceeds it, the check records it for `architector` (AGENTS.md: split the transfer). | AGENTS.md software SPI rules. O-1: the full-screen transfer time is not measured yet. |
| U-58 | Records: new UX decisions from UX-101, the changes of 5.11 (frame exception for Vary Speed), 5.14 and 5.20.4 (the band column of the tables, if the band depends on the state) and 5.22.5. V-vectors from V-255: the band pixels and the dirty pages in each state of U-54, both modes, band equal to the header pair for at least `5/5`, `23/23`, `50/10` and `50/50`, the U-55 rule in each of its cases, and one vector per program that proves a Koch session and a Callsigns session draw no band. Device checks from D-65: readability at 30-60 cm with contrast 32 and backlight 8 and 0, the U-57 timing, and whether the user finds the band helpful. The 6.1 control tables (no new control expected). Contract facts that the new subsection assumes, from this section. | The V-vectors and dirty pages of D12 are binding for T23 and Q14. |

### 26.4 Interface

Source: D-T139, D-T143, D-T148 to D-T151, `ui-ux.md` 5.22.9.

`training.h`, `training.c`, `receiving.h`, `sending.h`, `free_training.h` and `free_training.c` do not change.

Additions to `src/modes/training_screen_internal.h`:

```c
#define TRAINING_SCREEN_RX_BAND_ROW 5U /* the Receiving speed band: y 41-47, gap line y 40 (ui-ux.md UX-101) */
#define TRAINING_SCREEN_TX_BAND_ROW 6U /* the Sending speed band: y 49-55, gap line y 48 */

/**
 * In a Vary Speed session: clears the band row of the session mode and draws "<w>/<e> WPM" there as the speed band
 * (ui-ux.md 5.22.9, UX-101, UX-102). The pair is the one of the header. Outside a Vary Speed session: nothing.
 */
void training_screen_draw_speed_band(void);
```

`src/modes/training_screen.c`:

| Item | Rule |
| --- | --- |
| Pair helper | One `static` helper appends `<w>/<e>` to `training_screen_text`: `w` = `training_item_wpm()`, `e` = min(effective speed setting of `training_mode()`, `w`). `training_screen_draw_header()` and `training_screen_draw_speed_band()` both use it. The header pixels and dirty pages do not change. |
| Band row form (D-T151) | One `static` function draws `training_screen_text` as a band in row r. It clears row r and draws the text centered at column c = floor((25 - n) / 2) (`training_screen_draw_centered()`). Then it inverts the pixels x 5c - 3 to 5c + 5n + 6 in y 8r + 1 to 8r + 7. The same x range is off in y 8r. `training_screen_draw_band(label)` composes `label` and calls it with row `TRAINING_SCREEN_LAST_ROW`. The `Start` and `OK` pixels do not change. |
| Unit text | `static const MEM_CODE char` with the value `" WPM"` (5 bytes with the NUL). |
| `training_screen_draw_speed_band()` | If `training_is_vary_speed()` is false: return. Else compose the pair, append the unit text, and call the row form with `TRAINING_SCREEN_RX_BAND_ROW` in Receiving or `TRAINING_SCREEN_TX_BAND_ROW` in Sending (`training_mode()`). |
| Placement | Some values live across a call, for example the row of the row form. Each such value is a pushed register, or an existing or new `MEM_XDATA` byte inside 26.5. No new DSEG, OSEG, ISEG or BSEG bytes. |

Call places (the only calls, D-T143, UX-105):

| File | Place | Change |
| --- | --- | --- |
| `receiving.c`, `sending.c` | `receiving_render()`, `sending_render()` | The header first, then the branch of the phase (D-T153). |
| `receiving.c` | `rx_draw_session()` | Calls `training_screen_draw_speed_band()` after the key bars. So the session start through `free_training.c` (`receiving_render()`) and every whole-screen render of a session state draw the band. The Koch start from the start screen also calls it, and it does nothing there. |
| `receiving.c` | `receiving_poll()`, GAP event | After the clear of rows 1-5, the header and the labels: `training_screen_draw_speed_band()`. |
| `sending.c` | `sending_render()`, the session branch (not SELECT, not END) | After `tx_draw_input()`: `training_screen_draw_speed_band()`. `tx_draw_input()` itself never draws the band: it runs at every result, skip and retry, and UX-105 keeps page 6 clean there. |
| `sending.c` | `sending_poll()`, ITEM and RETRY event | Clears row 7 only, then `tx_draw_input()` (D-T149 (1)). The comment about row 6 changes with the code. |
| `sending.c` | `sending_poll()`, GAP event | After the keyer restart, the clear of rows 1-7 and the header: `training_screen_draw_speed_band()`. |

END and the leave need no band code: `training_screen_draw_end()` clears rows 1-7, and the menu draws the list
(D-T148).

Rules:

- No call of the band function at any other place, and no other write of the band row in a session.
- No call in an interrupt. No change of the ISR files, `lcd*` or `gfx*`.
- No new library helper. The pair uses `training_screen_append_u16()` as the header does.

### 26.5 Constraints

Baseline, measured by `architector` on 2026-11-12 with `firmware/build.sh` at commit `5c62558`: flash 33 317 of
61 440 B, xdata 1859 of 3072 B, stack starts at 0x44 with 188 B free, OSEG 5 B.

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, whole change | 33 317 B | at most +200 B | +350 B |
| xdata, whole change | 1859 B | +0 B: the band uses `training_screen_text` and the existing work bytes | +2 B |
| DSEG, OSEG, ISEG, bit bytes | OSEG 5 B | +0 B | +0 B (user rule: no internal RAM) |
| Stack | 188 B free | deepest main-loop chain unchanged. A chain through the band function at most +2 B over the header chain. | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in the ISR files | - |

Software SPI and LCD rules (AGENTS.md):

- The band is drawn into the framebuffer in the main loop through `gfx`. `lcd.c` sends the dirty pages, as now. No
  change in `lcd.c`, `lcd_spi.c`, `lcd_fb.c` or `lcd_config.h`.
- No code disables interrupts around a draw or a transfer. No interrupt handler writes the LCD pins or the
  framebuffer.
- The band adds at most one page transfer to the pause redraw (D-T144). The pause is 500 ms in Receiving and 300 ms
  in Sending. The main loop sends at most one page (`LCD_FLUSH_CHUNK_COLUMNS` 128) per poll. So each poll still reads
  the keyer events between two pages.
- The transfer time is measured on the device (U-57, DC-T17). Host builds are not hardware evidence.

Other rules:

- `MEM_CODE` for every fixed text. No `printf`-style formatter. No new library helper (`__mulint`, `__divuint` and
  others) beyond those already linked.
- Each new source file starts with the SPDX lines. `pre-commit run --files <changed files>` passes.

### 26.6 Files

Likely to change:

| File | Owner | Change |
| --- | --- | --- |
| `firmware/src/modes/training_screen.c` | `c-embedded-developer` | The pair helper and the band function. |
| `firmware/src/modes/training_screen_internal.h` | `c-embedded-developer` | The band function and its row constant. |
| `firmware/src/modes/receiving.c` | `c-embedded-developer` | Band calls, clear ranges. |
| `firmware/src/modes/sending.c` | `c-embedded-developer` | Band calls, clear ranges, the TX answer-state rule. |
| `firmware/Tests/test_menu_vary_speed.c` or a new `firmware/Tests/test_menu_vary_band.c` | `c-embedded-developer` | Developer tests. The file name matches the patterns of `Tests/CMakeLists.txt`. |
| New `firmware/Tests/test_qa_*vary_band*.c`, existing Vary Speed `test_qa_*` files | `qa-embedded` | QA tests, and updates where a Vary Speed frame now holds the band (26.7). |
| `references/internal/ui-ux.md` | `ui-ux-embedded-designer` | D12. |
| `references/internal/training_spec.md` | `architector` | G3, reviews. |
| `docs/user_manual.md`, `docs/quick_guide.md` | `technical-writer` | W13. |
| `llm.md` | `architector` | The document table rows of `training_spec.md` and `ui-ux.md`. |

Protected (no change in this work):

- The ISR files: `sidetone.c`, `keyer_service.h`, `player_service.h`, `keyer.c`, `player.c`, `timing.c`.
- `training.h`, `training.c`, `receiving.h`, `sending.h`, `free_training.h`, `free_training.c`.
- `buttons.c`, `keyboard.c`, `koch.c`, `koch.h`, `koch_item.c`, `callsign.c`, `callsign.h`, `util/rng.h`,
  `util/rng.c`, `progress`, `settings`, `eeprom`, `stats`, `src/menu/`, `inc/menu/`, `src/lcd/`, `inc/lcd/`,
  `inc/board/lcd_config.h`, `src/gfx/`, `inc/gfx/`.
- `firmware/drivers/`, `firmware/VERSION`, `Tests/CMakeLists.txt`, `Tests/fakes/`.
- `test_qa_*` files and `Tests/qa/` for the developer (D-T43 (4)).

If T23 needs a change of a protected file or of an interface of 26.4, it stops and reports to `architector`.

### 26.7 Acceptance criteria

The V-vectors of `ui-ux.md` 9.11 and the updated V-247 to V-249 are binding, with their pixels and dirty pages.

| ID | Criterion |
| --- | --- |
| AC-T82 | Band in Vary Speed sessions (D-T136, D-T139, D-T140, UX-101 to UX-103). V-255, V-256, V-257, V-258, V-260, V-261, V-263 and V-264 pass, in RX and TX, for both content types (at least one `Callsigns` content run per mode). In every frame of a session state, the band text equals the header speed field and ` WPM`. The pair changes only at the session start and the GAP step. A replay, a retry, a result, the answer state and a skip leave the band bytes unchanged. |
| AC-T83 | TX answer-state rule (D-T141, UX-104). V-259 passes: cases (a) to (f) with all 8 combinations of `Show CW Code`, `TX Char Marker` and `TX Attempts` (cases (a) and (b) with `3` only). Row 5 equals the reference frame without the band. Page 6 stays clean in the step. |
| AC-T84 | No change outside Vary Speed (D-T137, D-T138). V-262 passes. Koch sessions, Callsigns program sessions, the Koch start screen, the configuration screens, the free end screen and the Free Training list are bit-identical to the baseline, frames and dirty pages. The Koch and Callsigns goldens, V-250, V-251 and V-252 do not change. A Koch session and a Callsigns session after a Vary Speed session draw no band. |
| AC-T85 | Redraw (D-T144, D-T148, D-T149, UX-105). The dirty pages of each step equal the table of `ui-ux.md` 5.22.9.5. The band page changes only at the session start, the GAP step, END and the leave. A keyer event, a pick, a tap, a replay, a result, a retry, a skip and the steps of UX-104 never write the band row. |
| AC-T86 | Memory and gates (D-T145, 26.5). The report of 26.8.2. `build.sh` passes with no `check_asm.sh` violation. `pre-commit run --files <changed files>` passes. No change in the protected files of 26.6. Code review: one pair helper, one band row form, the call places of 26.4 and no other. |
| AC-T87 | Regression. `firmware/test.sh` passes in full. An existing test changes only for two reasons. (1) It checks a frame, a row or a dirty mask of a Vary Speed session, and that frame now holds the band (for example V-247, V-248 and V-249, D-T152). (2) It records the clear calls of the Sending ITEM or RETRY step (D-T149 (1)). Each changed existing test is listed with its reason. |

### 26.8 Tasks and order

Order: D12 (done). Gate G3 (passed, D-T148 to D-T152). Then T23. Then Q14. Then the final review by `architector`.
Then W13.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D12 | `ui-ux-embedded-designer` | `ui-ux.md` 5.22.9: U-51 to U-58 (26.3). Done, accepted (D-T150). | - |
| G3 | `architector` | Review of D12, rulings on Q-18 and C-20, 26.4, 26.7, 26.8. Done. | D12 |
| T23 | `c-embedded-developer` | 26.4, developer tests of 26.8.1, the AC-T87 developer test updates, the report of 26.8.2. | G3 |
| Q14 | `qa-embedded` | AC-T82 to AC-T87 with an independent model of `ui-ux.md` 5.22.9 (the band pixels from the `SPEEDBAND` formula, not from the code), V-255 to V-264, the fault and mutation cases of 26.8.3, the `test_qa_*` updates of AC-T87. Verdict `approved`, `changes_requested` or `blocked`. | T23 |
| W13 | `technical-writer` | `docs/user_manual.md` and `docs/quick_guide.md`: the speed band of Vary Speed sessions. Its place: under the item, in RX row 5 and in TX row 6 above the keyed code. Its text and the moment it changes. The TX answer code keeps its place. Koch and Callsigns sessions have no band. The release notes wait for the version decision of the user (D-T146). | `architector` approval of T23 |

#### 26.8.1 Scope of T23

| Area | Files | Content |
| --- | --- | --- |
| Shared screen | `src/modes/training_screen_internal.h`, `src/modes/training_screen.c` | 26.4: the row constants, `training_screen_draw_speed_band()`, the pair helper, the band row form, the unit text. |
| Modes | `src/modes/receiving.c`, `src/modes/sending.c` | The call places and the clear range of 26.4 (D-T149). |
| Developer tests | `test_menu_vary_speed.c` and a new `test_menu_vary_band.c` (or the extension of the first) | V-255, V-258, V-260, V-261, V-263 and V-264. V-259 cases (a), (c) and (e) with `Show CW Code` `Off`, `TX Char Marker` `On`, `TX Attempts` `3`. V-262 for one Koch RX, one Koch TX, one Callsigns RX and one Callsigns TX session: Item, a result, the blank moment and the end screen. The updates of V-247, V-248 and V-249 (D-T152). |
| Report | - | 26.8.2. |

Not in T23: a change of the protected files of 26.6, and of `test_qa_*` files and `Tests/qa/` (D-T43 (4)). If T23
must change an interface of 26.4 or a protected file, it stops and reports to `architector`.

Exit rule. T23 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests of the AC-T87 reasons can fail. Q14 updates them. Q14 ends with `test.sh` passing in full.

#### 26.8.2 T23 report

- The 26.5 table before and after: flash, xdata, the `.mem` stack line, OSEG.
- Per-file CSEG and XSEG of `training_screen.c`, `receiving.c` and `sending.c` from the `.sym` files. Their DSEG,
  OSEG, ISEG and BSEG sizes do not change. At the baseline, `training_screen.c` has 1 B of OSEG and `receiving.c` has
  1 BSEG bit. All others are 0.
- The "Libraries Linked" list of the `.map` file, before and after: no new helper.
- Stack: the deepest main-loop chain by name, before and after, with the summed-push bound of D-T104 (2). The chain
  through `training_screen_draw_speed_band()` from `free_training_render()` and from `sending_poll()`, against the
  header chain from the same caller (limit +2 B).
- `check_asm.sh`, `pre-commit`, `test.sh` results.
- The list of changed existing tests with the AC-T87 reason.
- `git diff --stat`: only the files of 26.8.1, plus test files.

Report by `c-embedded-developer`, 2026-11-12. "Baseline" is commit `5c62558`, built with `firmware/build.sh` before
the change. It gives the numbers of 26.5. "T23" is the working tree with the change.

Memory (26.5):

| Resource | Baseline | T23 | Change | Target / hard limit | Result |
| --- | --- | --- | --- | --- | --- |
| Flash | 33 317 B | 33 377 B | +60 B | +200 B / +350 B | Inside the target |
| xdata | 1859 B | 1859 B | 0 B | +0 B / +2 B | At the target |
| OSEG (whole image) | 5 B | 5 B | 0 B | +0 B | The internal RAM map of the `.mem` file is identical |
| `.mem` stack line | `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.` | the same | 0 B | margin at least 64 B | Margin 129 B (see below) |
| Timer 0 ISR | 16 B | 16 B | 0 B | no change in the ISR files | No ISR file changed |

Per file, from the `.sym` files (sizes in bytes):

| File | CSEG | XSEG | CONST | DSEG | OSEG | ISEG | BSEG |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `training_screen.c` | 2681 -> 2732 (+51) | 55 -> 55 | 213 -> 218 (+5, `" WPM"`) | 0 | 1 -> 1 | 0 | 0 |
| `receiving.c` | 1415 -> 1417 (+2) | 13 -> 13 | 16 -> 16 | 0 | - | 0 | 1 -> 1 |
| `sending.c` | 1122 -> 1124 (+2) | 16 -> 16 | 0 -> 0 | 0 | - | 0 | 0 |

- The DSEG, OSEG, ISEG and BSEG sizes do not change. Two of them were not 0 at the baseline, and they stay as they
  were: the OSEG byte of `training_screen.c` is `_screen_slot_x_PARM_2` (overlay), and the BSEG bit of `receiving.c`
  is `_rx_is_answer_shown_sloc0_1_0`. No new internal RAM byte.
- The y of the band row waits in the existing xdata byte `screen_x` across the calls of the row form. Its comment now
  names this use.
- Library helpers: the "Libraries Linked" list of the `.map` file is identical before and after: `_divuint`,
  `_divulong`, `crtclear`, `crtxinit`, `_gptrput`, `_mulint`, `_mullong`, `_moduint`, `crtxclear`, `crtpagesfr`,
  `crtstart`, `_gptrget`, `_startup`. No new helper.

Stack. A developer script reads the generated `.asm` files. Each function counts its largest number of pushes, and
each `lcall` adds 2 B (summed-push bound, D-T104 (2)). A tail `ljmp` adds 0 B. Library helpers count as 0 B, as in
25.7.

| Chain | Baseline | T23 |
| --- | --- | --- |
| Deepest main-loop chain | 44 B | 43 B |
| From `free_training_render()`: through `training_screen_draw_header()` | 14 B | 16 B |
| From `free_training_render()`: through `training_screen_draw_speed_band()` | - | 16 B (+0 B against the header chain, +2 B against the baseline header chain) |
| From `sending_poll()`: through `training_screen_draw_header()` | 17 B | 17 B |
| From `sending_poll()`: through `training_screen_draw_speed_band()` | - | 17 B (+0 B) |
| From `receiving_poll()`: header / band | 16 B / - | 16 B / 16 B (+0 B) |

The deepest chain, baseline:

```text
main -> menu_handle -> menu_handle_mode_screen -> free_training_handle -> ft_handle_config -> ft_start
  -> free_training_render -> receiving_render -> rx_draw_session -> rx_draw_input -> rx_draw_item_line
  -> training_screen_draw_item_text -> screen_draw_big_text -> gfx_draw_text -> font_u8g2_draw_glyph
  -> font_put_pixels -> lcd_fb_set_pixel                                                          (44 B)
```

The deepest chain, T23:

```text
main -> menu_handle -> menu_handle_mode_screen -> free_training_handle -> ft_handle_config -> ft_start
  -> free_training_render -> sending_render -> tx_draw_input -> tx_draw_item_line
  -> training_screen_draw_item_text -> screen_draw_big_text -> gfx_draw_text -> font_u8g2_draw_glyph
  -> font_put_pixels -> lcd_fb_set_pixel                                                          (43 B)
```

The band chain, T23 (16 B from `free_training_render()`):

```text
free_training_render -> receiving_render -> rx_draw_session -> training_screen_draw_speed_band (ljmp)
  -> screen_draw_band_row -> training_screen_draw_centered -> training_screen_draw_text -> gfx_draw_text -> ...
```

- `screen_draw_band_row()` pushes no register. It keeps the y in `screen_x`. It draws the gap line first and the
  inverted band last, so the second fill is a tail jump and x and the width need no push.
- The gap line is a fill of the whole pixel row y 8r, not of the band x range only. The row is blank outside the
  text after `training_screen_draw_centered()`, so the pixels are the same. The fills do not overlap, so the order
  gives the same pixels. V-264 and the `Start` and `OK` vectors pass.
- Deviation from the letter of 26.4, for the 26.5 stack target. `receiving_render()` and `sending_render()` draw the
  header first, then the branch of the phase. Without this, the header is a tail jump of the render functions and
  `rx_draw_session()` is not. The band chain from `free_training_render()` is then 18 B against a header chain of
  14 B: +4 B, over the +2 B target. With the header first, the band chain is 16 B: +0 B against the new header chain.
  The deepest chain goes down by 1 B, and flash goes down by 8 B. The frames and the dirty pages do not change: the
  header writes page 0 only, and no branch writes page 0 (the V-262 goldens below). `architector` can reject this
  part. Then the render functions go back to the baseline order, and the band chain is +4 B, inside the 64 B margin.
- Largest ISR frame: `sidetone_timer0_isr` -> `keyer_service`, 16 B. Margin: 188 - (43 + 16) = 129 B.

Checks:

| Check | Result |
| --- | --- |
| `build.sh` | Passes. Flash 33 377 B, xdata 1859 B. |
| `check_asm.sh` | No violations: the post-build step, and a direct run on `build/CMakeFiles/putikeeg_cw_trainer.dir/src`. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on the 4 production files, `test_menu_vary_speed.c` and `test_menu_vary_band.c`. |
| `test.sh` | 111 of 113 host tests pass. `check_asm.sh` self-test: 168 of 168. The 2 failures are `test_qa_*` tests of the AC-T87 reason (1), listed below. Q14 updates them. |
| Protected files (26.6) | `git diff` shows only the 4 production files of 26.8.1 and `test_menu_vary_speed.c`, plus the new `test_menu_vary_band.c`. No `test_qa_*` file, no file in `Tests/qa/`, `Tests/fakes/` or `Tests/CMakeLists.txt` changed. |
| Call places | `training_screen_draw_speed_band()` is called in the 4 places of 26.4 only: `rx_draw_session()`, the RX GAP event, the session branch of `sending_render()` and the TX GAP event. `tx_draw_input()` does not call it. |

`test_qa_*` tests that fail for an AC-T87 reason (Q14 updates them):

| Test | Check | AC-T87 reason |
| --- | --- | --- |
| `test_qa_receiving_vary.c`: `test_top_speed_5` (line 197) | `body_off(2, 5)` at the session start | (1): row 5 of the Vary Speed session start now holds the band (V-247). |
| `test_qa_sending_vary.c`: `test_top_speed_5` (line 206) | `body_off(1, 7)` at the session start | (1): row 6 of the Vary Speed session start now holds the band. |

Changed existing developer tests (`test_menu_vary_speed.c`), all for AC-T87 reason (1), D-T152:

| Test | Change |
| --- | --- |
| `test_v247_rx_top_5` | At the session start: `body_off(2, 4)` and the band `5/5 WPM` in row 5, in place of `body_off(2, 5)`. |
| `test_v248_rx_item_speed` | The band with each header check. At the GAP: `body_off(1, 4)` and the band of the next item, in place of `body_off(1, 5)`. Pages 0 and 5 do not change from the session start to the `Correct` result of item 1. |
| `test_v249_tx_keyer_restart` | The band in row 6 with each header check. Row 7 is off at the session start. |

The file comment names section 26. A helper `vary_band_is()` (VBAND) is new in the file.

New tests in `test_menu_vary_band.c`:

| Test | Vector | Cases |
| --- | --- | --- |
| `test_v255_rx_states` | V-255 | Every step and dirty mask of the vector, `BANDSAME` from 0 to the GAP. |
| `test_v258_tx_states`, `test_v258_tx_marks` | V-258 runs 1 and 2 | Every step and dirty mask of run 1. Run 2: 12 marks, OVERFLOW, page 6 clean. |
| `test_v259_answer_code` | V-259 (a), (c), (e) | `Show CW Code` `Off`, `TX Char Marker` `On`, `TX Attempts` `3`: `CODE` in row 5, `BANDSAME`, `DIRTY(1,3,4,5)`, then the GAP. |
| `test_v260_pairs` | V-260 (1) to (5) | RX and TX, the literal texts and band x ranges. Item 1 speed by a search over the press tick. |
| `test_v261_width_and_same_pair` | V-261 | RX and TX: 10 to a lower speed clears x 37-41 and x 87-91. Same pair: equal band bytes, band page dirty. |
| `test_v262_no_band` | V-262, AC-T84 | Koch RX, Koch TX, Callsigns RX and Callsigns TX: Item, `Wrong`, the retry, the answer state or the failed result, the blank moment, a skip and the end screen. `NOBAND` in every step. A hash of every frame and dirty mask equals the hash of the same script on the baseline code. The same for the Vary Speed configuration screen and the frame of the free end screen. |
| `test_no_band_after_vary` | AC-T84 | A Callsigns session and a Koch session after a Vary Speed session draw no band. |
| `test_v263_rx_render`, `test_v263_tx_render` | V-263 | A render from a clear framebuffer in each state equals the frame after the step. |
| `test_v264_ranges` | V-264 | Every pair `w` 5-50, `e` 5-`w`, rows 5 and 6: `SPEEDBAND`, and no pixel outside the band row and x 37-91. Outside a Vary Speed session: no pixel and no dirty page. |

Mutation check: each mutant of this list makes `test_menu_vary_band` fail.

- M43: `tx_draw_input()` draws the band.
- M44: the ITEM clear covers rows 5-7.
- M45: the RX band is in row 6.
- M46: no `training_is_vary_speed()` check.
- M47: no band at the RX GAP.
- M49: no gap line.
- M50: `WPM` with no space.

Findings for `architector` (not changed, outside 26.4):

- V-263, RX blank moment: the engine keeps the last answer until the next item (`training_clear_answer()` runs at
  ITEM, not at GAP). So a Receiving render in GAP draws the last answer on the item line (pages 3 and 4). This is the
  same at the baseline and in Koch and Callsigns sessions. It is not a band defect. `test_v263_rx_render` compares
  the pages outside the item line in GAP. A fix is a change of `rx_draw_item_line()` or of the engine.
- V-263, TX with `Show CW Code` `On`: a render does not draw the keyed marks of row 7 (baseline behavior). So
  `test_v263_tx_render` uses `Show CW Code` `Off`.

`git diff --stat` (firmware):

```text
 firmware/Tests/test_menu_vary_speed.c         | 43 ++++++++++++++++--
 firmware/src/modes/receiving.c                |  8 +++-
 firmware/src/modes/sending.c                  | 12 +++--
 firmware/src/modes/training_screen.c          | 63 ++++++++++++++++++---------
 firmware/src/modes/training_screen_internal.h |  7 +++
 5 files changed, 104 insertions(+), 29 deletions(-)
```

New file: `firmware/Tests/test_menu_vary_band.c`. This report is in `references/internal/training_spec.md`.

Not verified: the device. DC-T17 and `ui-ux.md` D-65 to D-68 stay open until the user tests on the device. They check
the readability, the pause redraw time on the LCD pins and the keyer events in the pause.

#### 26.8.3 Q14 fault and mutation cases

Fault cases:

| ID | Case |
| --- | --- |
| F24 | Same pair in two items in a row, in RX and TX: equal band bytes, band page dirty at the GAP (V-261). |
| F25 | Width change from 9 to 7 cells and from 7 to 9 cells at a GAP: no pixel of the old band stays (V-261). |
| F26 | Whole-screen render in each session state of V-263 equals the frame after the step, with the two exceptions of D-T154. |
| F27 | V-259 in all 8 combinations, both `Show CW Code` values with a half-keyed character at the skip. |
| F28 | A Vary Speed session, then a Callsigns session, then a Koch Receiving and a Koch Sending session from the main menu: no band, RX row 5 and TX row 6 off in every state, the Koch and Callsigns goldens bit-identical. |
| F29 | A long `menu/back` in each session state of V-252, and `menu/back` on the end screen: `FTLIST2`, no band pixel. A new entry and a new session draw the band again at the session start. |
| F30 | All pairs `w` 5 to 50, `e` 5 to `w`, in rows 5 and 6 (V-264): only x 37-91, only the band row, never y 55 in RX, no cut text. |
| F31 | TX: keyer events queued across the GAP redraw (DIT, DAH, CHAR_GAP in the same poll as the GAP event): the drop rules of 5.13.2 hold, and no event writes row 6. |
| F32 | The end of a session from each last-item state (RX `Correct`, RX answer state, TX `Correct`, TX failed result, TX skip): the free end screen bit-identical to V-250, the band page dirty at END (D-T148). |

Mutation cases:

| ID | Mutant |
| --- | --- |
| M42 | The band shows the speed setting in place of the item speed, or the effective setting in place of the minimum. |
| M43 | `tx_draw_input()` draws the band, so page 6 is dirty at each result, skip and retry. |
| M44 | The Sending ITEM and RETRY clear still covers rows 5-7, so the band goes away at each item. Variant: the band is drawn again at ITEM, so page 6 is dirty at each item. |
| M45 | The band rows swap: RX row 6 or TX row 5. |
| M46 | The band draws in a Koch or a Callsigns session (no `training_is_vary_speed()` check). |
| M47 | The band is drawn only at the session start, not at the GAP (a stale pair). |
| M48 | `rx_draw_session()` or `sending_render()` does not draw the band (no band in the start pause or after a render). |
| M49 | Geometry: the gap line y 8r on, the band one cell too narrow or too wide, or c = ceil((25 - n) / 2). |
| M50 | The unit text is `WPM` with no space, or is missing. |
| M51 | The END event draws the band after `training_screen_draw_end()`. |
| M52 | The header shows ` WPM`, or the header loses its pair (a wrong split of the pair helper). |

### 26.9 Device checks and risks

| ID | Check |
| --- | --- |
| DC-T17 | D-T136 to D-T144, `ui-ux.md` D-65 to D-68. RX and TX Vary Speed sessions at `RX Speed` and `TX Speed` 40, with effective settings 40 and 10. The band is readable at 30-60 cm, and it shows the header pair in each pause. The pause redraw with the band, on a logic analyzer (P2.0-P2.4): the new pair shows within 100 ms of the start of the pause. In TX, keying in the pause and in the item gives no lost element (no OVERFLOW). The U-55 rule on the glass. The D12 device checks give the details. |

| Risk | Mitigation |
| --- | --- |
| R-T28: an inverted band in the session body reads as a focus mark or a button. | U-51 records why it does not. DC-T17 asks the user. |
| R-T29: the band page adds transfer time to the pause and delays the first item or the keyer event reads. | One page at most (D-T144), one page per poll (26.5). DC-T17 measures it. |
| R-T30: the TX answer-state rule moves elements, and the user loses the answer code. | U-55 keeps the code readable. AC-T83, DC-T17. |
| R-T31: latent render defect (D-T154). A whole-screen render in the Receiving blank moment draws the last answer, and a Sending render draws no keyed marks. | No user step renders a mode in a session today. A later change that renders a session screen again (for example after a display recovery) must fix both first. No user decision is needed. |

### 26.10 User questions

No open user question blocks this work. The user decided the scope (D-T137), the header (D-T138) and the owner of
the TX answer-state rule (D-T141). D12 settled the layout, and `ui-ux.md` Q-18 is ruled (D-T148). The device test
D-67 asks the user whether the unit `WPM` helps. A "no" there opens a later change.

### 26.11 Final review (2026-11-12)

Verdict: `approved`.

Q14 verdict: `blocked` only on the rulings D-T153 and D-T154. QA stated that the verdict is `approved` with these
rulings, and found no band defect. `architector` ruled as QA recommended, so Q14 is `approved`.

Evidence that `architector` checked again on the working tree:

| Check | Result |
| --- | --- |
| `firmware/test.sh` | 115 of 115 host tests pass. `check_asm.sh` self-test: 168 of 168. |
| `firmware/build.sh` | Passes. Flash 33 377 B (+60 B, target +200 B). xdata 1859 B (+0 B). `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`, the same as the baseline. |
| `check_asm.sh` on `build/CMakeFiles/putikeeg_cw_trainer.dir/src` | No violations. |
| `.sym` segments | `training_screen.c`: OSEG 1 B, DSEG, ISEG and BSEG 0, XSEG 55 B. `receiving.c`: BSEG 1 bit, DSEG and ISEG 0. `sending.c`: DSEG, ISEG and BSEG 0. These equal the baseline (26.8.2). |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on the 4 production files and the 6 test files. |
| Protected files (26.6) | `git diff` shows only `receiving.c`, `sending.c`, `training_screen.c` and `training_screen_internal.h` in production code. `firmware/VERSION` does not change. |

Code review against 26.4, D-T149, D-T151 and D-T153:

- One pair helper, `screen_append_speed_pair()`, for the header and the band. The min rule has one copy.
- One band row form, `screen_draw_band_row()`. `training_screen_draw_band()` keeps its signature and pixels. The
  gap line is a fill of the whole pixel row y 8r. That gives the same pixels, because `training_screen_draw_centered()`
  clears the row first. The row y waits in the existing xdata byte `screen_x`. No path between the store and the last
  use writes `screen_x`.
- `training_screen_draw_speed_band()` returns outside a Vary Speed session and picks row 5 or 6 by mode.
- The calls are in the 4 places of 26.4 only. `tx_draw_input()` does not draw the band. The Sending ITEM and RETRY
  step clears row 7 only (D-T149 (1)).
- The comments state why, not what, and name no task history.

Tests:

- Developer: `test_menu_vary_band.c` (new) and `test_menu_vary_speed.c` (V-247 to V-249, AC-T87 (1)).
- QA: `test_qa_menu_vary_band.c` and `test_qa_menu_vary_band_golden.c` (new). `test_qa_receiving_vary.c` and
  `test_qa_sending_vary.c` changed for AC-T87 (1) only: the session start frame now holds the band.
- QA mutants M42 to M52 are killed. The only survivor is M47c: the Receiving GAP clear of rows 1-4 in place of rows
  1-5. It is an equivalent mutant: in a Vary Speed session the band redraw clears row 5, and in other sessions row 5
  is blank.

Open, not blocking:

- Device checks DC-T17 and `ui-ux.md` D-65 to D-68 stay unverified until the user tests on the device: readability,
  the pause redraw time on the LCD pins, keyer events in the pause, and the user view of the band and of `WPM`.
- R-T31 (D-T154) is latent and needs no user decision.
- `ui-ux.md` (owner `ui-ux-embedded-designer`): V-263 needs the exceptions of D-T154, and Q-18 needs the mark
  "answered by D-T148".
- `firmware/VERSION` stays 0.2.0. The coordinator asks the user about the version (D-T146).
- W13 can start. W12 (the Vary Speed program in the user manual and the quick guide) is still open, so W13 and W12 go
  to `technical-writer` together.


## 27. Vary Speed: the default Length at a character level

User report (2026-11-13): in `Free Training > Vary Speed`, a `Mode` step from `RX` to `TX` changes `Length` from 6
to 3. The TX level is L31.

Cause. L31 is level index 30. Index 30 is a character level (30 mod 3 = 0), so `koch_word_length()` gives 0 and the
floor of D-T108 gives 3. Index 29, one level lower, is a word level with word length 6. So the user already keyed
words of 6 characters in TX, but the default drops to 3. The firmware does what D-T108 says. The rule is the
surprise. `technical-writer` found the same surprise in the user manual.

User decision (2026-11-13), proposed by the coordinator: at a character level, the default `Length` comes from the
last word level at or below the current level.

Status: done on 2026-11-13. D13 done (`ui-ux.md` 5.22.2, V-243, V-265 in 9.12). T24 done (27.7). Q15 `approved`.
Final review by `architector` `approved` (27.9). W14 can start. The device is not checked.

This section adds to section 24. It replaces the character-level clause of D-T108, the formula of FT-14 and
AC-T72 (3). Everything else of section 24 stays. Where they differ, this section wins.

Terms. The **length level** of a level L is the level whose Koch word length gives the default `Length`.

### 27.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T155 | User decision (2026-11-13). Default `Length` = max(`koch_word_length(length level, Max Word Length)`, 3). The length level of L: (1) L itself if L is a word level or a level of the final word phase (`koch_kind(L)` is `KOCH_KIND_WORD`). (2) If L is a character level 3g or 3g + 1 with g >= 1: the word level 3g - 1, the last word level below L. (3) If L is 0 or 1 (no word level at or below L): no length level, and the default is 3. `L` is the earned level of the `Mode` at the speed of that mode (`progress_level(mode, speed)`, as in D-T108). This replaces the clause "So a level of the character kind (word length 0) gives 3" of D-T108. | User decision. A character level adds one character to the words that the user already trained. The default must not fall below the words of the last word level. |
| D-T156 | Unchanged from D-T108 and section 24: each `Mode` value step sets `Length` to the default of the new mode, also with `Content Type` `Callsigns` (D-T109). The first opening of the Vary Speed screen after a power-on sets it (FT-14 (1)). No other event sets it. R-T27 stays: a later level change, or a later change of `Max Word Length`, does not change the stored `Length` until the next `Mode` step. `Max Word Length` only shapes the default (D-T111). | User decision: only the character-level clause changes. |
| D-T157 | Effect. The default changes only at character levels with index 15 to 61 (shown L16 to L62). At index 0 to 14 the length level has word length 3 or less, so the default stays 3. Word levels and the final word phase (index `KOCH_FINAL_LEVEL` = 63 and higher) do not change. `Max Word Length` is 4 to 8 (`settings.c`), so at index 15 to 61 the new default is 4 or more, and it always differs from the old 3. | Follows from D-T155 and `koch_word_length()`: index 14 is the first word level with word length 4. |
| D-T158 | Interface. `koch/koch.h`, `koch/koch.c` and `modes/free_training.h` do not change. `free_training.c` finds the length level with the public `koch_kind()` and passes it to the public `koch_word_length()`: from L, step one level down while the level is a character level and above 0 (27.3). | Only `free_training.c` needs the rule. `koch_kind()` already holds the level model, so `free_training.c` needs no copy of the "mod 3" rule and no 16-bit `%`. A new `koch.h` function changes the protected Koch module and its tests for one caller. A change of `koch_word_length()` changes Koch sessions. |
| D-T159 | Memory. No new internal RAM: DSEG, OSEG, ISEG and bit bytes do not grow. Budget 27.4. | User rule (AGENTS.md, `llm.md`). |
| D-T160 | Version. `firmware/VERSION` stays 0.2.0 (user decision 2026-11-13). Vary Speed is new in 0.2.0, which is not released. So the release notes change the existing 0.2.0 text of the default `Length`. They add no "changed" item. | User decision. A user of a released version never saw the old default. |

### 27.2 Scope

In scope: the default `Length` of the Vary Speed screen, its host tests, `ui-ux.md` 5.22.2 and its V-vectors, the
user manual, the quick guide and the 0.2.0 release notes.

Out of scope: Koch sessions and `koch_word_length()`, the Koch start screen, the Callsigns program, the session
content of Vary Speed (D-T111, D-T133), the range 3 to 8 of `Length`, `Max Word Length` and its range, the redraw
rule (the byte rule decides the dirty pages, so no screen code changes), the engine, the ISR files, and
`firmware/VERSION`.

### 27.3 Interface and changes per file

No public interface changes. The only production file that changes is `firmware/src/modes/free_training.c`, in the
`static` function `ft_set_default_length()` (FT-14). The required result, as pseudocode:

```text
length_level = ft_level()                      // earned level of the Mode at its speed (unchanged)
while length_level != 0 and koch_kind(length_level) == KOCH_KIND_CHAR:
    length_level = length_level - 1            // at most two steps
default = koch_word_length(length_level, Max Word Length)
if default < 3: default = 3                    // FT_LENGTH_MIN
Length = default
```

Why it gives D-T155. Character levels are 3g and 3g + 1 below `KOCH_FINAL_LEVEL`, and 3g - 1 is a word level for
g >= 1, so the loop stops there after one or two steps. Level 0 is a character level and `koch_word_length(0, m)`
gives 0, so levels 0 and 1 give 3. A level of the final word phase is `KOCH_KIND_WORD`, so the loop does not run, and
the result is `Max Word Length` as before. `koch_word_length()` clamps `Max Word Length` to 2..8 as before.

Rules for `c-embedded-developer`:

- Another form is allowed if it gives the same result for every level 0..65535 and every `Max Word Length` 4..8,
  meets 27.4, calls only public `koch.h` functions, and links no new library helper. Do not copy the level model
  (no "mod 3" arithmetic) into `free_training.c`.
- A value that lives across a call (the length level across `koch_kind()`) goes to xdata or to pushed registers,
  never to DSEG or OSEG. The existing work byte `ft_work` holds 8 bits only, so the 16-bit length level needs its
  own storage or registers.
- The comment above `ft_set_default_length()` states the new rule (D-T155) in one or two lines. It names no task
  history.
- The callers and the moments of the call do not change (D-T156).

| File | Change |
| --- | --- |
| `src/modes/free_training.c` | `ft_set_default_length()` per the pseudocode above, and its comment. |
| `Tests/test_menu_vary_speed.c` (developer test) | Tests of AC-T88 and AC-T89. Comments that cite the old character-level rule state D-T155. |

### 27.4 Memory budget

Baseline, measured by the coordinator at commit `3075185` with `firmware/build.sh`: flash 33 377 of 61 440 B,
xdata 1859 of 3072 B, `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, whole change | 33 377 B | at most +40 B | +64 B |
| xdata, whole change | 1859 B | at most +2 B | +3 B |
| DSEG, OSEG, ISEG, bit bytes | as at the baseline | +0 B | +0 B (user rule: no new internal RAM) |
| Stack | 188 B free | deepest main-loop chain unchanged (43 B at the baseline by the script of 25.7; D-T153 made it 1 B shorter than the 44 B of 25.7); the chain through `ft_set_default_length()` at most +2 B over its old form | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in the ISR files | - |

Estimate: the loop with two calls of `koch_kind()` and a 16-bit decrement, about +25 to +35 B of flash. A 16-bit
length level in xdata, +2 B.

### 27.5 Acceptance criteria

Test vectors. `MWL` is `Max Word Length`. "Old" is the D-T108 default, for the record. Each vector is the `Length`
value on the Vary Speed screen at the first opening after a power-on, with the level on the `Mode` `RX`, unless the
vector says otherwise.

| Level index (shown) | Kind | Length level | MWL | Default (new) | Old |
| --- | --- | --- | --- | --- | --- |
| 0 (L1) | character | none | 8 | 3 | 3 |
| 1 (L2) | character | none | 8 | 3 | 3 |
| 2 (L3) | word | 2 (word length 2) | 8 | 3 | 3 |
| 3 (L4) | character | 2 | 8 | 3 | 3 |
| 12 (L13) | character | 11 (word length 3) | 8 | 3 | 3 |
| 14 (L15) | word | 14 (word length 4) | 8 | 4 | 4 |
| 15 (L16) | character | 14 | 8 | 4 | 3 |
| 16 (L17) | character | 14 | 4 | 4 | 3 |
| 29 (L30) | word | 29 (word length 6) | 8 | 6 | 6 |
| 30 (L31) | character | 29 | 8 | 6 | 3 |
| 31 (L32) | character | 29 | 8 | 6 | 3 |
| 30 (L31) | character | 29 | 4 | 4 | 3 |
| 30 (L31) | character | 29 | 5 | 5 | 3 |
| 31 (L32) | character | 29 | 7 | 6 | 3 |
| 32 (L33) | word | 32 (word length 7) | 8 | 7 | 7 |
| 61 (L62) | character | 59 (word length 11, clamped) | 8 | 8 | 3 |
| 61 (L62) | character | 59 | 5 | 5 | 3 |
| 62 (L63) | word | 62 (clamped) | 8 | 8 | 8 |
| 63 (L64), `KOCH_FINAL_LEVEL` | final phase | 63 | 8 | 8 | 8 |
| 63 (L64) | final phase | 63 | 4 | 4 | 4 |
| 65535 (L65535) | final phase | 65535 | 8 | 8 | 8 |

| ID | Criterion |
| --- | --- |
| AC-T88 | Rule (D-T155). Every vector of the table above shows its "Default (new)" value in row 4 (`CROW(4,"Length",l,false)`), and `Chars` shows `Learned L<shown>`. The same vectors with the level on `TX` (TX level at `TX Speed`, then a `Mode` step to `TX`) give the same values. |
| AC-T89 | `Mode` steps and openings (D-T156). MWL 8 unless stated. (1) RX index 29, TX index 30 (the user report): the opening shows 6. A `Mode` step to `TX` shows 6, and `Chars` shows `Learned L31`. A step back to `RX` shows 6. Row 4 does not change in these two steps, so the dirty pages are `DIRTY(1,2)` (byte rule). (2) RX index 0, TX index 30: the opening shows 3. A step to `TX` shows 6, `DIRTY(1,2,4)`. A step back to `RX` shows 3, `DIRTY(1,2,4)`. (3) RX index 0, TX index 30: `VLEN(8)`, then a step to `TX`: 6. The user value is lost. (4) RX index 0, TX index 30: `Content Type` `Callsigns`, a step to `TX` (rows 4 and 5 show `-`), then `Content Type` `Random`: 6. (5) MWL 4, RX index 30, TX index 31: 4 at the opening and 4 after the step to `TX`. (6) RX index 30, TX index 0: the opening shows 6. `MWL` changed to 4 in `Settings` after that opening, then a new opening of Vary Speed: still 6 (R-T27, the value is not 0). Then a `Mode` step to `TX` and back to `RX`: 4. (7) The end screen `enter` keeps the `Length` (FT-18). |
| AC-T90 | Sweep. For every level index 0 to 70, and 65534 and 65535, and every MWL 4 to 8, the default equals an independent model of D-T155 written in the test. The model and the D-T108 model differ exactly at the character levels 15 to 61 (D-T157). The sweep may use the first opening or the `Mode` step path. |
| AC-T91 | Regression and gates. `firmware/test.sh` passes in full. `firmware/build.sh` passes with no `check_asm.sh` violation. Memory within 27.4, with the report of 27.7. `pre-commit run --files <changed files>` passes. An existing test changes only if it encodes the D-T108 default at a character level 15 to 61. Each changed existing test is listed with reason D-T155. The pixels of every other screen and every session stay bit-identical. |
| AC-T92 | Protected files. Production code: only `src/modes/free_training.c` changes. No change in `inc/koch/koch.h`, `src/koch/koch.c`, `src/koch/koch_item.c`, `inc/modes/free_training.h`, `training.h`, `training.c`, `training_screen.c`, `receiving.c`, `sending.c`, `callsign`, `progress`, `settings`, `eeprom`, `stats`, `menu`, the ISR files of 24.4, `firmware/drivers/`, `firmware/VERSION`, `Tests/CMakeLists.txt`, `Tests/fakes/`. T24 does not change `test_qa_*` files (D-T43 (4)). |

### 27.6 Tasks and order

D13 and T24 start together: this section fixes the behavior, and D13 only records it in `ui-ux.md`. Q15 starts
after T24 and D13. Then the final review by `architector`. W14 starts after the final review `approved`.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D13 | `ui-ux-embedded-designer` | `ui-ux.md` 5.22.2 and every place that states the old default (U-59 below). The new V-vectors. No layout, text form or control changes. | - |
| T24 | `c-embedded-developer` | 27.3. Developer tests for AC-T88 and AC-T89 in `test_menu_vary_speed.c`. The report of 27.7. | - |
| Q15 | `qa-embedded` | AC-T88 to AC-T92 with an independent model, the D13 V-vectors, the fault and mutation cases below. QA updates every `test_qa_*` file that encodes the D-T108 default at a character level 15 to 61 (expected: the `default_length()` model of `test_qa_menu_vary_speed.c`), with reason D-T155. Verdict `approved`, `changes_requested` or `blocked`. | T24, D13 |
| W14 | `technical-writer` | The user manual, the quick guide and the 0.2.0 release notes state D-T155 (D-T160). | final review `approved` |

Exit rule. T24 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests that encode the D-T108 default at a character level 15 to 61 may fail. T24 lists them. Q15 updates them and
ends with `test.sh` passing in full. If T24 must change a file of AC-T92 or a public interface, it stops and reports
to `architector`.

UX item for D13:

| ID | Item | Source |
| --- | --- | --- |
| U-59 | The default `Length` at a character level (D-T155). Update the texts of 5.22 and 5.22.2 that say "max(Koch word length, 3)" or "a character level gives 3": the value table of the settings (section 3, the `Length` row), the 5.22 summary, the first-entry text of 5.22.2 (index 0 still gives 3), the row table of 5.22.2, the `Mode` step text, the feedback table row of UX-96 if needed, and the summary lines at the end. Record the user decision of 2026-11-13 in the decision source table. V-243: add runs at index 30 with MWL 8 (6) and 4 (4), and index 61 with MWL 8 (8). D13 also added index 31 with MWL 8 (6), for the level 3g + 1 (M53); accepted, so V-243 has four new runs. Add one V-vector for the user report: AC-T89 (1) and (2) with the frames and dirty pages. V-242 keeps its values (index 14 and index 0 do not change). | D-T155 to D-T157, AC-T88, AC-T89 |

Q15 fault cases:

| ID | Case |
| --- | --- |
| F33 | Levels 0 and 1: no length level. The default is 3 for every MWL 4 to 8. |
| F34 | Levels 63 and 65535 with every MWL: the default equals MWL, as before. |
| F35 | `Content Type` `Callsigns` during the `Mode` step: the hidden `Length` gets the new default (AC-T89 (4)). |
| F36 | `MWL` changes between openings: the stored `Length` stays until a `Mode` step (AC-T89 (6)). |
| F37 | RX and TX at different speed settings with other levels stored at other speeds: the length level comes from the level at the speed setting of the `Mode` only. |

Q15 mutation cases:

| ID | Mutant |
| --- | --- |
| M53 | The step down runs once only: level 3g + 1 gives 3. |
| M54 | The loop does not stop at 0: level 0 or 1 wraps to 65535 and gives MWL. |
| M55 | The length level is the next word level 3g + 2 in place of 3g - 1 (level 30 gives 7). |
| M56 | The default skips the MWL clamp, for example with an own word length formula (level 61 gives 11). |
| M57 | The floor of 3 is dropped (level 2 gives 2). |
| M58 | The step down also runs at a word level (level 32 gives 6). |
| M59 | The length level uses the level of the other `Mode`. |

### 27.7 T24 report

The 27.4 table before and after, with the CSEG and XSEG of `free_training.c`, its `.sym` segments (DSEG, OSEG,
ISEG, BSEG as at the baseline), the `.mem` stack line, newly linked library helpers (none expected), the stack of the
chain through `ft_set_default_length()` and the deepest chain by name, `check_asm.sh`, `pre-commit`, the new tests,
and the list of failing or changed existing tests with the reason.

Report by `c-embedded-developer`, 2026-11-13. The baseline is commit `3075185`, built with `firmware/build.sh`
before the change. "T24" is the working tree with the T24 change.

Implementation. `ft_set_default_length()` follows the pseudocode of 27.3. The length level is a local `uint16_t`.
SDCC keeps it in `R6`/`R7` and pushes these 2 B around each `koch_kind()` call and around `settings_get()`. No value
goes to DSEG or OSEG, and the form needs no xdata byte. A first form kept the level in a static xdata word. It gave
+70 B of flash, above the hard limit of +64 B. So T24 does not use it. The function calls only `ft_level()`,
`koch_kind()`, `settings_get()` and `koch_word_length()`. The comment above it states D-T155.

Memory (27.4):

| Resource | Baseline | T24 | Change | Target / hard limit | Result |
| --- | --- | --- | --- | --- | --- |
| Flash | 33 377 B | 33 407 B | +30 B | +40 B / +64 B | Inside the target |
| xdata | 1859 B | 1859 B | 0 B | +2 B / +3 B | Inside the target |
| DSEG, OSEG, ISEG, bit bytes | 0 B in `free_training.c` | 0 B | 0 B | +0 B | The internal RAM map of the `.mem` file is identical |
| Stack | 0x44, 188 B free | 0x44, 188 B free | 0 B | margin at least 64 B | See below |
| Timer 0 ISR | unchanged | unchanged | - | no change in the ISR files | No ISR file changed |

`free_training.c` (from the `.sym` file):

| Segment | Baseline | T24 | Change |
| --- | --- | --- | --- |
| CSEG | 1762 B (0x6E2) | 1792 B (0x700) | +30 B |
| XSEG | 12 B | 12 B | 0 B |
| CONST | 220 B | 220 B | 0 B |
| DSEG, OSEG, ISEG, BSEG | 0 B | 0 B | 0 B |

- `.mem` line, the same before and after: `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`
- Library helpers: the "Libraries Linked" list of the `.map` file is identical before and after: `_divuint`,
  `_divulong`, `crtclear`, `crtxinit`, `_gptrput`, `_mulint`, `_mullong`, `_moduint`, `crtxclear`, `crtpagesfr`,
  `crtstart`, `_gptrget`, `_startup`. No new helper. The loop decrement is `dec r6` / `dec r7` inline.

Stack. The developer script of 25.7 and 26 (summed-push bound, D-T104 (2)): each function counts its largest number
of pushes, each `lcall` adds 2 B, a tail `ljmp` adds 0 B, library helpers count as 0 B.

| Chain | Baseline | T24 | Change |
| --- | --- | --- | --- |
| `ft_set_default_length` -> `ft_level` -> `settings_get` | 7 B | 7 B | 0 B (limit +2 B) |
| `ft_set_default_length` -> `koch_kind` -> `koch_split` (new call) | - | 6 B | below the chain above |
| `ft_open` -> `ft_set_default_length` -> ... | 7 B | 7 B | 0 B |
| Deepest main-loop chain | 43 B | 43 B | 0 B |

The deepest chain, the same before and after:

```text
main -> menu_handle -> menu_handle_mode_screen -> free_training_handle -> ft_handle_config -> ft_start
  -> free_training_render -> sending_render -> tx_draw_input -> tx_draw_item_line
  -> training_screen_draw_item_text -> screen_draw_big_text -> gfx_draw_text -> font_u8g2_draw_glyph
  -> font_put_pixels -> lcd_fb_set_pixel                                                          (43 B)
```

27.4 names 44 B for this chain. The same script gives 43 B at the baseline `3075185`, as in the T23 report of 26.
The largest ISR frame is 16 B (`sidetone_timer0_isr` -> `keyer_service`, 25.7), so the margin is
188 - (43 + 16) = 129 B.

Checks:

| Check | Result |
| --- | --- |
| `build.sh` | Passes. Flash 33 407 B, xdata 1859 B. |
| `check_asm.sh` | No violations (the post-build step and a direct run). |
| `test.sh` | 114 of 115 host tests pass, also `test_menu_vary_speed`. `test_qa_menu_vary_speed` fails (see below). `check_asm.sh` self-test: 168 of 168. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on `free_training.c` and `test_menu_vary_speed.c`. |
| `clang-tidy` (`-p Tests/build`) | No finding on the changed lines of `free_training.c`. The new test code has the `snprintf` and swappable-parameter findings that the existing test code of the file has too. |
| Protected files (AC-T92) | `git diff` shows T24 changes in `src/modes/free_training.c`, `Tests/test_menu_vary_speed.c` and this section only. No `test_qa_*` file changed. |
| Mutant run (developer) | The new tests fail on the old D-T108 form, M53, M54, M57 and M58. The file was restored, and the tests pass. |

New tests in `Tests/test_menu_vary_speed.c`:

| Test | AC item |
| --- | --- |
| `length_vectors[]`: the 21 vectors of 27.5 | AC-T88 (the table) |
| `run_t88_rx()` -> `fresh_t88_rx_default()`: each vector at the first opening after a power-on, RX level, `Chars` `Learned L<shown>` | AC-T88 (RX) |
| `test_t88_tx_default()`: each vector as TX level at `TX Speed`, then a `Mode` step to `TX` | AC-T88 (TX) |
| `fresh_t89_user_report()`: RX 29, TX 30: 6, 6 with `Learned L31`, 6 again, `DIRTY(1,2)` both steps | AC-T89 (1) |
| `fresh_t89_mode_steps()`: RX 0, TX 30: 3, 6, 3, `DIRTY(1,2,4)` both steps | AC-T89 (2) |
| `fresh_t89_user_value_lost()`: `Length` 8, then a step to `TX`: 6 | AC-T89 (3) |
| `fresh_t89_callsigns()`: `Callsigns`, step to `TX` (`-` rows), `Random`: 6 | AC-T89 (4) |
| `fresh_t89_max_word_len_4()`: MWL 4, RX 30, TX 31: 4 and 4 | AC-T89 (5) |
| `fresh_t89_max_word_len_later()`: RX 30 gives 6. MWL 4 and a new opening: 6. A step to `TX`: 3. A step back to `RX`: 4 | AC-T89 (6) |
| `fresh_t89_end_enter()`: RX 30, default 6, a full session. MWL 4 before the end screen `enter`. Then 6 stays, `ALL_PAGES_BUT_6` | AC-T89 (7) |

The MWL changes of AC-T89 (6) and (7) use `settings_set()`, the store that the `Settings` menu writes, as V-243 does.
The file header comment and the V-243 comment name D-T155. No other comment of the file states the old
character-level rule.

Failing existing tests (Q15 updates them, D-T155):

| Test | Case | Reason |
| --- | --- | --- |
| `test_qa_menu_vary_speed` | `test_power_on_cases` -> `fresh_default_sweep()`: level 40 with MWL 4 to 8 (5 failures) | Its `default_length()` model encodes D-T108: level 40 is a character level, the model gives 3, the firmware gives the word length of level 38 (4 to 8). |
| `test_qa_menu_vary_speed` | `test_random_walk`: 5 `screen_is(&model_screen)` failures | The same `default_length()` model. The walk uses level 24, a character level: the model gives 3, the firmware gives 5 (word level 23). |

No other test fails or changed.

### 27.8 Device checks and risks

| ID | Check |
| --- | --- |
| DC-T18 | Optional, on demand of the user. The steps of the user report: TX at a character level from L16 (for example L31), RX at another level, `Mode` steps in Vary Speed. `Length` shows the word length of the last TX word level, limited by `Max Word Length`. The change has no timing or circuit behavior, so host tests are the evidence. |

| Risk | Mitigation |
| --- | --- |
| R-T32: a user at a character level from L16 gets longer default words than before. | User decision D-T155. The user can lower `Length` or turn `Vary Length` `On`. W14 explains the rule. |

### 27.9 Final review (2026-11-13)

Verdict: `approved`.

Evidence that `architector` checked again on the working tree:

| Check | Result |
| --- | --- |
| `firmware/build.sh` | Passes. Flash 33 407 B (+30 B, target +40 B). xdata 1859 B (+0 B). `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`, the same as the baseline. |
| `.sym` of `free_training.c` | DSEG, OSEG, ISEG and BSEG 0. XSEG 12 B, as at the baseline. |
| Generated `.asm` of `ft_set_default_length()` | The length level stays in `R6`/`R7`, pushed around `koch_kind()` and `settings_get()`. The decrement is inline. No library helper call. |
| `firmware/test.sh` | 115 of 115 host tests pass. `check_asm.sh` self-test: 168 of 168. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on the 3 code files, `llm.md`, this document and `ui-ux.md`. |
| AC-T92 | `git status` shows production changes only in `src/modes/free_training.c`. The other changes: `test_menu_vary_speed.c` (T24), `test_qa_menu_vary_speed.c` (Q15), `ui-ux.md` (D13), `llm.md` and this document. `firmware/VERSION` does not change. |

Code review against 27.3:

- `ft_set_default_length()` matches the pseudocode: it steps down while the level is not 0 and `koch_kind()` gives
  `KOCH_KIND_CHAR`, then calls `koch_word_length()` and applies `FT_LENGTH_MIN`. It calls only public `koch.h`
  functions and copies no level model. The callers and the moments of the call do not change (D-T156).
- The comment states D-T155 in one line and names no task history.
- An independent model of D-T155 and `koch.c` gives the 21 vectors of 27.5. The old and new rules differ exactly at
  the character levels 15 to 61 (D-T157).

Tests:

- Developer: `test_menu_vary_speed.c` covers AC-T88 in RX (first opening after a power-on) and in TX (a real `Mode`
  step, because `power_on_with()` resets the Mode to RX), and AC-T89 (1) to (7).
- QA: `test_qa_menu_vary_speed.c` holds the D-T155 model and the sweep of AC-T90 (default 0..767 and
  64768..65535, full 0..65535 with `QA_LENGTH_SWEEP=full`). M53 to M59 are killed.
- D13: `ui-ux.md` V-243 and V-265 match 27.5 and AC-T89. The examples of the "Default `Length`" block are correct.

QA findings:

| Severity | Finding | Outcome |
| --- | --- | --- |
| Low | `run_v243()` in `test_menu_vary_speed.c` does not list the four new V-243 runs by name. | Accepted, no action. `length_vectors[]` runs the same inputs with the same expected values (index 30 with MWL 8 and 4, index 31 and index 61 with MWL 8), at the same first opening. Only the name trace is missing. |
| Info | The 8-bit truncation mutant MX2 is killed only by the QA sweep. | Accepted. The QA sweep runs in the default suite and covers levels above 255. |
| Info | 27.4 named 44 B for the deepest chain. | Fixed in 27.4: 43 B at the baseline, after D-T153. |

Open, not blocking:

- DC-T18 is optional and unverified until the user tests on the device. The change has no timing or circuit
  behavior.
- `firmware/VERSION` stays 0.2.0 (D-T160).
- W14 can start. The W14 brief of 27.6 stands.

## 28. Free Training: portable callsigns

User decisions (2026-11-16): callsigns of Free Training can get a portable form, a portable prefix (`DL/UT2UBM`), a
portable suffix (`UT2UBM/P`), or both (`DL/UT2UBM/P`). A new configuration row turns the forms on and off. Items of
9 or more characters use a smaller character pitch on the item line.

Status: plan published on 2026-11-16 by `architector`. Gate G4 passed on 2026-11-16: the user answered Q-T6 to Q-T9
(D-T178). D14 done: `ui-ux.md` section 5.23 (UX-106 to UX-111) and 9.13 (V-266 to V-281). Gate G5 passed on
2026-11-16: `architector` accepted D14 and ruled on Q-19 and Q-20 (D-T179 to D-T183). T25 done on 2026-11-16, over
the flash budget. Rulings D-T184 to D-T191 (28.12). T25b done. Q16 `approved`. Final review by `architector`
`approved` on 2026-11-16 (28.13). W15 can start. The device is not checked (DC-T19 to DC-T21).

This section adds to sections 23, 24 and 26. Where they differ, this section wins. For a Koch session, nothing
changes. With `Portable` `Off`, nothing in a free session changes (D-T166).

Terms. A **home callsign** is a callsign of section 23.3. A **portable prefix** is a prefix of the prefix list
before the home callsign, with a `/` after it. A **portable suffix** is one of `P`, `M`, `MM`, `AM`, `QRP` after the
home callsign, with a `/` before it. A **portable callsign** is a home callsign with a portable prefix, a portable
suffix, or both. A **portable form** is one of the three shapes: prefix, suffix, both.

### 28.1 Decisions

| ID | Decision | Reason |
| --- | --- | --- |
| D-T161 | User decisions (2026-11-16). (1) Display: items of 1 to 8 characters keep the 16 px pitch and the x of `ui-ux.md` 5.11.2. Longer items use a smaller pitch p(n), so the line fits x 2 to 126 with the 8 x 16 font (D-T171). (2) Control: a configuration row (proposed label `Portable`, values `On` and `Off`) on the Callsigns screen, and on the Vary Speed screen for Content Type `Callsigns`. `Off` keeps the sessions of today byte for byte. RAM only, as the other rows of Free Training. (3) Forms: prefix only, suffix only, both. (4) Suffixes: `/P`, `/M`, `/MM`, `/AM`, `/QRP`. (5) Rate: about 1 in 4 callsigns gets a portable form when the row is `On`. | User decisions. They do not reopen any decision of sections 2 to 27. |
| D-T162 | Portable prefix. It comes from the prefix list of 23.2 (no second table). The allowed rule of D-T79 applies: every character of the prefix is in the character set. The prefix is written as in the list, with no extra area digit (the user example `DL/UT2UBM`). A prefix with its own area digit keeps it (`KH6/UT2UBM`). The portable prefix is never the list entry of the home callsign (Q-T9, D-T179). | One table of 300 B already holds the real prefixes. A second table costs flash for no new training value. |
| D-T163 | Length. A home callsign has 3 to 6 characters (D-T82). A portable prefix adds 2 to 4 (1 to 3 characters and `/`). A portable suffix adds 2 to 4. So a portable callsign has 5 to 14 characters. The longest: `KH6/KL7ABC/QRP`. `CALLSIGN_PORTABLE_LENGTH_MAX` = 14. The brief of 2026-11-16 named 15 with a 4-character prefix. The list has no prefix above 3 characters (D-T81), so the limit is 14. | `CALLSIGN_PREFIX_SIZE` (3) + 1 + `CALLSIGN_LENGTH_MAX` (6) + 1 + 3. |
| D-T164 | RNG order (28.3) is binding. Tests can predict each item from a seed. The portable pick is `rng_fair_below(4)` with result 0, so the rate is exactly 1 in 4. Every pick uses `rng_fair_below()` (D-T132). The form pick is a pick of 4 for the shares 1:2:1 (prefix only, suffix only, both; Q-T7). The suffix pick gives each allowed suffix the same chance (Q-T8). | The fair pick gives exact shares, as for all other item picks. |
| D-T165 | Allowed suffix. A suffix is allowed when each of its letters is in the character set, as for prefixes (D-T79). The list order is `P`, `M`, `MM`, `AM`, `QRP`. With `/` in the set (Koch index 23, so a count of 24 or more), `P` (6), `M` (1) and `A` (5) are in the set too, so the first four suffixes are always allowed. `QRP` needs `Q` (Koch index 24, a count of 25 or more). With `Chars` `Learned`, a count of 24 is the level index 33 (shown L34). There, `QRP` never comes. From index 34 (L35) and with `Full`, all five are allowed. | Every character of an item stays in the character set (D-T76, D-T86): the RX keyboard can enter every item. |
| D-T166 | `Off` is byte for byte. With `Portable` `Off`, the engine calls the unchanged `callsign_make()`. No new RNG step, no new branch in the generator path. Items, RNG states, player inputs, keyer inputs and the session pixels equal the build at commit `c070856`. The default is `Off`: the C start-up value 0 of each new value byte gives `Off`. Configuration screen pixels change (the new row), by design. | User decision (2). A zero default needs no init code, and a power-on gives the 0.2.0 behavior. |
| D-T167 | Item length limit. A new `TRAINING_ITEM_LEN_MAX` (14) in `modes/training.h` sizes `training_item` and `training_answer` (`TRAINING_TEXT_SIZE` = `TRAINING_ITEM_LEN_MAX` + 1). `PLAYER_TEXT_MAX` becomes 14. `KOCH_WORD_LEN_MAX` stays 8: it stays the maximum of `Max Word Length`, the Koch item length, the Vary Speed `Length` and the clamp of `training_make_random_word()`. `TRAINING_VARY_LENGTH_MASK` (4 bits) does not change. | Koch content and its settings do not change. Only the buffers that carry any item grow. |
| D-T168 | Engine interface. `training_set_free(char_count)` takes the flag `TRAINING_FREE_PORTABLE` (0x80) in bit 7 of `char_count`. With the flag, each callsign item is `callsign_portable_make(count, item)`; without it, `callsign_make(count, item)` as before. `count` is `char_count` without the flag. `training_alphabet_count()` and the Random words of Vary Speed use `count`. `training_prepare()` clears the flag with the free state. `receiving_start_free()` and `sending_start_free()` keep their signatures and pass the byte as it is. | Bit 7 is free: a free count is at most `KOCH_WORD_ALPHABET_MAX` (40). No new parameter bytes, no change of the two mode entries, and the free state stays one call. The shape bits of D-T120 stay free for Vary Speed. |
| D-T169 | Generator split. `callsign.c` has a user flash limit of 1024 B (23.3) and has 916 B at the baseline. The portable forms need about 150 B. So they go to a new module `callsign/callsign_portable.c`. `callsign.c` gets one new function, `callsign_make_other_prefix()`: a prefix pick with the home entry left out (D-T179). `callsign_make()` keeps its results and its RNG order. The user gave no answer to Q-T10, so the limit and the split stay by default (D-T182). | Keeps the user limit. The new module calls the public functions of `callsign.h`, so the prefix list stays private to `callsign.c`. |
| D-T170 | `/` not in the set (Learned below L34). User answer Q-T6: option B. The rule depends only on `Portable` (ruling D-T180, `ui-ux.md` UX-109). `Off`: the check is `callsign_is_possible(count)` and the message is the "no digit" message, as today (D-T77). `On`: the check is `callsign_portable_is_possible(count)` and the message is `No slash learned yet` / `Use Full or reach L34`, also at L1 to L24. The digit message never shows with `On`. `callsign_portable_is_possible()` includes `callsign_is_possible()`, so one check per value is enough, and the screen and the generator cannot disagree. | User decision (Q-T6). With `On`, "reach L25" is false: L25 to L33 still block. |
| D-T171 | Item line pitch (user decision (1)). Slot k (0-based) of an item of n characters, n >= 2: x = 64 - (p(n) (n - 1) + 8) / 2 + p(n) k. p(n) = 16 for n = 2 to 8, so x = 68 - 8n + 16k, as today. For n = 9 to 14: p = 14, 13, 11, 10, 9, 9 (28.5, `ui-ux.md` 5.23.1, ruling D-T181). Integer division. An item of 1 character keeps x = 64 - 4m. The block and the bar (7 px wide) stay under each slot at its x. Font, cell top y 24, the marks, the clear range and every other row do not change. | The largest p with p (n - 1) + 8 <= 125, so the cells use x 2 to 126 (user decision (1)). The text is centered. The formula gives the old x for p = 16, so n <= 8 is bit-identical. |
| D-T172 | Configuration rows. Callsigns: row 3 `Portable`. Vary Speed: row 6 `Portable`. With Content Type `Random`, row 6 shows `-` and is not a focus place (as UX-94). With `Callsigns`, rows 4 and 5 show `-`, and the focus places are `Mode`, `Chars`, `Content Type`, `Portable`, `Start`. Each program has its own value byte (FT-13 pattern). A `Portable` step clears the message flag. An `enter` on the end screen and a leave keep the value. Values `Off`, `On` in this order (fw 3). The pixels, the focus orders and the dirty pages are those of `ui-ux.md` 5.23.2, 5.23.3 and 5.23.5 (UX-107, UX-108, UX-111). | Row 3 of Callsigns and row 6 of Vary Speed are blank today, so no row moves. Rows 4 and 5 stay free for the message (UX-87, UX-97). |
| D-T173 | No change in `receiving.c` logic, `sending.c`, the keyboard, the keyer, the status row, the code row, the speed band and the header. RX: the keyboard holds `/` when the set holds it (D-T86). TX: a portable callsign is one word (D-T87). Only one compile-time check goes to `receiving.c`: `TRAINING_ITEM_LEN_MAX <= PLAYER_TEXT_MAX`. | The engine and the screen helpers carry the length. The mode code reads `training_item_length()`. |
| D-T174 | ISR. No ISR file changes. `player_codes[PLAYER_TEXT_MAX]` grows by 6 B in xdata. `player_service.h` indexes it with the 8-bit `player_index`, so its code does not change. `check_asm.sh` R6 and R7 pass unchanged. | `llm.md` ISR rules. |
| D-T175 | Memory. No new internal RAM: DSEG, OSEG, ISEG and bit bytes do not grow (budget 28.7). | User rule (AGENTS.md, `llm.md`). |
| D-T176 | Version. This plan does not change `firmware/VERSION`. After the work, the coordinator asks the user (AGENTS.md). Proposal: stay at 0.2.0, which is not released and is open for Free Training (as D-T160). The 0.2.0 release notes then add the feature. | User picks version numbers. |
| D-T177 | Test seams: as D-T98. The session seam and the menu seam, plus direct calls of `callsign_make()`, `callsign_make_other_prefix()` and `callsign_portable_make()` with the real RNG. | Existing tests already call `callsign_make()` directly. |
| D-T178 | User answers at gate G4 (2026-11-16). Q-T6: option B, the start is blocked with a message. Q-T7: prefix only, suffix only and both at 1:2:1. Q-T8: equal shares for the five suffixes. Q-T9: exclude, the portable prefix never matches the home prefix. Q-T10: no answer (D-T182). | User decisions. |
| D-T179 | Exclusion of Q-T9. The excluded prefix is the list entry that the home callsign of the same item used (23.3 step 1). `callsign.c` keeps that entry index in one xdata byte. The portable prefix is the k-th allowed entry other than it: n = the allowed count - 1, k = `rng_fair_below(n)`. So the home callsign comes first in the RNG order (28.3). Two entries that give the same text stay two entries (D-T104 (4)): `HB0/HB0ABC` can come when the home callsign is `HB` with the area digit `0`. With `Full` this is below 1 in 10 000 items. Accepted. | The entry is the only exact form of "the home prefix" that the generator has. A text compare costs flash for an effect of below 0.01 %. |
| D-T180 | Ruling on `ui-ux.md` Q-19 (gate G5): accepted. The message rule of UX-109 replaces the "digit message first" clause of the proposed D-T170. F39 covers the counts 0 to 23. | The message names the level that removes the block. With `On`, that level is L34 for every set with no `/`. The flag stays one bit; the text follows from the `Portable` value at the draw (C-26). |
| D-T181 | Ruling on `ui-ux.md` Q-20 (gate G5): accepted. The bound is p (n - 1) + 8 <= 125, the table of UX-106. At n = 10 and 14, x0 = 2 and the last cell ends at x 126. Glyph ink is in cell columns 0-6 (only `T` and `*` use column 7, `ui-ux.md` 3.3.1), so ink ends at x 125, and x 126 only for a last `T`. x 0, 1 and 127 stay off. The smallest pitch is 9, so two marks have at least 2 blank px. The 28.5 claim of a 1 px gap at p = 8 is withdrawn. | User decision (1) gives x 2 to 126 inclusive. A 1 px gap between two 2 px bars can vanish on the glass (R-T33). The formula of D-T171 does not change. |
| D-T182 | Q-T10 default (not a user decision). The user did not answer. The user limit of 1024 B on `callsign.c` stays, and the split of D-T169 stays. | The limit is a user rule (23.3). Only the user can raise it. |
| D-T183 | D14 accepted (gate G5). `architector` read `ui-ux.md` 5.23 and 9.13: UX-106 to UX-111, V-266 to V-281, D-69 to D-71, C-23 to C-28. (1) The vectors and the dirty pages of 9.13 are binding for T25 and Q16. (2) With `Off`, the session frames stay bit-identical. The session start from the Callsigns screen also dirties page 3 (row 3 held the row), and the Vary Speed TX session start also dirties page 6 (5.23.5). These are configuration-screen effects, accepted in AC-T93 and AC-T101. (3) The changed vectors V-217, V-218, V-219, V-222, V-224, V-229, V-235, V-238, V-239, V-245, V-251, V-262 and the macros `CFGV`, `VCFGV`, `NODIGIT`, `VNODIGIT`, `MODE TX`, `CHARS FULL`, `VTYPE CS`, `VTYPE RANDOM` follow 9.13. (4) On Vary Speed with `Callsigns`, the focus step `Content Type` - `Start` is gone: `Portable` is between them. (5) The message texts may share `MEM_CODE` parts; the pixels of the full texts are binding (C-26). Every value fits D-T161 to D-T182. | No interface of 28.4 changes, except the rename of D-T179. |

### 28.2 Scope

In scope: the portable forms in the Callsigns program and in Vary Speed with Content Type `Callsigns`; the
`Portable` rows; the item limit of 14 in the engine and the player; the item line pitch for 9 to 14 characters;
the `/` rule (D-T170); `ui-ux.md`; host tests; the user manual, the quick guide, the 0.2.0 release notes and
`GLOSSARY.md`.

Out of scope: Koch sessions and Koch content; `Max Word Length` and its range; `Length` 3 to 8 of Vary Speed; the
prefix list content (gate G1); the EEPROM and the settings layout; the ISR files; `firmware/drivers/`; the LCD driver
(`lcd.c`, `lcd_spi.c`, `lcd_fb.c`); `firmware/VERSION`.

### 28.3 Generator: `callsign_portable_make()`

Definitions of 23.3 apply ("in the set", "allowed", "the k-th allowed item"). `count` has no flag bit. Steps, with
the RNG order binding:

1. Portable pick: k = `rng_fair_below(4)`. If k is not 0, write the home callsign with `callsign_make(count, text)`
   and return its length. No other RNG step.
2. Form pick: f = `rng_fair_below(4)`. 0 = prefix only, 1 and 2 = suffix only, 3 = both. So the shares are 1:2:1
   (Q-T7).
3. Home callsign: `callsign_make(count, ...)` (23.3 steps 1 to 6). `callsign.c` keeps its prefix entry (D-T179).
4. If f is 0 or 3: `callsign_make_other_prefix(count, ...)` gives the portable prefix: n = (the count of allowed
   prefixes) minus 1, k = `rng_fair_below(n)`, the k-th allowed prefix with the home entry left out.
5. If f is 1, 2 or 3: n = the count of allowed suffixes (D-T165). k = `rng_fair_below(n)`, the k-th allowed suffix.
   Each allowed suffix has the same chance (Q-T8).
6. The text is: the portable prefix and `/` (forms 0 and 3), the home callsign, `/` and the suffix (forms 1, 2 and
   3), then the NUL. Return the length, 3 to 14 (3 to 6 when step 1 gives a home callsign).

The order of the picks is binding; the order of the writes is free. One layout: write the home callsign at
`text + CALLSIGN_PREFIX_SIZE + 1` and the suffix after it; write the prefix at `text[0]` (its NUL is at most at
`text[3]`); then write `/` after the prefix and move the home callsign and the suffix left to follow it. Every step
stays inside the 15 bytes of `CALLSIGN_PORTABLE_LENGTH_MAX` + 1.

Example of one draw sequence: k = 0, f = 3, home callsign `UT2UBM` (entry `UT`), prefix `DL`, suffix `P`:
`DL/UT2UBM/P`.

`callsign_portable_is_possible(char_count)`: `callsign_is_possible(char_count)` is true and `/` is in the set (the
capped count is above `koch_index_of('/')`, which is 23). With the prefix list, false for counts 0 to 23, true for
24 to 255.

Precondition and bounds. Call `callsign_portable_make()` only when `callsign_portable_is_possible(count)` is true.
A call against it must still write at most `CALLSIGN_PORTABLE_LENGTH_MAX` + 1 bytes and a NUL-terminated text
(compare Q-C4 of section 23). A call of `callsign_make_other_prefix()` with no other allowed entry writes only the
NUL, inside `CALLSIGN_PREFIX_SIZE` + 1 bytes. An allowed count of 0 (prefix or suffix) writes no part and no `/` for
it.

### 28.4 Interface and changes per file

```c
/* inc/callsign/callsign.h: additions */
/**
 * Writes one allowed prefix of the first @p char_count Koch characters, other than the prefix entry of the last
 * callsign_make() call, then a NUL, to @p text (at least CALLSIGN_PREFIX_SIZE + 1 bytes). Each such prefix has the
 * same chance (section 28.3 step 4, D-T179). Returns its length, 1..CALLSIGN_PREFIX_SIZE. Call it after a
 * callsign_make() with the same @p char_count, only when callsign_portable_is_possible(@p char_count) is true.
 */
uint8_t callsign_make_other_prefix(uint8_t char_count, char MEM_XDATA* MEM_XDATA text);

/* inc/callsign/callsign_portable.h: new */
#define CALLSIGN_PORTABLE_SUFFIX_MAX 3U /* "QRP" */
#define CALLSIGN_PORTABLE_LENGTH_MAX \
  (CALLSIGN_PREFIX_SIZE + 1U + CALLSIGN_LENGTH_MAX + 1U + CALLSIGN_PORTABLE_SUFFIX_MAX) /* 14, D-T163 */
/** True when callsign_is_possible(@p char_count) is true and the set holds '/' (D-T170). Uses no RNG. */
bool callsign_portable_is_possible(uint8_t char_count);
/**
 * Writes one callsign, a portable callsign in 1 of 4 calls, then a NUL, to @p text (at least
 * CALLSIGN_PORTABLE_LENGTH_MAX + 1 bytes). Returns its length, CALLSIGN_LENGTH_MIN..CALLSIGN_PORTABLE_LENGTH_MAX.
 * RNG order of section 28.3. Call it only when callsign_portable_is_possible(@p char_count) is true.
 */
uint8_t callsign_portable_make(uint8_t char_count, char MEM_XDATA* MEM_XDATA text);

/* inc/modes/training.h: changes */
#define TRAINING_ITEM_LEN_MAX 14U /* the longest item: a portable callsign (D-T167) */
#define TRAINING_TEXT_SIZE (TRAINING_ITEM_LEN_MAX + 1U)
#define TRAINING_FREE_PORTABLE 0x80U /* flag of training_set_free(): portable callsigns (D-T168) */
/* training_set_free(): bits 0-6 the character count, bit 7 TRAINING_FREE_PORTABLE. */
/* training_item_text(): NUL-terminated, 1..TRAINING_ITEM_LEN_MAX characters. */
/* training_alphabet_count(): the count without the flag. */

/* inc/cw/player.h: change */
#define PLAYER_TEXT_MAX 14U /* equal to TRAINING_ITEM_LEN_MAX */
```

Names, comments and file headers follow the conventions of the files (SPDX lines on the new files). The constant
and function names above are binding. Static helpers and work variables are free.

| File | Change |
| --- | --- |
| `inc/callsign/callsign.h`, `src/callsign/callsign.c` | `callsign_make_other_prefix()` and the xdata byte of the home entry (D-T179). The scans may share static code. The output and RNG order of `callsign_make()` do not change (AC-T60 (4) stays the proof). The `_Static_assert` "a callsign must fit the item buffer and the player" moves to `training.c` in its new form. |
| `inc/callsign/callsign_portable.h`, `src/callsign/callsign_portable.c` (new) | 28.3. The suffix list as a `MEM_CODE` table. Calls only `callsign.h`, `koch_index_of()`, `koch_char()` if needed, and `rng_fair_below()`. |
| `inc/modes/training.h`, `src/modes/training.c` | D-T167, D-T168. The GAP to ITEM step: the flag selects `callsign_portable_make()` or `callsign_make()`. Static asserts: `CALLSIGN_PORTABLE_LENGTH_MAX <= TRAINING_ITEM_LEN_MAX`, `KOCH_WORD_LEN_MAX <= TRAINING_ITEM_LEN_MAX`, `TRAINING_FREE_PORTABLE > KOCH_WORD_ALPHABET_MAX`. |
| `inc/cw/player.h` | `PLAYER_TEXT_MAX` 14. `player.c` does not change. |
| `src/modes/receiving.c` | One `_Static_assert(TRAINING_ITEM_LEN_MAX <= PLAYER_TEXT_MAX, ...)`. No other change. |
| `src/modes/training_screen.c` | `screen_slot_x()` per D-T171 and 28.5. |
| `src/modes/free_training.c` | D-T172: the `Portable` rows, the value bytes, the focus places, the flag in the start count, and the message rule of D-T170. |
| `CMakeLists.txt` (firmware), `Tests/CMakeLists.txt` | The new source file and the new tests. |
| `firmware/build.sh`, `check_asm.sh`, the ISR files, `firmware/drivers/` | No change. |

### 28.5 Item line pitch (contract numbers, `ui-ux.md` 5.23.1, D-T181)

| n | p | x of slot 0 | x of the last slot | Ink and marks | Blank px between two marks |
| ---: | ---: | ---: | ---: | --- | ---: |
| 2 to 8 | 16 | 68 - 8n | 52 + 8n | as today | 9 |
| 9 | 14 | 4 | 116 | x 4-122 (123 with a last `T`) | 7 |
| 10 | 13 | 2 | 119 | x 2-125 (126 with a last `T`) | 6 |
| 11 | 11 | 5 | 115 | x 5-121 (122 with a last `T`) | 4 |
| 12 | 10 | 5 | 115 | x 5-121 (122 with a last `T`) | 3 |
| 13 | 9 | 6 | 114 | x 6-120 (121 with a last `T`) | 2 |
| 14 | 9 | 2 | 119 | x 2-125 (126 with a last `T`) | 2 |

The x of every slot is x0 + p k. The block covers x to x + 6, y 26 to 39; the bar x to x + 6, y 38 to 39. x 0, 1
and 127 stay off. Receiving draws the answer with the item length, so the answer slots stay on the item slots. A table
of p, or of p and x0, per n is allowed. No library helper may link. The x lists of `ui-ux.md` 5.23.1 are binding.

### 28.6 Configuration screens (contract for `free_training.c`, pixels in `ui-ux.md` 5.23)

| Program | Rows | Focus places |
| --- | --- | --- |
| Callsigns | 1 `Mode`, 2 `Chars`, 3 `Portable`, 4-5 message, 7 `Start` | `Mode`, `Chars`, `Portable`, `Start` |
| Vary Speed, `Random` | 1-5 as today, 6 `Portable` `-` | `Mode`, `Chars`, `Content Type`, `Length`, `Vary Length`, `Start` |
| Vary Speed, `Callsigns` | 1-3, 4-5 `-` or the message, 6 `Portable` | `Mode`, `Chars`, `Content Type`, `Portable`, `Start` |

Start action (FT-4, FT-17 extended, UX-109). Callsign content only; `Random` never blocks:

| `Portable` | Check | False: no session, rows 4 and 5 show |
| --- | --- | --- |
| `Off` | `callsign_is_possible(count)` | `No digit learned yet` / `Use Full or reach L25` (as today) |
| `On` | `callsign_portable_is_possible(count)` | `No slash learned yet` / `Use Full or reach L34` |

With `On` and a session start, the count passed to the mode entry is `ft_char_count() | TRAINING_FREE_PORTABLE`.
Random content never gets the flag. A `Mode`, `Chars`, `Content Type` or `Portable` step clears the message flag.
The flag stays one bit; the draw takes the text from the `Portable` value of the program (C-26).

### 28.7 Memory budget

Baseline, measured by `architector` on 2026-11-16 with `firmware/build.sh` at commit `c070856`: flash 33 407 of
61 440 B, xdata 1859 of 3072 B, `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.` Per file (CSEG
+ CONST, XSEG): `callsign.c` 616 + 300 B, 6 B; `training.c` 1730 B, 53 B; `training_screen.c` 2732 + 218 B, 55 B,
OSEG 1 B; `free_training.c` 1792 + 220 B, 12 B; `player.c` 268 B, 21 B, BSEG 2 bits.

| Resource | Baseline | Target | Hard limit (above it, `architector` decides) |
| --- | --- | --- | --- |
| Flash, whole change | 33 407 B | at most +450 B (amended by D-T184: at most +820 B) | +600 B (amended by D-T184: +850 B) |
| Flash, `callsign.c` | 916 B | at most +60 B (amended by D-T184: at most +108 B) | below 1024 B (user limit, 23.3, D-T182) |
| Flash, `callsign_portable.c` | - | at most 180 B (suffix table included; amended by D-T184: at most 360 B) | 240 B (amended by D-T184: 380 B) |
| Flash, `training_screen.c` | 2950 B | at most +70 B | +100 B |
| Flash, `free_training.c` | 2012 B | at most +160 B (with the message of D-T170) | +220 B (amended by D-T184: +260 B) |
| Flash, `training.c` | 1730 B | at most +30 B | +50 B |
| xdata, whole change | 1859 B | at most +26 B: item +6, answer +6, player +6, two `Portable` bytes +2, the home entry in `callsign.c` +1, `callsign_portable.c` at most 5 B (the text parameter included) | +30 B |
| DSEG, OSEG, ISEG, bit bytes | as at the baseline | +0 B | +0 B (user rule) |
| Stack | 188 B free | deepest main-loop chain unchanged (43 B, 27.7). The chain from `training_poll()` through the generator at most +6 B over the chain through `callsign_make()` today. | margin at least 64 B |
| Timer 0 ISR | unchanged | no change in the ISR files | - |

Estimate: flash +350 to +450 B, xdata +24 to +26 B. The brief of 2026-11-16 estimated +28 B and +150 to +300 B. The
difference: the split of D-T169 and the message of D-T170.

Time. A portable prefix needs a second prefix scan, so a portable callsign with `Full` needs about twice the time of
23.3 (below 10 ms at 24 MHz by estimate). It runs once per item in the GAP to ITEM step. DC-T20 measures it.

Rules: `MEM_CODE` for each fixed text and table. No `printf`-style formatter. No new library helper. A value that
lives across a call goes to xdata or to pushed registers, never to DSEG or OSEG. No code disables interrupts. No
interrupt handler writes the LCD pins or the framebuffer.

### 28.8 Acceptance criteria

| ID | Criterion |
| --- | --- |
| AC-T93 | `Off` byte for byte (D-T166). For both programs, both modes, `Learned` at index 33 and 60 and `Full`, and at least 50 seeds each: the 20 items, the RNG state after each item, the `player_start()` and `keyer_start()` inputs and the LCD frames of a session with `Portable` `Off` equal a reference of commit `c070856` (the 23.3 model and the existing session goldens, V-281). The dirty pages of each session step equal the baseline, except the session start: page 3 from the Callsigns screen, page 6 at the Vary Speed TX start (D-T183 (2)). Every existing session test passes unchanged except for that start step. |
| AC-T94 | Generator order (28.3). For at least 1000 seeds per count 24, 25, 33 and 40, `callsign_portable_make()` equals an independent model of 28.3 and 23.3 in the test, character for character, and leaves the same RNG state. |
| AC-T95 | Shares. Over at least 40 000 calls with `Full`: portable share 25 % (binomial 4-sigma bound); form shares 1/4 prefix only, 1/2 suffix only, 1/4 both; suffix shares 1/5 each; the portable prefix is never the home entry, and its shares are equal over the other 99 entries (the D-T104 (1) group method). With count 24: `QRP` never; four suffixes 1/4 each. |
| AC-T96 | Content. Each item matches `[P/]H[/S]`: P an allowed prefix as in 23.2, H a home callsign of 23.3, S an allowed suffix. Every character is in the set. Length 3 to 14; 14 is reached (`KH6/KL7ABC/QRP` form). No item has the same list entry for its portable prefix and its home callsign. A call against the precondition (counts 0 to 23 with the flag path) writes at most 15 bytes and a NUL (ASan, exact-size buffer). |
| AC-T97 | Engine (D-T167, D-T168). `training_set_free(c | TRAINING_FREE_PORTABLE)`: `training_alphabet_count()` gives c, `keyboard_reset()` gets c, `training_is_free()` true. `training_prepare()` clears the flag. A Random shape with the flag set still gives Random words of the count c. Items of 14 characters: the RX check (whole answer) and the TX check (each character, the word-space error, the skip) work at every position. `player_start()` accepts 14 characters and rejects 15. |
| AC-T98 | Item line (D-T171, D-T181, 28.5). V-266 to V-269. For n = 1 to 14, the glyph x of every slot equals `ui-ux.md` 5.23.1; n = 1 to 8 bit-identical to 5.11.2. RX: the block and the bars under the free slots, the answer slots on the item slots. TX: the bar under the next character and under the failed character. x 0, 1 and 127 off in y 24 to 39. At n = 14, two neighbor bars have 2 blank px. |
| AC-T99 | Configuration screens (D-T172, 28.6). V-270 to V-279 of `ui-ux.md` 9.13: rows, values, `-`, focus places, steps, markers, the default `Off` at the first opening, the value kept over a session, the end screen `enter`, a leave and a new entry, the separate value per program, the message rule of D-T170 and the dirty pages of 5.23.5. |
| AC-T100 | V-280. Vary Speed with `Callsigns` and `Portable` `On`: items as AC-T94 at their item speeds; the speed band and the header as in section 26 for items of 9 to 14 characters. `Random` with a stored `Portable` `On`: no flag, Random words as before. |
| AC-T101 | Regression and gates. `firmware/test.sh` passes in full. `firmware/build.sh` passes with no `check_asm.sh` violation. Memory inside 28.7 with the report of 28.9.2. `pre-commit run --files <changed files>` passes. An existing test changes only for these reasons: (a) Callsigns configuration frames (row 3), (b) Vary Speed configuration frames (row 6), (c) the focus order of the Callsigns screen and of Vary Speed with `Callsigns`, (d) a bound that encodes 8 as the item or player maximum, (e) the dirty pages of the session start of D-T183 (2), (f) a free count of 128 to 255 passed to `training_set_free()`, where bit 7 is now `TRAINING_FREE_PORTABLE` (D-T188). The changed vectors and macros of `ui-ux.md` 9.13 (D-T183 (3)) name the expected forms. Each changed test is listed with its reason. |
| AC-T102 | Protected files. Production changes only in the files of 28.4. No change in `koch`, `progress`, `settings`, `eeprom`, `stats`, `menu`, `keyboard`, `keyer`, `player.c`, `player_service.h`, `player_shared.h`, `sending.c`, the ISR files, `firmware/drivers/`, `firmware/VERSION`, `Tests/fakes/` (except a size that follows `PLAYER_TEXT_MAX` by its macro). T25 does not change `test_qa_*` files or `Tests/qa/` (D-T43 (4)). |

### 28.9 Tasks and order

Order: D14 and gate G4 (both done). G5 (done, D-T178 to D-T183). Then T25. Then Q16. Then the final review by
`architector`. Then W15.

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| D14 | `ui-ux-embedded-designer` | `ui-ux.md` 5.23 and 9.13: U-60 to U-65 below. Done, accepted (D-T183). | - |
| G4 | user, through the coordinator | Answers Q-T6 to Q-T9. Done (D-T178). | - |
| G5 | `architector` | Review of D14 and the G4 answers; rulings on Q-19 and Q-20; updates of this section. Done. | D14, G4 |
| T25 | `c-embedded-developer` | 28.3 to 28.7 and `ui-ux.md` 5.23. Developer tests of 28.9.1. The report of 28.9.2. | G5 |
| Q16 | `qa-embedded` | AC-T93 to AC-T102 with independent models (the generator of 28.3 and 23.3, the pitch formula of D-T171 with the table of D-T181, the frames of `ui-ux.md` 9.13). The cases of 28.9.3. QA updates the `test_qa_*` files of the AC-T101 reasons. Verdict `approved`, `changes_requested` or `blocked`. | T25 |
| W15 | `technical-writer` | `docs/user_manual.md`, `docs/quick_guide.md`, the 0.2.0 release notes (after the version answer, D-T176), `GLOSSARY.md` (home callsign, portable prefix, portable suffix, portable callsign; the `Callsign` entry). | final review `approved` |

UX items for D14 (closed by `ui-ux.md` 5.23, D-T183):

| ID | Item | Source |
| --- | --- | --- |
| U-60 | Item line for 9 to 14 characters: confirm or change the pitch table of 28.5 (readability of the Spleen 8 x 16 font at p = 8 and 9, the tail of `Q` next to the bar, `/` next to a letter). Update 5.11.2. V-vectors: RX Item with the block and the bars, the RX answer state, TX Item with the bar, a TX `Wrong` result, for n = 9, 11 and 14. A change of the formula of D-T171 goes to `architector` first. | D-T161 (1), D-T171 |
| U-61 | Callsigns row 3: label (proposed `Portable`), value texts and order (start-up value 0 must be `Off`), fit rule of 5.3, marker column, browse and edit frames, focus places, dirty pages. | D-T172 |
| U-62 | Vary Speed row 6: the same row; `-` with `Random`; the frames for a `Content Type` step (rows 4, 5, 6 change), the focus places for both content types, and the message in rows 4 and 5 with row 6 shown. | D-T172 |
| U-63 | After G4: the screen of the `/` rule (Q-T6). For option B: the message text (two rows of 25 cells), its place, its priority after the "no digit" message, the way out text (`Full` or the shown level L34), the V-vectors. | D-T170 |
| U-64 | Session screens with portable items: confirm that the header, the status row, the RX keyboard (with `/`), the TX code rows, the speed band and the free end screen need no change. Record it. | D-T173 |
| U-65 | Device checks: readability of 9 to 14 characters at 30 to 60 cm, contrast 32, backlight 8 and 0; a `/` item in RX and TX. | DC-T19 |

#### 28.9.1 Scope of T25

| Area | Files | Content |
| --- | --- | --- |
| Generator | `callsign.h/.c`, `callsign_portable.h/.c` | 28.3, 28.4. |
| Engine and player | `training.h/.c`, `player.h`, `receiving.c` (assert only) | D-T167, D-T168. |
| Screen | `training_screen.c` | D-T171, 28.5. |
| Configuration | `free_training.c` | D-T170, D-T172, 28.6, `ui-ux.md` 5.23.2 to 5.23.5. |
| Developer tests | a new `test_callsign_portable.c`; `test_training_free.c`, `test_menu_free_training.c`, `test_menu_vary_speed.c` and the screen tests as needed | AC-T94 (one exact model run), AC-T96, AC-T97, AC-T98 for n = 9, 10 and 14 (V-266, V-267), AC-T99 for V-270 to V-279, AC-T93 for one seed per program and mode. The developer test updates of the changed vectors of 9.13. |

Exit rule. T25 hands over with `build.sh`, `check_asm.sh` and `pre-commit` passing. In `test.sh`, only `test_qa_*`
tests of the AC-T101 reasons may fail. T25 lists them. Q16 updates them and ends with `test.sh` passing in full. If
T25 must change a file of AC-T102 or an interface of 28.4, it stops and reports to `architector`.

#### 28.9.2 T25 report

The 28.7 table before and after; CSEG, CONST and XSEG per file of 28.4 from the `.sym` files, DSEG, OSEG, ISEG and
BSEG as at the baseline; the `.mem` stack line; the "Libraries Linked" list of the `.map` file (no new helper); the
deepest main-loop chain by name and the chain through the generator, with the summed-push bound of D-T104 (2);
`check_asm.sh`, `pre-commit`, `test.sh`; the new tests per AC item; the changed or failing existing tests with the
AC-T101 reason.

#### 28.9.3 Q16 cases

Fault cases:

| ID | Case |
| --- | --- |
| F38 | Count 24 (`Learned` at index 33): `QRP` never; `Q` never in an item. |
| F39 | Counts 0 to 23 with `Portable` `On`: no session, the slash message (never the digit message), nothing in the EEPROM (D-T170, V-275, V-277, V-278). |
| F45 | Counts 0 to 17 with `Portable` `Off`: the digit message as before; counts 18 to 23 with `Off`: a session of home callsigns (V-276). |
| F46 | A blocked start with `On`, then a `Portable` step to `Off`: the message goes; a new start with a count of 0 to 17 shows the digit message, not the slash text (C-26). |
| F40 | Out-of-contract calls of `callsign_portable_make()` and `callsign_make_other_prefix()` (counts 0 to 23, and no `callsign_make()` before): in bounds, NUL-terminated. |
| F41 | 14-character items end to end: `player_start()` true, the RX answer of 14 picks, TX keying of 14 characters with a word space after character 13, the skip at the last position, the item line pixels. |
| F42 | `Portable` `On` stored, then Content Type `Random`: Random sessions with no flag. Back to `Callsigns`: the value is still `On`. |
| F43 | The value survives a session, the end screen `enter`, a long `menu/back`, a leave and a new entry; the other program keeps its own value. |
| F44 | `training_prepare()` after a portable session (a Koch session next): no flag, Koch items as before. |

Mutation cases:

| ID | Mutant |
| --- | --- |
| M60 | The portable pick is 1 in 2, or uses `rng_below()`. |
| M61 | The flag-clear path makes one more RNG step (breaks AC-T93). |
| M62 | The suffix allowed check is dropped (`QRP` at count 24). |
| M63 | The portable prefix ignores the allowed rule. |
| M64 | The form pick is a pick of 3 (1:1:1), or has no "both" form. |
| M65 | The pitch table is shifted by one n. |
| M66 | n <= 8 uses a rounded form that moves one slot by 1 px. |
| M67 | `training_alphabet_count()` keeps the flag (the keyboard gets 0x80 + c). |
| M68 | `PLAYER_TEXT_MAX` stays 8 (RX plays nothing for long items). |
| M69 | One `Portable` value for both programs. |
| M70 | A `Portable` step keeps the message flag. |
| M71 | No exclusion: the portable prefix can be the home entry. |
| M72 | The exclusion leaves out the wrong entry (for example the entry after the home entry), or picks from n in place of n - 1. |
| M73 | With `On`, the digit message shows below L25 (the proposed D-T170 order). |
| M74 | The suffix count of D-T185 is always 5, or tests a letter other than `Q`. |
| M75 | `callsign_is_possible()` keeps the home entry of a call with another count, so a later count with one allowed prefix gives false (D-T186). |

### 28.10 Device checks and risks

| ID | Check |
| --- | --- |
| DC-T19 | Readability of items of 9 to 14 characters, RX and TX, with the marks (U-65). On demand of the user. |
| DC-T20 | Optional. The time of the GAP to ITEM step with `Full` and a portable form (logic analyzer on a spare pin or the tick): below 10 ms, no audible delay before the RX playback. |
| DC-T21 | A Vary Speed TX session with `Callsigns` and `Portable` `On` at 40 WPM: `/` keyed and checked right, no lost element. |

| Risk | Mitigation |
| --- | --- |
| R-T33: at p = 9 the characters come close and slots are harder to count. | D-T181: p never below 9, so two marks have at least 2 blank px; D-69 and DC-T19 check it on the glass. |
| R-T34: many configuration frame tests change. | AC-T101 limits the reasons; QA keeps goldens for the session frames, which do not change. |
| R-T35: a portable item with a character out of the set. | D-T165, D-T170, AC-T96, F38, M62, M63. |
| R-T36: the flag bit collides with a count. | `_Static_assert(TRAINING_FREE_PORTABLE > KOCH_WORD_ALPHABET_MAX)`, M67. |
| R-T37: `callsign.c` has 1019 of 1024 B (user limit). | A later change of `callsign.c` goes to the user first (28.13). |

### 28.11 User questions (gate G4, answered 2026-11-16)

Answers: Q-T6 B, Q-T7 1:2:1, Q-T8 equal, Q-T9 exclude (D-T178). Q-T10: no answer, the default of D-T182 holds.

| ID | Question | Options | Proposal |
| --- | --- | --- | --- |
| Q-T6 | `Chars` `Learned` below L34 has no `/` (and below L35 no `Q` for `/QRP`). What happens with `Portable` `On`? | A: sessions start, but every item is a plain callsign (the row has no effect there), no message. B: no session; a message as "No digit learned yet" (for example "No / learned yet" / "Use Full or reach L34"). C: the row shows `-` and cannot be changed while the set has no `/`. D: portable items use `/` anyway (rejected: the RX keyboard has no `/` key below L34, so RX cannot be answered). | B (D-T170): the same pattern as the digit rule. |
| Q-T7 | Shares of the three forms (prefix, suffix, both). | Equal 1/3 each; or more suffix forms (for example 1:2:1). | Equal. |
| Q-T8 | Shares of the five suffixes. | Equal 1/5 each; or more `/P` and `/M` (for example 3:3:1:1:1). | Equal. |
| Q-T9 | May the portable prefix equal the home prefix (for example `UT/UT2UBM`, about 1 in 100 prefix forms with `Full`)? | Allowed; or excluded (a changed RNG order of 28.3, about +30 B flash). | Allowed. |
| Q-T10 | Not blocking. `callsign.c` has a user flash limit of 1024 B. The plan keeps it with a second module (D-T169). | Keep the limit and the split; or raise the limit (for example to 1200 B) and keep all generator code in `callsign.c` (about 20 B flash and 3 B xdata less). | Keep the limit. |

Not a question, for the record: the default is `Off` (D-T166), the value lives in RAM only (user decision (2)),
and the portable prefix has no extra area digit (D-T162, from the user example).

### 28.12 Rulings on T25 (2026-11-16)

T25 report by `c-embedded-developer`, checked again by `architector` on the working tree: `firmware/build.sh` gives
flash 34 331 B (+924), xdata 1886 B (+27), `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.` DSEG,
OSEG, ISEG and BSEG as at the baseline. Per file (CSEG + CONST, XSEG), from the `.sym` files:

| File | Baseline | T25 | Change | 28.7 target / hard limit |
| --- | --- | --- | --- | --- |
| `callsign.c` | 916 B, 6 B | 1019 B, 9 B | +103 B, +3 B | +60 B / below 1024 B |
| `callsign_portable.c` | - | 473 B (448 + 25), 4 B | +473 B | 180 B / 240 B |
| `free_training.c` | 2012 B, 12 B | 2265 B, 14 B | +253 B | +160 B / +220 B |
| `training.c` | 1730 B, 53 B | 1768 B, 65 B | +38 B | +30 B / +50 B |
| `training_screen.c` | 2950 B, 55 B | 3007 B, 55 B | +57 B | +70 B / +100 B |

Functions of `callsign_portable.c` (from the `.rst` listing): `portable_join()` 128 B, `callsign_portable_make()`
about 158 B, `portable_scan_suffixes()` 95 B, `portable_pick_suffix()` 39 B, `callsign_portable_is_possible()` 28 B,
the suffix table 25 B.

| ID | Ruling | Reason |
| --- | --- | --- |
| D-T184 | Flash. The 28.7 targets were estimates made before G4. G4 and G5 added the exclusion of Q-T9 (D-T179), the pick of 4 of Q-T7 and the message by the `Portable` value (D-T180). The image has 27 109 B of flash free. (1) Accepted as they are: `callsign.c` +103 B (it stays below the user limit of 1024 B), `free_training.c` +253 B (`ft_field()`, `ft_portable()` and the message follow from D-T172 and D-T180; two more full rows of 26 B would cost the same), `training.c` +38 B, `training_screen.c` +57 B. (2) Changes requested for `callsign_portable.c`, task T25b: reduction R1 (D-T185) is required, R2 is to try. (3) The 28.7 limits are amended: whole change target +820 B and hard limit +850 B; `callsign_portable.c` target 360 B and hard limit 380 B; `free_training.c` hard limit +260 B; `callsign.c` target +108 B, user limit unchanged. No behavior that the user decided changes, so the user is not asked. | The image is far below the device limit, and each accepted part comes from a user decision. `callsign_portable.c` is 2.6 times its target, and R1 removes code with no change of behavior. |
| D-T185 | Reduction R1 (required). Replace the generic suffix scan (`portable_scan_suffixes()`, `portable_pick_suffix()`, 134 B) by the facts of D-T165: under the precondition of 28.3, the allowed suffixes are the first four rows, and the fifth (`/QRP`) only when `koch_index_of('Q') < count`. So n = 4 or 5, k = `rng_fair_below(n)`, the suffix is row k. Within the contract, the items and the RNG order do not change. Out of the contract (no `/` in the set), the output must stay in bounds; it may hold letters out of the set. A developer test proves the fact for every count 0 to 255: if `callsign_portable_is_possible(count)`, then `P`, `M`, `A` and `R` are in the set. Expected saving: about 100 B. Reduction R2 (to try): `portable_join()` uses the lengths that `callsign_make()` and `callsign_make_other_prefix()` return in place of the NUL scans, and appends the suffix before the one move of the text. Keep R2 only if it is smaller, has no new internal RAM, and costs at most +1 B xdata. | D-T165 states the facts, so R1 adds no new rule. The developer test guards the Koch order: a change of `koch_order[]` that breaks the fact fails the test. |
| D-T186 | Accepted: the prefix scan leaves out `callsign_home`, and `callsign_make()` sets it to `CALLSIGN_SCAN_ALL` first. So `callsign_is_possible()` counts without the home entry of the last call. The result is the same: the digit check comes first, and a set with a digit has at least 36 allowed prefixes (23.2). The developer test of all counts proves it. Q16 proves it also after a `callsign_make()` with another count (M75). `callsign.c` has 5 B left below the user limit, so no reset is added. | A reset costs about 5 B for no change of any result. |
| D-T187 | Accepted: (1) the suffix rows hold the `/` (one copy loop writes both). (2) `training_prepare()` stores 0 in the free count, so a Koch session never holds the flag (this is the clear of D-T168). (3) The Random word path calls `training_alphabet_count()` (the count without the flag, D-T168). | Each matches 28.3 and 28.4 and has no visible effect. |
| D-T188 | New reason (f) of AC-T101: a test that passes a free count of 128 to 255 to `training_set_free()`. Bit 7 is the flag of D-T168, so such a count now means a portable session. The test keeps its intent (a count above 40 acts as 40) with 127, the largest count with no flag. Accepted for `test_training_free.c` (255 to 127) and for `test_qa_training_free.c` in Q16. `callsign_make()` itself has no flag: counts up to 255 still act as 40 there. | The flag is the contract of D-T168. |
| D-T189 | xdata. Accepted: +27 B (hard limit +30 B). `callsign.c` has 9 B: 6 B, the home entry (+1 B) and the 2 B text parameter of `callsign_make_other_prefix()`, which 28.7 did not count (a plan error). The stack: `.mem` unchanged at 188 B free; the deepest main-loop chain 42 B; the generator chain 10 B to 14 B (+4 B, limit +6 B). | Inside the limits. |
| D-T190 | Developer test gaps, moved to Q16: V-267 with `T` in the last slot at n = 14 (the generator cannot give it: a 14-character item always ends in a suffix, so the session seam sets the item), the answer state of V-268, the "pause too long" step of V-269, and V-273 as a whole. Accepted for T25: 28.9.1 does not ask for them. | 9.13 allows the session seam for an item of a given form. |
| D-T191 | The 9 failing `test_qa_*` files go to Q16 with the AC-T101 reasons. `architector` ran `test_qa_menu_free_training`: its timeout comes from the old focus order (reason (c)). The old key sequences end in a session, and the test then waits for frames that do not come. Q16 confirms this for each failing file and must not take a failure for a reason outside (a) to (f). `git status` shows no `test_qa_*` and no `Tests/qa/` change by T25 (D-T43 (4)). | QA owns the QA files. A timeout can hide a hang, so each one needs a cause. |

Tasks after T25:

| Task | Owner | Content | Depends on |
| --- | --- | --- | --- |
| T25b | `c-embedded-developer` | R1 (required) and R2 (to try) of D-T185 in `callsign_portable.c` only. The developer test of D-T185. A report: the per-file table of 28.12 before and after, the `.mem` stack line, the generator chain, `build.sh`, `check_asm.sh`, `pre-commit`, `test.sh` (the same 9 `test_qa_*` failures at most). Stop and report if `callsign_portable.c` stays above 380 B, or the whole change stays above +850 B. | rulings D-T184 to D-T191 |
| Q16 | `qa-embedded` | Starts now. The scope of 28.9 (AC-T93 to AC-T102, V-266 to V-281, F38 to F46, M60 to M75) and the updates of the 9 failing `test_qa_*` files with the AC-T101 reasons (a) to (f). The gaps of D-T190. The proofs of D-T186 (M75) and of the facts of D-T185 with an independent suffix model (the generic allowed rule, not the n = 4 or 5 rule). The cause of every timeout (D-T191). The QA verdict runs on the tree after T25b, with `test.sh` passing in full. | T25; the verdict also T25b |
| final review | `architector` | After the Q16 verdict. | T25b, Q16 |

### 28.13 Final review (2026-11-16)

Verdict: `approved`.

Evidence that `architector` checked again on the working tree (T25, T25b, Q16):

| Check | Result |
| --- | --- |
| `firmware/build.sh` | Passes, with the `check_asm.sh` post-build step. Flash 34 216 B (+809; target +820, hard limit +850, D-T184). xdata 1887 B (+28; hard limit +30). `Stack starts at: 0x44 (sp set to 0x43) with 188 bytes available.`, as at the baseline. |
| `.sym` per file (CSEG + CONST, XSEG) | `callsign.c` 1019 B, 9 B (below the user limit of 1024 B). `callsign_portable.c` 358 B (333 + 25), 5 B (target 360 B). `free_training.c` 2265 B (+253, hard limit +260). `training.c` 1768 B (+38). `training_screen.c` 3007 B (+57). DSEG, OSEG, ISEG and BSEG as at the baseline (OSEG 1 B in `training_screen.c` only). |
| Stack | A summed-push estimate over the generated `.asm`: the chain from `training_poll()` through `callsign_portable_make()` is 14 B; the main-loop bound stays below the 42 B of the T25 report. Margin above 188 - (42 + 16) = 130 B. |
| `firmware/test.sh` | 122 of 122 host tests pass. `check_asm.sh` self-test: 168 of 168. |
| `pre-commit run --files` | `reuse lint-file` and `clang-format` pass on the 33 changed or new C, header and CMake files. |
| Protected files (AC-T102) | No change in `firmware/drivers/`, `firmware/VERSION`, `src/cw/`, `src/koch/`, `src/sidetone/`, `sending.c`, `Tests/fakes/` or `Tests/qa/` except the new QA model `qa_portable_model.h`. Production changes only in the files of 28.4. |

Code review against 28.3 to 28.6:

- `callsign_portable_make()` follows the RNG order of 28.3: the portable pick of 4, the form pick of 4 (0 prefix,
  1 and 2 suffix, 3 both), the home callsign, the other prefix (D-T179), the suffix pick of 4 or 5 (D-T185 R1). The
  join uses the returned prefix length (R2, +1 B xdata, allowed). The writes stay inside 15 bytes: the home callsign
  ends at most at `text[10]`, the joined text at most at `text[14]`.
- With the flag clear, `training_poll()` calls `callsign_make(training_free_count, ...)` as before, and
  `callsign_make()` keeps its output and RNG order (AC-T93; the QA golden at `c070856` is byte-identical over 600
  `Off` sessions).
- `screen_slot_x()` keeps the old formula for n <= 8 and gives the table of D-T181 for n = 9 to 14 with 8-bit
  arithmetic and no library helper.
- `free_training.c`: the `Portable` rows, the field remap, the focus places, the message by the `Portable` value
  (C-26) and the flag in the start count match 28.6 and `ui-ux.md` 5.23.

QA findings, all accepted with no action:

| Severity | Finding | Outcome |
| --- | --- | --- |
| Low | Out of the contract, with counts below 18, `callsign_make()` can return a length above `strlen()`. | Behavior of section 23, out of the contract; the writes stay in bounds (Q-C4). No action. |
| Low | `callsign_home` starts at 0, so before the first `callsign_make()`, `callsign_is_possible()` leaves out `UR`. | No result changes (D-T186, the exhaustive QA check). |
| Info | The 16-bit RNG fails a 4-sigma bound over 80 000 calls from one seed with no mixing. | `util/rng.c` is out of scope. The share tests of AC-T95 use several seeds, as on the device, where button times mix the state. No action. |
| Info | The literal M75 is an equivalent mutant with the real prefix list; the variant M75a is killed. | Accepted, as D-T104 (3). |

Open, not blocking:

- DC-T19, DC-T20 and DC-T21, and the LCD transfer time at the narrow pitch, are unverified until the user tests on
  the device. The item line writes the same pages 3 and 4 as before, so the transfer size does not change.
- `callsign.c` has 5 B left below the user limit of 1024 B (R-T37: a later change of `callsign.c` goes to the user
  first).
- `firmware/VERSION` stays 0.2.0 until the user decides (D-T176).
- W15 can start. Its brief is 28.9, with the additions below.

W15 additions to 28.9:

- The user manual and the quick guide: the `Portable` row on the Callsigns screen (row 3) and on the Vary Speed
  screen (row 6, `-` with `Random`); default `Off`, kept until a power-off; with `On`, about 1 in 4 callsigns get a
  form, prefix only, suffix only and both at 1:2:1, the five suffixes equally often, the portable prefix never the
  prefix of the home callsign; `/QRP` only from L35 with `Learned`; the message `No slash learned yet` /
  `Use Full or reach L34` and its three ways out (`Full`, L34, `Portable` `Off`); items of 9 to 14 characters use a
  narrower spacing; with `Off`, sessions are as before.
- `GLOSSARY.md`: home callsign, portable prefix, portable suffix, portable callsign, portable form; the `Callsign`
  entry names the portable forms.
- The release notes wait for the version answer of the user (D-T176). With 0.2.0, the feature goes into the existing
  0.2.0 text.
- Describe the behavior only. Make no claim about device tests.
