# Agent notes

Agent-maintained project instructions. `AGENTS.md` holds the user rules. If the two differ, `AGENTS.md` wins.

## Firmware notes

### Internal RAM placement

Source: `references/internal/sidetone_spec.md` sections 6.2, 9 and 14.

- The linker gives all internal RAM that data does not use to the stack. So the message "No spare internal RAM
  space left" does not mean that data fills the RAM. Read `firmware/build/putikeeg_cw_trainer.mem`: it shows the
  stack start and the free stack bytes.
- Stack depth is the real limit on internal RAM. Each change reports a stack estimate from the generated `.asm`:
  the deepest main-loop call chain plus the largest interrupt frame. Interrupts at the same priority level do not
  nest, so only the largest frame counts. Keep a margin of at least 64 bytes.
- `MEM_DATA` (`__data`): small state that an interrupt reads on every call.
- `MEM_BIT` (`__bit`): flags shared with an interrupt. One bit instruction is atomic. An SDCC `bool` is a full
  `__data` byte, so do not use `bool` for these flags.
- `MEM_XDATA`: tables, and state that only the main loop uses. This includes main-loop `bool` flags and work
  variables of long calculations.
- `MEM_CODE`: constant tables.

### Interrupt service routines

Source: `references/internal/sidetone_spec.md` sections 9 and 21, `references/internal/keyer_spec.md` section 3.1
(decision D-K1), `references/internal/training_spec.md` section 3.1 (decision D-T1).

- An interrupt calls only functions of its own file. The firmware compiles with `--norestartseqatomics`. With
  SDCC 4.6.0, an interrupt that calls a function of another file still gets the `sdcc_atomic_maybe_rollback`
  epilogue, and the link fails. Only `architector` changes this layout.
- A service of another module comes into the ISR file through a header. The header defines the service as a
  `static` function. Only the ISR file includes it on the target, so the service is a function of that file.
  Example: `firmware/inc/cw/keyer_service.h` defines `static void keyer_service(void)`, and only
  `firmware/src/sidetone/sidetone.c` includes it, at the end of the file, before the Timer 0 ISR.
  `firmware/inc/cw/player_service.h` defines `static void player_service(void)` in the same way. The ISR body is
  `keyer_service(); player_service(); sidetone_service();` in this order.
- Every file that includes such a header calls its `static` function. Otherwise GCC reports an unused function,
  and `-Werror` stops the host build. Host tests include the header directly.
- The ISR reads and writes the state that it shares with the main loop directly. That is a memory access, not a
  call. Example: `firmware/src/cw/keyer.c` defines the shared keyer state, and `firmware/inc/cw/keyer_shared.h`
  declares it `extern`.
  `firmware/src/sidetone/sidetone.c` defines `sidetone_ramp_calls`, and `firmware/inc/sidetone/sidetone_shared.h`
  declares it. The keyer and the player read it as their early release (`sidetone_spec.md` D-RM3).
- `sidetone_timer0_isr` has exactly three calls: `lcall _keyer_service`, `lcall _player_service` and
  `lcall _sidetone_service`, in this order. `firmware/tools/check_asm.sh` rule R6 checks the call list and the leaf
  services, and rule R7 rejects every `sdcc_atomic` symbol. If the build shows an `sdcc_atomic` symbol or another
  call in this ISR, stop and report it to `architector`.
- At most one of the keyer and the CW player is enabled at a time. Both write the sidetone request bit.
- A function that an interrupt calls uses `#pragma nooverlay`. It calls no other function and no library
  arithmetic helper (`__mulint`, `__divulong` and others), because the main loop uses them too.
- No source uses `<stdatomic.h>` or C11 atomics.
- `P_SW2.EAXFR` stays set after init. No code clears it. An interrupt never reads, saves or restores `P_SW2`.

### Pre-commit hooks

`.pre-commit-config.yaml` runs `reuse lint-file` and `clang-format` on each commit. Before you report a change as
done, run `pre-commit run --files <changed files>`. Each new source file starts with the SPDX lines.

## Documents

Project documents in `references/internal/`:

| Document | Content |
| --- | --- |
| `components_and_wiring.md` | Board revision, components, pins, audio routes, backlight circuit, measurements. |
| `menu_subsystem_spec.md` | Menu, settings, EEPROM and button contract. `Ramp` setting, settings layout version 3, CW scrolling and Ramp preview hooks (section 18). Settings layout version 4 and the `Settings > Training` node (section 19). Training flags in byte 14, CRC in byte 15. The CRC position follows the record version. Migration of versions 1-3, attempt ids 13 and 14, test vectors. `TX Char Marker` setting: id 15 in bit 2 of byte 14, inverted storage, no layout version change, test vectors (section 20). |
| `ui-ux.md` | UI/UX decision record: display, buttons, long presses, Tone preview, Free Input screen, keyer from the user's view. `Paddle` setting, `Prosigns` setting (section 5.10, UX-38). Training modes: Receiving, Sending and session end screens, group keyboard, tap mode, delays and layout constants (sections 5.11-5.15, 6.8-6.10, 9.4, UX-39 to UX-50). Four-button Receiving keyboard, tap `enter` and long `enter` (UX-51). Sending retry screen and pause limit in a word (UX-52). Level selection: start screen, level selector, earned level in the main menu (section 5.16, UX-53 to UX-57). Start screen with a big level description and the Sending code, end screen with score and result only, redraw rule (UX-65 to UX-70). Receiving answer state after the third wrong attempt: it waits for an `enter` tap, a long `enter` replays the answer (UX-64). `Ramp` setting, CW list scroll and Ramp preview (UX-71 to UX-73, sections 5.3, 5.5, 6.5, 9.6). `Settings > Training` list, unlimited attempts with the `Try <N>` status, and the long `next` skip with the `Skipped` results (UX-74 to UX-78, sections 5.19, 5.20, 9.7). `TX Char Marker` setting and the Sending bar (UX-79 to UX-81, sections 5.13.5, 5.19, 9.8). Free Training and the Callsigns program (UX-83 to UX-91, sections 5.21, 9.9). Main menu order with `Free Training` in row 3, and the Free Training list. Configuration screen with `Mode`, `Chars` (`Learned L<n>` or `Full`) and `Start`. The "no digit learned" message. The `Callsigns` session header and the free end screen with the score only. Redraw budget, V-216 to V-234, D-55 to D-59. Device checks. Free Training list with two items, and the Vary Speed program (UX-92 to UX-100, section 5.22): configuration rows `Mode`, `Chars`, `Content Type`, `Length` and `Vary Length`, the `-` rows, the `Content Type` exception of the fit rule (UX-95), the message in rows 4 and 5, the header with `Vary Speed` and the item speed pair, the redraw budget, V-235 to V-254, D-60 to D-64. The speed band of Vary Speed sessions (UX-101 to UX-105, section 5.22.9): the item speed pair `<w>/<e> WPM` under the item in inverted video, in Receiving row 5 and Sending row 6, shown in every session state but not on the free end screen. The Sending answer code stays in row 5 (UX-104). The redraw budget and page transfers, the contract facts C-14 to C-22, V-255 to V-264 (section 9.11), D-65 to D-68, question Q-18 (ruled by `training_spec.md` D-T148). The default `Length` of Vary Speed at a character level comes from the last word level below it (user decision 2026-11-13, `training_spec.md` D-T155, U-59): section 5.22.2, V-243, V-265 (section 9.12). Portable callsigns in Free Training (UX-106 to UX-111, section 5.23): the item line for 9 to 14 characters (pitch 14, 13, 11, 10, 9, 9, x 2 to 126), the `Portable` row (`Off`, `On`) in row 3 of Callsigns and row 6 of Vary Speed, the focus places, the "No slash learned" message by the `Portable` value, the redraw budget, the session screens with no change, the contract facts C-23 to C-28, V-266 to V-281 and the changed vectors (section 9.13), D-69 to D-71, questions Q-19 and Q-20 (ruled by `training_spec.md` D-T180 and D-T181). |
| `sidetone_spec.md` | Sidetone contract: API, envelope, registers, memory, decisions. Ramp duration setting 4-12 ms: envelope position, `sidetone_set_ramp_ms()`, `sidetone_ramp_calls`, task split R0-R6, QA checks (section 24, D-RM1 to D-RM15; D-RM15 is in `menu_subsystem_spec.md` 18.2). |
| `training_spec.md` | Koch training modes Receiving and Sending. Three-call ISR (D-T1), CW player and timing extraction. RNG, Koch level model and the four-button group keyboard with tap `enter` and long `enter` (D-T27, D-T28). Progress record in EEPROM page 1. Session engine, menu wiring, memory budget, tasks T0-T11, D1, Q2. Sending retry screen and word-space error (D-T30, D-T31), tasks D2, T12, Q3, W3. Word pass rate 80 % (D-T33), tasks D3, T13, Q4, W4. Level selection: start screen, selector, replay rule, main menu level (D-T35 to D-T43), tasks D4, T14, Q5, W5. Receiving waits for `enter` after the third wrong attempt, long `enter` replays the answer (D-T44), tasks D5, T15, Q6, W6. Start screen with a big level description and the Sending code (D-T45 to D-T47). End screen with score and result only, where `enter` opens the start screen (`training_reopen_select()`). Shared code-mark helpers. Tasks D6, T16, Q7, W7. Player early release at the `Ramp` setting and the `timing.h` speed check (D-T51, section 17.7). Unlimited attempts per mode and the long `next` skip: `training_skip()`, `training_is_skipped()`, wrong counter stops at 255, Sending skip drops a half-keyed character, score and level logic unchanged (D-T52 to D-T60). Tasks D7, T17, Q8, W8 (section 17.8). `TX Char Marker` setting: the Sending bar shows in ITEM only with `On` and always under the failed character after an error (D-T63 to D-T65). Tasks D8, T18, Q9, W9 (section 17.9). With `Off`, the bar still shows under the first character of a word before the first accepted character of each attempt (D-T69, D-T70). Tasks D9, T19, Q10, W10 (section 17.10). Free Training and the Callsigns program (section 23, D-T73 to D-T104, gates G1 and G2 passed, final review `approved` in 23.13). The `Free Training` menu, and Mode and Chars of Callsigns in RAM only. The callsign generator and the prefix list that the user approved (gate G1, D-T99). Free sessions in the engine: `training_set_free()`, `TRAINING_OUTCOME_FREE`, 20 items, no progress write. The hand-off from `free_training.c` to the Receiving and Sending code. The shared `Start` band (`training_screen_draw_band()`) and the own row helper of `free_training.c`. Memory budget, test seams, tasks D10, T20, Q11, W11. UX items U-37 to U-44 closed by `ui-ux.md` 5.21. Free Training: the Vary Speed program (section 24, D-T105 to D-T128): `rng_fair_below()`, the engine Vary Speed shape (`training_set_vary_speed()`, `training_item_wpm()`), the item speed drawn at the start of the pause before each item, the Random words, the mode entries with the shape, the TX keyer restart in the pause, two programs in `free_training.c` (FT-12 to FT-20), the header speed pair, memory budget, AC-T68 to AC-T75, tasks D11, T21, Q12, W12, user question Q-T4. One random word builder `koch_make_word()` for Koch words and Vary Speed, and `rng_fair_below()` for every item pick: Koch items, callsigns, Vary Speed (section 25, D-T129 to D-T135, AC-T76 to AC-T81, tasks T22, Q13, user question Q-T5, answered in 25.8). The speed band under the item in Vary Speed sessions: scope, decisions D-T136 to D-T147, the UX task D12 (U-51 to U-58), memory budget, protected files, gate G3 rulings D-T148 to D-T152 (END and leave pages, clear ranges, band row form), the interface `training_screen_draw_speed_band()`, AC-T82 to AC-T87, tasks D12, G3, T23, Q14, W13, Q14 cases F24 to F32 and M42 to M52, rulings D-T153 (header first in the render functions) and D-T154 (whole-screen render exceptions, latent risk R-T31), final review `approved` in 26.11 (section 26). Vary Speed: the default `Length` at a character level comes from the last word level at or below it, clamped by `Max Word Length`, at least 3 (section 27, D-T155 to D-T160): `koch.h` unchanged, the length level found in `free_training.c` with `koch_kind()`, memory budget, test vectors AC-T88 to AC-T92, tasks D13 (U-59), T24, Q15, W14, cases F33 to F37 and M53 to M59, DC-T18, R-T32, final review `approved` in 27.9. `firmware/VERSION` stays 0.2.0. Portable callsigns in Free Training (section 28, D-T161 to D-T191, plan published 2026-11-16, gates G4 and G5 passed 2026-11-16, T25 done over the flash budget, rulings in 28.12: amended limits, reduction task T25b; T25b done, Q16 `approved`, final review `approved` in 28.13, W15 can start): portable prefix, suffix or both, 1 in 4 callsigns, forms 1:2:1, five suffixes at equal shares, the portable prefix never the home entry (D-T179), the `Portable` rows, the new module `callsign_portable.c` and `callsign_make_other_prefix()`, the 1024 B limit of `callsign.c` kept by default (D-T182), `TRAINING_ITEM_LEN_MAX` 14 and `PLAYER_TEXT_MAX` 14 with `KOCH_WORD_LEN_MAX` still 8, the flag `TRAINING_FREE_PORTABLE` of `training_set_free()`, the item line pitch for 9 to 14 characters (p 14, 13, 11, 10, 9, 9, D-T181), the message rule by the `Portable` value (D-T170, D-T180), memory budget, AC-T93 to AC-T102, tasks D14 (U-60 to U-65), G4, G5, T25, Q16, W15, cases F38 to F46 and M60 to M75, DC-T19 to DC-T21, R-T33 to R-T36, user questions Q-T6 to Q-T10 with the G4 answers (D-T178). |
| `keyer_spec.md` | Keyer, Free Input and long-press contract: ISR layout (D-K1), keyer behavior and timing, Morse table, P3.2 and P5.5 use, `Paddle` setting, memory, device checks DC-K1 to DC-K7. Prosign display setting (section 17): prosign codes, `morse_format()`, settings layout version 2, device checks DC-P1 to DC-P3. Early release at the `Ramp` setting (section 18). |
| `sidetone_pwm_envelope_research.md` | Sidetone research and the implemented design. |
| `sidetone_validation.md` | Sidetone device checks and measurement results. |
| `paddle_keyer_research.md` | Paddle input and iambic keyer guide. |
| `paddle_keyer_howtoimplement_research.md` | Iambic mode B notes. |

External context: `references/context/STC8H_datasheet.md` (STC8H family reference manual).
