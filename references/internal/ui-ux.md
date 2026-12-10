# UI/UX decision record

Scope: the whole device (one product, one display, one set of buttons). Owner: `ui-ux-embedded-designer`.
This file is the durable UI/UX contract. The implementation spec (`menu_subsystem_spec.md`, owned by `architector`)
refers to this file for all visual and interaction details.

Status of the content:

- **Fact**: comes from a repository source that is named in the text.
- **Decision**: binding for the implementation. Decisions marked "plan" come from the plan that the user approved.
  Decisions marked "UX" are made in this file.
- **Proposed**: needs approval from the user before anybody implements it.
- **Unverified**: an assumption that needs a check on the device. Host tests cannot prove it.

## 1. Scope

- Product: Putikeeg CW Trainer, board CW_MINI_V2.0D, custom firmware.
- UI scope in this version:
  - The menu tree, the Settings editor, the `Paddle` setting and the `Prosigns` setting (section 5.10). The `Ramp`
    setting and the scroll of the CW list (sections 5.3 and 5.5, UX-71, UX-72).
  - The Koch training modes Receiving and Sending (sections 5.11 to 5.15, 6.8 and 6.9): the header, the group
    keyboard, the result feedback, the transitions between items and the session end screen.
  - Level selection in Receiving and Sending (section 5.16): the start screen with the level selector and the level
    description, and the earned level in the main menu. The session end screen shows the result only and opens the
    start screen (section 5.15).
  - The Free Input mode (section 5.9) and the keyer for the three key types (section 6.7).
  - Long presses (section 6.6) and the other button input.
  - The Reset Statistics dialog. It sets the training level of every mode and speed back to level 1.
  - The live effect of contrast and backlight, and the Tone and Ramp previews (section 6.5).
  - The startup screen at power-on (section 5.17) and the `About` screen of the main menu (section 5.18), both with
    the firmware version.
  - The `Settings > Training` list (section 5.19): the attempt limit of each training mode, `Max Word Length`,
    `Show CW Code` and `TX Char Marker`. Unlimited attempts and the skip of an item with a long `next` (section 5.20,
    UX-74 to UX-78). The Sending bar with `TX Char Marker` (section 5.13.5, UX-79 to UX-82).
  - The `Free Training` menu and its program `Callsigns` (section 5.21, UX-83 to UX-91): the configuration screen,
    the session header and the free end screen. A free session never changes the learning progress.
  - The second Free Training program `Vary Speed` (section 5.22, UX-92 to UX-100). Each item has its own item speed.
    Its configuration screen has the rows `Mode`, `Chars`, `Content Type`, `Length` and `Vary Length`.
  - The speed band of Vary Speed sessions (section 5.22.9, UX-101 to UX-105): the speed pair of the item under the
    item, in inverted video.
  - Portable callsigns in Free Training (section 5.23, UX-106 to UX-111): the `Portable` row of the Callsigns and
    the Vary Speed screens, the "no slash learned" message, and the item line for items of 9 to 14 characters.
- Out of scope in this version: statistics other than the training levels, any sound other than the two previews,
  the keyer sidetone (Free Input and Sending) and the CW playback in Receiving. A level above the earned level
  cannot be selected (section 5.16).
- Users: amateur radio operators who learn or practise Morse code. They know the terms WPM, RX, TX, Iambic A/B and
  Farnsworth (effective) speed.
- Environment: a handheld device or a device on a desk, indoor light, viewing distance about 30-60 cm
  (unverified). Long practice sessions.
- Frequent tasks:
  - Most frequent, long practice: a Receiving or Sending session of 10 to 100 items, many sessions in a row.
  - Frequent: key text in Free Input and read the decoded result. Start a mode from the main menu.
  - Sometimes: change a speed, the key type, the tone or the ramp.
  - Rare: change contrast or backlight. Reset statistics.

## 2. Sources

| Source | What it gives |
| --- | --- |
| `references/internal/components_and_wiring.md` | Buttons, pins, display, paddle socket, backlight pin. |
| `firmware/inc/u8g2_fonts.h` (`u8g2_font_spleen5x8_mf`) | Font header bytes and glyph bitmaps (decoded, see section 3.3). |
| `firmware/drivers/u8g2_font_render/u8g2_font_render.c` in git commit `01c8e94` (not in the repository) | How the driver places a glyph relative to the `y` argument. |
| `firmware/inc/lcd/lcd_fb.h`, `firmware/inc/board/lcd_config.h` | 128 x 64 framebuffer, 8 pages of 8 rows, contrast range 0-63, default 0x20. |
| `references/context/STC8H_datasheet.md` | EEPROM sector erase about 4-6 ms, byte program about 30-40 us. Avoid EEPROM writes at low voltage. |
| `references/internal/sidetone_spec.md` (owner `architector`) | Sidetone API, rise and fall time from the `Ramp` setting (4-12 ms, `sidetone_set_ramp_ms()`), retune through silence, automatic route, menu hooks H1-H6 (section 10.3). |
| `references/internal/keyer_spec.md` (owner `architector`) | Keyer contract: filter, entry mask, state machine, events, timing formulas, Morse table, long-press events, P3.2 ownership. Section 17: the prosign display setting (decoder codes, `morse_format()`, flags bits 2-3, record layout version 2). It refers to sections 5.9, 5.10, 6.6 and 6.7 of this file. |
| `references/internal/paddle_keyer_research.md`, `paddle_keyer_howtoimplement_research.md` | Iambic A/B behaviour, squeeze release, entry mask, straight-key mode. |
| Plan "Koch training modes Receiving and Sending" (approved by the user, 2026-10) | User decisions for the training modes: session sizes, pass rule, level model, Koch order, word length, attempts, Receiving input, progress key, button order on the case. |
| Plan "Firmware version, startup screen and About item" (approved by the user, 2026-10-08) | User decisions: the startup screen mockup and its time. The plan gave 2 s. A later user decision (2026-10-08) changed it to 5 s. Any button skips it. The `About` item after `Settings` and its text rows. The version `0.1.0` comes from the build macro `FIRMWARE_VERSION` (file `firmware/VERSION`). |
| Plan "Receiving: wait for `enter` after the third wrong attempt" (approved by the user, 2026-10-15) | User decision UX-64: the answer state of Receiving waits for an `enter` tap, a long `enter` replays the answer, row 7 shows `Next` or `Finish` above `enter`. Sending keeps its timed answer. |
| Plan "Start screen with a big level description, and a split end screen" (approved by the user, 2026-10-15) | User decisions UX-65 to UX-70. The selector moves to row 1, and a label shows in row 2. The level description uses the 8 x 16 font in the place of the item line, at every level kind. In Sending, row 5 always shows the code of the new character. The end screen shows only the result. `enter` on the end screen opens the start screen at the preselected level. |
| Plan "Sidetone ramp duration setting" (approved by the user, 2026-10-16) | User decisions: a `Settings > CW` item sets the rise and fall time of the tone, 4 ms to 12 ms, step 1 ms, default 6 ms. The edit plays a preview, as the Tone edit does. The CW list gets an eighth item and scrolls with the rule of section 5.5. Facts: at 50 WPM a dit is 24 ms, so 12 ms is the largest ramp that fits. At 400 Hz the PWM loads a new level only once per carrier period (2.5 ms), so a 4 ms ramp has fewer than 2 level steps. |
| Plan "Unlimited attempts and word skip in the training modes" (approved by the user, 2026-11-02) | User decisions: a new `Settings > Training` section holds `RX Attempts`, `TX Attempts` (3 or unlimited, per mode), `Max Word Length` and `Show CW Code`. The last two move from `Settings` and keep their stored values. A long `next` skips the current item in Receiving and Sending, with any attempt setting. The skip ends the item as the third wrong attempt does. The score and the level logic do not change. `ui-ux-embedded-designer` chose the labels, the choice texts, the status texts and the skip screens (UX-74 to UX-78). |
| Plan "`TX Char Marker` setting for the Sending bar" (approved by the user, 2026-11-03) | User decisions: the label `TX Char Marker`, the choice texts `Off` and `On`, default `On`. It is the last item of `Settings > Training`, after `Show CW Code`. Sending only. With `Off`, the bar under the next character of a word item does not show while the user keys. A result with a wrong check (a wrong character, `Wrong: pause too long`, the third wrong attempt, a skip) always shows the bar under the failed character. A correct result and a character item show no bar. The setting is read once at the mode start. Storage: one bit that means "marker hidden", so 0 gives `On` (`menu_subsystem_spec.md` section 20). `ui-ux-embedded-designer` chose the choice order, the field width and the screens (UX-79 to UX-81). The user changed the Item rule of `Off` on 2026-11-04 (next row, UX-82). |
| User feedback on the device for `TX Char Marker` (2026-11-04) | Verbatim: "At least for me not really clear when I can start my retry of wrong sending, moving the char indicator to the first char was totally clear for me. I suggest to always show the indicator for the first char." User decision: with `Off`, Sending shows the bar under the first character of a word item while the user has keyed no character of the attempt (Item, nothing accepted yet). This covers the start of every word item and every retry after a wrong result. After the first correct character, the bar goes off for the rest of the attempt. `On`, the result rules, character items and Receiving do not change (UX-82). |
| User decisions of 2026-11-11 (grilling session, `training_spec.md` section 24, D-T105 to D-T125) | The Free Training program `Vary Speed`. Its place is under `Callsigns`. The decisions give the title, the rows, their values and defaults, and the `-` rows with Content Type `Callsigns`. They give the Length default and its reset at each Mode step. The "no digit learned" rule applies to Callsigns content only. The item speed is 5 WPM to the speed setting. The header shows `Vary Speed` and the item speed pair. The free end screen is that of Callsigns. `ui-ux-embedded-designer` chose the layout, the message place, the header columns and the `Content Type` pixels (UX-92 to UX-100). |
| User decision of 2026-11-13 (`training_spec.md` section 27, D-T155 to D-T157) | The default `Length` of the Vary Speed screen at a character level. It comes from the last word level at or below the level: for index 3g or 3g + 1 with g >= 1, the word level 3g - 1. `Max Word Length` still clamps it, and it is never below 3. Index 0 and 1 give 3. Word levels and the final word phase do not change. So only the character levels with index 15 to 61 (L16 to L62) change. Each `Mode` step and the first opening after a power-on still set `Length` (D-T108, R-T27). Cause: a user report. At TX level L31, a `Mode` step from `RX` to `TX` changed `Length` from 6 to 3. No layout, text, control or redraw rule changes (U-59, section 5.22.2, V-243, V-265). |
| User decisions of 2026-11-16 and the gate G4 answers of 2026-11-16 (`training_spec.md` section 28, D-T161 to D-T177) | Portable callsigns in Free Training: a portable prefix, a portable suffix or both, in about 1 in 4 callsigns. The forms come at 1:2:1 (Q-T7), and the five suffixes equally often (Q-T8). The portable prefix never equals the home prefix (Q-T9). A `Portable` row has the values `On` and `Off`, default `Off`, in RAM only. It is on the Callsigns screen, and on the Vary Speed screen for Content Type `Callsigns`. Items of 1 to 8 characters keep their pixels, longer items use a smaller pitch in x 2 to 126. With `On` and no `/` learned, the start is blocked with a message (Q-T6, option B). `ui-ux-embedded-designer` chose the pitch table, the row pixels, the message text and its rule (UX-106 to UX-111). |
| `references/internal/training_spec.md` (owner `architector`) | Interface contract of the training modes: Koch tables, level model, item generation, player, progress record, session engine. This file gives the visible and audible behaviour. If the two differ, report it to `architector`. |
| `firmware/inc/buttons/buttons.h` | Button events: press, repeat (`prev`, `next`), long (`menu/back`, `prev`, `next`, and `enter` in tap mode only, `training_spec.md` D-T28). There is no release event. In tap mode, the press event comes at the release. |
| `firmware/inc/cw/keyer.h`, `firmware/inc/cw/morse.h` | Keyer events (DIT and DAH at the end of a mark, CHAR_GAP, WORD_GAP, OVERFLOW). Prosign codes and `morse_format()` texts. |

## 3. Inventories

### 3.1 Controls (fact, unless marked)

| ID | Control | Pin | Behaviour | Notes |
| --- | --- | --- | --- | --- |
| C-1 | `next` button | P0.0 | Active low, no external pull-up. | Third of the four buttons from the left, between `prev` and `enter` (user fact 2026-10-06, below). |
| C-2 | `prev` button | P0.1 | Active low, no external pull-up. | Second of the four buttons from the left (user fact, below). |
| C-3 | `menu/back` button | P0.2 | Active low, no external pull-up. | Left button of the four (user fact, below). |
| C-4 | `enter` button | P3.2 | Active low. Shared with the tip of the paddle/key socket. | In the menu and in Receiving, a paddle dit contact or a straight key also presses `enter`. In Free Input and in the input states of Sending, the keyer owns the pin. The `enter` button then keys like the tip contact (sections 6.7 and 5.13). Inserting a plug can short the tip for a short time (unverified). Right button of the four, right of `next` (user fact 2026-10-06, below). In Receiving, a tap of `enter` or a short tip closure selects the right run, and a hold of 800 ms replays (section 6.8). |
| C-5 | Paddle ring | P5.5 | Dah contact (with `Paddle` = `Normal`). Active low, internal pull-up (plan). | The menu ignores it. Only the keyer in Free Input reads it. A mono plug shorts the ring to the sleeve (research Step 3). |
| C-6 | `on/off` button | none | Not read by the MCU (no pin in the wiring table). | Unverified: the effect of the button on the MCU power is not known. |
| C-7 | Volume potentiometer | analog | Not read by the MCU. Sets the sidetone loudness in the analog path (`components_and_wiring.md`). | The firmware has no volume control. At the lowest setting the previews can be silent. |

Button order (user facts 2026-10 and 2026-10-06, closes D-8): from left to right on the case, the buttons are
`menu/back`, `prev`, `next`, `enter`. So `prev` is left of `next`, and `enter` is right of `next`. The meaning
`prev` = up, left and decrease, and `next` = down, right and increase, agrees with the case. The four group labels of
the Receiving keyboard follow this order: one label above each button (section 5.12.1).

### 3.2 Outputs

| ID | Output | Budget | Notes |
| --- | --- | --- | --- |
| O-1 | LCD, 128 x 64, monochrome, probably ST7567 | 8 text rows x 25 columns with the 5 x 8 font | Contrast 0-63 (`lcd_set_contrast`), default 0x20 = 32. The full-screen transfer time is not measured yet. |
| O-2 | LCD backlight, Q6 switch driven from P0.3 (HIGH = on; HX4004A supply, Vout unverified) | Levels 0-10, duty = level x 10 % (plan) | Perceived brightness per level is unverified. |
| O-3 | Sidetone, PWM on P1.1 (speaker) or P1.2 (headphones) | One tone at a time, 400-1000 Hz. Rise and fall in the `Ramp` time: 4-12 ms, default 6 ms (UX-71). A tone change while sounding falls to silence, waits for the carrier update (at most 3 ms) and rises again: a dip of 2 x `Ramp` plus 1 to 3 ms, about 13-15 ms at 6 ms. | Uses: the Tone and Ramp previews (section 6.5), the keyer sidetone in Free Input and Sending (section 6.7), the CW playback in Receiving (section 5.12). The route is automatic. With the plug in (P1.0 LOW), the headphones play. Otherwise the speaker plays. A plug change takes effect at the next silence. Loudness comes from C-7. Facts from `sidetone_spec.md` sections 2, 6.3, 10.3. The sound at the ear is unverified (D-10 to D-14). |

### 3.3 Font facts (decoded from `u8g2_fonts.h`)

Header bytes of `u8g2_font_spleen5x8_mf`:

| Field | Value |
| --- | --- |
| Glyph count | 192 |
| Bounding box mode | 2 (monospace) |
| Bounding box | 5 x 8, x offset 0, y offset -1 |
| Ascent of `A`, descent of `g` | 6, -1 |
| Ascent and descent of `(` | 7, -1 |

Decoding every glyph with the same arithmetic as the driver gives:

- Every glyph is a full 5 x 8 bitmap with pitch 5. Ink is in cell columns 0-3. Column 4 is blank, except for
  `# & + T ^ ~`. Letters next to these glyphs can touch.
- Cell rows: capital letters and digits use rows 1-6. These glyphs also use row 0: `! " $ % & ' ( ) / ? [ \ ] b d f h k l t { | }`
  and the backtick. These glyphs also use row 7: `$ % ( ) , / ; Q [ \ ] _ g j p q y { | }`.
- **Driver offset (decision UX-18, user):** the driver computes the first glyph row as
  `y + bbx_height - glyph_height - glyph_y_offset` = `y + 1`. It does not use the bounding box y offset (-1). So a
  glyph drawn at `y` covers pixel rows `y + 1` to `y + 8`. The driver stays unchanged. The `gfx` module compensates:
  it draws at the row top minus the font y offset, so a text cell for row `r` is drawn at `y = 8r - 1`. The visible
  result is binding: cell row 0 is on pixel row `8r`.
- Use only ASCII 0x20-0x7E in UI strings (decision UX-11). The glyph search compares a `char` with a byte. A
  character above 0x7F depends on the signedness of `char`.

#### 3.3.1 Large font `u8g2_font_spleen8x16_mf` (`FONTS_ID_8X16`)

Decoded with `firmware/Tests/tools/gen_font_golden.py`, which uses the arithmetic of the C decoder
(`firmware/src/gfx/font_u8g2.c`: the glyph top is the bbox height plus the bbox y offset, minus the glyph height,
minus the glyph y offset). Facts of
the bitmap. Their look on the glass is unverified until D-26.

| Field | Value |
| --- | --- |
| Glyph count | 192 |
| Bounding box mode | 2 (monospace), pitch 8 for every glyph 0x20-0x7E |
| Bounding box | 8 x 15 (not 16), x offset 0, y offset -3. Rows from the cell top to the baseline: 12 |
| Ascent of `A`, descent of `g` | 10, -3 |

A glyph drawn with `gfx_draw_text()` at the cell top `y` uses these cell rows (`y + row`):

| Cell rows | Glyphs (0x21-0x7E) |
| --- | --- |
| 2-11 | Capitals except `Q`, digits, `! # % & < > ?` |
| 2-13 | `Q` (the tail ends in row 13) |
| 1-12 | `( ) / [ \ ] { } $ \|` |
| 5-9 | `+` |
| 5-8 | `=` |
| 7 | `-` |
| 10-11 | `.` |
| 10-12 | `,` |
| 14 | `_` |

- Cell rows 0 and 15 are blank for every glyph. Rows 12-15 are blank for every glyph of the Koch set except `Q`
  (rows 12-13) and `( ) / ,` (row 12).
- Ink is in cell columns 0-6. Column 7 is blank, except for `*` and `T`.
- A line of 16 cells fills the 128 px width with no margin. The training screens use at most 15 cells per line, so
  the margin columns x 0, 1 and 127 stay off (section 5.11). An item of 9 to 14 characters uses a pitch of 9 to
  14 px (UX-106), never less than the font pitch 8.

## 4. Global display conventions

### 4.1 Grid (decision UX-1)

- Text cell `(r, c)`, row `r` = 0..7, column `c` = 0..24: pixels `x = 2 + 5c` to `6 + 5c`, `y = 8r` to `8r + 7`.
- Margins: x 0-1 on the left, x 127 on the right (the blank glyph column at x 126 adds to it). Text never uses
  x 0, 1 or 127. Tests use these margin columns as font-independent probes.
- Row 0 is the title bar. Rows 1-7 are content. Every text row and its highlight stay inside one LCD page, so a
  cursor move changes the pixels of two pages and a value change changes the pixels of one page. In a list that
  scrolls (section 5.5), a cursor move also changes the pixels of page 0 (the `i/n` mark), and a window move
  changes the pixels of all pages 0-7.
- Exception: the item line of the training screens uses the 8 x 16 font in pixel positions, not on this grid. It
  fills pages 3 and 4 (section 5.11.2).
- Exception: the startup screen has no title bar, and its 8 x 16 line `CW Trainer` is in pixel positions. It fills
  pages 2 and 3 (section 5.17).
- Text never wraps. A string that is too long is cut at column 24. All strings in this file fit. A cut is a defect.
  The only exception is the decoded text in Free Input, which wraps per character (section 5.9).

### 4.2 Video modes (decision UX-2)

| Element | Pixel rows | x range | Video |
| --- | --- | --- | --- |
| Title bar | 0 to 7 (full 8 rows) | 0-127 | Inverted: background on, glyph ink off. |
| Normal row | `8r` to `8r+7` | 0-127 | Normal: background off, glyph ink on. |
| Highlight band | `8r+1` to `8r+7` (7 rows) | depends on the element | Inverted: background on, glyph ink off. |
| Gap line | `8r` | the x range of the highlight band (browse: 0-127, edit: `106 - 5 * fw` to 127, button: its band) | Off across the band, also where a glyph has ink in cell row 0. Outside a band, row `8r` is normal video and keeps its glyph ink (for example the label in edit mode). |

The gap line keeps a selected row 1 apart from the title bar. Inside a band, glyph ink in cell row 0 is off. So the
tops of `l`, `t` and `h` join the gap line. The letters stay readable on the mockup. The device check is D-1.

There is exactly one highlight band on a screen at a time. The highlight is the only focus indicator. Colour does
not exist on this display. The band is a shape, not a shade.

The header of the training screens (section 5.11.1) and the speed band of Vary Speed sessions (section 5.22.9,
UX-101) are inverted too. They are information areas, not highlight bands. They never show the focus.

### 4.3 Text rules

- Item labels, screen titles and choice values use Title Case: `Show CW Code`, `Iambic B`. Sentences in dialogs use
  sentence case: `Reset statistics?` (decision UX-10).
- Numbers: decimal, no leading zeros, no plus sign. A unit follows after one space: `600 Hz`, `32 WPM`.
- Values are right-aligned so that the last character is in column 22. Column 23 is always blank. Column 24 holds
  the submenu marker `>` or the edit marker `>` (section 5.4).

## 5. Screen types

### 5.1 Title bar

- Row 0, inverted, x 0-127, y 0-7.
- The title starts in column 0.
- Title of the main menu: `CW Trainer`. Title of a list: the path from Settings, joined with ` > `
  (`Settings`, `Settings > CW`, `Settings > Training`, `Settings > Display`). Title of a placeholder, dialog or message screen: the label
  of the item that opened it.
- Scroll position (section 5.5): when a list has more than 7 items, the title bar also shows `i/n` right-aligned
  so that its last character is in column 24 (`i` = 1-based cursor index, `n` = item count, no leading zeros). The
  `i/n` mark is inverted, as the title. The title is then cut so that at least one blank column stays before
  `i/n`: the title keeps at most `24 - len(i/n)` characters. In this version only CW has more than 7 items. Its
  title `Settings > CW` (13 characters) and `8/8` (3 characters) need 17 columns, so no title is cut. A cut title
  is a defect (section 4.1). V-32 and V-182 check it.
- Lists with 7 items or fewer show no `i/n` mark. Their title bar does not change.

### 5.2 List rows (browse mode)

```
    0         1         2
    0123456789012345678901234
0  |Settings > CW         1/8| title bar, inverted; `1/8` in columns 22-24 (section 5.1)
1  |Tone             600 Hz  | selected: highlight x 0-127, y 9-15
2  |Ramp               6 ms  |
3  |RX Speed         32 WPM  |
4  |RX Eff. Speed    32 WPM  |
5  |TX Speed         20 WPM  |
6  |TX Eff. Speed    20 WPM  |
7  |Key Type       Iambic B  |
```

This is the first window of the CW list (8 items, section 5.5). `Paddle` is item 8, below the window.

- Label in column 0.
- Value item: value right-aligned, last character in column 22.
- Submenu item: `>` in column 24, no value.
- Mode item: `Receiving` and `Sending` show the earned level `L<n>`, right-aligned, last character in column 22
  (section 5.16.6, UX-57). `Free Input`, `Callsigns`, `Vary Speed`, `About` and the action item: label only, no marker. The `>`
  marker means "opens a list" (UX-61). `Free Training` is a submenu item: it shows `>` (UX-83).
- Selected row: highlight band over x 0-127. The label, value and marker of that row are inverted.
- Rows below the last item are blank (all pixels off).

### 5.3 Labels, values and field widths (decision UX-3)

Each value item has a fixed field width `fw` = the length of its longest value text. The field does not move while
the value changes.

| Level | Label | Kind | Values shown | fw | Default (plan) |
| --- | --- | --- | --- | --- | --- |
| Main | `Receiving` | mode, read-only level | `L1` .. `L65535`: the earned level at `RX Speed` (section 5.16.6) | 6 | `L1` |
| Main | `Sending` | mode, read-only level | `L1` .. `L65535`: the earned level at `TX Speed` (section 5.16.6) | 6 | `L1` |
| Main | `Free Training` | submenu (section 5.21.1, UX-83) | - | - | - |
| Free Training | `Callsigns` | mode (section 5.21, UX-83) | - | - | - |
| Free Training | `Vary Speed` | mode (section 5.22, UX-92) | - | - | - |
| Main | `Free Input` | mode | - | - | - |
| Main | `Settings` | submenu | - | - | - |
| Main | `About` | info screen (section 5.18) | - | - | - |
| Settings | `CW` | submenu | - | - | - |
| Settings | `Training` | submenu (section 5.19, UX-74) | - | - | - |
| Settings | `Prosigns` | choice | `Punctuation`, `Prosign`, `Both` | 11 | `Both` (user) |
| Settings | `Display` | submenu | - | - | - |
| Settings | `Reset Statistics` | action | - | - | - |
| Training | `RX Attempts` | choice (UX-75) | `3`, `Unlimited` | 9 | `3` (user) |
| Training | `TX Attempts` | choice (UX-75) | `3`, `Unlimited` | 9 | `3` (user) |
| Training | `Max Word Length` | value | `4` .. `8`, step 1 | 1 | `5` |
| Training | `Show CW Code` | choice | `Off`, `On` | 3 | `On` |
| Training | `TX Char Marker` | choice (UX-79) | `On`, `Off` | 3 | `On` (user) |
| CW | `Tone` | value | `400 Hz` .. `1000 Hz`, step 10 | 7 | `600 Hz` |
| CW | `Ramp` | value | `4 ms` .. `12 ms`, step 1 | 5 | `6 ms` (user, UX-71) |
| CW | `RX Speed` | value | `5 WPM` .. `50 WPM`, step 1 | 6 | `32 WPM` |
| CW | `RX Eff. Speed` | value | `5 WPM` .. RX Speed, step 1 | 6 | = RX Speed |
| CW | `TX Speed` | value | `5 WPM` .. `50 WPM`, step 1 | 6 | `20 WPM` |
| CW | `TX Eff. Speed` | value | `5 WPM` .. TX Speed, step 1 | 6 | = TX Speed |
| CW | `Key Type` | choice | `Straight`, `Iambic A`, `Iambic B` | 8 | `Iambic B` |
| CW | `Paddle` | choice | `Normal`, `Reversed` | 8 | `Normal` |
| Display | `Backlight` | value | `Off` (level 0), `1` .. `10` | 3 | `8` |
| Display | `Contrast` | value | `0` .. `63`, step 1 | 2 | `32` |
| Vary Speed screen | `Mode` | choice (section 5.22.2, UX-93) | `RX`, `TX` | 2 | `RX` (user) |
| Vary Speed screen | `Chars` | choice (UX-86, UX-93) | `Learned L<n>`, `Full` | 14 | `Learned L<n>` (user) |
| Vary Speed screen | `Content Type` | choice (UX-93, UX-95) | `Random`, `Callsigns` | 9 | `Random` (user) |
| Vary Speed screen | `Length` | value (UX-93, UX-94) | `3` .. `8`, step 1. `-` with Content Type `Callsigns` | 1 | max(Koch word length of the length level, 3) of the Mode. At a character level, the length level is the last word level below it (user, `training_spec.md` D-T108, D-T155, section 5.22.2) |
| Vary Speed screen | `Vary Length` | choice (UX-93, UX-94) | `On`, `Off`. `-` with Content Type `Callsigns` | 3 | `On` (user) |
| Callsigns screen | `Portable` | choice (section 5.23.2, UX-107) | `Off`, `On` | 3 | `Off` (user, `training_spec.md` D-T166) |
| Vary Speed screen | `Portable` | choice (section 5.23.3, UX-108). `-` with Content Type `Random` | `Off`, `On` | 3 | `Off` (user) |

Order of the items in each list is the order in this table. Choice order (prev = towards the first entry, next =
towards the last entry) is the order in the "Values shown" column.

Fit rule: `len(label) <= 20 - fw`. This keeps one blank column between the label and the `<` edit marker. Every
row above passes. The main menu levels have no edit mode, but they pass too: `Receiving` uses 9 of 14 allowed. The tightest rows are `RX Attempts` and `TX Attempts` (11 of 11 allowed, UX-75), `RX Eff. Speed` and
`TX Eff. Speed` (13 of 14 allowed) and `Prosigns` (8 of 9 allowed). `Paddle` uses 6 of 12 allowed. `Ramp` uses 4 of
15 allowed. `Max Word Length` uses 15 of 19, `Show CW Code` 12 of 17 and `TX Char Marker` 14 of 17 in the Training
list.

The Vary Speed screen rows are rows of a mode screen, not a list (section 5.22.2). The Callsigns screen rows
`Mode` and `Chars` are in section 5.21.2. Fit rule on the Vary Speed screen: `Mode` uses 4 of 18 allowed, `Chars` 5
of 6, `Length` 6 of 19, `Vary Length` 11 of 17 and `Portable` 8 of 17. `Portable` uses 8 of 17 on the Callsigns
screen too. `Content Type` (12 characters, fw 9) does not pass: 11 are
allowed. This is the only exception in the device. UX-95 gives this row the marker place of fw 8, so the label
keeps its blank column before `<` (12 of 12 allowed). The cost: in edit mode, `<` stands next to `Callsigns` with no
blank column (section 5.22.3). The label is a user decision (`training_spec.md` D-T124, Q-T4).

`TX Char Marker` (UX-79) lists `On` first. This is the opposite order of `Show CW Code` (`Off`, `On`). The default
is the first value, as for `RX Attempts` and `TX Attempts`. In edit mode, `On` shows only `>` and `Off` shows only
`<`, so the marker always shows the one direction that changes the value. `Char` is the short form of "character".
The label does not fit with the full word (19 > 17).

`Punctuation` (11 characters) is the longest value or choice text of the tree. The menu value text buffer holds it
and the NUL (12 bytes, `keyer_spec.md` decision D-P7). A longer value text in a later change needs a larger buffer
first.

`RX` = receive, `TX` = send (decision UX-3, decided by the user). The full words do not fit with the edit markers.

`Ramp` (UX-71) is the rise time and the fall time of the tone. One value sets both. The unit `ms` follows the
number after one space (section 4.3), in lower case, as the SI symbol. The value text has no leading zero:
`4 ms`, not `04 ms`. So the one-digit values have one blank column on the left inside the field.

### 5.4 Edit mode (decision UX-4)

```
    0         1         2
    0123456789012345678901234
0  |Settings > CW         4/8|
1  |Tone             600 Hz  |
2  |Ramp               6 ms  |
3  |RX Speed         32 WPM  |
4  |RX Eff. Speed  < 25 WPM >| edit: highlight x 76-127, y 33-39; label normal video
5  |TX Speed         20 WPM  |
6  |TX Eff. Speed    20 WPM  |
7  |Key Type       Iambic B  |
```

- The highlight moves from the whole row to the value field. The label goes back to normal video. This change of
  the highlight shape is the edit-mode marker.
- Field layout: value in columns `23 - fw` to 22 (right-aligned inside the field), `<` in column `21 - fw`,
  column `22 - fw` blank, column 23 blank, `>` in column 24.
- Highlight band: x from `106 - 5 * fw` to 127 (one pixel left of the `<` cell), y `8r + 1` to `8r + 7`.
  Examples (fw -> x): 1 -> 101, 2 -> 96, 3 -> 91, 5 -> 81, 6 -> 76, 7 -> 71, 8 -> 66, 11 -> 51.
- Condition for `<`: prev can change the value (value > its minimum, or not the first choice).
  Condition for `>`: next can change the value (value < its current maximum, or not the last choice).
  At a limit the marker cell is blank but stays inside the highlight.
- In browse mode both marker cells are blank and are not highlighted separately (the row highlight covers them).
- Exception: the `Content Type` row of the Vary Speed screen (UX-95, section 5.22.3). Its value field has fw 9, but
  its markers and its band use fw 8: `<` in column 13, band x 66-127.

Examples at the limits:

```
1  |Tone          < 1000 Hz  |   at the maximum: no '>'
1  |Backlight           Off >|   at the minimum: no '<'
4  |RX Eff. Speed  < 32 WPM  |   RX Speed is 32: the effective maximum is reached, no '>'
```

`Ramp` in edit mode (fw 5: `<` in column 16, field columns 18-22, band x 81-127, row 2: y 17-23):

```
    0         1         2
    0123456789012345678901234
2  |Ramp            <  6 ms >|   the default; '6 ms' in columns 19-22, column 18 blank
2  |Ramp               4 ms >|   at the minimum: no '<' (cell 16 blank inside the band)
2  |Ramp            < 12 ms  |   at the maximum: no '>'; '12 ms' in columns 18-22
```

### 5.5 Scrolling (decision UX-5, UX-72)

Item counts in this version: main 6, Free Training 2, Settings 5, CW 8, Training 5, Display 2 (UX-74, UX-81,
UX-83, UX-92). Only CW has more than 7 items, so only CW scrolls (UX-72). The other lists show all items at once, with
no `i/n` mark: the main menu uses 6 rows, and row 7 stays blank. Settings and Training use 5 rows, and rows 6
and 7 stay blank. Free Training uses rows 1 and 2, and rows 3-7 stay blank. The rule applies
to every list with more than 7
items, also to a later one.

- The window shows 7 items in rows 1-7. There is no scroll bar. The title bar shows `i/n` (section 5.1).
- Notation: `n` = item count, `c` = cursor index (1 to `n`), `t` = index of the item in row 1 (the window top).
  Row `r` shows item `t + r - 1`. The cursor row is `c - t + 1`.
- Minimum movement: after each cursor change, if `c < t`, then `t = c`. If `c > t + 6`, then `t = c - 6`. Else `t`
  does not change. So the window moves only by the rows that keep the cursor inside it: one row per step.
- The same rule gives the wrap result (section 6.3): after a wrap to the last item the window shows the last 7
  items (`t = n - 6`). After a wrap to the first item it shows the first 7 items (`t = 1`).
- A list opens with `c = 1` and `t = 1` (section 6.1). Back in the parent list, the cursor and the window of the
  parent are the same as before the child opened. In this version no parent list scrolls, so its `t` is always 1.
- `c` and `t` are 1-based in this file. The code keeps the 0-based index `t - 1` for each menu level in
  `menu_stack_tops[3]` (`menu_subsystem_spec.md` section 18.3).
- Edit mode, a value change and the effective-speed clamp never move the cursor, so they never move the window.
- Pages whose pixels change: a cursor step inside the window changes the pixels of page 0 (`i/n`), of the old
  cursor row and of the new cursor row. A window move changes the pixels of all pages 0-7: every content row shows
  another item.

CW list, item order (section 5.3): 1 `Tone`, 2 `Ramp`, 3 `RX Speed`, 4 `RX Eff. Speed`, 5 `TX Speed`,
6 `TX Eff. Speed`, 7 `Key Type`, 8 `Paddle`. With `n` = 8, `t` is 1 (first window) or 2 (last window). Both
windows show items 3-6, so each base speed and its effective speed are always on the screen together (UX-14).

First window, `t` = 1. Left: the list opens (`c` = 1). Right: after 6 `next` presses (`c` = 7), the window has not
moved yet:

```
    0         1         2                0         1         2
    0123456789012345678901234            0123456789012345678901234
0  |Settings > CW         1/8|       0  |Settings > CW         7/8|
1  |Tone             600 Hz  | sel   1  |Tone             600 Hz  |
2  |Ramp               6 ms  |       2  |Ramp               6 ms  |
3  |RX Speed         32 WPM  |       3  |RX Speed         32 WPM  |
4  |RX Eff. Speed    32 WPM  |       4  |RX Eff. Speed    32 WPM  |
5  |TX Speed         20 WPM  |       5  |TX Speed         20 WPM  |
6  |TX Eff. Speed    20 WPM  |       6  |TX Eff. Speed    20 WPM  |
7  |Key Type       Iambic B  |       7  |Key Type       Iambic B  | sel
```

Last window, `t` = 2. Left: one more `next` (`c` = 8). The window moves up by one row, and the cursor stays in row 7.
Right: then 6 `prev` presses (`c` = 2). The cursor is in row 1, and the window has not moved:

```
    0         1         2                0         1         2
    0123456789012345678901234            0123456789012345678901234
0  |Settings > CW         8/8|       0  |Settings > CW         2/8|
1  |Ramp               6 ms  |       1  |Ramp               6 ms  | sel
2  |RX Speed         32 WPM  |       2  |RX Speed         32 WPM  |
3  |RX Eff. Speed    32 WPM  |       3  |RX Eff. Speed    32 WPM  |
4  |TX Speed         20 WPM  |       4  |TX Speed         20 WPM  |
5  |TX Eff. Speed    20 WPM  |       5  |TX Eff. Speed    20 WPM  |
6  |Key Type       Iambic B  |       6  |Key Type       Iambic B  |
7  |Paddle           Normal  | sel   7  |Paddle           Normal  |
```

One more `prev` (`c` = 1) moves the window down by one row: the first window with `1/8` and `Tone` selected in
row 1 (the left screen of the first pair).

Wrap (a press event, never a repeat, section 6.3):

```
    0         1         2                0         1         2
    0123456789012345678901234            0123456789012345678901234
0  |Settings > CW         1/8|  prev 0  |Settings > CW         8/8|
1  |Tone             600 Hz  | sel   1  |Ramp               6 ms  |
2  |Ramp               6 ms  | ----> 2  |RX Speed         32 WPM  |
3  |RX Speed         32 WPM  |       3  |RX Eff. Speed    32 WPM  |
4  |RX Eff. Speed    32 WPM  | <---- 4  |TX Speed         20 WPM  |
5  |TX Speed         20 WPM  |  next 5  |TX Eff. Speed    20 WPM  |
6  |TX Eff. Speed    20 WPM  |       6  |Key Type       Iambic B  |
7  |Key Type       Iambic B  |       7  |Paddle           Normal  | sel
```

- `prev` on `Tone` (`1/8`, first window): the cursor goes to `Paddle`, the last window shows, `8/8`, `SEL(7)`.
- `next` on `Paddle` (`8/8`, last window): the cursor goes to `Tone`, the first window shows, `1/8`, `SEL(1)`.
- A held `next` from `Tone` stops on `Paddle` (`8/8`, last window). A held `prev` from `Paddle` stops on `Tone`
  (`1/8`, first window). A hold never wraps.

Step table for the CW list (`n` = 8). Every row is a press event unless it says repeat.

| Start `c`, `t` | Event | New `c`, `t` | Cursor row | Title mark | Pages whose pixels change |
| --- | --- | --- | --- | --- | --- |
| (list opens) | `enter` on `CW` in Settings | 1, 1 | 1 | `1/8` | 0-7 (new screen) |
| 1..6, 1 | `next` | `c + 1`, 1 | `c + 1` | `(c+1)/8` | 0, old row, new row |
| 7, 1 | `next` | 8, 2 | 7 | `8/8` | 0-7 |
| 2..7, 2 | `next` | `c + 1`, 2 | `c` | `(c+1)/8` | 0, old row, new row |
| 8, 2 | `next` | 1, 1 (wrap) | 1 | `1/8` | 0-7 |
| 8, 2 | `next` repeat | 8, 2 (no wrap) | 7 | `8/8` | none |
| 2..7, 1 | `prev` | `c - 1`, 1 | `c - 1` | `(c-1)/8` | 0, old row, new row |
| 3..8, 2 | `prev` | `c - 1`, 2 | `c - 2` | `(c-1)/8` | 0, old row, new row |
| 2, 2 | `prev` | 1, 1 | 1 | `1/8` | 0-7 |
| 1, 1 | `prev` | 8, 2 (wrap) | 7 | `8/8` | 0-7 |
| 1, 1 | `prev` repeat | 1, 1 (no wrap) | 1 | `1/8` | none |

### 5.6 Placeholder screen (decision plan + UX-6, UX-31)

No menu item opens a placeholder in this version: `Receiving` and `Sending` open the training modes (sections 5.11
to 5.15). The layout and rules below stay as the pattern for a later mode that is not ready.

```
0  |Receiving                | title bar, inverted
3  |        Not ready        | column 8
```

- Title: `Receiving` or `Sending`. Body: `Not ready` in row 3, column 8. All other rows blank.
- No highlight on the screen.
- Only a long `menu/back` works (section 6.1). A short press does nothing. The keyer is off: the tip acts as
  `enter`, and `enter` does nothing here.

### 5.7 Reset Statistics dialog (decision plan + UX-7)

```
0  |Reset Statistics         | title bar, inverted
3  |    Reset statistics?    | column 4
5  |        No    Yes        | No: columns 8-9, Yes: columns 14-16
```

- The focused button has a highlight band in row 5: `No` x 37-56 (cells 7-10), `Yes` x 67-91 (cells 13-17).
- The focus is on `No` each time the dialog opens.
- Centering rule for all body text: start column = floor((25 - length) / 2).

### 5.8 Message screen (decision UX-8)

Shown after `Yes` in the dialog:

```
0  |Reset Statistics         | title bar, inverted
3  |    Statistics reset     | column 4
5  |           OK            | columns 11-12, highlight x 52-71 (cells 10-13), always focused
```

Shown after a display recovery start (section 8.1):

```
0  |Display Defaults         | title bar, inverted
2  |  Default contrast and   | column 2
3  |  backlight are in use.  | column 2
5  |           OK            | columns 11-12, highlight x 52-71 (cells 10-13), always focused
```

Message screen rules: body text in rows 2-3 (one line: row 3), each line centered. `OK` in row 5, always focused.
`enter` or `menu/back` closes the screen. The same layout is used for any later one-button message (for example a
save error, see question Q-4).

If the reset is not stored (`stats_reset()` returns false, `training_spec.md` D-T11 and U-17), `Yes` in the
dialog shows the `Not saved` message of F-7:

```
0  |Settings                 | title bar, inverted
3  |        Not saved        | column 8
5  |           OK            | columns 11-12, highlight x 52-71 (cells 10-13), always focused
```

`enter` or `menu/back` closes it to the list that is open below it. After the reset, that is Settings with the
cursor on `Reset Statistics`. After a failed settings save (F-7), it is the main menu with the cursor on `Settings`.

### 5.9 Free Input screen (decision UX-25 to UX-30, UX-38)

Purpose: the user keys with the paddle or a straight key, hears the sidetone and reads the decoded text. The screen
shows only the text. It has no cursor, no status and no hint.

Keyed text: `CQ CQ DE UT2UBM UT2UBM K`, a delimiter, then `UR 5NN BT NAME VADIM BT QTH KY*V AR 73 SK`. `Prosigns` =
`Both` (the default):

```
    0         1         2
    0123456789012345678901234
0  |Free Input               | title bar, inverted (section 5.1)
1  |CQ CQ DE UT2UBM UT2UBM K | text, normal video
2  |-------------------------| delimiter: one 1 px line, y = 8r + 3, x 2-126 (not '-' glyphs)
3  |UR 5NN <BT/=> NAME VADIM | '<BT/=>' = prosign BT (Both). The word space after VADIM leaves column 24 blank
4  |<BT/=> QTH KY*V <AR/+> 73| '*' = unknown pattern, '<AR/+>' = AR. A full line: the next character wraps
5  |<SK>                     | '<SK>' = prosign SK (the same text for every value)
6  |                         |
7  |                         |
```

The same keyed text with the two other values (rows 3-5 only):

```
    0123456789012345678901234
3  |UR 5NN = NAME VADIM = QTH|   Punctuation
4  |KY*V + 73 <SK>           |

3  |UR 5NN <BT> NAME VADIM <B|   Prosign: the second <BT> splits at the line end
4  |T> QTH KY*V <AR> 73 <SK> |
```

The mockups are illustrative. Legibility on the glass is device check D-21. Legibility of the prosign texts is
device check D-25.

#### Layout

- Font: `FONTS_ID_5X8`, the UI font. The grid of section 4.1 applies: cell `(r, c)` is at `x = 2 + 5c`, `y = 8r`.
- Row 0: the title bar with `Free Input` (section 5.1). It does not change while the mode is open.
- Rows 1-7: the text area, 7 lines of 25 cells, normal video. No highlight, no cursor mark, no inverted cell.
- Letters are capitals. The decoder gives printable ASCII or the code of a prosign. The screen shows printable ASCII
  only (UX-11).
- The firmware draws each character straight into the framebuffer. There is no text buffer. After the mode ends,
  the text is gone.

#### Cursor

The cursor is the cell where the next character goes. It is not drawn. Its row is 1-7 and its column is 0-25.
Column 25 means "line full": the line has no free cell, but the next line does not exist yet.

Invariant: every cell at the cursor and after it, in the text area, is blank.

| Event | Rule |
| --- | --- |
| Mode start, clear | Cursor at row 1, column 0. |
| Character | If the column is 25, first go to a new line. Then draw the character at the cursor and add 1 to the column. |
| Word space | If the column is 0 or 25, do nothing. Else add 1 to the column. The cell stays blank. |
| New line | If the row is below 7, add 1 to the row. Else scroll. The column becomes 0. |
| Scroll | Move the content of rows 2-7 up to rows 1-6. Clear row 7. The cursor stays on row 7. The title bar does not move. |

Results of these rules:

- Wrap is per character. A word can break across two lines, for example `VAD` at the end of one line and `IM` at
  the start of the next. There is no word wrap.
- The wrap is lazy. A full line stays the last line until the next character comes. So the screen never scrolls to
  show an empty line, and a full row 7 stays on the screen while the user pauses.
- A line never starts with a space. A space at the end of a full line is dropped. The line break then acts as the
  word space.
- Two word spaces in a row cannot occur: the keyer gives one word-gap event per pause (`keyer_spec.md`).
- A text of more than one cell (`<SK>`, and the prosign texts of `Prosign` and `Both`, up to 6 cells) has no
  special rule. Each of its cells wraps like other text. Example: with the cursor in column 23, `<S` goes to
  columns 23-24 and `K>` starts the next line. A split in row 7 scrolls in the middle of the text. More examples:
  "Prosign texts" below.
- The text area keeps the last 7 lines, at most 175 cells.

#### Characters

When the character gap comes (section 6.7), the decoder turns the elements of one character into one text. Most
texts are one glyph. A prosign text has 1 to 6 cells (`keyer_spec.md` section 17.4.1).

| Pattern | Display | Decision |
| --- | --- | --- |
| A pattern in the Morse table | Its character: `A` to `Z`, `0` to `9` and the punctuation of the table. | plan |
| AR `.-.-.`, BT `-...-`, KN `-.--.`, AS `.-...` | The text that the `Prosigns` setting selects. See the next table. | UX-38, user |
| SK `...-.-` | `<SK>` for every value of `Prosigns`: four cells, the angle brackets included, no space inside. Each of the four characters follows the character rule, so `<SK>` can split across two lines like any word. | UX-28, user |
| A pattern that is not in the table, more than 6 elements, or a lost event | `*` (one cell) | UX-27, user |
| The 8-dit error sign | `*` | user |
| A character gap with no elements (for example after a clear) | Nothing. The cursor does not move. | UX-30 |

Prosign texts per value of `Prosigns` (decision UX-38, user). The four prosigns have the code of a punctuation mark:

| Prosign | Code | `Punctuation` | `Prosign` | `Both` (default) |
| --- | --- | --- | --- | --- |
| AR | `.-.-.` | `+` | `<AR>` | `<AR/+>` |
| BT | `-...-` | `=` | `<BT>` | `<BT/=>` |
| KN | `-.--.` | `(` | `<KN>` | `<KN/(>` |
| AS | `.-...` | `&` | `<AS>` | `<AS/&>` |
| SK | `...-.-` | `<SK>` | `<SK>` | `<SK>` |

- `Punctuation`: one cell, the mark only.
- `Prosign`: four cells, the name in angle brackets, as `<SK>`.
- `Both`: six cells: `<`, the name, `/`, the mark, `>`. No space inside.
- No other prosign has a text. A pattern that is not in the Morse table gives `*`.

Rules for the Morse table and the text (`keyer_spec.md` sections 6.10 and 17, owner `architector`):

- The decoder gives at least `A` to `Z`, `0` to `9` and `.` `,` `?` `/` `-`. It also gives the codes of AR and BT.
  With `Punctuation` and `Both`, AR and BT show the marks `+` and `=`. With `Prosign`, `+`, `=`, `(` and `&` never
  show, because no other code gives them. Other punctuation is the choice of `architector`.
- The decoder never gives a lowercase letter, a space, `*`, `<` or `>`. The glyph `*` means "unknown" and nothing
  else.
- In Free Input, `<` and `>` appear only as the brackets of a prosign text: `<SK>` in every value, and the texts of
  AR, BT, KN and AS in `Prosign` and `Both`. So a `<` always opens a prosign text and a `>` always closes it.
- `*` has no Morse code in the ITU table, so it never looks like a correct character. `*` uses cell columns 0-3
  and cell rows 1-6 only (section 3.3), so it does not touch its neighbours.

#### Prosign texts (decision UX-38)

Free Input row 1 for each value. Keyed: AR, BT, KN, AS, SK with a word gap after each of the first four:

```
    0123456789012345678901234
1  |+ = ( & <SK>             |   Punctuation
1  |<AR> <BT> <KN> <AS> <SK> |   Prosign
1  |<AR/+> <BT/=> <KN/(> <AS/|   Both: '<AS/&>' splits at the line end
2  |&> <SK>                  |
```

The same five prosigns with no word gap (the host test V-84):

```
    0123456789012345678901234
1  |+=(&<SK>                 |   Punctuation
1  |<AR><BT><KN><AS><SK>     |   Prosign
1  |<AR/+><BT/=><KN/(><AS/&><|   Both
2  |SK>                      |
```

A 6-cell text at a line end (`Both`, AR). Each cell wraps on its own (UX-26). Row 1 holds `E` letters up to the
cursor:

```
    0123456789012345678901234
1  |EEEEEEEEEEEEEEEEEEE<AR/+>|   cursor in column 19: the text fits, the column becomes 25 (line full)
1  |EEEEEEEEEEEEEEEEEEEEEE<AR|   cursor in column 22: '<AR' in columns 22-24
2  |/+>                      |                        '/+>' in row 2, columns 0-2
1  |EEEEEEEEEEEEEEEEEEEEEEE<A|   cursor in column 23: '<A' in columns 23-24
2  |R/+>                     |                        'R/+>' in row 2, columns 0-3
1  |EEEEEEEEEEEEEEEEEEEEEEEEE|   cursor in column 25 (line full): the whole text on row 2
2  |<AR/+>                   |
```

A split in row 7 scrolls in the middle of the text. Rows 1-6 hold `A` to `F` (25 each), row 7 holds 22 letters
`G`, then AR in `Both`:

```
    0123456789012345678901234
1  |BBBBBBBBBBBBBBBBBBBBBBBBB|
2  |CCCCCCCCCCCCCCCCCCCCCCCCC|
3  |DDDDDDDDDDDDDDDDDDDDDDDDD|
4  |EEEEEEEEEEEEEEEEEEEEEEEEE|
5  |FFFFFFFFFFFFFFFFFFFFFFFFF|
6  |GGGGGGGGGGGGGGGGGGGGGG<AR|   '<AR' is drawn in row 7, then the scroll moves it to row 6
7  |/+>                      |
```

How the user reads a prosign text:

- A `<` always opens a prosign text and the next `>` closes it. Everything between them is one prosign.
- In `Both`, the `/` inside the brackets separates the name and the mark. A keyed `/` (`-..-.`) is a one-cell
  character outside the brackets. Examples with no word gap: AR then a keyed `/` gives `<AR/+>/`. A keyed `/`
  then AR gives `/<AR/+>`.
- At a line end, a text can split. The part on the next line can then start with `/`, a letter, a mark or `>`.
  Examples: `/+>`, `R/+>`, `&>`. The closing `>` shows that the part belongs to the text above. This is the accepted cost of the per-character
  wrap (UX-26, UX-38).
- `(` (KN with `Punctuation` and `Both`) and `<` are both left brackets of 3 px width. Glyph facts below. D-25
  checks on the glass that the user tells them apart.

Glyph facts, decoded from `u8g2_font_spleen5x8_mf` with the driver arithmetic (section 3.3). They are facts of
the bitmap. Their look on the glass is unverified until D-25.

| Glyph | Cell columns | Cell rows | Shape |
| --- | --- | --- | --- |
| `<`, `>` | 1-3 | 1-6 (capital height) | A point at rows 3-4. |
| `(`, `)` | 1-3 | 0-7 (one row more above and below) | A straight vertical stroke at rows 2-5. |
| `/` | 0-3 | 0-7 | Taller than the capitals beside it. |
| `+` | 0-4 | 2-6 | The bar in row 4 uses column 4. |
| `&` | 0-4 | 0-6 | Ink in column 4 at rows 4 and 6. |
| `=` | 0-3 | 3 and 5 | Two bars. |

`>` has no ink in cell column 0, so `+>` and `&>` keep a 1 px blank column between the glyphs. No glyph pair inside a
prosign text touches. Pixel rendering of three `Both` texts (`#` = ink, 30 x 8 px, cell row 0 on top):

```
<AR/+>                           <KN/(>                           <AS/&>
..................#...........   ..................#....#......   ..................#...#.......
...#..##..###.....#.......#...   ...#.#..#.#..#....#...#...#...   ...#..##...###....#..#.#..#...
..#..#..#.#..#...#....#....#..   ..#..#..#.##.#...#...#.....#..   ..#..#..#.#......#...#.#...#..
.#...#..#.#..#...#....#.....#.   .#...###..##.#...#...#......#.   .#...#..#..##....#...##.....#.
.#...####.###...#...#####...#.   .#...#..#.#.##..#....#......#.   .#...####....#..#...#.#.#...#.
..#..#..#.#..#..#.....#....#..   ..#..#..#.#.##..#....#.....#..   ..#..#..#....#..#...#..#...#..
...#.#..#.#..#.#......#...#...   ...#.#..#.#..#.#......#...#...   ...#.#..#.###..#.....##.#.#...
...............#..............   ...............#.......#......   ...............#..............
```

#### Delimiter (long `next`, decision UX-29)

- If the column is not 0, go to a new line first (with a scroll on row 7). At the start position (row 1, column 0)
  the delimiter uses row 1.
- Draw one horizontal line in that row: pixel row `y = 8r + 3`, `x` = 2 to 126 (the 25 text cells). All other
  pixels of the row stay off. Margin pixels x 0, 1 and 127 stay off.
- Set the column to 25. The next character starts a new line under the delimiter. Until then the delimiter can be
  the last row, and no empty row shows under it.
- Two delimiters in a row give two lines on two rows.
- The delimiter does not change the decoder. A character in progress during the long press still shows, on the row
  after the delimiter.
- The line scrolls with the text, because it is part of the row.
- A continuous line is different from the `-` glyph: the glyph is short and has a gap at each cell edge.

#### Clear (long `prev`, decision UX-30)

- All pixels of rows 1-7 go off. The title bar stays and is not drawn again.
- The cursor goes to row 1, column 0.
- The elements of the character in progress are dropped. The next character starts from its first element.
- The keyer and the sidetone do not change. A tone that sounds while the user clears continues until the key opens.
- The device does not ask again before it clears. The 800 ms hold is the protection (UX-23).

### 5.10 `Prosigns` setting (decision UX-38)

Purpose: the user chooses how AR, BT, KN and AS show in Free Input (section 5.9). SK always shows as `<SK>`.

| Item | Value |
| --- | --- |
| Label | `Prosigns` (8 characters, fit rule 8 <= 9) |
| List and position | `Settings`, index 2: row 3, after `Training` and before `Display` (UX-74) |
| Kind | choice, field width 11 |
| Values in order | `Punctuation`, `Prosign`, `Both`. `prev` goes towards `Punctuation`, `next` towards `Both`. No wrap. |
| Default | `Both`. A record of the earlier firmware also gives `Both` (section 8, F-14). |
| Effect | At the next start of Free Input (section 6.7). No effect in the menu, no sound, no preview. |
| Save | The rule of section 7 (UX-15): on the exit from Settings, after an edit step. |

Settings list in browse mode, cursor on `Prosigns`, default values:

```
    0         1         2
    0123456789012345678901234
0  |Settings                 | title bar, inverted
1  |CW                      >|
2  |Training                >|
3  |Prosigns           Both  | selected: highlight x 0-127, y 25-31
4  |Display                 >|
5  |Reset Statistics         |
6  |                         | blank: the list has 5 items (UX-74)
7  |                         |
```

The value is right-aligned to column 22 in browse mode: `Both` in columns 19-22, `Prosign` in columns 16-22,
`Punctuation` in columns 12-22. Each value shows in full.

Edit mode (section 5.4) with fw 11: the value field is columns 12-22, `<` is in column 10, column 11 is blank, `>` is
in column 24. The highlight band is x 51-127, y 25-31. The label `Prosigns` (columns 0-7) stays in normal video.
Columns 8 and 9 stay blank.

```
    0         1         2
    0123456789012345678901234
3  |Prosigns  <        Both  |   Both (default, last value): only '<'
3  |Prosigns  <     Prosign >|   Prosign: both markers
3  |Prosigns    Punctuation >|   Punctuation (first value): only '>'
```

From `Both`, two `prev` presses reach `Punctuation`. A third `prev` changes nothing. `next` goes back.

### 5.11 Training screens: common layout (decision UX-39 to UX-41)

Receiving and Sending use the same frame. The user decisions of the plan (session sizes, pass rule, level model,
attempts) are in section 5.15 and in `training_spec.md`.

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L12         7/50| header, inverted (UX-39)
1  |       Try 2 of 3        | status line, normal video, centered
2  |                         | blank
3  |                         | item line: 8 x 16 font, cell top y = 24, pages 3 and 4 (UX-41)
4  |                         |
5  |                         | Sending: the code of the answer (section 5.13). Receiving: blank
6  |_____ _____ ____ ________| Receiving: four key bars at y = 55. Sending: blank
7  |A-K    L-V  W-6    7-<AR>| Receiving: group labels (section 5.12.1). Sending: keyed code (section 5.13)
```

| Area | Pixels | Font and video | Content |
| --- | --- | --- | --- |
| Header | y 0-7, x 0-127 | 5 x 8, inverted | Section 5.11.1. |
| Status line | row 1, y 8-15 | 5 x 8, normal | One text of section 5.14, centered: start column = floor((25 - length) / 2). With no text, the row is blank. |
| Item line | y 24-39 | 8 x 16, normal, plus the block and bar marks | Section 5.11.2. |
| Answer code | row 5, y 40-47 | marks (section 5.13) | Sending only. |
| Key bars | y 55, four segments: x 2-26, 30-54, 58-82, 87-126 | 1 px lines | Receiving only. One segment above each label field (section 5.12.1, UX-51). All other pixels of row 6 are off. |
| Bottom row | row 7, y 56-63 | 5 x 8, normal, or marks | Receiving: group labels. Sending: keyed code. |
| Speed band | Vary Speed sessions only. Receiving: row 5, y 40-47. Sending: row 6, y 48-55. | 5 x 8, inverted, gap line off | The speed pair of the item (section 5.22.9, UX-101). |

- Rows 2 and 6 hold no text. Each area stays inside its own LCD pages, so a status change dirties page 1 only, and an
  item change dirties pages 3 and 4 only. Exception: in a Vary Speed session, Sending row 6 holds the speed band
  (section 5.22.9).
- The training screens have no highlight band. The speed band of a Vary Speed session is an information area, not a
  highlight band (UX-101). In a Vary Speed session, Receiving row 5 holds the speed band, so it is not blank. Koch
  and Callsigns sessions do not change. The block mark (section 5.11.2) is the only focus mark. The start
  screen has one highlight band, on `Start` (section 5.16.1). The session end screen has one highlight band, on `OK`
  (section 5.15).
- The start screen uses the same frame in a different way (UX-65): the selector in row 1, a label in row 2, the
  level description in the item line place, and in Sending the code of the new character in row 5 (section 5.16.1).
- Pixels with x = 0, 1 and 127 are off in rows 1-7, as in Free Input. The key bars and the marks start at x 2.
- The mockups show the labels and the key bars on the 25-column grid. This is illustrative. The labels are placed in
  pixels (section 5.12.1).

#### 5.11.1 Header (decision UX-39)

| Field | Cells | Text |
| --- | --- | --- |
| Mode tag | 0-1 | `RX` in Receiving, `TX` in Sending (the abbreviations of UX-3). |
| Speed | from column 3, left-aligned, 3 to 5 cells | `<speed>/<effective speed>`: `RX Speed` and `RX Eff. Speed` in Receiving, `TX Speed` and `TX Eff. Speed` in Sending. Both numbers always show, for example `20/20`. |
| Level | from column 9, left-aligned, 2 to 6 cells | `L` and the level number, no leading zeros. The level number is the level index plus 1, at most 65535 (`training_spec.md` D-T5). |
| Item | right-aligned, last character in column 24, 3 to 7 cells | `<i>/<n>`. `i` is the 1-based number of the current item. `n` is the item count of the session: 50 for characters, 10 to 100 for words. No leading zeros. |

Examples:

```
    0123456789012345678901234
0  |RX 32/32 L1          1/50|   first session at the default RX speeds
0  |TX 5/5   L12         7/50|   the speed field is 3 cells wide, the level stays in column 9
0  |RX 50/50 L65535   100/100|   worst case: 25 cells, columns 15-17 stay blank
```

- The worst case `RX 50/50 L65535   100/100` fills all 25 columns. At least 3 blank cells (columns 15-17) stay
  between the level and the item. No short form is necessary.
- Video: inverted over x 0-127, y 0-7, the same as the title bar (UX-2). The header takes the place of the title.
- The tag, the speeds and the level do not change during a session. The item number changes at the start of the
  blank moment between two items (section 5.14). The rule: in a gap (the start pause or a blank moment), the header
  shows the number of the next item. At other times it shows the number of the item on the screen. So the start pause shows `1/<n>`.
  The session end screen keeps the header of the session that ended, with `i` = `n` (section 5.15). It has no
  selector, so this header never changes on the end screen.
- Start screen (UX-53, section 5.16.1): the level field shows the selected level, and the item field shows `1/<n>`
  with `n` = the item count of the selected level. This is the header of the start pause of that level. So the
  session start does not change the header.
- The move from the end screen to the start screen changes the header from the session that ended to the
  preselected level (UX-69).

#### 5.11.2 Item line (decision UX-41)

Font: `FONTS_ID_8X16` (section 3.3.1), cell top `TRAINING_ITEM_Y` = 24. Glyph ink is in y 25-38, capitals in y 26-35.

Position of the text:

- Character item: one character text of `m` cells (1, 4 or 6, by the `Prosigns` setting). Its x is `64 - 4m`:
  60 for `K`, 48 for `<SK>` or `<AR>`, 40 for `<AR/+>`. The text is centered.
- Word item of `n` characters (2 to 8): every character is one cell (UX-48). Character `k` (0-based) is at
  `x = 68 - 8n + 16k`. One blank cell separates two characters, and the word is centered.

| n | x of the characters |
| --- | --- |
| 1 | 60 |
| 2 | 52, 68 |
| 3 | 44, 60, 76 |
| 4 | 36, 52, 68, 84 |
| 5 | 28, 44, 60, 76, 92 |
| 6 | 20, 36, 52, 68, 84, 100 |
| 7 | 12, 28, 44, 60, 76, 92, 108 |
| 8 | 4, 20, 36, 52, 68, 84, 100, 116 |

Word item of 9 to 14 characters (a portable callsign of Free Training only): slot `k` is at `x = x0 + p k`, with the
pitch `p` and `x0` of section 5.23.1 (UX-106). `p` is 14, 13, 11, 10, 9 or 9 for n = 9 to 14. The block and the
bar stay under each slot at its x. The items of 1 to 8 characters do not change.

Marks (all on pixels, normal video):

| Mark | Pixels | Meaning |
| --- | --- | --- |
| Block | x to x + 6, y 26-39 (7 x 14 px) | Receiving: the slot that the next pick fills. |
| Bar | x to x + 6, y 38-39 (7 x 2 px) | Receiving: an empty slot that is not the next one. Sending: the character that the user keys next, in a word item only. With `TX Char Marker` = `Off`, Sending shows the bar in Item only under the first character, before the first correct character of the attempt. It also shows in a result with a wrong check, under the failed character (section 5.13.5, UX-80, UX-82). |

- `x` is the slot x of the table above (60 for a character item).
- The bar is under the glyph rows. Only the tail of `Q` (y 37) is next to it. D-26 checks that `Q` stays readable.
- All other pixels of y 24-39 are off.
- The start screen uses this place for the level description (section 5.16.3, UX-66). The font and the cell top
  y 24 are the same. The text has no block and no bar.

### 5.12 Receiving screen (decision UX-42 to UX-44, UX-48, UX-51, UX-64)

Purpose: the device plays an item in CW. The user picks the characters with the four buttons. The device checks
the answer.

Character session, all 43 characters learned, `Prosigns` = `Both`, before the first pick. The item is AR:

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L62        12/50| header, inverted
1  |                         | status: blank in the first attempt
2  |                         |
3  |            #            | item line: block at x 60 (the slot of the answer)
4  |            #            |
5  |                         |
6  |_____ _____ ____ ________| four key bars, y 55
7  |A-K    L-V  W-6    7-<AR>| labels: menu/back, prev, next, enter
```

The same item after `enter` (into `7-<AR>`), then after `enter` again (into `<SK><AR>`):

```
7  |789    .,? /<BT> <SK><AR>|   'enter' narrows to SK and AR
7  |<SK>  <AR>               |   two runs of one character: 'prev' picks AR, the slot shows <AR/+>
```

Exact label x (the mockups above are on the grid and are illustrative):

| Screen | `menu/back` | `prev` | `next` | `enter` |
| --- | --- | --- | --- | --- |
| Whole set | `A-K` at x 2 | `L-V` at x 35 | `W-6` at x 63 | `7-<AR>` at x 97 |
| After `enter` | `789` at x 2 | `.,?` at x 35 | `/<BT>` at x 58 | `<SK><AR>` at x 87 |
| After `enter`, `enter` | `<SK>` at x 2 | `<AR>` at x 32 | blank | blank |

Word session, 5 characters, two picks done (`K`, `M`):

```
    0         1         2
    0123456789012345678901234
3  |    K  M  #  _  _        |   K at x 28, M at x 44, block at x 60, bars at x 76 and 92 (illustrative)
4  |                         |
```

The mockups are illustrative. The item line is in pixels, not on the 25-column grid.

#### 5.12.1 Group keyboard (decision UX-42, UX-51)

Keyboard set: the characters that the session can ask for, in keyboard order: `A` to `Z`, `0` to `9`, `.` `,` `?`
`/`, then BT, SK, AR (plan). A character session uses all learned characters. A word session uses the learned
characters without BT, SK and AR (UX-48).

Current group: a run of the keyboard set. At the start of each pick it is the whole set. The four buttons split the
current group into four runs, in keyboard order. Each run belongs to the button under it, from left to right
(user decision 2026-10-06, `training_spec.md` D-T27 and section 8):

- `c` = size of the current group. Integer division.
- Run `k` has `s_k = (c + 3 - k) / 4` characters: `k` = 0 for `menu/back`, 1 for `prev`, 2 for `next`, 3 for
  `enter`.
- The runs differ by at most 1 character. The larger runs are on the left. Empty runs are on the right.

| `c` | 2 | 3 | 4 | 5 | 9 | 13 | 16 | 17 | 40 | 43 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Runs | 1/1/0/0 | 1/1/1/0 | 1/1/1/1 | 2/1/1/1 | 3/2/2/2 | 4/3/3/3 | 4/4/4/4 | 5/4/4/4 | 10/10/10/10 | 11/11/11/10 |

A tap of a group button (tap mode: it acts at the release, section 6.8):

| Run size | Effect |
| --- | --- |
| 0 | Nothing: no change, no redraw. The label is blank. The key bar stays. |
| 1 | Pick: the character goes into the slot of the block. The current group becomes the whole set again. The pick that fills the last slot starts the check at once. |
| 2 or more | Narrow: the run becomes the current group. The labels change. |

Presses per pick (every character, every Koch prefix, script check below):

| Keyboard set | Presses per pick |
| --- | --- |
| 2 to 4 characters | 1. Every run holds at most one character. |
| 5 to 16 characters | 1 or 2, at most 2. |
| 17 to 43 characters | 2 or 3, at most 3. With 43 characters (11 -> 3 -> 1) and with the 40-character word keyboard (10 -> 3 -> 1), every pick takes exactly 3 presses. |

Empty runs: with 2 characters, `next` and `enter` select nothing. With 3 characters, `enter` selects nothing. From 4
characters on, every button has a run at the start of a pick.

Label fields in row 7 (y 56-63, 5 x 8 font, normal video). `n` = cells of the label. Integer division:

| Run | Button | Field (pixel x) | Width | Text x |
| --- | --- | --- | --- | --- |
| 0 | `menu/back` (left) | 2-26 | 5 cells | Left-aligned: x = 2. |
| 1 | `prev` | 30-54 | 5 cells | Centered: x = 30 + (5 * (5 - n)) / 2. |
| 2 | `next` | 58-82 | 5 cells | Centered: x = 58 + (5 * (5 - n)) / 2. |
| 3 | `enter` (right) | 87-126 | 8 cells | Right-aligned: x = 127 - 5n. The last cell ends at x 126. |

- Pixels x 27-29, 55-57 and 83-86 of row 7 stay off. With the blank glyph column, two labels have at least 4 blank
  pixels between their ink. Letters inside a label have 1.
- The key bar above each field has the x range of its field (section 5.11). The four bars show four keys, also when a
  label is blank or long.
- The positions are compile-time constants (`training_spec.md` LC-3). A label redraw writes row 7 only (LC-7). The
  key bars are drawn with the screen and do not change in a session.
- The `enter` field is wider: the prosigns are at the end of the keyboard order, so only the right run can hold two
  of them (`<BT><SK>`, `<SK><AR>`: 8 cells). The fields of the other three runs need at most 5 cells.

Label text of a character (UX-51): the text of `morse_format()` in `MORSE_STYLE_PUNCTUATION` when `Prosigns` =
`Punctuation`, else in `MORSE_STYLE_NAME`. A letter, a digit or a mark is itself. BT is `<BT>` or `=`, SK is
`<SK>`, AR is `<AR>` or `+`. In `Both`, a label shows the first text of `<AR/+>`: `<AR>`. No new style and no
label table (`training_spec.md` LC-4).

| Run | Label |
| --- | --- |
| Empty | Blank. |
| One character | Its label text: `K`, `.`, `<BT>`, `=`, `<SK>`, `<AR>`, `+`. |
| Two or more characters, and the label texts written one after the other fit the field | List: the texts with no separator: `KM`, `AEFIJ`, `/<BT>`, `<SK><AR>`, `<SK>+`, `Z059.,/`. |
| Two or more characters, and the list does not fit | Range: the text of the first character, `-`, the text of the last character: `A-K`, `4-/`, `7-<AR>`, `7-+`. |

- `-` is not in the keyboard set, so a `-` in a label always means a range.
- A range holds only the learned characters between its ends. For example, with 30 learned characters, `A-K` holds
  A, E, F, G, H, I, J and K: B, C and D are not learned yet. The user hears only learned characters, so the label
  is not misleading.
- The list limit is the field width. So the `enter` field can show a list of 6 to 8 characters while the other
  fields show ranges. Example, 28 learned characters: `A-J`, `K-Q`, `R-Y`, `Z059.,/`.
- A prosign label never splits and never loses its brackets: `<` and `>` always bound a prosign name, as in Free
  Input (UX-38).
- The item line, the answer and the status texts keep the full text of the `Prosigns` setting. So in `Both`, the
  label `<AR>` picks AR, and the slot shows `<AR/+>`.
- The `Prosigns` setting is read once at the mode start, as in Free Input (UX-38).

Fit check (task D1, script `label_check.py`, 2026-10-06): every Koch prefix of 2 to 43 learned characters, as a
character session and as a word session (word sets have at most the first 40 Koch characters), for all three
`Prosigns` values. Every range that the user can reach, at every depth. 12 096 labels checked. Result: pass.

| Field | Longest label | Cells |
| --- | --- | --- |
| `menu/back` | `AEFIJ` (17 learned) | 5 of 5 |
| `prev` | `KLMNO` (18 learned) | 5 of 5 |
| `next` | `PRSTU` (19 learned), `/<BT>` (41 or 43 learned) | 5 of 5 |
| `enter` | `<SK><AR>` (43), `<BT><SK>` (42), `3589.,?/` (32) | 8 of 8 |

Also checked: no label pixel at x 0, 1 or 127, at least 4 blank pixels between two labels, at most 3 selects per
pick (2 for 5 to 16 characters, 1 for 2 to 4), no prosign in a word set. The hard cases of `training_spec.md` LC-6:
`7-<AR>` is 6 of 8 cells in the `enter` field. `<SK><AR>` is a list of 8 of 8 cells, so the range `<SK>-<AR>` (9)
never shows. `<BT/=>` and `<AR/+>` (6) never show in a label. One row is enough: row 6 holds no label (LC-2).

Labels with all 43 characters (character session). `Prosign` and `Both` give the same labels. `Punctuation` differs
only where the table shows it in brackets:

| Group (taps from the whole set) | `menu/back` | `prev` | `next` | `enter` |
| --- | --- | --- | --- | --- |
| Whole set | `A-K` | `L-V` | `W-6` | `7-<AR>` (`7-+`) |
| `menu/back` | `ABC` | `DEF` | `GHI` | `JK` |
| `prev` | `LMN` | `OPQ` | `RST` | `UV` |
| `next` | `WXY` | `Z01` | `234` | `56` |
| `enter` | `789` | `.,?` | `/<BT>` (`/=`) | `<SK><AR>` (`<SK>+`) |
| `enter`, `next` | `/` | `<BT>` (`=`) | blank | blank |
| `enter`, `enter` | `<SK>` | `<AR>` (`+`) | blank | blank |

Labels of the word keyboard with 40 characters (word session, no prosign, the same for every `Prosigns` value):

| Group | `menu/back` | `prev` | `next` | `enter` |
| --- | --- | --- | --- | --- |
| Whole set | `A-J` | `K-T` | `U-3` | `4-/` |
| `menu/back` | `ABC` | `DEF` | `GH` | `IJ` |
| `prev` | `KLM` | `NOP` | `QR` | `ST` |
| `next` | `UVW` | `XYZ` | `01` | `23` |
| `enter` | `456` | `789` | `.,` | `?/` |

Prosign tail with 41 and 42 learned characters (character sessions):

| Learned, group | `menu/back` | `prev` | `next` | `enter` |
| --- | --- | --- | --- | --- |
| 41, whole set | `A-K` | `L-U` | `V-4` | `5-<BT>` (`5-=`) |
| 41, `enter` | `567` | `89.` | `,?` | `/<BT>` (`/=`) |
| 41, `enter`, `enter` | `/` | `<BT>` (`=`) | blank | blank |
| 42, whole set | `A-K` | `L-V` | `W-5` | `6-<SK>` |
| 42, `enter` | `678` | `9.,` | `?/` | `<BT><SK>` (`=<SK>`) |
| 42, `enter`, `enter` | `<BT>` (`=`) | `<SK>` | blank | blank |

#### 5.12.2 Item flow

States of a Receiving session. They follow the phases of the session engine (`training_spec.md` section 5.10).
Section 6.8 gives the button rules of each state.

| State (engine phase) | Screen | Sound | Ends when |
| --- | --- | --- | --- |
| Start screen (SELECT) | Section 5.16.1. Tap mode is off. | None | An `enter` press or a tip closure: the session starts at the selected level (start pause). A `menu/back` press: the main menu (section 5.16.4). |
| Start pause (GAP) | Item line blank, labels of the whole set, status blank, header `1/<n>` | None | `TRAINING_START_MS` (1000 ms) after the session start. Then Item. |
| Item, playing (ITEM) | Empty slots, block on the first slot, labels. Picks show at once. | The player plays the item at `RX Speed` and `RX Eff. Speed`, at the `Tone` pitch. | The player is idle: Item, waiting. The last slot filled: the check. A long `enter`: the playback starts again. |
| Item, waiting (ITEM) | Picks, block, bars, labels | None | The last slot filled: the check. A long `enter` (or a tip closure of 800 ms): replay, then Item, playing. A long `next`, also in Item, playing: Answer, waiting, after a skip (UX-78). |
| Result (RESULT) | Section 5.14 | Section 5.14 | Section 5.14. After the third wrong attempt, the state is Answer, waiting. A long `next` in a `Wrong` result: Answer, waiting, after a skip (UX-78). |
| Answer, waiting (RESULT, third wrong attempt or a skip, UX-64, UX-78) | Status `Wrong. The answer is:` (after a skip: `Skipped. The answer is:`), the answer in the item line, the key bars. Row 7 shows only `Next` in the `enter` field, or `Finish` on the last item (section 5.14). | At the start of the state, the answer plays once. A long `enter` plays it again. | An `enter` tap (or a short tip closure), also during the playback. Not the last item: the blank moment. Last item: End at once. No time limit. |
| Blank moment (GAP) | Section 5.14 | None | `TRAINING_RECEIVING_GAP_MS` (500 ms). Then Item with the next item. |
| End (END) | Section 5.15. Tap mode is off. | None | An `enter` press or a tip closure: the start screen at the preselected level (UX-69). A `menu/back` press: the main menu (section 5.15). |

Rules:

- The check comes at the pick that fills the last slot, at the release of the button. It compares the whole answer
  with the item. One check is one attempt. `RX Attempts` sets the attempts per item: 3 (plan), or no limit
  (section 5.20, UX-75, UX-76).
- Skip (UX-77, UX-78): a long `next` in Item or in a `Wrong` result ends the item at once. The screen then shows the
  answer state with the status `Skipped. The answer is:` (section 5.20.3).
- At the check, a running playback stops (the tone falls in the `Ramp` time). The player and the keyer are never on together.
- Retry (attempt 2 or 3): the slots become empty, the block goes to the first slot, the status shows `Try 2 of 3`
  or `Try 3 of 3`, and the item plays again. No start pause, no blank moment. With `RX Attempts` = `Unlimited`, the
  status is `Try <N>` (UX-76).
- Replay: a long `enter` (a hold of 800 ms) in Item plays the item again from its start. The replay starts at
  800 ms, while the button is still held. The release then does nothing. A running playback starts again from the
  start. The picks, the current group and the labels stay. Replays are free: they use no attempt and do not change
  the score. In the start pause, a `Correct` or `Wrong` result and the blank moment, a long `enter` does nothing.
  In Answer, waiting, a long `enter` plays the answer again (UX-64).
- Answer, waiting (UX-64): after the third wrong attempt, the answer stays on the screen with no time limit. The
  user reads it and can play it again. An `enter` tap continues. It acts at the release, as every tap in tap mode.
  A running playback stops (the tone falls in the `Ramp` time). The other taps, a long `prev` and a long `next` do nothing.
  A long `menu/back` exits. The answer state after a skip works in the same way (UX-78).
- An `enter` tap (released before 800 ms) in Item selects the right run (section 5.12.1). It never replays.
- In Receiving, the paddle tip is `enter` (C-4). A short closure of the dit lever or a straight key (opened before
  800 ms) is an `enter` tap: it selects the right run. A closure of 800 ms or longer is a long `enter`: it replays.
  In Answer, waiting, a short closure continues and a closure of 800 ms replays the answer (UX-64).
  The ring does nothing. The keyer is off and the paddle gives no tone.
- The `enter` press that opens Receiving from the menu shows the start screen and does nothing else. Only the start
  screen starts a session. The `enter` press (or tip closure) that starts it gives no event at its release. It also
  gives no event after 800 ms, because tap mode goes on after its press (section 6.2). So it never picks and never
  replays (`training_spec.md` 5.9).
- The `enter` press (or tip closure) on the end screen opens the start screen (UX-69). Tap mode stays off, and one
  press gives one event (section 6.2). So a held contact does not start a session from the start screen.

### 5.13 Sending screen (decision UX-45, UX-50, UX-52, UX-80, UX-82)

Purpose: the device shows an item. The user keys it with the paddle or a straight key. The device checks each
character at once. In a word item, it also checks the pause between two characters (UX-52).

Character session, `Show CW Code` = `On`, the user keyed `-.` (N) for the item K:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L12         7/50| header, inverted
1  |        Wrong: N         | status (section 5.14)
2  |                         |
3  |            K            | item line: K at x 60, no bar (character item)
4  |            K            |
5  |                         | blank (the answer code shows here after the 3rd wrong attempt)
6  |                         |
7  |-- -                     | keyed code: dash, dot (marks, illustrative)
```

Word session, 4 characters, the first two keyed correctly:

```
3  |      K  M  R  S         |   K at x 36, M at x 52, R at x 68, S at x 84 (illustrative)
4  |            ==           |   bar under R (x 68-74, y 38-39): the next character to key
```

The same word, attempt 1. The user keyed K and M, then paused too long (UX-52):

```
    0         1         2
    0123456789012345678901234
1  |  Wrong: pause too long  | status, column 2, for TRAINING_WRONG_MS (1200 ms)
3  |      K  M  R  S         |
4  |            ==           | the bar stays under R: the pause came before R
5  |                         | blank (after the 3rd attempt: the code of R here)
7  |-- --                    | row 7 unchanged: the marks of M, the last keyed character
```

The same word at the retry (1200 ms after the check). The screen looks like a fresh item, but the status keeps the
attempt number:

```
    0         1         2
    0123456789012345678901234
1  |       Try 2 of 3        | status
3  |      K  M  R  S         |
4  |      ==                 | bar back under K (D-T6)
5  |                         | blank
7  |                         | row 7 off (UX-52), with Show CW Code On and Off
```

#### 5.13.1 Item line and checks

- Start pause: for `TRAINING_START_MS` (1000 ms) after the session start, the item line is blank. Keyer events in
  this time are dropped (section 5.13.2). Then the first item appears.
- The item line shows the whole item (section 5.11.2). Prosign texts follow the `Prosigns` setting,
  read once at the mode start. A character item has no bar.
- Word item: the bar is under the character that the user keys next. A correct character moves the bar to the next
  character. The keyed characters keep their normal look. With `TX Char Marker` = `Off`, Item shows the bar under
  the first character only until the first correct character of the attempt. That character turns the bar off, and
  a later correct character does not change the item line (section 5.13.5, UX-80, UX-82). The bar rules in the rest of this
  section and in section 5.14 are for `On`. Section 5.13.5 gives the changes for `Off`.
- The check: at each CHAR_GAP event, the decoded character (`morse_decode()`) is compared with the expected
  character. The compare uses the character code, not the text. So `=` and `<BT/=>` are the same answer.
- A correct character that is not the last one: no status text, no delay. The bar moves on.
- The last character correct: the result `Correct` (section 5.14).
- A wrong character, also `*` (a pattern that is not in the table, the 8-dit error sign): the attempt ends. The
  result `Wrong` (section 5.14).
- Pause too long (word item only, UX-52): a WORD_GAP in Item counts when it ends the space right after a correct
  character that is not the last one of the item. It ends the attempt. The result is `Wrong: pause too long`
  (section 5.14). It uses an attempt, as a wrong character does. The bar stays under the next character: the pause came before it.
- Rule: a WORD_GAP in Item counts when it ends the space right after a correct character that is not the last one
  of the item. A WORD_GAP does nothing in these cases: a character item, and a word item before the first correct
  character of the attempt. It also does nothing in every state that is not Item (section 5.13.2), and after
  OVERFLOW (a lost event is a device fault, D-T16). In the result delay, the blank moment, or the next attempt
  before its first correct character, a WORD_GAP does nothing. At a low `TX Eff. Speed` the WORD_GAP can come late:
  5 units take about 2669 ms at 20 / 5.
- Retry (`training_spec.md` D-T6): the user keys the whole item again from its first character. The bar goes back
  to the first character, also with `TX Char Marker` = `Off` (UX-82). The bar move is the cue that the retry can
  start. This matches CW practice: after an
  error, the operator sends the word again. The retry
  screen is in sections 5.13.3 and 5.14.
- First-attempt correct: the item had no wrong character and no pause error.
- Attempts: `TX Attempts` sets them: 3 (plan), or no limit (UX-75). With no limit, each wrong check gives the
  `Wrong` result and a retry. The answer shows only after a skip (section 5.20).
- Skip (UX-77, UX-78): a long `next` in Item or in a `Wrong` result ends the item at once, with the result
  `Skipped` (section 5.20.4).

Pause limit (UX-52). After the last element, the space grows. At 5 Farnsworth units of `TX Eff. Speed`, the keyer
gives WORD_GAP (`KEYER_WORD_GAP_UNITS`, `keyer_spec.md` section 6.7). Free Input inserts a word space at the same
point. The limit counts from the end of the last element of a character to the start of the first element of the
next character. Examples, from the keyer table (4 ticks per ms):

| `TX Speed` / `TX Eff. Speed` | Normal space between characters | Pause limit |
| --- | --- | --- |
| 32 / 32 | 113 ms (3 units) | 188 ms |
| 20 / 20 | 180 ms | 300 ms |
| 13 / 13 | 277 ms | 461 ms |
| 5 / 5 | 720 ms | 1200 ms |
| 20 / 10 | 654 ms | 1090 ms |
| 20 / 5 | 1601 ms | 2669 ms |

The normal space between characters is 3 units. So the user has 2 units of margin before the limit. A user who needs
more time lowers `TX Eff. Speed`.

#### 5.13.2 Keyer events

| Event | In an input state (ITEM) | During the start pause, a result delay or the blank moment (GAP, RESULT) |
| --- | --- | --- |
| DIT, DAH | Builds the character. With `Show CW Code` = `On`, a mark appears in row 7. | Dropped. The character that it starts is dropped (next row). |
| CHAR_GAP | The check (section 5.13.1). If an element of this character was dropped, nothing: no check, no attempt. | Dropped. |
| WORD_GAP | Word item: a WORD_GAP in Item counts when it ends the space right after a correct character that is not the last one of the item. Then the attempt ends, result `Wrong: pause too long` (UX-52). Nothing in all other cases: a character item, a word item before the first correct character of the attempt, and after OVERFLOW (a lost event is a device fault, D-T16). | Dropped. |
| OVERFLOW | The character in progress is dropped: no check, no attempt, no status. | Dropped. |

- Dropped-character rule: when a DIT or DAH is dropped, the mode also drops every event up to and including the
  next CHAR_GAP. So a character that starts during a delay never counts, even after the delay ends. The user
  then keys it again.
- The keyer and its sidetone run during the delays. The user hears what they key, but it does not count.
- A lost event is a fault of the device, not of the user. So OVERFLOW never uses an attempt (F-11 for Sending).
- WORD_GAP comes once per space, after the CHAR_GAP of that space (`keyer_spec.md` 6.6). After OVERFLOW, a
  WORD_GAP never counts (`training_spec.md` D-T31, D-T16):
  - If the lost events held the CHAR_GAP, the drop flag is still set when the WORD_GAP comes. So the WORD_GAP is
    dropped with the rest of the character.
  - If the CHAR_GAP came after the OVERFLOW, the WORD_GAP of that space does nothing.

#### 5.13.3 Code row (row 7, decision UX-50)

`Show CW Code` = `On`: row 7 shows the marks of the character in progress. `Off`: row 7 stays blank.

| Item | Value |
| --- | --- |
| Dot mark | 2 x 2 px |
| Dash mark | 6 x 2 px |
| Mark rows | `y = 8r + 3` and `8r + 4` (row 7: y 59-60, row 5: y 43-44) |
| Gap between marks | 3 px |
| Row 7 start | x = 2, left-aligned. Each new mark goes to the right of the last one. |
| Row 5 start (answer) | Centered: x = floor((128 - w) / 2), w = the width of all marks and gaps. |
| Limit | `TX_CODE_MAX_MARKS` = 12 marks. Later marks of the same character are not drawn. 12 dashes are 105 px. |

- A mark appears at the DIT or DAH event, at the end of the element. The sidetone already gives the element at
  once. The marks show what the keyer decoded.
- Row 7 keeps the marks of a character until the first element of the next character. Then row 7 clears and the
  new mark appears. So after a wrong character, the user sees what they keyed.
- During the result delay (`Wrong: ...`, 1200 ms), row 7 does not change. The user reads the wrong code there.
  After a pause error, row 7 keeps the marks of the last correct character.
- The retry clears row 7 (UX-52, user decision 2026-10-07). At the retry moment, all pixels of row 7 go off, in
  the same redraw as `Try 2 of 3` or `Try 3 of 3` and the bar move. The first element of the new attempt then
  draws its mark from x 2. With `Show CW Code` = `Off`, row 7 is already off, and the retry gives no visible change
  there.
- An element that the mode drops (a character that started in the delay, section 5.13.2) draws no mark, also after
  the retry.
- The blank moment clears row 7.
- The setting is read once at the mode start.

#### 5.13.4 P3.2 and the keyer (decision UX-33, extended)

- The keyer runs in all states of a Sending session: input, result delays and the blank moment. It does not run on
  the start screen. It stops at the session end screen and at the exit.
- Session start (from the start screen only): the `enter` press or tip closure that starts the session gives no
  element and no tone. A contact closed at the start stays ignored until it opens (the entry mask of UX-33).
- Session end screen: the keyer stops and P3.2 goes back to the menu. A contact held at that moment gives no
  `enter` until it opens and closes again. The next closure opens the start screen (UX-69). One more closure then
  starts the session.
- The keyer reads `Key Type`, `Paddle`, `TX Speed`, `TX Eff. Speed` and `Tone` at the session start (section 6.7).

#### 5.13.5 `TX Char Marker` and the bar (decision UX-79, UX-80, UX-82)

Purpose: the user can key a word with no help from the screen. With `TX Char Marker` = `Off`, the user keeps the
place in the word without the bar, as on the air. The bar under the first character shows where and when an
attempt starts (UX-82). After an error, the bar shows where the error is. Source: the plan of 2026-11-03 and the
user decision of 2026-11-04 after a device test. Contract: `menu_subsystem_spec.md` section 20 and
`training_spec.md` D-T63 to D-T65, section 17.9 (owner `architector`).

The bar has the pixels of section 5.11.2 (7 x 2 px, y 38-39) for both values. The setting changes only the phases
that show the bar.

| Phase and state | `On` (default) | `Off` |
| --- | --- | --- |
| Start pause, blank moment | No item line | No item line |
| Item, word item, before the first correct character of the attempt: at the item start, after a retry, while the user keys the first character | Bar under the first character | Bar under the first character (UX-82) |
| Item, word item, after each correct character that is not the last one | Bar under the next character | No bar |
| `Wrong: <character>` result, attempt 1 or 2 (or every wrong attempt with `Unlimited`) | Bar under the wrong position | Bar under the wrong position |
| `Wrong: pause too long` result, attempt 1 or 2 (or every one with `Unlimited`) | Bar under the next character | Bar under the next character |
| Failed result after the third wrong attempt (wrong character or pause) | Bar as in the two rows above | Bar as in the two rows above |
| `Skipped` result (section 5.20.4) | Bar under the reference character | Bar under the reference character |
| `Correct` result | No bar | No bar |
| Character item (length 1), every phase | No bar | No bar |

- The failed character is the character under the bar of the `On` column. So the two values give the same screen
  in every result with a wrong check. They differ only in Item, after the first correct character of the attempt.
- With `Off`, the item start and the retry show the same screen as with `On`: the glyphs and the bar under the first
  character (UX-82). The bar stays there while the user keys the elements of the first character. A WORD_GAP before
  the first correct character does nothing (UX-52), so the bar stays.
- With `Off`, the check of the first correct character of the attempt turns the bar off. In the item line, this redraw
  changes only the bar pixels in page 4. It draws pages 3 and 4 again, so both pages go to the LCD (`training_spec.md` D-T72). Every later correct character that is not the last one changes nothing in the item line. No text, no
  delay, no mark. The user gets the sidetone and, with `Show CW Code` = `On`, the marks in row 7. This is the
  purpose of `Off`.
- With `Off`, after the first correct character, the bar appears again at a wrong check: in the same redraw as the
  status text. If the check fails at the first character, the bar is already under it and stays. It stays for the
  whole result: 1200 ms in a `Wrong` result, 2500 ms in a failed or a skip result.
- With `Off`, the retry moment moves the bar to the first character, as with `On`. This is in the same redraw as
  `Try 2 of 3` (or `Try <N>`) and the row 7 clear. The item then looks as at its start. The bar move is the cue that
  the user can start the retry (UX-82).
- A skip in Item with `Off` shows the bar under the reference character of section 5.20.4: the next character to
  key. With no correct character in this attempt, that is the first character, where the bar already is.
- Row 5 (the answer code), row 7 (`Show CW Code`) and the status texts do not change with this setting.
  `TX Char Marker` and `Show CW Code` are independent. With both `Off`, Item shows the header, the status, the item
  glyphs and, before the first correct character of the attempt, the bar under the first character.
- Receiving, Free Input and the start screen do not use this setting. The Receiving block and bars do not change.
- The mode reads the setting once at the mode start (UX-49). A change in the menu acts at the next start of
  Sending. A new session after the end screen keeps the value of the mode start.

Word `KMRS`, `TX Char Marker` = `Off`, `Show CW Code` = `On`. The item start, and every retry (UX-82):

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L20         3/10| header, inverted
1  |                         | status blank (at a retry: Try 2 of 3)
3  |      K  M  R  S         | item line
4  |      ==                 | bar under K (x 36-42, y 38-39), as with On
5  |                         | blank
7  |                         | row 7 off until the first element
```

The same word. The user keyed K and M correctly. The check of K turned the bar off:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L20         3/10| header, inverted
1  |                         | status blank
3  |      K  M  R  S         | item line: K at x 36, M at x 52, R at x 68, S at x 84 (illustrative)
4  |                         | no bar
5  |                         | blank
7  |-- --                    | row 7: the marks of M (illustrative)
```

The same word, then the user keyed N in the place of R (attempt 1):

```
    0         1         2
    0123456789012345678901234
1  |        Wrong: N         | status
3  |      K  M  R  S         |
4  |            ==           | the bar appears under R (x 68-74, y 38-39): the failed character
5  |                         | blank (after the 3rd attempt: the code of R here)
7  |-- -                     | row 7: the marks of N, dash and dot (illustrative)
```

The retry, 1200 ms later:

```
    0         1         2
    0123456789012345678901234
1  |       Try 2 of 3        | status
3  |      K  M  R  S         |
4  |      ==                 | bar under K, the same as with On (UX-82): the user can start the retry
7  |                         | row 7 off
```

Pages whose pixels change with `Off`: the first correct character of an attempt changes page 4 (the bar goes off).
A later correct character changes no pixel of pages 3 and 4. A wrong check after the first correct character
changes page 4 (the bar appears), and the retry changes page 4 again (the bar moves to the first character). A wrong
check at the first character changes no pixel of page 4. The redraw cost is the cost of `On` or less (UX-70).

### 5.14 Results and transitions (decision UX-46, UX-52, UX-64)

Status texts (row 1, centered, section 5.11):

| Moment | Status text | Item line | Row 5 (Sending) | Row 7 |
| --- | --- | --- | --- | --- |
| Attempt 1, input | Blank | Receiving: slots. Sending: the item. | Blank | Receiving: labels of the current group. Sending: marks of the current or last character (5.13.3) |
| Attempt 2 or 3, input (the retry) | `Try 2 of 3`, `Try 3 of 3` | Receiving: empty slots, block on the first slot. Sending: the item, bar under the first character of a word, for both `TX Char Marker` values (UX-82). | Blank | Receiving: labels of the whole set. Sending: off at the retry moment, then the marks of the new attempt |
| Correct, any attempt | `Correct` | Unchanged: the picks or the item. | Blank | Unchanged |
| Wrong, attempt 1 or 2, Receiving | `Wrong` | Unchanged: the wrong picks stay visible. | - | Unchanged: labels of the whole set |
| Wrong character, attempt 1 or 2, Sending | `Wrong: ` and the full text of the keyed character (`Wrong: N`, `Wrong: *`, `Wrong: <AR/+>`) | Unchanged. In a word, the bar stays under the wrong position. | Blank | Unchanged: the marks of the wrong character |
| Pause too long, attempt 1 or 2, Sending word (UX-52) | `Wrong: pause too long` | Unchanged. The bar stays under the next character, where the pause came. | Blank | Unchanged: the marks of the last correct character |
| Wrong, attempt 3, Receiving (the answer state, UX-64) | `Wrong. The answer is:` | The correct item, in the layout of section 5.11.2, no marks | - | Only the `enter` field: `Next`, or `Finish` on the last item, right-aligned (x = 127 - 5n). The other three fields are blank. The key bars stay. |
| Wrong character, attempt 3, Sending | `Wrong: ` and the keyed text, as above | Unchanged | The code of the expected character, centered marks (section 5.13.3). Shown also with `Show CW Code` = `Off`. | Unchanged |
| Pause too long, attempt 3, Sending word (UX-52) | `Wrong: pause too long` | Unchanged, bar under the next character | The code of the next character (the character under the bar), centered marks. Shown also with `Show CW Code` = `Off`. | Unchanged |
| Retry with `Unlimited` attempts, both modes (UX-76) | `Try <N>`: `Try 2` to `Try 99`, then `Try 99+` from attempt 100 | As in the retry row above | Blank | As in the retry row above |
| Skip, Receiving (the answer state, UX-78) | `Skipped. The answer is:` | The correct item, in the layout of section 5.11.2, no marks | - | As after the third wrong attempt: only `Next` or `Finish` in the `enter` field |
| Skip, Sending (UX-78) | `Skipped` | Unchanged. The bar stays where it was at the skip (section 5.20.4). | The code of the character under the bar (in a character item, the item), centered marks. Shown also with `Show CW Code` = `Off`. | Unchanged |

The bar in the Sending rows of this table is for `TX Char Marker` = `On`. With `Off`, Item shows the bar under the
first character until the first correct character of the attempt, then no bar (UX-82). So the retry row is the same
for both values. Every result with a wrong check shows the bar at the same place for both values (section 5.13.5,
UX-80).

In a Vary Speed session, the speed band (section 5.22.9) is the same in every row of this table: Receiving row 5,
Sending row 6, the pair of the item. The band does not depend on the state, so the table has no band column (UX-103).
Sending row 5 keeps the answer code (UX-104).

Longest status texts: `Skipped. The answer is:` (23 cells, start column 1, UX-78), `Wrong. The answer is:` (21 cells), `Wrong: pause too long` (21 cells, start column 2) and
`Wrong: <KN/(>` (13 cells). All fit the 25 cells.

Status text of a pause error (UX-52). The prefix `Wrong: ` is the same as for a wrong character. So the user reads
"the attempt failed" first, as in UX-46. A character text after `Wrong: ` is 1 to 6 cells and has no space. So
`pause too long` (three words) never reads as a keyed character. The bar shows where the pause came.

The answer state (Receiving, attempt 3 wrong, UX-64, user decision 2026-10-15). Character session, item 7 of 50, the
answer is K:

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L12         7/50| header, inverted
1  |  Wrong. The answer is:  | status, start column 2
2  |                         |
3  |            K            | item line: the answer at x 60, no block, no bar
4  |            K            |
5  |                         | blank
6  |_____ _____ ____ ________| four key bars, y 55, unchanged
7  |                     Next| enter field only: Next at x 107
```

Row 7 in the answer state (5 x 8 font, normal video, cell top y 56):

| Field | Text | Text x | Cells |
| --- | --- | --- | --- |
| `menu/back`, `prev`, `next` | Blank | - | - |
| `enter`, not the last item | `Next` | 107 (127 - 5 x 4) | 4 of 8 |
| `enter`, the last item of the session | `Finish` | 97 (127 - 5 x 6) | 6 of 8 |

- The `enter` text is right-aligned, as every `enter` label (section 5.12.1, `rx_field_x` = 87). On the 25-column
  grid, `Next` fills columns 21-24 and `Finish` fills columns 19-24. The last cell ends at x 126.
- The blank fields follow the rule of an empty run: a tap there does nothing (section 5.12.1). The key bars stay,
  so the user still sees four keys and finds the text above `enter`.
- `Next` says that a new item follows. `Finish` says that the session end screen follows.
- The last item is the item where the header item number equals the session size (`50/50`, `10/10`).
- The answer state has no time limit. Only an `enter` tap, a short tip closure or a long `menu/back` ends it.

The retry moment (both modes, attempt 2 or 3). It comes `TRAINING_WRONG_MS` (1200 ms) after the check. One redraw
does all of this:

| Area | Receiving | Sending |
| --- | --- | --- |
| Header | Unchanged | Unchanged |
| Status (row 1) | `Try 2 of 3` or `Try 3 of 3` | `Try 2 of 3` or `Try 3 of 3` |
| Item line | All slots empty, block on the first slot | The item, unchanged glyphs. Word: bar under the first character, for both `TX Char Marker` values (UX-82). Character: no bar. |
| Row 5 | - | Blank (it is already blank) |
| Row 6 and 7 | Key bars and labels of the whole set | Row 7 off, for every `Show CW Code` value |
| Sound | The item plays again | None. The keyer runs all the time. |

Before the retry moment, during the 1200 ms, nothing of this changes. So the user reads the wrong code in row 7
and the status text for the full delay. After the retry moment, the screen looks like a fresh item. Only
`Try N of 3` tells the user that this is a retry. Receiving and Sending show the same status at a retry.
With `Unlimited` attempts, the status is `Try <N>` (UX-76).

Delays (UX-46). The names are the constants of `training_spec.md` section 5.10:

| Constant | Value | From | To |
| --- | --- | --- | --- |
| `TRAINING_START_MS` | 1000 ms | The session start (`Start` on the start screen). | The first item. |
| `TRAINING_CORRECT_MS` | 600 ms | The check: the pick that fills the last slot (Receiving), or the CHAR_GAP of the last character (Sending). | The blank moment. |
| `TRAINING_WRONG_MS` | 1200 ms | The check, attempt 1 or 2. In Sending also the WORD_GAP of a pause error (UX-52). | The retry moment (table above). |
| `TRAINING_FAILED_MS` | 2500 ms | Sending only: the CHAR_GAP of the wrong character, the WORD_GAP of a pause error, or the long `next` of a skip (UX-78). Receiving has no answer delay: the answer state waits for an `enter` tap (UX-64). | The blank moment. |
| `TRAINING_RECEIVING_GAP_MS` | 500 ms | The end of a result that ends the item. | The next item appears and plays. |
| `TRAINING_SENDING_GAP_MS` | 300 ms | The end of a result that ends the item. | The next item appears. |

The Receiving gap is longer: the next sound starts with the next item, and the ear needs a short rest after the
result. In Sending, the eye only needs to see the blank.

Answer playback (Receiving, attempt 3 wrong, UX-64): the item plays once more while the answer shows. So the user
hears and sees the answer together. Then the answer stays on the screen with no time limit:

- A long `enter` (or a tip closure of 800 ms) plays the answer again from its start. The screen does not change.
  Replays are free, as in Item.
- An `enter` tap (or a short tip closure) continues, also while the answer still plays. The playback stops (the
  tone falls in the `Ramp` time). Not the last item: the blank moment starts at the tap. The last item: the session end screen
  shows at the tap.
- A word at a low speed can play for many seconds. The user can stop it with the tap and need not wait for it.

Blank moment (both modes):

1. At its start: rows 1-5 of the body go off (status, item line, row 5). Sending also clears row 7. Receiving keeps
   the key bars and the labels of the whole set. The header shows the next item number. After the answer state,
   the labels of the whole set come back in row 7 in this redraw, in place of `Next` (UX-64). In a Vary Speed
   session, the speed band shows the pair of the next item in this redraw (UX-103).
2. For the gap time (500 ms in Receiving, 300 ms in Sending) the item line stays blank.
3. At its end: the next item appears. Receiving: empty slots with the block, and the playback starts at once.
   Sending: the next item text.

The blank moment comes before every next item, also before the same character again. So the user always sees a
new item start.
After the last item of a session, no blank moment comes: the session end screen follows the result at once. After
the answer state on the last item, the end screen comes at the `enter` tap (UX-64).

Example timelines (Receiving, character item):

```text
first attempt correct:  last pick 0 ... 'Correct' 0-600 ... blank 600-1100 ... next item and playback 1100
first attempt wrong:    last pick 0 ... 'Wrong' 0-1200 ... retry 1200: 'Try 2 of 3', empty slots, playback
third attempt wrong:    last pick 0 ... 'Wrong. The answer is:', 'Next' + playback ... no time limit
                        ... 'enter' tap at T (the playback stops if it still runs) ... blank T to T + 500
                        ... next item and playback T + 500
third wrong, last item: last pick 0 ... 'Wrong. The answer is:', 'Finish' + playback ... 'enter' tap at T: end screen
```

Example timelines (Sending, word item `KMRS` at 20/20, `Show CW Code` = `On`, `TX Char Marker` = `On`):

```text
pause error:  CHAR_GAP of M ... WORD_GAP 0 (180 ms later): 'Wrong: pause too long', bar under R, row 7 '-- --'
              ... retry 1200: 'Try 2 of 3', bar under K, row 7 off
wrong char:   CHAR_GAP of N 0: 'Wrong: N', bar under M, row 7 '-.' ... retry 1200: 'Try 2 of 3', bar under K, row 7 off
```

### 5.15 Session end screen (decision UX-47, UX-56, UX-68, UX-69)

The plan gives the rules (user decisions): a character session has 50 items and passes at 45 or more. A word
session has 10 to 100 words and passes at 80 % of the count, rounded up (user decision 2026-10-07): 8 of 10, 80 of
100. "Correct" for the score means correct on the first attempt. A pass at the earned level advances the earned level
by one and saves the progress. A pass below the earned level (a replay, section 5.16) changes nothing in the store.
A fail changes nothing in the store.

The end screen shows only the result of the session (UX-68, user decision 2026-10-15). It has no level selector and
no level description. An `enter` press opens the start screen at the preselected level (UX-69, section 5.16.1). The
user reads the level there, and a second `enter` starts the session. The preselect rule is the rule of UX-56: after a
pass, the level after the session level. After a fail, the session level.

Pass at the earned level (L13), progress saved:

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L13        50/50| header of the session that ended
1  |                         | 'Not saved' here when the save failed (column 8)
2  |       Score 46/50       | column 7
3  |    Passed, new level    | column 4
4  |                         | blank
5  |                         | blank
6  |                         | blank
7  |           OK            | 'OK' in columns 11-12, highlight x 52-71, y 57-63, always focused
```

Fail at the earned level (L13):

```
0  |RX 20/15 L13        50/50|
1  |                         |
2  |       Score 43/50       | column 7
3  |   Not passed, need 45   | column 3
4-6                            blank
7  |           OK            |
```

Replay pass and replay fail: the earned level is L20, the session level is L5:

```
0  |RX 20/15 L5         50/50|
2  |       Score 47/50       |
3  |         Passed          | column 9: no 'new level', the earned level stays L20
7  |           OK            |

0  |RX 20/15 L5         50/50|   replay, fail
2  |       Score 44/50       |
3  |   Not passed, need 45   |
7  |           OK            |
```

Pass at the earned level, save failed (F-16):

```
0  |RX 20/15 L13        50/50|
1  |        Not saved        | column 8
2  |       Score 46/50       |
3  |    Passed, new level    |
7  |           OK            |
```

The start screen that the `enter` press opens (section 5.16.1):

| End screen | Selector line of the start screen |
| --- | --- |
| Pass at the earned level L13, saved or `Not saved` | `L14 of 14` |
| Fail at the earned level L13 | `L13 of 13` |
| Replay pass at L5, earned level L20 | `L6 of 20` |
| Replay fail at L5, earned level L20 | `L5 of 20` |
| Pass at index 65535 (`Passed`) | `L65535 of 65535` (A-L5) |

| Row | Text | Rule |
| --- | --- | --- |
| 0 | Header | The header of the session that ended, `i` = `n` (section 5.11.1). It does not change on the end screen. |
| 1 | `Not saved`, or blank | Only after a failed progress save of a pass at the earned level (F-16). Row 1 is the status line of the training frame (section 5.11), so the message is in the place where the session showed its messages. |
| 2 | `Score <c>/<n>` | `c` = items correct on the first attempt, `n` = item count. |
| 3 | `Passed, new level`, `Passed`, or `Not passed, need <t>` | `Passed, new level`: a pass that advanced the earned level (saved or not saved). `Passed`: a replay pass, and a pass at the highest level index 65535 (no level change, `training_spec.md` D-T17). `t` = the pass threshold of the session (45 for 50 characters, 8 for 10 words, 80 for 100 words). |
| 4-6 | Blank | All pixels off. |
| 7 | `OK` | `OK` in columns 11-12 (x 57-66), inverted inside the band. Highlight band cells 10-13 (x 52-71, y 57-63). Gap line y 56 off across x 52-71 (UX-2). All other pixels of row 7 are off. It is the button of the message screen (section 5.8) in row 7. Always focused. The only highlight on the screen. |

- All texts are centered (start column = floor((25 - length) / 2)). The longest are `Not passed, need 80` and
  `Not passed, need 45` (19 cells, column 3). A threshold has at most 2 digits: the largest is 80 (100 words).
  `Passed, new level` has 17 cells, column 4. `Score 79/100` has 12 cells, column 6.
- Row 3 is the only place on the end screen that tells a pass at the earned level from a replay pass. The start screen
  after `enter` shows it again. After a pass at the earned level, the selected level and the earned level are equal
  (`L14 of 14`). After a replay pass, `of <e>` keeps the earned level (`L6 of 20`).
- Body texts are normal video. `OK` is the only highlight: `enter` activates it, as `OK` on a message screen.
- After `Not saved`, the new level stays in RAM until the power goes off (plan). The start screen, the next session
  and the main menu use it.
- The screen has no timeout.

Controls of the end screen (UX-69, user decision 2026-10-15). Tap mode is off in both modes, so every event acts at
the press (section 6.2):

| Event | Effect |
| --- | --- |
| `enter` press, or a paddle tip closure | The start screen at the preselected level (section 5.16.1). Only the pages whose bytes change get dirty (UX-70). No session starts. |
| `menu/back` press | The main menu, with the cursor on the mode item (`Receiving` or `Sending`). No EEPROM access. The preselected level is lost. |
| `prev` or `next`, press or repeat | Nothing. |
| Long `menu/back` | Nothing. The press of the same hold already opened the main menu. |
| Long `prev`, long `next` | Nothing. |
| Long `enter` | No event (tap mode is off). |
| Ring (P5.5) | Nothing. |

"Nothing" means: no state change, no redraw, no dirty page, no sound (section 6.1).

- A held `enter` or a held tip gives one event per press (section 6.2). The start screen gets no event from the hold
  that opened it. So a held contact never runs through both screens. The user releases it and presses again to start.
- A `prev` or `next` held on the end screen does nothing there. If the user presses `enter` during that hold, the
  start screen shows, and the later repeats of the hold step the selector (`training_spec.md` B-3). Accepted: the
  user still holds the button, and each step shows at once.
- Receiving: at the end screen, tap mode goes off. `buttons_set_tap_mode()` drops a press in progress. So a button
  held across the session end gives no event until it is released and pressed again (`training_spec.md` D-T43).
- Sending: at the end screen, the keyer stops (section 5.13.4). A contact held at that moment gives no `enter`
  until it opens and closes again.

### 5.16 Level selection (decision UX-53 to UX-57, UX-65 to UX-70)

Purpose: the user chooses the level of the next session. The user can repeat any level from L1 up to the earned
level. Source: the plan "Level selection in Receiving and Sending", approved by the user on 2026-10-07. This
section is task D4 of `training_spec.md` (D-T35 to D-T41, SL-1 to SL-7). The start screen layout and the split end
screen of 2026-10-15 (UX-65 to UX-70) are task D6 of `training_spec.md` (owner `architector`).

Terms:

- **Earned level**: the stored progress of the mode at the current speed: `progress_level()` of Receiving at
  `RX Speed`, or of Sending at `TX Speed`. The effective speed has no effect (progress key of the plan). The shown
  number is the index plus 1, saturated at 65535 (`training_spec.md` D-T5).
- **Selected level**: the level of the next session. From L1 up to the earned level.
- **Preselected level**: the selected level that the end screen gives to the start screen (section 5.15).
- **Replay**: a session at a selected level below the earned level. A replay never changes the earned level and never
  accesses the EEPROM.

Example (plan): the earned level is L20. The user selects L5 and passes. An `enter` on the end screen opens the start
screen at L6. The earned level stays L20, and the selector still reaches L20.

#### 5.16.1 Start screen (UX-53, UX-65)

The start screen shows at each entry of Receiving or Sending from the main menu, also at L1. It also shows after the
end screen, at the `enter` press there (UX-69). From the main menu, the selected level is the earned level. From the
end screen, it is the preselected level. No session runs: no player, no keyer, no sound. Tap mode is off.

| Row | Pixels | Content | Rule |
| --- | --- | --- | --- |
| 0 | y 0-7 | Header | Section 5.11.1. The level field shows the selected level. The item field shows `1/<n>`, `n` = the item count of the selected level (`koch_item_count()`): 50 at a character level, 10 at a word level, 10 to 100 in the final word phase. This is the header that the start pause of that level shows (the "next item" rule of section 5.11.1). So the session start does not redraw row 0. |
| 1 | y 8-15 | Selector line | Section 5.16.2. 5 x 8 font, normal video. |
| 2 | y 16-23 | Label | Section 5.16.3. 5 x 8 font, normal video, centered. Blank at a word level. |
| 3-4 | y 24-39 | Level description | Section 5.16.3. `FONTS_ID_8X16`, cell top `TRAINING_ITEM_Y` = 24, normal video: the place of the item line (section 5.11.2). |
| 5 | y 40-47 | Code of the new character | Sending only (section 5.16.3). Marks in y 43-44. Receiving: blank. |
| 6 | y 48-55 | Blank | All pixels off. |
| 7 | y 56-63 | `Start` | `Start` in columns 10-14, inverted inside the band. Highlight band cells 9-15 (x 47-81, y 57-63). Gap line y 56 off across the band (UX-2). Always focused. The only highlight on the screen. |

The mockups below are on the 25-column grid. The 8 x 16 text and the marks are illustrative there. The pixel lines
under each mockup are binding.

Sending, earned level L20 at 20/20. The new character is J:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L20         1/50| header, inverted
1  |     <  L20 of 20        | selector
2  |        New char         | label
3  |            J            | 8 x 16
4  |            J            |
5  |      . --- --- ---      | code of J (illustrative)
6  |                         |
7  |          Start          | band x 47-81
```

| Element | Text | x | y |
| --- | --- | --- | --- |
| Selector `<` | `<` | cell 5, x 27-31 | ink 9-14 |
| Selector text | `L20 of 20` | cells 8-16, x 42-86 | ink 8-14 (`f` has ink in y 8) |
| Selector `>` | blank: the earned level | cell 19, x 97-101 | - |
| Label | `New char` | cells 8-15, x 42-81 | ink 16-22 |
| Description | `J` (m = 1) | cell x 60-67, ink 60-66 | ink 26-35 |
| Code | `.---` (w = 29) | dot 49-50, dash 54-59, dash 63-68, dash 72-77 | 43-44 |
| `Start` | `Start` | text cells 10-14, band x 47-81 | band 57-63 |

Receiving, earned level L20 at 20/15. Rows 0-4 follow the rules of the Sending mockup. Row 5 is blank:

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L20         1/50| header, inverted
1  |     <  L20 of 20        | selector, the same pixels as in Sending
2  |        New char         | label, x 42-81
3  |            J            | J: cell x 60-67, ink y 26-35
4  |            J            |
5  |                         | blank in Receiving, at every level
6  |                         |
7  |          Start          | band x 47-81
```

L1, first use (empty EEPROM, default speeds). Receiving, then the rows of Sending that differ:

```
    0         1         2
    0123456789012345678901234
0  |RX 32/32 L1          1/50| header, inverted
1  |         L1 of 1         | no marker: no step is possible. Text cells 9-15, x 47-81
2  |        New chars        | label, cells 8-16, x 42-86
3  |          K  M           | 8 x 16 text 'K M' (m = 3) from x 52
4  |          K  M           |
5  |                         | Receiving: blank
6  |                         |
7  |          Start          | band x 47-81

0  |TX 20/20 L1          1/50| Sending header
5  |   --- . ---   --- ---   | code of K, code gap, code of M (illustrative)
```

| Element | Text | x | y |
| --- | --- | --- | --- |
| Selector text | `L1 of 1`, no markers | cells 9-15, x 47-81 | ink 8-14 |
| Label | `New chars` | cells 8-16, x 42-86 | ink 16-22 |
| Description | `K M` (m = 3) | `K` cell x 52-59 (ink 52-58), blank cell 60-67, `M` cell x 68-75 (ink 68-74). The same x as the word slots of 2 (section 5.11.2). | ink 26-35 |
| Code, Sending | K `-.-` (20 px), code gap 9 px, M `--` (15 px): w = 44 | K: dash 42-47, dot 51-52, dash 56-61. Gap 62-70. M: dash 71-76, dash 80-85 | 43-44 |

Prosign level in `Both` style: Sending, earned level L62 (index 61, the new character AR) at 20/20. The widest
character text (6 cells, 48 px):

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L62         1/50| header, inverted
1  |     <  L62 of 62        | selector
2  |        New char         | label
3  |        <AR/+>           | 8 x 16, 6 cells from x 40
4  |        <AR/+>           |
5  |      . --- . --- .      | code of AR (illustrative)
6  |                         |
7  |          Start          | band x 47-81
```

| Element | Text | x | y |
| --- | --- | --- | --- |
| Description, `Both` | `<AR/+>` (m = 6) | cells x 40-87, ink 41-86 | ink 25-36 (`/` uses cell rows 1-12) |
| Description, `Prosign` | `<AR>` (m = 4) | cells x 48-79, ink 49-78 | ink 26-35 |
| Description, `Punctuation` | `+` (m = 1) | cell x 60-67, ink 61-66 | ink 29-33 |
| Code, every style | `.-.-.` (w = 30) | dot 49-50, dash 54-59, dot 63-64, dash 68-73, dot 77-78 | 43-44 |

`<BT/=>` (L59, index 58) has the same width as `<AR/+>`: cells x 40-87. Its code `-...-` is also 30 px, x 49-78.

Word level. Sending, earned level L20, selected L18 (index 17, two `prev` presses), `Max Word Length` 5:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L18         1/10| header: 10 words
1  |     <  L18 of 20  >     | '>' in cell 19, x 97-101
2  |                         | no label
3  |    Words of 4           | 8 x 16, 10 cells (illustrative: 80 px are 16 grid cells)
4  |    Words of 4           |
5  |                         | no code, also in Sending
6  |                         |
7  |          Start          | band x 47-81
```

| Element | Text | x | y |
| --- | --- | --- | --- |
| Label | blank | all pixels of row 2 off | - |
| Description | `Words of 4` (m = 10) | cells x 24-103, ink 24-102 | ink 26-35 (lowercase `o r s` use cell rows 5-11) |
| Code | blank | all pixels of row 5 off | - |

Final word phase. Sending, earned level L65 at 20/20, `Max Word Length` 5, after one `prev`:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L64         1/10| L64 has 10 words, L65 has 11
1  |     <  L64 of 65  >     |
2  |                         | no label
3  |    Words of 5           | cells x 24-103, the same rule as a word level
4  |    Words of 5           |
5  |                         | no code
6  |                         |
7  |          Start          |

0  |TX 20/20 L65         1/11| after 'next': the earned level
1  |     <  L65 of 65        |
```

- Pixels with x = 0, 1 and 127 are off in rows 1-7, as on the other training screens. The start screen has no key
  bars and no labels of the keyboard, also in Receiving.
- The settings of the mode are read once at the mode entry (section 6.1): the speeds, `Tone`, `Prosigns`,
  `Max Word Length`, the attempt setting of the mode (UX-75), and in Sending also `Key Type`, `Paddle` and
  `Show CW Code`. The start screen uses `Prosigns`
  and `Max Word Length` for the description. It does not use `Show CW Code` (UX-67).

#### 5.16.2 Selector line (UX-54, UX-65)

Row 1, 5 x 8 font, normal video. The text is `L<s> of <e>`: `s` = the shown selected level, `e` = the shown earned
level. Both are the index plus 1, saturated at 65535 (D-T5), with no leading zeros. The text has 7 to 15 cells.

| Item | Rule |
| --- | --- |
| Line | `<`, two blanks, the text, two blanks, `>`: `len + 6` cells, 13 to 21. |
| Position | Centered: `c = floor((25 - (len + 6)) / 2)` = `floor((19 - len) / 2)`. `<` in column `c`, the text from column `c + 3`, `>` in column `c + len + 5`. All other cells of row 1 are blank. |
| `<` | Selected index above 0 (`prev` can step): `<`. Index 0: blank. |
| `>` | Selected index below the earned index (`next` can step): `>`. At the earned index: blank. |
| At a limit | The marker cell is blank. The text does not move. The same rule as the edit markers of section 5.4 (UX-4). |
| Video | Normal. No highlight band: the band of the screen is on `Start` (UX-2: one band per screen). The markers are the cue for `prev` and `next`. |

| Selected / earned | Row 1 (columns 0-24) |
| --- | --- |
| L1 / L1 | `         L1 of 1         ` |
| L1 / L2 | `         L1 of 2  >      ` |
| L2 / L2 | `      <  L2 of 2         ` |
| L5 / L20 | `     <  L5 of 20  >      ` |
| L20 / L20 | `     <  L20 of 20        ` |
| L100 / L120 | `    <  L100 of 120  >    ` |
| L65534 / L65535 (widest) | `  <  L65534 of 65535  >  ` |

- The text moves left by one column for each second extra digit: `L9 of 20` and `L10 of 20` start in column 8,
  `L99 of 120` starts in column 7. The user reads the number, not its column. A fixed text start pushes the widest
  line past column 22 or leaves the short lines off center.
- Saturation: the indexes 65534 and 65535 both show L65535 (D-T5). With the earned index 65535 and the selected
  index 65534, the line is `<  L65535 of 65535  >`. One `next` then only removes `>`. Accepted: this case needs
  65535 passed sessions.
- Row 1 is directly under the inverted header. The `f` of `of` has ink in cell row 0 (y 8), next to the header edge
  at y 7. The status line `Try 2 of 3` of the session has the same glyph in the same place. D-42 checks it.

#### 5.16.3 Level description (UX-66, UX-67)

The description tells what the selected level adds (user decisions 2026-10-07 and 2026-10-15). It has three parts:

- a label in row 2,
- a large text in the place of the item line,
- in Sending only, the code of the new character in row 5.

The level model is `training_spec.md` section 6.

| Selected level | Row 2 label (5 x 8, centered) | Large text (8 x 16) | Row 5, Sending only |
| --- | --- | --- | --- |
| L1 (index 0, K and M mixed) | `New chars` (9 cells, columns 8-16, x 42-86) | `K M` (3 cells: K, a blank cell, M) | The code of K, a code gap of 9 px, the code of M: one centered group, x 42-85 |
| Character level, index 1 and up | `New char` (8 cells, columns 8-15, x 42-81) | The text of the new character, `koch_char(koch_learned_count(L) - 1)`, through `morse_format()` in the style of the `Prosigns` setting: 1, 4 or 6 cells. This is the full text of the item line (section 5.11.2), not the short label text of the keyboard. | The code of the new character, centered |
| Word level, and the final word phase (L64 and up) | Blank: all pixels of row 2 off | `Words of <len>`, `len` = `koch_word_length(L, Max Word Length)`, 2 to 8: always 10 cells | Blank |

Large text rules:

- One rule for every level kind: the text is one line of `m` cells at the 8 px pitch of the font, cell top y 24,
  centered: `x = 64 - 4m`. `K M`: x 52. A character: x 60, 48 or 40 (as a character item, section 5.11.2).
  `Words of <len>`: x 24.
- `K M` puts K at x 52 and M at x 68: the slots of a word of 2 (section 5.11.2). The blank cell is a space of the text.
- `Words of 4` is not a word item. It uses the 8 px pitch of the font, not the 16 px slot pitch of a word item.
- Normal video. No block and no bar. All other pixels of y 24-39 are off.
- Widest texts: `Words of <len>` (10 cells, cells x 24-103, ink x 24-102) and `<AR/+>`, `<BT/=>` (6 cells, x 40-87).
  All texts are inside x 4-123 (the item line limit of V-121), so the margin columns x 0, 1 and 127 stay off.
- Glyph rows (decoded from `u8g2_font_spleen8x16_mf` with `gen_font_golden.py`): capitals, digits and `d f` use cell
  rows 2-11 (y 26-35), `o r s` use rows 5-11. Section 3.3.1 gives the other glyphs: `/ ( ) ,` reach row 12 (y 36),
  `Q` reaches row 13 (y 37). So at least 5 pixel rows (y 38-42) are off above the code marks.
- The label ink is in y 16-22 (`h` reaches cell row 0). The large text ink starts at y 25 or 26. So 2 or 3 pixel rows
  are off between the label and the large text. D-42 checks it on the glass.
- `New chars` and `New char` both start in column 8. The label does not move between L1 and L2.

Examples of the large text:

| Level (index) | Large text | x |
| --- | --- | --- |
| L1 (0) | `K M` | 52 |
| L2 (1) | `R` | 60 |
| L3 (2), word level | `Words of 2` | 24 |
| L18 (17), `Max Word Length` 5 | `Words of 4` | 24 |
| L20 (19) | `J` | 60 |
| L59 (58), `Both` / `Prosign` / `Punctuation` | `<BT/=>` / `<BT>` / `=` | 40 / 48 / 60 |
| L61 (60) | `<SK>` in every style | 48 |
| L62 (61), `Both` / `Prosign` / `Punctuation` | `<AR/+>` / `<AR>` / `+` | 40 / 48 / 60 |
| L63 (62), word level | `Words of 5` or `Words of 8` (`Max Word Length` 5 or 8) | 24 |
| L64 (63) and up, final word phase | `Words of <len>` | 24 |

Code row (Sending only, UX-67):

- The code shows for every value of `Show CW Code` (user decision 2026-10-15). The start screen is a reference: the
  user sees the code of the new character before keying it. In the session, `Show CW Code` still controls row 7 only
  (UX-50).
- Mark geometry: the answer code of section 5.13.3. Dot 2 x 2 px, dash 6 x 2 px, gap 3 px between two marks, mark rows
  y 43 and 44, centered: `x0 = floor((128 - w) / 2)`, `w` = the width of all marks and gaps.
- L1 group: first the code of K (`-.-`, 20 px). Then a code gap of 9 px. Then the code of M (`--`, 15 px).
  `w` = 44, `x0` = 42, and the marks end at x 85. The code gap is 3 mark gaps. So the group keeps the CW ratio: the space between
  two characters (3 units) is 3 times the space between two elements (1 unit).
- The code comes from the Morse table of the keyer (`morse_encode()`), prosigns included. It does not depend on the
  `Prosigns` style.
- Receiving: row 5 stays blank at every level (user decision 2026-10-15).

Code width check (all 43 Koch characters, script 2026-10-15). Each code has at most 6 elements, so it is far below
the 12 marks (105 px) of `TX_CODE_MAX_MARKS`:

| Character | Code | w (px) | Marks x |
| --- | --- | --- | --- |
| `,` (widest) | `--..--` | 43 | 42-84 |
| `0` | `-----` | 42 | 43-84 |
| `.` | `.-.-.-` | 39 | 44-82 |
| `1`, `9` | `.----`, `----.` | 38 | 45-82 |
| `<SK>`, `?` | `...-.-`, `..--..` | 35 | 46-80 |
| `/`, AR, BT | `-..-.`, `.-.-.`, `-...-` | 30 | 49-78 |
| `J` | `.---` | 29 | 49-77 |
| L1 group (K, gap, M) | `-.-`, `--` | 44 | 42-85 |

All codes are inside x 42-85, far from the margin columns x 0, 1 and 127.

#### 5.16.4 Selector controls (UX-55, UX-69)

This table applies to the start screen in both modes. The end screen has no selector. Its controls are in section
5.15 (UX-69). Tap mode is off on the start screen, so every press acts at the press edge (section 6.2).

| Event | Effect |
| --- | --- |
| `prev` press or repeat | The selected level goes down by one. At L1: nothing. |
| `next` press or repeat | The selected level goes up by one. At the earned level: nothing. |
| `enter` press, or a paddle tip closure | The session starts at the selected level. Then the start pause (sections 5.12.2 and 5.13.1). |
| `menu/back` press | The main menu, with the cursor on the mode item (`Receiving` or `Sending`). No EEPROM access. The selection is lost. |
| Long `menu/back` | Nothing. The press of the same hold already opened the main menu. |
| Long `prev`, long `next` | Nothing. The repeats of the same hold act. |
| Long `enter` | No event (tap mode is off). |
| Ring (P5.5) | Nothing. |

"Nothing" means: no state change, no redraw, no dirty page, no sound (section 6.1).

- Repeat: the first repeat comes 400 ms after the press, then one every 80 ms (section 6.2): 12.5 levels per
  second. From L1, a hold of `next` reaches L20 with the press and 18 repeats, at 1760 ms. The repeats stop at a
  limit. They never wrap (UX-13). A held `prev` or `next` also gives one long event at 800 ms. It does nothing, and
  the repeats continue.
- No sound for a step. The new number and the new description are the feedback. At a limit, the missing marker is
  the feedback.
- Receiving: at the end screen, tap mode goes off. It stays off on the start screen and goes on at the session
  start. `buttons_set_tap_mode()` drops a press in progress. So a button that is held across the switch
  gives no event until it is released and pressed again. The `enter` press or tip closure that starts the session
  gives no tap at its release and no long `enter` after 800 ms (section 6.2).
- Sending: the keyer starts at the session start. At the end screen, it stops (section 5.13.4). On the start
  screen and the end screen, P3.2 is `enter`.
- The `enter` press that opens the mode from the main menu gives one event only, in the menu. So it shows the start
  screen and does not start a session. The `enter` press on the end screen also gives one event only. So it shows the
  start screen and does not start a session (UX-69).
- The mode entry from the main menu always preselects the earned level. The end screen gives its preselected level
  (section 5.15). If the user leaves the start screen to the main menu, the selection is lost.
- A long `menu/back` in a session still goes to the main menu (UX-49), not to the start screen.

Redraw budget (LCD pages, section 5.11, UX-70, `training_spec.md` D-T49). The user requirement of 2026-10-07 stays:
a selector change sends as few pages as possible over the software SPI. The rule:

- Only a byte change makes a page dirty. `gfx` marks the page at the byte change. No screen code marks a page dirty
  by hand, on a step or at the move from the end screen.
- `lcd.c` sends only the dirty pages. A page that the screen draws again with the same bytes stays clean.
- A step draws rows 0-5 again, blank cells included, because the selector text can move by one column. The dirty
  pages are a subset of pages 0-5. Pages 6 and 7 never get dirty on a step.

| Event | Dirty pages |
| --- | --- |
| A step on the start screen (`prev` or `next`) | Exactly the pages whose bytes change, inside pages 0-5. Pages 0 (header) and 1 (selector) change at every step. Page 0 is dirty at every step, also at the step between the indexes 65534 and 65535. There, both indexes show L65535 with 100 items, so the header bytes do not change, but the header redraw marks page 0. This is an accepted deviation from the byte rule (`training_spec.md` D-T50 (1)). It costs one extra page transfer, only at the earned level 65535. Page 2 (label) changes only at a change of the label text. Pages 3 and 4 (large text) change only where the glyph pixels differ. Page 5 (code) changes only in Sending, and only at a change of the code. A Receiving step never dirties page 5. |
| A press at a limit on the start screen | None |
| The start screen from the main menu | The whole frame is drawn. The pages whose bytes change get dirty. |
| The end screen to the start screen (`enter` or the tip on the end screen) | The pages whose bytes change. Always pages 0, 1, 2, 3, 4 and 7. Page 0: the header. Page 1: row 1. Page 2: the score to the label. Page 3: the result to the top of the large text. Page 4: the bottom of the large text. Page 7: `OK` to `Start`. Page 5 only in Sending, at L1 or a character level (the code). Page 6 stays clean (blank on both screens). Receiving: pages 0, 1, 2, 3, 4 and 7. |
| `prev`, `next`, a repeat or a long event on the end screen | None |
| The session starts from the start screen | At most pages 1-7 (the session screen): the pages whose bytes change. Page 0 stays clean, because the header is already right. |

Examples of a step (computed from the glyph bitmaps, script 2026-10-15). The same pages in both directions:

| Step | Receiving | Sending | Why |
| --- | --- | --- | --- |
| L1 and L2 (`K M` and `R`) | 0, 1, 2, 3, 4 | 0-5 | The label, the large text and the code change. |
| L20 and L19 (`J` and `N`) | 0, 1, 3, 4 | 0, 1, 3, 4, 5 | The label `New char` stays. |
| L19 and L18 (`N` and `Words of 4`) | 0, 1, 2, 3, 4 | 0-5 | A change of the level kind. |
| L22 and L23 (`E` and `F`) | 0, 1, 4 | 0, 1, 4, 5 | The top halves of the large `E` and `F` are equal, so page 3 stays clean. |
| L63 and L64, L64 and L65 (`Words of 5`, `Max Word Length` 5) | 0, 1 | 0, 1 | The label, the large text and the code row stay the same. |

- The header changes at each step: the level always, the item count at a change of the level kind. The tag and the
  speeds do not change, but they share page 0.
- The longest step sends 6 pages in Sending and 5 pages in Receiving. During auto-repeat, it can take longer than
  80 ms. Then the screen skips an intermediate level, but no step is lost. The last level shows within 100 ms after
  the release (UX-16, D-35, D-43).

#### 5.16.5 Engine facts that this section assumes

`training_spec.md` (owner `architector`) gives the engine interface. This section assumes the facts below. A-L1 to
A-L3 match D-T9, D-T36 and D-T38. A-L6 and A-L7 match D-T46 (task D6 of the approved plan of 2026-10-15). If the
interface differs, report it to `architector`.

| ID | Assumption |
| --- | --- |
| A-L1 | `progress_level()` reads the record image in xdata (fact, `training_spec.md` D-T9). So the main menu reads it at every row draw with no EEPROM access, and after a failed save (F-16) the earned level is the new level in RAM. |
| A-L2 | The engine tells the end screen which pass it was: a pass that advanced the earned level (saved, or `Not saved`), a replay pass (`TRAINING_OUTCOME_PASS_REPLAY`), a pass at index 65535 (`TRAINING_OUTCOME_PASS_TOP`), or a fail. Row 3 maps them as in section 5.15. |
| A-L3 | `training_select_step()` returns false when nothing changed (a limit). The mode then redraws nothing. |
| A-L4 | The start screen can get the item count of the selected level (`koch_item_count()`) for the header. |
| A-L5 | A pass at index 65535 preselects index 65535 (`level + 1` saturated). A pass at index 65534 below an earned index 65535 is a replay and preselects 65535. |
| A-L6 | The selector acts only in phase SELECT (the start screen). In phase END (the end screen), `prev` and `next` change nothing, and the mode redraws nothing. |
| A-L7 | One engine call moves phase END to phase SELECT and keeps the preselected level: `training_reopen_select()` (`training_spec.md` D-T46). After the call, the header and the start screen use the selected level and its item count (A-L4). |
| A-L8 | The Morse table gives the code of every Koch character, prosigns included (`morse_encode()`, `keyer_spec.md`). The start screen uses it for the code row. |

#### 5.16.6 Main menu level (UX-57)

`Receiving` and `Sending` show the earned level at the current speed setting: Receiving at `RX Speed`, Sending at
`TX Speed`. `Free Training`, `Free Input`, `Settings` and `About` show no level. The main menu order is that of
UX-83 (`training_spec.md` D-T74).

```
    0         1         2
    0123456789012345678901234
0  |CW Trainer               | title bar, inverted
1  |Receiving           L12  | selected: highlight x 0-127, 'L12' inverted with the label
2  |Sending              L1  | 'L1' in columns 21-22, normal video
3  |Free Training           >| submenu: '>' in column 24, no level (UX-83)
4  |Free Input               |
5  |Settings                >|
6  |About                    | no marker: it opens a screen, not a list (UX-61)
7  |                         |
```

- Text: `L<n>`, `n` = the earned index plus 1, saturated at 65535 (D-T5). 2 to 6 cells.
- Position: right-aligned, last character in column 22: the value column of the lists (section 4.3). `L65535` uses
  columns 17-22. `Receiving` ends in column 8, so at least 8 blank cells separate the label and the level.
- Video: the same as a value of a value item (section 5.2). On the selected row, the band covers the label and the
  level, so both are inverted. On another row, both are normal video.
- Read-only: `enter` opens the mode, as before. There are no edit markers and no edit mode.
- Update: every draw of the row reads the level (A-L1). The main menu draws its rows when it shows, and the cursor
  move redraws the two rows of the move. So the menu shows the new level after a passed session, after
  `Reset Statistics`, and after a change of `RX Speed` or `TX Speed`. No extra redraw is necessary.
- Page budget: the level is part of its row. A cursor move still dirties two pages.
- Each character speed has its own level (progress key of the plan). After a change of `RX Speed`, the menu can show
  `L1` although the user trained at another speed. The level of the other speed stays stored and shows again when
  the user sets that speed back. The user manual explains it (`technical-writer`).

### 5.17 Startup screen (decision UX-58 to UX-60, UX-63)

Purpose: each power-on shows the product name, the mod and the firmware version for 5 s. Then the main menu shows.
The user can skip the screen with any button. Source: the plan "Firmware version, startup screen and About item"
and the mockup of the user (2026-10-08).

```
    0         1         2
    0123456789012345678901234
0  |                         | blank
1  |                Putikeeg | columns 16-23, right-aligned to column 23
2  | CW Trainer              | 8 x 16 font, cell top-left (7, 16), pages 2 and 3
3  |                         |   (the 8 x 16 line is 80 px wide: this grid drawing is illustrative)
4  | mod by UT2UBM           | columns 1-13
5  |                         | blank
6  |                         | blank
7  |                  v0.1.0 | right-aligned to column 23: columns 18-23 for "v0.1.0"
```

#### 5.17.1 Layout (UX-58)

All text is in normal video. The screen has no title bar and no highlight band.

| String | Font | Cell top-left (x, y) | Cells and pixels | LCD page | Alignment |
| --- | --- | --- | --- | --- | --- |
| `Putikeeg` | 5 x 8 | (82, 8) | row 1, columns 16-23, x 82-121 | 1 | Right: the last character in column 23. |
| `CW Trainer` | 8 x 16 (`FONTS_ID_8X16`) | (7, 16) | 10 cells of 8 px, x 7-86, y 16-31 | 2 and 3 | Left: x 7. |
| `mod by UT2UBM` | 5 x 8 | (7, 32) | row 4, columns 1-13, x 7-71 | 4 | Left: column 1. |
| `v` + `FIRMWARE_VERSION` | 5 x 8 | (122 - 5n, 56), `n` = length of the text. `v0.1.0`: (92, 56) | row 7, columns `24 - n` to 23 | 7 | Right: the last character in column 23 (UX-63). |

Pixel facts (from a decode with `firmware/Tests/tools/gen_font_golden.py`, section 3.3.1):

- `Putikeeg`: ink in y 8-15 (`k` uses cell row 0, `g` uses cell row 7), x 82-120.
- `CW Trainer`: ink in y 18-27 (cell rows 2-11), x 7-85. The text has no descender. So y 16-17 and y 28-31 are off.
- `mod by UT2UBM`: ink in y 32-39 (`d` and `b` use cell row 0, `y` uses cell row 7), x 7-71.
- `v0.1.0`: ink in y 57-62, x 92-120.
- The left ink edge is x 7 on both left lines. The right ink edge is x 120 on both right lines. So the blank margin
  is 7 px on both sides (x 0-6 and x 121-127).
- Pages 0, 5 and 6 have all pixels off. Pixels with x = 0, 1 and 127 are off in all rows.
- The 8 x 16 line fills whole pages 2 and 3, as the item line of the training screens fills pages 3 and 4
  (section 5.11.2).

The screen does not change while it shows: no countdown, no animation, no sound. It is drawn once.

#### 5.17.2 Time and skip (UX-59)

| Name | Value | Use |
| --- | --- | --- |
| `MENU_SPLASH_MS` | 5000 ms | The time from `menu_init()` to the end of the startup screen. Tests can set another value. User decision 2026-10-08 (UX-59). |

- The time counts on the 1 ms tick from `menu_init()`. The screen ends at the first `menu_poll()` that sees an
  elapsed time of 5000 ms or more. Tolerance: +/- 2 ms against the tick, plus one main-loop pass.
- Skip: the first button event of any kind ends the screen at once. This is a press, a repeat or a long event of
  `menu/back`, `prev`, `next` or `enter`. The paddle tip is `enter` here.
- The skip event does nothing else. It does not move the cursor, open an item or close the message that comes next.
- The events after the skip event act on the next screen as usual. If the user keeps `next` held, its repeats from
  400 ms move the cursor in the main menu, the same as in every list. A held `prev` stops on `Receiving` (no wrap on
  a repeat, section 6.3). The long event of the hold does nothing in a list.
- A button that is held at power-on gives no event until the user releases it and presses it again (section 6.2).
  So it does not skip the screen. This includes the held `menu/back` of the display recovery gesture (section 8.1).
- The keyer is off. Tap mode is off. Nothing sounds. A plug insertion can give one `enter` (D-5). It only skips the
  screen.

End of the screen:

- Normal start: the main menu with the cursor on `Receiving`. The main menu is drawn in full.
- Display recovery start: the `Display Defaults` message (section 5.8, UX-60). When the user closes the message, the
  main menu shows.

#### 5.17.3 Display recovery start order (UX-60)

The order is: the startup screen, then the `Display Defaults` message, then the main menu. Reasons:

- The default contrast and backlight apply before the first frame (section 8.1). So the startup screen is the first
  readable frame, and it shows the user that the recovery worked.
- The message must stay until the user closes it. If the message came first, the startup screen comes after the
  `OK` and delays the main menu by 5 s.
- Every start has the same first screen. One sequence is simpler to test and to explain.
- The skip event does nothing else (UX-59). So a press that skips the startup screen never closes the message by
  accident. The user always sees the message.

Rejected: the message first and then the startup screen (5 s of delay after the user closed the message). No startup
screen on a recovery start (two start sequences for a rare path, and the user does not see the version).

#### 5.17.4 Version text (UX-63)

- `FIRMWARE_VERSION` is `MAJOR.MINOR.PATCH`: digits and dots only, ASCII (UX-11). It is `0.1.0` in this version.
- Maximum length: 17 characters. The `About` row `Version ` + version then ends in column 24 at most (section 5.18).
  The startup text `v` + version is 2 to 18 cells, from column 6 at the earliest.
- Start column of the startup text: `24 - n`. Examples: `v0.1.0` (n = 6) column 18, x 92. `v10.12.3` (n = 8)
  column 16, x 82. 18 cells: column 6, x 32.
- A longer version must stop the build. A cut text on the glass is a defect (section 4.1). `architector` decides
  where the build checks the length (the CMake check of `firmware/VERSION` or a compile-time check in C).
- Both screens build the text at compile time. The width is a constant, so the right alignment needs no run-time
  measure.

Reason for column 23 on the startup screen, not column 24 or 22: the screen has no title bar and no value fields.
Column 1 on the left and column 23 on the right give the same blank margin on both sides. The mockup of the user
also has blank space on both sides: a blank cell on the left of the left lines, and blank cells on the right of the
right lines.

### 5.18 About screen (decision UX-61, UX-62)

Purpose: the user can read the name, the mod, the firmware version and the project link at any time. The text
comes from the layout that the user chose (2026-10-08).

#### 5.18.1 `About` item in the main menu (UX-61)

- The sixth item of the main menu, after `Settings`, in row 6 (section 5.16.6, UX-83). Label `About`. Kind: info
  screen.
- No marker and no value. The `>` marker means "opens a list" (section 5.2). `Free Input`, `Receiving`, `Sending`
  and `Reset Statistics` open a screen and have no marker. `About` also opens a screen.
- Cursor: `prev` on `Receiving` wraps to `About`. `next` on `About` wraps to `Receiving`. A held `next` stops on
  `About` (section 6.3).

Rejected: `>` on the `About` row (it promises a list). A `...` suffix (no other item uses it).

#### 5.18.2 Layout (UX-62)

```
    0         1         2
    0123456789012345678901234
0  |About                    | title bar, inverted
1  |Putikeeg CW Trainer      | columns 0-18
2  |mod by UT2UBM            | columns 0-12
3  |Version 0.1.0            | columns 0-12: "Version " + FIRMWARE_VERSION
4  |                         | blank
5  |https://github.com/Quard/| columns 0-24
6  |putikeeg_cw_trainer__    | columns 0-20
7  |ut2ubm                   | columns 0-5
```

| Row | Text | Cell top-left (x, y) | Columns | Video |
| --- | --- | --- | --- | --- |
| 0 | `About` | (2, 0) | 0-4 | Inverted title bar, x 0-127 (section 5.1). |
| 1 | `Putikeeg CW Trainer` | (2, 8) | 0-18 | Normal. |
| 2 | `mod by UT2UBM` | (2, 16) | 0-12 | Normal. |
| 3 | `Version ` + `FIRMWARE_VERSION` | (2, 24) | 0-12 for `0.1.0`, at most 0-24 (UX-63) | Normal. |
| 4 | none | - | - | All pixels off. |
| 5 | `https://github.com/Quard/` | (2, 40) | 0-24 | Normal. |
| 6 | `putikeeg_cw_trainer__` | (2, 48) | 0-20 | Normal. |
| 7 | `ut2ubm` | (2, 56) | 0-5 | Normal. |

- The text is left-aligned in column 0, not centered as on the message screen. Reason: the link uses three rows.
  One left edge makes the three rows read as one text, and rows 1-3 keep the same edge.
- The link is `https://github.com/Quard/putikeeg_cw_trainer__ut2ubm`. It breaks after column 24 and after `__`.
  No hyphen is added, because a hyphen changes the link. The user manual gives the full link
  (`technical-writer`).
- The screen has no highlight band and no `OK` button. It has no choice, and the link uses the rows that a button
  needs. The title tells the user where they are. `enter` and `menu/back` close the screen, the same as on the
  message screen.
- The text is static. When the screen opens, it is drawn in full. After that, it does not change.
- Pixels with x = 0, 1 and 127 are off in rows 1-7.
- `Putikeeg CW Trainer` and `mod by UT2UBM` are the same names as on the startup screen.

#### 5.18.3 Controls (UX-62)

| Event | Effect |
| --- | --- |
| `enter` press (also the paddle tip) | The main menu, cursor on `About`. |
| `menu/back` press | Same as `enter`. |
| `prev`, `next`: press and repeat | Nothing. |
| Long `menu/back`, `prev`, `next` | Nothing. |
| Long `enter` | No event (tap mode off). |

- "Nothing" means the same as in section 6.1: no state change, no redraw, no dirty page, no sound.
- The keyer is off. Nothing sounds on this screen.
- The `enter` press that opens `About` acts at the press. Its release gives no event. So the screen stays open until
  the next press.

### 5.19 `Settings > Training` (decision UX-74, UX-75, UX-79, UX-81)

Purpose: the user sets how a training session runs. The list holds the attempt limit of each training mode, the
word length, the Sending code row and the Sending bar. Source: the plans of 2026-11-02 and 2026-11-03 (user
decisions).

Settings list in browse mode, cursor on `Training`, default values:

```
    0         1         2
    0123456789012345678901234
0  |Settings                 | title bar, inverted
1  |CW                      >|
2  |Training                >| selected: highlight x 0-127, y 17-23
3  |Prosigns           Both  |
4  |Display                 >|
5  |Reset Statistics         |
6  |                         | blank: the list has 5 items
7  |                         | blank
```

`enter` on `Training` opens the Training list with the cursor on its first item (section 6.1). Default values:

```
    0         1         2
    0123456789012345678901234
0  |Settings > Training      | title bar, inverted: 19 characters, no i/n mark (5 items)
1  |RX Attempts           3  | selected: highlight x 0-127, y 9-15
2  |TX Attempts           3  |
3  |Max Word Length       5  |
4  |Show CW Code         On  |
5  |TX Char Marker       On  | 'On' in columns 21-22 (UX-79)
6  |                         | blank: the list has 5 items
7  |                         | blank
```

The same rows with both attempt items at `Unlimited`:

```
    0         1         2
    0123456789012345678901234
1  |RX Attempts   Unlimited  |   'Unlimited' in columns 14-22
2  |TX Attempts   Unlimited  |
```

Edit mode (section 5.4) with fw 9: the value field is columns 14-22, `<` is in column 12, column 13 is blank, and `>`
is in column 24. The highlight band is x 61-127 (row 1: y 9-15). The label `RX Attempts` (columns 0-10) stays in
normal video. Its ink ends at x 55. Column 11 is the one blank column between the label and the band (fit rule
11 <= 11).

```
    0         1         2
    0123456789012345678901234
1  |RX Attempts           3 >|   3 (the default, first value): only '>'
1  |RX Attempts < Unlimited  |   Unlimited (last value): only '<'
```

From `3`, one `next` press gives `Unlimited`. A second `next` changes nothing. `prev` goes back.

`TX Char Marker` (UX-79), fw 3. Browse mode: `On` in columns 21-22, `Off` in columns 20-22. Edit mode (section 5.4):
the value field is columns 20-22, `<` is in column 18, column 19 is blank, and `>` is in column 24. The band is
x 91-127 (row 5: y 41-47). The label (columns 0-13) stays in normal video. Columns 14-17 are blank.

```
    0         1         2
    0123456789012345678901234
5  |TX Char Marker       On >|   On (the default, first value): only '>'
5  |TX Char Marker    < Off  |   Off (last value): only '<'
```

From `On`, one `next` press gives `Off`. A second `next` changes nothing. `prev` goes back.

| Item | Value |
| --- | --- |
| Title | `Settings > Training` (19 characters). The list has 5 items. It fits the window of 7 rows (rows 1-5, rows 6-7 blank), so it does not scroll and shows no `i/n` mark (section 5.5, UX-81). |
| Items in order | `RX Attempts`, `TX Attempts`, `Max Word Length`, `Show CW Code`, `TX Char Marker` (section 5.3). |
| `RX Attempts`, `TX Attempts` | Choice, fw 9. Values in order: `3`, `Unlimited`. `prev` goes towards `3`, `next` towards `Unlimited`. No wrap. Default `3`. |
| `Max Word Length`, `Show CW Code` | The values, ranges, defaults and field widths do not change. Only the list changes. The stored values stay (F-27). |
| `TX Char Marker` | Choice, fw 3. Values in order: `On`, `Off`. `prev` goes towards `On`, `next` towards `Off`. No wrap. Default `On`. A record of layout version 1, 2 or 3 gives `On` (F-27, UX-79). `On`: the Sending bar is under the next character of a word item. `Off`: the bar is under the first character until the first correct character of the attempt, then off until a result with a wrong check (section 5.13.5, UX-80, UX-82). |
| Back | `menu/back` in browse mode opens Settings with the cursor on `Training`. This step does not save. |
| Save | The rule of section 7 (UX-15): on the exit from Settings, after an edit step. |
| Effect | At the next start of the mode (UX-49). `RX Attempts` acts in Receiving. `TX Attempts` and `TX Char Marker` act in Sending. A new session after the end screen keeps the value of the mode start. The edit gives no effect in the menu, no sound and no preview. Free Input does not use these items. |

The user reads a row as a short sentence: `RX Attempts 3` or `RX Attempts Unlimited`. The value `3` is the same
number as in the status `Try 2 of 3`.

### 5.20 Unlimited attempts and skip (decision UX-76 to UX-78)

Purpose: the user can practise an item until it is correct, and can give up on an item at any time. The score and
the level logic do not change. Only an item that is correct on the first attempt gives a point (section 5.15). A
retry and a skip never give a point.

#### 5.20.1 Status line with unlimited attempts (UX-76)

The mode reads its attempt setting once at the mode start (UX-49): `RX Attempts` in Receiving, `TX Attempts` in
Sending.

| Setting | After a wrong check | Retry status (row 1, centered) |
| --- | --- | --- |
| `3` | Attempts 1 and 2: the `Wrong` result, then the retry. Attempt 3: the answer (section 5.14). | `Try 2 of 3`, `Try 3 of 3` (UX-46, no change) |
| `Unlimited` | Every wrong check: the `Wrong` result for `TRAINING_WRONG_MS` (1200 ms), then the retry. The answer shows only after a skip (section 5.20.2). | `Try <N>`. `N` is the number of the attempt: the wrong attempts of the item plus 1, with no leading zeros. `N` is 2 to 99. From attempt 100 on, the text is `Try 99+`. |

Start column = floor((25 - length) / 2):

| Text | Cells | Start column |
| --- | --- | --- |
| `Try 2` to `Try 9` | 5 | 10 |
| `Try 10` to `Try 99` | 6 | 9 |
| `Try 99+` | 7 | 9 |
| `Try 2 of 3`, `Try 3 of 3` (setting `3`) | 10 | 7 |

```
    0         1         2
    0123456789012345678901234
1  |          Try 4          |   Unlimited, attempt 4: column 10
1  |         Try 12          |   attempt 12: column 9
1  |         Try 99+         |   attempt 100 and later: column 9
```

- The result texts and the retry moment are the same as in section 5.14: Receiving `Wrong`, Sending `Wrong: <text>`
  or `Wrong: pause too long`, then the one redraw of the retry moment.
- The text has no `of <limit>`, because there is no limit to show. The missing `of 3` is the only sign of the
  setting on the session screen. The user chose the setting in the menu.
- The engine counter of wrong attempts stops at 255 (plan). The text stops at attempt 100, far below that point.
  So the screen never shows a wrong count after the counter stops.

#### 5.20.2 Skip with a long `next` (UX-77)

A long `next` (a hold of 800 ms, section 6.2) ends the current item at once, with every attempt setting. The result
is the result of the third wrong attempt, with a skip text (sections 5.20.3 and 5.20.4). The state at the long
event decides, not the state at the press.

| State at the long event | Receiving | Sending |
| --- | --- | --- |
| Start screen | Nothing. The repeats of the hold step the level (UX-55). | Same |
| Start pause | Nothing | Nothing |
| Item | Skip | Skip |
| `Wrong` result, attempts left (1200 ms) | Skip | Skip |
| `Correct` result | Nothing | Nothing |
| Answer state (Receiving) or failed result (Sending), after the third wrong attempt or a skip | Nothing | Nothing |
| Blank moment | Nothing | Nothing |
| Session end screen | Nothing (UX-69) | Nothing (UX-69) |

"Nothing" means: no state change, no redraw, no sound (section 6.1).

Button events:

- Receiving (tap mode, section 6.8): a hold of `next` gives only the long event at 800 ms. Its release gives no tap.
  So a skip never selects run 2. A `next` tap (released before 800 ms) selects run 2, with no change.
- Sending (tap mode off, section 6.9): the press event of `next` comes first, at the press, and the repeats come from
  400 ms. The session ignores both (UX-24). The long event at 800 ms skips. The release does nothing. The keyer runs
  on during the hold.
- A `next` hold that starts on the start screen gives its long event in the start pause at the latest (1000 ms):
  nothing happens. In Receiving, tap mode drops that hold (section 6.2).

Effect on the score and the attempts:

- The skipped item gives no point. This is also true for a skip in the first attempt with no wrong check.
- The skip is not a check, and it uses no attempt.
- With the setting `3`, a skip in attempt 1 or 2 ends the item before the third attempt.
- The header item number changes only at the blank moment, as after the third wrong attempt.

Accepted risk (UX-77): a hold can start in the `Correct` result or in the blank moment and reach 800 ms in the next
item. Then it skips that new item. In Receiving, this needs a hold that starts 300 ms or later after a correct check
(600 ms `Correct` plus 500 ms blank moment). In Sending, 100 ms or later (600 ms plus 300 ms). The user holds `next`
only to skip, so this needs a deliberate hold at the wrong moment. The loss is one point. A guard needs the press
time of a hold, and tap mode does not give it. D-52 checks the risk on the device.

#### 5.20.3 Receiving skip result (UX-78)

The skip shows the answer state of UX-64. Only the status text is different. Character item 7 of 50, the answer is
K:

```
    0         1         2
    0123456789012345678901234
0  |RX 20/15 L12         7/50| header, inverted, no change
1  | Skipped. The answer is: | status: 23 cells, start column 1
2  |                         |
3  |            K            | item line: the answer at x 60, no block, no bar
4  |            K            |
5  |                         | blank
6  |_____ _____ ____ ________| four key bars, y 55, no change
7  |                     Next| enter field only: Next at x 107 (Finish at x 97 on the last item)
```

Word item of 4 characters, after a skip with one pick done:

```
1  | Skipped. The answer is: |
3  |      K  M  R  S         |   K at x 36, M at x 52, R at x 68, S at x 84 (illustrative), no block, no bar
```

One redraw at the skip:

| Area | Change |
| --- | --- |
| Status (row 1) | `Skipped. The answer is:` |
| Item line | The correct item in the layout of section 5.11.2, with no block and no bar. The picks and the wrong picks go away. |
| Row 7 | Only `Next`, or `Finish` on the last item, in the `enter` field (section 5.14). The current group is dropped. |
| Key bars, header | No change |
| Sound | A running playback stops (the tone falls in the `Ramp` time). Then the answer plays once from its start. |

After the skip, the state works as the answer state of UX-64. It has no time limit. An `enter` tap (or a short tip
closure) continues. A long `enter` plays the answer again. The other taps, a long `prev` and a long `next` do
nothing. A long `menu/back` exits. If the item is not the last item, the blank moment and the next item follow. After
the last item, the session end screen follows.

#### 5.20.4 Sending skip result (UX-78)

Status `Skipped` (7 cells, start column 9). The result stays for `TRAINING_FAILED_MS` (2500 ms) from the skip. Then
the blank moment (300 ms) and the next item follow. After the last item, the session end screen shows at once.

The reference character is the character under the bar. The bar does not move at the skip:

| Skip in | Bar (word item) | Row 5 |
| --- | --- | --- |
| Item | Under the next character to key. If the user keyed no correct character in this attempt, under the first character. | The code of that character |
| A `Wrong: <character>` result | Under the wrong position, where the bar already is (section 5.14) | The code of the expected character at that position: the same code as after a third wrong attempt |
| A `Wrong: pause too long` result | Under the next character, where the bar already is (UX-52) | The code of that character |
| Character item, Item or `Wrong` result | No bar | The code of the item character |

- Row 5 shows the code for every `Show CW Code` value, as the failed result does (UX-50, UX-52). The marks are
  centered (section 5.13.3).
- Row 5 shows the code of one character, not of the rest of the word. The rest of a word can need about 40 marks,
  more than the 128 px of a row. One code is also the rule of the failed result, so the user learns one rule.
- Item line: the glyphs do not change. A word item keeps only its bar. A character item shows no mark.
- With `TX Char Marker` = `Off` (UX-80, UX-82), Item shows the bar under the first character only before the first
  correct character of the attempt. A skip at that time keeps the bar there. After the first correct character,
  Item shows no bar, and the skip draws the bar at the place of the table above, in the same redraw as `Skipped`.
  A skip in a `Wrong` result keeps the bar of that result. So the user sees
  where they stopped for both values.
- Row 7 does not change at the skip. With `Show CW Code` = `On`, it keeps its marks: the last keyed character, or the
  first elements of a character in progress. With `Off`, it stays off.
- A character in progress at the skip is dropped. Its later elements draw no mark, and its CHAR_GAP gives no check
  (section 5.13.2). Elements in the 2500 ms are dropped, as in every delay. The keyer and its sidetone run on.
- The blank moment clears rows 1-7, as after every result.
- In a Vary Speed session, the speed band stays in row 6 with no change during the skip result. Row 5 holds the code
  as above (UX-104, section 5.22.9.4).

Word `KMRS`. The user keyed K, then gave a long `next` in Item (`Show CW Code` = `On`). The screen is the same for
both `TX Char Marker` values:

```
    0         1         2
    0123456789012345678901234
0  |TX 20/20 L20         3/10| header, inverted, no change
1  |         Skipped         | status, start column 9
2  |                         |
3  |      K  M  R  S         | item line, no change (illustrative)
4  |         ==              | bar under M (x 52-58): the next character to key
5  |           -- --         | the code of M, centered: dashes at x 56-61 and 65-70 (illustrative)
6  |                         |
7  |-- - --                  | row 7, no change: the marks of K (illustrative)
```

Character item K. The user keyed nothing, then gave a long `next` in Item:

```
    0         1         2
    0123456789012345678901234
1  |         Skipped         | status, start column 9
3  |            K            | item line: K at x 60, no bar
4  |            K            |
5  |          -- - --        | the code of K, centered: x 54-73 (illustrative)
7  |                         | row 7 off: nothing keyed
```

Example timelines:

```text
Sending, skip in Item:    long 'next' at 0 (pressed at -800): 'Skipped', row 5 code ... blank 2500-2800
                          ... next item 2800
Sending, skip in Wrong:   CHAR_GAP of N at 0: 'Wrong: N' ... long 'next' at 700: 'Skipped', the bar stays, row 5 code
                          ... no retry at 1200 ... blank 3200-3500 ... next item 3500
Receiving, skip in Item:  long 'next' at 0: the playback stops, 'Skipped. The answer is:', 'Next', the answer plays
                          ... no time limit ... 'enter' tap at T: blank T to T + 500 ... next item and playback T + 500
```

#### 5.20.5 Engine facts that this section assumes

Sources: `training_spec.md` D-T53 to D-T59 (owner `architector`), checked against `firmware/src/modes/training.c`,
`sending.c`, `receiving.c` and `training_screen.c` on 2026-11-02.

- E-1. A skip gives `TRAINING_CHECK_FAILED` and sets `training_is_skipped()` (D-T55). The screens read the flag for
  the status text in both modes (UX-78), and for the bar and row 5 in Sending. The play and hold path of Receiving
  stays the failed path.
- E-2. A wrong check in Sending adds the rejected character (or `TRAINING_CHAR_WORD_SPACE`) to the answer. A skip in
  a `Wrong` result removes it again (D-T54 (2)). So after every skip, the slot of the reference character of section
  5.20.4 is `training_answer_length()` (D-T54 (6), D-T59 (1)). After a third wrong attempt, it stays
  `training_answer_length() - 1`. The visible rule of section 5.20.4 is the same in both cases: the bar does not
  move.
- E-3. `tx_draw_item_line()` moves the bar back by one slot after a FAILED that is not a skip. After a skip, it must
  not move the bar. With an empty answer, `0 - 1` gives slot 255 (D-T59 (1)).
- E-4. A skip in a `Wrong` result ends the 1200 ms at once. No retry follows. Sending counts `TRAINING_FAILED_MS` from
  the skip (D-T54 (3)).
- E-5. The wrong-attempt counter stops at 255 (D-T53). The cap of the status needs only this 8-bit counter. If the
  wrong attempts are 99 or more, the text is `Try 99+`.
- E-6. Row 5 after a skip shows one code. `training_screen_draw_code_group()` draws it with an empty second pattern
  (D-T59 (4)).
- E-7. `TX Char Marker` (UX-80, UX-82, `training_spec.md` D-T64): with `Off`, in ITEM only, `tx_draw_item_line()`
  draws the bar only while the answer of the attempt is empty (no correct character yet). Then the bar is under
  slot 0. With a non-empty answer, it returns after the item text. The RESULT branch is the same for both values, so
  the slot rule of E-2 and E-3 does not change. `training_screen_draw_item_text()` clears the item rows, and the
  retry starts with an empty answer (D-T6), so the retry draws the bar under slot 0 for both values. `architector`
  owns the contract change in `training_spec.md`.

### 5.21 Free Training and the Callsigns program (decision UX-83 to UX-91)

Purpose: the user practises callsigns in Receiving (RX) or Sending (TX). A free session never changes the learning
progress. Source: the plan of 2026-11-03 (user decisions Q1 to Q16) and `training_spec.md` section 23 (D-T73 to
D-T98, FT-1 to FT-10, owner `architector`). This section is task D10. It closes the open items U-37 to U-44 of
`training_spec.md` section 23.11. The terms are those of `GLOSSARY.md`: Free Training, program, character set,
callsign, learned characters, mode.

The user decisions that this section takes as fixed:

- Main menu order: `Receiving`, `Sending`, `Free Training`, `Free Input`, `Settings`, `About` (D-T74).
- Free Training holds the program `Callsigns`. Section 5.22 adds the second program `Vary Speed` (UX-92).
- The configuration screen has the rows `Mode` (RX or TX, default RX) and `Chars` (Learned or Full, default
  Learned) and a start action. The rows work as the choice rows of Settings. The values stay in RAM until a
  power-off (D-T75).
- Learned with no digit learned shows a message and does not start (D-T77).
- A session has 20 callsigns (D-T84). The end screen shows the score, with no pass and no fail (D-T89).
- `enter` on the end screen opens the configuration screen. `menu/back` on the configuration screen opens the Free
  Training list (D-T89). A long `menu/back` opens the Free Training list from every state (D-T97).

Screen flow:

```text
main menu --enter on 'Free Training'--> Free Training list --enter on 'Callsigns'--> configuration screen
configuration screen --enter on 'Start'--> start pause -> 20 items (RX or TX session screens) -> free end screen
free end screen --enter--> configuration screen (same Mode and Chars, focus on 'Start')
free end screen --menu/back--> Free Training list, cursor on 'Callsigns'
configuration screen --menu/back--> Free Training list, cursor on 'Callsigns'
Free Training list --menu/back--> main menu, cursor on 'Free Training'
every Callsigns state --long menu/back--> Free Training list, cursor on 'Callsigns'
```

#### 5.21.1 Main menu and the Free Training list (UX-83)

Main menu (section 5.16.6). `Free Training` is the third item, in row 3. It is a submenu, so it shows `>` in column
24 and no value (D-T96). `Free Input` moves to row 4, `Settings` to row 5 and `About` to row 6. Row 7 stays blank.
Six items fit the 7 rows, so the main menu does not scroll and shows no `i/n` mark (section 5.5).

```
    0         1         2
    0123456789012345678901234
0  |CW Trainer               | title bar, inverted
1  |Receiving           L12  |
2  |Sending              L1  |
3  |Free Training           >| selected: highlight x 0-127, y 25-31, '>' inverted with the label
4  |Free Input               |
5  |Settings                >|
6  |About                    |
7  |                         | blank
```

`enter` on `Free Training` opens the Free Training list with the cursor on `Callsigns`:

```
    0         1         2
    0123456789012345678901234
0  |Free Training            | title bar, inverted: 13 characters, no i/n mark (2 items)
1  |Callsigns                | selected: highlight x 0-127, y 9-15. No value, no marker
2  |Vary Speed               | the second program (section 5.22.1, UX-92). No value, no marker
3  |                         | blank
4  |                         | blank
5  |                         | blank
6  |                         | blank
7  |                         | blank
```

| Item | Value |
| --- | --- |
| Title | `Free Training`, the label of the item that opened the list (section 5.1). |
| Items | `Callsigns`, then `Vary Speed` (UX-92). Kind: mode. Each opens a screen, so it has no `>` (UX-61). It shows no level (D-T96). |
| Cursor | The list opens with the cursor on `Callsigns`. A `prev` or `next` press moves the cursor and wraps. A repeat stops at `Callsigns` or `Vary Speed` (section 5.22.1). |
| `enter`, or the paddle tip | The configuration screen of the selected program: Callsigns (section 5.21.2) or Vary Speed (section 5.22.2). |
| `menu/back` | The main menu, with the cursor on `Free Training`. No EEPROM access. |
| Long events | Nothing, as in every list (section 6.1). |

A later program goes into this list as a new mode item. With 7 items or more, the scroll rule of section 5.5
applies.

#### 5.21.2 Configuration screen (UX-84, UX-85, UX-86)

Section 5.23.2 adds the `Portable` row in row 3 and a fourth focus place (UX-107). Where the two differ, section
5.23.2 wins.

The screen is the first state of the Callsigns mode screen. The engine phase is IDLE (FT-2). No session runs: no
player, no keyer, no sound. Tap mode is off. The tip of the paddle socket is `enter` (FT-9).

First entry after a power-on. The RX level is L12 at `RX Speed`. The focus is on `Start`:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                | title bar, inverted
1  |Mode                 RX  | 'RX' in columns 21-22
2  |Chars       Learned L12  | 'Learned L12' in columns 12-22
3  |                         | blank
4  |                         | blank: message line 1 (section 5.21.3)
5  |                         | blank: message line 2
6  |                         | blank
7  |          Start          | 'Start' in columns 10-14, band x 47-81, y 57-63
```

The same screen with the focus on `Mode`. `Start` is plain text:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                |
1  |Mode                 RX  | selected: highlight x 0-127, y 9-15
2  |Chars       Learned L12  |
7  |          Start          | 'Start' in columns 10-14, normal video, no band
```

Mode TX and Chars Full. The focus is on `Chars`:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                |
1  |Mode                 TX  |
2  |Chars              Full  | selected: highlight x 0-127, y 17-23. 'Full' in columns 19-22
7  |          Start          | normal video
```

| Row | Pixels | Content | Rule |
| --- | --- | --- | --- |
| 0 | y 0-7 | `Callsigns` | Title bar (section 5.1): the label of the item that opened the screen. Inverted. |
| 1 | y 8-15 | `Mode` and `RX` or `TX` | Choice row, fw 2. The value ends in column 22 (section 4.3). |
| 2 | y 16-23 | `Chars` and `Learned L<n>` or `Full` | Choice row, fw 14 (UX-86). The value ends in column 22. |
| 3 | y 24-31 | Blank | All pixels off. |
| 4-5 | y 32-47 | The "no digit learned" message, or blank | Section 5.21.3. |
| 6 | y 48-55 | Blank | All pixels off. |
| 7 | y 56-63 | `Start` | `Start` in columns 10-14 (x 52-76). With the focus: inverted inside the band x 47-81, y 57-63, and the gap line y 56 off across the band. This is the `Start` band of the training start screen (section 5.16.1). Without the focus: normal video, no band. |

Value texts:

| Row | Label | Values in order | fw | Default |
| --- | --- | --- | --- | --- |
| 1 | `Mode` | `RX`, `TX` | 2 | `RX` |
| 2 | `Chars` | `Learned L<n>`, `Full` | 14 | `Learned L<n>` |

- `RX` = receive and `TX` = send, the abbreviations of UX-3 and of the session header.
- Fit rule (section 5.3): `Mode` uses 4 of 18 allowed, `Chars` 5 of 6 allowed.
- `Learned L<n>`: `n` is the shown level of the mode of row 1 at the speed of that mode (UX-86). It has 10 to 14
  characters: `Learned L1` to `Learned L65535`.

Focus (UX-84):

- The focus is on one of three places: `Mode`, `Chars` or `Start`. There is exactly one highlight band (UX-2).
- On `Mode` or `Chars`, the band covers the whole row (x 0-127), as a list row in browse mode (section 5.2).
- On `Start`, the band covers only the button (x 47-81), as on the training start screen.
- At each opening of the screen, the focus is on `Start` and edit mode is off. The openings are the entry from the
  Free Training list, the `enter` press on the free end screen, and a new entry after a long `menu/back`.
- `next` moves the focus down: `Mode`, `Chars`, `Start`, then back to `Mode`. `prev` moves it up. A press wraps. A
  repeat stops at `Mode` or `Start` and does not wrap (UX-13).

Value controls (UX-85). These are the controls of a choice row in Settings (sections 5.4 and 6.1):

- `enter` on `Mode` or `Chars` starts edit mode. The band shrinks to the value field, and the markers `<` and `>`
  show the possible steps (UX-4).
- In edit mode, `prev` gives the previous value and `next` the next value. A step stops at the first and the last
  value. It does not wrap (UX-13). The new value is in RAM at once (D-T75).
- `enter` or `menu/back` ends edit mode and keeps the value. A `menu/back` press in edit mode does not leave the
  screen.
- If `Chars` is Learned, a Mode step also changes the level in `Learned L<n>`, in the same redraw.

Edit mode of `Mode` (fw 2: `<` in column 19, value in columns 21-22, `>` in column 24, band x 96-127):

```
    0         1         2
    0123456789012345678901234
1  |Mode                 RX >|   RX, the first value: only '>'
1  |Mode               < TX  |   TX, the last value: only '<'
```

Edit mode of `Chars` (fw 14: `<` in column 7, value in columns 9-22, `>` in column 24, band x 36-127). The label
`Chars` (columns 0-4) stays in normal video. Column 5 is the blank column between the label and the band:

```
    0         1         2
    0123456789012345678901234
2  |Chars       Learned L12 >|   Learned, the first value: only '>'
2  |Chars  <           Full  |   Full, the last value: only '<'
2  |Chars    Learned L65535 >|   the widest value: columns 9-22
```

Start action (UX-85):

- `enter` (or the tip) with the focus on `Start` acts at the press. It computes the character count of FT-3.
- If `callsign_is_possible()` returns true, the session starts (FT-4): the screen of section 5.21.4 shows, and the
  start pause runs (`TRAINING_START_MS`, 1000 ms).
- If it returns false, no session starts. The message of section 5.21.3 shows. The focus stays on `Start`.
- The `enter` press that opens the screen gives one event only. So it opens the screen and does not start a
  session. The press that starts a session gives no event at its release (FT-9).

#### 5.21.3 "No digit learned" message (UX-87)

With `Portable` `On`, the message of section 5.23.4 shows in place of this message (UX-109). With `Off`, this
section holds with no change.

A start with Learned and no digit in the learned characters shows two lines in rows 4 and 5. Mode TX, TX level L1:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                |
1  |Mode                 TX  |
2  |Chars        Learned L1  |
3  |                         |
4  |  No digit learned yet   | 20 cells, column 2
5  |  Use Full or reach L25  | 21 cells, column 2
6  |                         |
7  |          Start          | the focus stays on Start: band x 47-81
```

| Item | Value |
| --- | --- |
| Text | Row 4: `No digit learned yet`. Row 5: `Use Full or reach L25`. Normal video, centered: start column = floor((25 - length) / 2). |
| When it shows | If `callsign_is_possible()` is false, an `enter` press (or a tip closure) on `Start` shows it (D-T77). Only Learned can give this result. |
| How long | No time limit. The device has no timeout (section 6.1). |
| What clears it | A value step of `Mode` or `Chars` (the reason of the message can change), or any exit from the screen. A focus move and the start or end of edit mode keep it. A second blocked start keeps it and redraws nothing. |
| After a clear | A new blocked start shows it again. |
| State | One flag in the screen state of FT-1. Each opening of the screen clears it. |

- The text names the two ways out. `Full` is a value on the same screen. `L25` is the level that removes the block.
- `L25` is fixed text. It is true for the Koch order of `training_spec.md` section 5.6 and the check of D-T77: level
  index 23 (L24) blocks, and index 24 (L25) starts. A change of the Koch order or of `callsign_is_possible()` must
  update the text. V-234 proves it.
- The level of the message is the level at the speed of the mode, the level that row 2 shows. So the user compares
  `L1` in row 2 with `L25` in row 5.
- No sound. The two lines are the only feedback.

#### 5.21.4 Session screens and header (UX-88)

From the start action to the end screen, the screens are those of a Receiving or Sending word session. Sections
5.11 to 5.14 and 5.20 apply (D-T85 to D-T87). Only the header and the end screen differ.

Header (section 5.11.1). The level field shows the program name `Callsigns` in place of `L<level>`. The item field
shows `<i>/20`.

```
    0123456789012345678901234
0  |RX 32/32 Callsigns   1/20|   the start pause and item 1 at the default RX speeds
0  |TX 20/20 Callsigns  12/20|   item 12 at the default TX speeds
0  |TX 5/5   Callsigns  20/20|   the speed field is 3 cells wide, the name stays in column 9
```

| Field | Cells | Text |
| --- | --- | --- |
| Mode tag | 0-1 | `RX` or `TX`, the Mode of the session (FT-8). |
| Speed | from column 3, 3 to 5 cells | As in section 5.11.1: `RX Speed`/`RX Eff. Speed` or `TX Speed`/`TX Eff. Speed`. |
| Program | columns 9-17 | `Callsigns`, 9 cells. Fixed for the whole session. |
| Item | right-aligned, last character in column 24, 4 or 5 cells | `<i>/20`, from `training_shown_item_number()` and `training_item_count()`. The "next item" rule of section 5.11.1 applies: the start pause shows `1/20`. |

- At least 2 blank cells (columns 18-19) stay between the program name and the item field. With `1/20` to `9/20`,
  3 cells stay blank.
- The longest header is `RX 50/50 Callsigns  20/20`: 25 cells.
- The tag, the speeds and the program name do not change in a session.
- The session start draws rows 0-7 (FT-4). Page 0 changes from the title `Callsigns` to the header.

Session body: the rules of Receiving and Sending apply with no change. In short:

- RX: the group keyboard with the character set of `Chars` (D-T86), slots for the callsign (3 to 6 characters), the
  replay, the undo, the answer state with `Next` or `Finish`, and the skip.
- TX: the callsign in the item line, the bar under the next character, the word-space error and the pause limit of
  a word (UX-52), `Show CW Code`, and the skip.
- The retry status follows `RX Attempts` or `TX Attempts` (section 5.20.1).
- `Max Word Length` does not apply (D-T83).

#### 5.21.5 Free end screen (UX-89, UX-90)

After item 20, the free end screen shows. Its frame is that of the session end screen (section 5.15, UX-68): the
header in row 0, the score in row 2, `OK` in row 7. It has no pass and no fail text (D-T89).

```
    0         1         2
    0123456789012345678901234
0  |RX 32/32 Callsigns  20/20| header of the session that ended
1  |                         | blank: a free session never saves, so never 'Not saved'
2  |       Score 17/20       | column 7
3  |                         | blank: no pass or fail text
4  |                         | blank
5  |                         | blank
6  |                         | blank
7  |           OK            | 'OK' in columns 11-12, band x 52-71, y 57-63, always focused
```

| Row | Text | Rule |
| --- | --- | --- |
| 0 | Header | The header of the session that ended, with `20/20` (section 5.21.4). It does not change on the end screen. |
| 1 | Blank | A free session never writes the progress (D-T90), so `Not saved` never shows. |
| 2 | `Score <c>/20` | `c` = items correct on the first attempt, `training_score()`. 10 or 11 cells, start column 7. |
| 3-6 | Blank | All pixels off. Row 3 holds no result text. |
| 7 | `OK` | The `OK` band of section 5.15: text columns 11-12 (x 57-66), band cells 10-13 (x 52-71, y 57-63), gap line y 56 off across the band. Always focused. The only highlight. |

Examples: `Score 0/20` (10 cells), `Score 9/20` (10 cells), `Score 20/20` (11 cells). All start in column 7.

Controls of the free end screen (UX-90). Tap mode is off and the keyer is off (FT-9), so every event acts at the
press:

| Event | Effect |
| --- | --- |
| `enter` press, or a paddle tip closure | The configuration screen with the same Mode and Chars, focus on `Start`, no message (section 5.21.2). No session starts. |
| `menu/back` press | The Free Training list, with the cursor on `Callsigns`. No EEPROM access. |
| `prev` or `next`, press or repeat | Nothing. |
| Long `menu/back` | Nothing. The press of the same hold already opened the Free Training list. |
| Long `prev`, long `next` | Nothing. |
| Long `enter` | No event (tap mode is off). |
| Ring (P5.5) | Nothing. |

"Nothing" means: no state change, no redraw, no dirty page, no sound (section 6.1).

- A held `enter` or tip gives one event per press (section 6.2). So a contact held across the session end opens
  nothing. A held contact never runs through the end screen and the configuration screen to a new session (FT-9,
  `training_spec.md` F9).
- The two buttons have the same meaning as on the session end screen of Koch training (UX-69). `enter` means "again"
  and opens the screen before the session. `menu/back` means "leave" and opens the list that holds the program.

#### 5.21.6 Redraw budget (UX-91)

Section 5.23.5 replaces the rows of this table that the `Portable` row changes (UX-111).

An opening of the configuration screen draws the whole screen. A step inside the screen draws only the parts that
it changes. The frame after a step must be equal to a whole-screen draw of the new state. No screen code marks a page
dirty by hand. The framebuffer makes a page dirty at each byte change. A later write of the same step can give the
old byte back, but the page stays dirty (`training_spec.md` D-T103 (1)). So a step does not clear or draw again a part
whose pixels do not change. The table gives the dirty pages after each step. They are binding.

| Step | Dirty pages after the step |
| --- | --- |
| Open from the Free Training list | 0, 1, 2 and 7 |
| Open from the free end screen (`enter`) | 0, 1, 2 and 7. Pages 3-6 are blank on both screens. |
| Focus step `Mode` - `Chars` | 1 and 2 |
| Focus step `Chars` - `Start` | 2 and 7 |
| Focus step `Start` - `Mode` (a wrap) | 1 and 7 |
| Start or end of edit mode | The page of the row: 1 or 2 |
| `Mode` step | 1. If `Chars` is Learned and the two levels differ, also 2. If the message shows, also 4 and 5. |
| `Chars` step | 2. If the message shows, also 4 and 5. |
| Blocked start, no message yet | 4 and 5 |
| Blocked start, message already shown | None |
| Step at a limit, or a press with no effect | None |
| Session start | The pages whose bytes change, at most 0-7 |

- A step on this screen changes at most 4 pages (a `Mode` step with Learned and the message). A focus step changes
  2 pages. So a step is fast also during the 80 ms repeat (UX-16). D-58 measures it.
- The level of `Learned L<n>` comes from the progress image in RAM. The draw needs no EEPROM access (UX-57).

#### 5.21.7 Contract facts that this section assumes

Source: `training_spec.md` section 23 (owner `architector`), read on 2026-11-03.

- C-1. `free_training_render()` draws the whole screen for the current state after the clear of `menu_render()`.
  A step inside the screen draws only the parts that it changes (section 5.21.6). The framebuffer marks a page dirty
  at each byte change (`lcd_fb.h`). The page stays dirty until the flush. A later write that gives the old byte back
  does not clean it. So a clear and a new draw of the same pixels make the page dirty (`training_spec.md` D-T103 (1)). A full
  redraw at each step does not meet UX-91. A part with no change keeps its pixels: no clear and no new draw. A part
  without the focus is written with its final pixels only, with no clear first. The vectors V-216 to V-234 give the
  binding pixels and dirty pages.
- C-2. The data of row 2 is `koch_shown_level(progress_level(mode, speed))`, with the speed of the mode of row 1
  (section 23.5). The start action computes the count of FT-3 and calls `callsign_is_possible()`.
- C-3. The screen state fits FT-1: the focus (3 values), the edit flag and the message flag. One byte holds all of
  them, two bytes are allowed.
- C-4. `menu.c` handles a long `menu/back` before `free_training_handle()` (section 23.6). So a hold of `menu/back`
  in edit mode first ends edit mode at the press, then leaves to the Free Training list at 800 ms (D-T97).
- C-5. `training_screen_draw_header()` and `training_screen_draw_end()` draw the free header and the free end screen
  when `training_is_free()` or `TRAINING_OUTCOME_FREE` holds (section 23.5). The `Start` band without the focus is
  plain centered text in row 7, with no band.
- C-6. The edit field of section 5.4 is drawn by `menu_render.c` for the lists only. `free_training.c` draws the same
  pixels with the `gfx` and `training_screen` helpers (FT-10). The pixels of section 5.4 are binding. The code that
  draws them is the choice of `c-embedded-developer`.
- C-7. Two paths open the configuration screen: `free_training_enter()` and the `enter` press on the free end screen
  (FT-6). Both set the focus to `Start` and clear the edit flag and the message flag. Neither changes Mode or Chars.
  Both clear rows 0-7 with pixel writes. `lcd_fb_clear()` marks every page dirty, so it breaks UX-91.

### 5.22 Free Training: the Vary Speed program (decision UX-92 to UX-105)

Purpose: the user copies or keys items, and each item comes at its own item speed. A free session never changes the
learning progress. Source: the user decisions of 2026-11-11 and `training_spec.md` section 24 (D-T105 to D-T125,
FT-12 to FT-20, owner `architector`). This section is task D11. It closes the open items U-45 to U-50 of
`training_spec.md` section 24.12. Section 5.22.9 (the speed band) is task D12. It closes U-51 to U-58 of
`training_spec.md` section 26.3. The terms are those of `GLOSSARY.md`: program, item, content type, Vary Speed,
item speed, character set, mode.

The user decisions that this section takes as fixed:

- `Vary Speed` is the second item of the Free Training list, under `Callsigns` (D-T106). The title of its screen is
  `Vary Speed`.
- The rows come in this order, then `Start` (D-T107):
  - `Mode`: `RX`, `TX`. Default `RX`.
  - `Chars`: `Learned L<n>`, `Full`. Default Learned. It is the row of Callsigns.
  - `Content Type`: `Random`, `Callsigns`. Default `Random`.
  - `Length`: `3` to `8`.
  - `Vary Length`: `On`, `Off` in this order. Default `On`.
- With Content Type `Callsigns`, `Length` and `Vary Length` show `-`, and the focus skips them (D-T109).
- The default Length is max(Koch word length of the length level, 3). The length level comes from the level of the
  Mode at its speed. At a word level, it is that level. At a character level, it is the last word level below it
  (D-T155, user decision 2026-11-13). L1 and L2 have no word level below them, so they give 3. Each `Mode` step sets
  `Length` again. The first opening after a power-on sets it (D-T108). All values stay in RAM until a power-off.
  They are separate from the values of Callsigns (D-T107).
- With Learned, no digit learned and Content Type `Callsigns`, the start is blocked. The message is the two lines of
  UX-87. Random never blocks (D-T112).
- Each item gets an item speed from 5 WPM to the speed setting of the mode. A replay and a retry keep it
  (D-T113, D-T114).
- A session is a free session of 20 items, as in Callsigns (D-T117). The header shows `Vary Speed` and the item
  speed pair (D-T125).
- A session shows the speed band: the speed pair under the item, on a black background. The header keeps its pair.
  The band shows only in Vary Speed sessions (D-T136 to D-T138, user decision 2026-11-12).
- The free end screen is that of Callsigns. `enter` opens the Vary Speed screen with the same values. `menu/back`
  opens the Free Training list with the cursor on `Vary Speed`. A long `menu/back` opens that list from every state
  (D-T117).

Screen flow:

```text
Free Training list --enter on 'Vary Speed'--> Vary Speed configuration screen
configuration screen --enter on 'Start'--> start pause -> 20 items (RX or TX session screens) -> free end screen
configuration screen --enter on 'Start', Learned, no digit, Content Type 'Callsigns'--> the same screen with the message
free end screen --enter--> configuration screen (same values, focus on 'Start')
free end screen --menu/back--> Free Training list, cursor on 'Vary Speed'
configuration screen --menu/back--> Free Training list, cursor on 'Vary Speed'
every Vary Speed state --long menu/back--> Free Training list, cursor on 'Vary Speed'
```

#### 5.22.1 Free Training list with two items (UX-92)

The list holds `Callsigns` in row 1 and `Vary Speed` in row 2. The list opens with the cursor on `Callsigns`. Left:
the opening. Right: after one `next`, or after a leave from the Vary Speed screen:

```
    0         1         2                0         1         2
    0123456789012345678901234            0123456789012345678901234
0  |Free Training            |       0  |Free Training            |
1  |Callsigns                | sel   1  |Callsigns                |
2  |Vary Speed               |       2  |Vary Speed               | sel
3  |                         |       3  |                         |
4  |                         |       4  |                         |
5  |                         |       5  |                         |
6  |                         |       6  |                         |
7  |                         |       7  |                         |
```

| Item | Value |
| --- | --- |
| Title | `Free Training`. No `i/n` mark: the list has 2 items (section 5.5). |
| Items | Row 1 `Callsigns`, row 2 `Vary Speed` (10 cells, x 2-51). Mode items: no value, no marker, no level (D-T96). |
| Selected row | Band x 0-127, y 9-15 (row 1) or y 17-23 (row 2). The label is inverted. |
| `prev`, `next` press | The cursor moves to the other item. A press wraps, so each press moves the cursor (section 6.3). |
| `prev`, `next` repeat | `next` stops on `Vary Speed`, `prev` stops on `Callsigns`. No wrap. |
| `enter`, or the paddle tip | The configuration screen of the selected program: Callsigns (section 5.21.2) or Vary Speed (section 5.22.2). |
| `menu/back` | The main menu, with the cursor on `Free Training`. No EEPROM access. |
| Return from a program | The cursor is on the item that opened the program (menu stack, `training_spec.md` 24.7). |
| Long events | Nothing, as in every list (section 6.1). |

A cursor move changes the pixels of rows 1 and 2 only. The list code (`menu_render()`) does not change in this work.
The vectors do not check its dirty pages, except for a press with no effect (no dirty page).

#### 5.22.2 Configuration screen (UX-93, UX-94, UX-96)

Section 5.23.3 adds the `Portable` row in row 6 and, with Content Type `Callsigns`, a focus place (UX-108). Where
the two differ, section 5.23.3 wins.

The screen is the first state of the Vary Speed mode screen. The engine phase is IDLE. No session runs: no player,
no keyer, no sound. Tap mode is off. The tip of the paddle socket is `enter`.

First entry after a power-on. The RX level is L1 (index 0, a character level with no word level below it), so the
default Length is 3. The
focus is on `Start`:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               | title bar, inverted: 'Vary Speed' in columns 0-9 (x 2-51)
1  |Mode                 RX  | 'RX' in columns 21-22
2  |Chars        Learned L1  | 'Learned L1' in columns 13-22
3  |Content Type     Random  | 'Random' in columns 17-22 (x 87-116)
4  |Length                3  | '3' in column 22 (x 112-116)
5  |Vary Length          On  | 'On' in columns 21-22
6  |                         | blank
7  |          Start          | 'Start' in columns 10-14, band x 47-81, y 57-63
```

Content Type `Callsigns`, Mode TX, Chars Full. The focus is on `Content Type`:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               |
1  |Mode                 TX  |
2  |Chars              Full  |
3  |Content Type  Callsigns  | selected: highlight x 0-127, y 25-31. 'Callsigns' in columns 14-22 (x 72-116)
4  |Length                -  | '-' in column 22: ink x 112-115, y 36. Normal video
5  |Vary Length           -  | '-' in column 22: ink x 112-115, y 44. Normal video
6  |                         |
7  |          Start          | normal video, no band
```

| Row | Pixels | Content | Rule |
| --- | --- | --- | --- |
| 0 | y 0-7 | `Vary Speed` | Title bar (section 5.1): the label of the item that opened the screen. Inverted. Drawn only at an opening. |
| 1 | y 8-15 | `Mode` and `RX` or `TX` | Choice row, fw 2, as in Callsigns. |
| 2 | y 16-23 | `Chars` and `Learned L<n>` or `Full` | Choice row, fw 14, as in Callsigns (UX-86). `n` is the shown level of the Mode of row 1 at its speed. |
| 3 | y 24-31 | `Content Type` and `Random` or `Callsigns` | Choice row, fw 9. Edit mode: the exception of UX-95 (section 5.22.3). |
| 4 | y 32-39 | `Length` and `3` to `8`, or `-` | Value row, fw 1. `-` with Content Type `Callsigns` (UX-94). The message line 1 replaces this row (section 5.22.4). |
| 5 | y 40-47 | `Vary Length` and `On` or `Off`, or `-` | Choice row, fw 3. `-` with Content Type `Callsigns` (UX-94). The message line 2 replaces this row (section 5.22.4). |
| 6 | y 48-55 | Blank | All pixels off. |
| 7 | y 56-63 | `Start` | As in Callsigns (section 5.21.2): columns 10-14, band x 47-81, y 57-63 with the focus. |

Value texts:

| Row | Label | Values in order | fw | Default |
| --- | --- | --- | --- | --- |
| 1 | `Mode` | `RX`, `TX` | 2 | `RX` |
| 2 | `Chars` | `Learned L<n>`, `Full` | 14 | `Learned L<n>` |
| 3 | `Content Type` | `Random`, `Callsigns` | 9 | `Random` |
| 4 | `Length` | `3`, `4`, `5`, `6`, `7`, `8` | 1 | From the level of the Mode, see "Default `Length`" below (FT-14, D-T155) |
| 5 | `Vary Length` | `On`, `Off` | 3 | `On` |

- `Random`: random words of the characters of `Chars`. `Callsigns`: callsigns of section 5.21. The value
  `Callsigns` is a content type here. The title `Vary Speed` tells the user which program is open.
- `Length` is the length of each word with `Vary Length` `Off`. With `On`, it is the longest length, and each word
  gets 3 to `Length` characters. The screen has no extra text for this. The user manual explains it (W12).
- Fit rule (section 5.3): `Mode` 4 of 18, `Chars` 5 of 6, `Length` 6 of 19, `Vary Length` 11 of 17 allowed.
  `Content Type` is the exception of UX-95.

Default `Length` (`training_spec.md` D-T108, D-T155, FT-14, user decision 2026-11-13):

- L is the earned level of the `Mode` at the speed of that mode. The length level is L itself at a word level or in
  the final word phase. At a character level (index 3g or 3g + 1, g >= 1), it is the word level 3g - 1. That is the
  last word level below L.
- The default is the Koch word length of the length level. `Max Word Length` clamps it, and it is at least 3.
  L1 and L2 (index 0 and 1) have no word level below them. They give 3.
- Examples with `Max Word Length` 8: L1 gives 3. L15 and L16 give 4. L30, L31 and L32 give 6. L33 gives 7. L62
  gives 8. With `Max Word Length` 4, L31 gives 4.
- So the default at a character level is never shorter than the words of the word level before it.

`-` for a row that the content type does not use (UX-94):

- With Content Type `Callsigns`, rows 4 and 5 show their label and `-` in column 22, right-aligned as a value
  (section 4.3). The `-` uses the field of the value: x 112-116. Its ink is one line, y `8r + 4`, x 112-115.
- The label stays in normal video. The row never gets the focus, so it never gets a band.
- The stored values do not change. A step back to `Random` shows them again. A `Mode` step still sets `Length` to the
  default of the new mode. The user sees that value after the step back to `Random`.
- `-` is not a value. The edit order of the row has no `-`.

Focus (UX-93):

- The focus has six places: `Mode`, `Chars`, `Content Type`, `Length`, `Vary Length` and `Start`. With Content Type
  `Callsigns`, `Length` and `Vary Length` are not places. Then four places remain: `Mode`, `Chars`,
  `Content Type` and `Start`. There is exactly one highlight band (UX-2).
- On a row, the band covers the whole row (x 0-127). On `Start`, it covers only the button (x 47-81).
- At each opening, the focus is on `Start`, edit mode is off and no message shows. The openings are the entry from
  the Free Training list, the `enter` press on the free end screen, and a new entry after a long `menu/back`.
- `next` moves the focus down through the places, `prev` moves it up. A press wraps: `next` on `Start` goes to
  `Mode`, and `prev` on `Mode` goes to `Start`. A repeat stops at `Mode` or `Start` and does not wrap (UX-13).
- With `Callsigns`, `next` on `Content Type` goes to `Start`, and `prev` on `Start` goes to `Content Type`.

Value controls (UX-96). These are the controls of Callsigns (UX-85) and of a list row in edit mode (section 5.4):

- `enter` on a row starts edit mode. The band shrinks to the value field, and the markers show the possible steps.
- In edit mode, `prev` gives the previous value and `next` the next value. A step stops at the first and the last
  value, with no wrap (UX-13). The new value is in RAM at once.
- `enter` or `menu/back` ends edit mode and keeps the value. A `menu/back` press in edit mode does not leave the
  screen.
- A `Mode` step redraws, in the same frame: the `Mode` value, the level in `Learned L<n>` (with Learned), and the
  `Length` value (with `Random`). `Length` always gets the default of the new mode ("Default `Length`" above). The
  default of the new mode can equal the value before the step. Then row 4 does not change (V-265). A value that the
  user set is
  lost.
- A `Content Type` step redraws rows 4 and 5 in the same frame: their values, or `-`.
- The stored `Length` does not follow a later level change in Koch training. Only a `Mode` step or the first
  opening after a power-on sets the default (`training_spec.md` R-T27).

Edit mode of `Length` (fw 1: `<` in column 20, value in column 22, `>` in column 24, band x 101-127, y 33-39):

```
    0         1         2
    0123456789012345678901234
4  |Length                3 >|   3, the minimum: only '>'
4  |Length              < 5 >|   4 to 7: both markers
4  |Length              < 8  |   8, the maximum: only '<'
```

Edit mode of `Vary Length` (fw 3: `<` in column 18, value in columns 20-22, `>` in column 24, band x 91-127,
y 41-47). `On` comes first, as in `TX Char Marker` (UX-79):

```
    0         1         2
    0123456789012345678901234
5  |Vary Length          On >|   On, the first value: only '>'
5  |Vary Length       < Off  |   Off, the last value: only '<'
```

Edit mode of `Mode` and `Chars`: as in Callsigns (section 5.21.2): band x 96-127 and x 36-127.

Start action (UX-97):

- `enter` (or the tip) with the focus on `Start` acts at the press. It computes the character count of FT-3 with the
  Mode and Chars of Vary Speed.
- Content Type `Random`: a session starts.
- Content Type `Callsigns`: if `callsign_is_possible()` returns true, a session starts. Else no session starts, and
  the message of section 5.22.4 shows. The focus stays on `Start`.
- At a session start, the screen of section 5.22.5 shows, and the start pause runs (1000 ms).
- The `enter` press that opens the screen gives one event only. So it does not start a session.

#### 5.22.3 `Content Type` row: the exception of the fit rule (UX-95)

`Content Type` has 12 characters. Its longest value `Callsigns` has 9 (fw 9). The fit rule of section 5.3 allows 11.
The label and the values are user decisions (`training_spec.md` D-T124), so the exception is in the pixels.

Browse mode has no problem. The label uses columns 0-11 (x 2-61). `Callsigns` uses columns 14-22. Columns 12 and 13
stay blank.

Edit mode with the standard field of fw 9 puts `<` in column 12 and starts the band at x 61. The `e` of `Type` has
ink up to x 60. So the band touches the label, with no blank pixel between them.

Decision: the row uses the marker place and the band of fw 8. The value text keeps fw 9 and ends in column 22.

| Part | Cells | Pixels |
| --- | --- | --- |
| Label `Content Type` | 0-11 | x 2-61, normal video. Ink ends at x 60. |
| Blank between the label and the band | 12 | x 62-66 off in y 24-31. With x 61 (the blank glyph column of `e`), 5 px stay off between the label ink and the band. |
| Band | 13-24 | x 66-127, y 25-31. The gap line y 24 is off for x 66-127. This is `EDIT(3, 8)` of section 9. |
| `<` | 13 | x 67-71, inverted. Glyph ink x 68-70. |
| Value `Random` | 17-22 | x 87-116, inverted. Cells 14-16 blank inside the band. |
| Value `Callsigns` | 14-22 | x 72-116, inverted. No blank cell between `<` and `C`: 1 px of band (x 71) separates their ink. |
| `>` | 24 | x 122-126, inverted. |

```
    0         1         2
    0123456789012345678901234
3  |Content Type     Random >|   Random, the first value: only '>'. Band x 66-127
3  |Content Type <Callsigns  |   Callsigns, the last value: only '<', next to the value
```

- The label keeps the blank column before `<` that the fit rule protects. The cost is the blank cell between `<` and
  the value: it is gone only for `Callsigns`. There, `<` and `C` stand as two letters of a word stand.
- `<` shows only with `Callsigns`, and it means "prev gives `Random`". The user reads it as the marker because the
  band starts one cell before it, as in every edit field.
- This is an explicit exception. No other row of the device uses it. V-32 checks the fit rule with the marker width
  of this row: 12 <= 20 - 8.
- `training_spec.md` Q-T4 asks the user whether to keep the label. If the user picks a label of 11 characters or
  fewer, the row uses the standard field of fw 9, and this exception goes away.

#### 5.22.4 "No digit learned" message (UX-97)

With `Portable` `On`, the message of section 5.23.4 shows in place of this message (UX-109). Row 6 then shows the
`Portable` row under the message.

The message can show only with Content Type `Callsigns`, because Random never blocks. With `Callsigns`, rows 4 and 5
show only `-`. So the message uses rows 4 and 5, in place of the `Length` and `Vary Length` rows. The text, the rows
and the columns are those of Callsigns (section 5.21.3). Mode TX, TX level L1, Content Type `Callsigns`:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               |
1  |Mode                 TX  |
2  |Chars        Learned L1  |
3  |Content Type  Callsigns  |
4  |  No digit learned yet   | 20 cells, column 2 (x 12-111), in place of the 'Length' row
5  |  Use Full or reach L25  | 21 cells, column 2 (x 12-116), in place of the 'Vary Length' row
6  |                         |
7  |          Start          | the focus stays on Start: band x 47-81
```

| Item | Value |
| --- | --- |
| Text | The two lines of UX-87, with no change. Normal video, centered. |
| When it shows | An `enter` press (or a tip closure) on `Start` with Learned, Content Type `Callsigns` and `callsign_is_possible()` false (D-T112). |
| How long | No time limit. |
| What clears it | A value step of `Mode`, `Chars` or `Content Type` (FT-16), or any exit from the screen. Then rows 4 and 5 show their rows again: `-` with `Callsigns`, the values with `Random`. A focus step and the start or end of edit mode keep it. A second blocked start keeps it and redraws nothing. |
| Focus | The rows under the message are not focus places. So the message never covers the focus. |
| State | The message flag of FT-15. Each opening clears it. |

- `Use Full or reach L25` is true for Vary Speed too: the `Chars` row and the rule of `callsign_is_possible()` are
  those of Callsigns. A third way out exists: `Random`. The text does not name it. The `Content Type` row is on the
  same screen, next to the message, and the text is fixed by the user decision.
- No sound. The two lines are the only feedback.

#### 5.22.5 Session screens and header (UX-98)

From the start action to the end screen, the screens are those of a Receiving or Sending word session. Sections 5.11
to 5.14 and 5.20 apply. Only the header, the speed band (section 5.22.9) and the end screen differ.

Header (section 5.11.1). The program field shows `Vary Speed`. The speed field shows the item speed pair:

```
    0123456789012345678901234
0  |RX 23/23 Vary Speed  1/20|   start pause and item 1: item speed 23, RX Eff. Speed 23 or more
0  |RX 50/10 Vary Speed 12/20|   item 12: item speed 50, RX Eff. Speed 10
0  |TX 5/5   Vary Speed 20/20|   item 20 at 5 WPM: the speed field is 3 cells wide
0  |RX 50/50 Vary Speed 20/20|   the longest header: 25 cells
```

| Field | Cells | Text |
| --- | --- | --- |
| Mode tag | 0-1 | `RX` or `TX`, the Mode of the session. |
| Speed | from column 3, left-aligned, 3 to 5 cells (columns 3-7) | `<w>/<e>`. `w` is the item speed, 5 to the speed setting of the mode. `e` is min(`RX Eff. Speed` or `TX Eff. Speed`, `w`) (D-T115, D-T125). No leading zeros. |
| Program | columns 9-18 (x 47-96) | `Vary Speed`, 10 cells. Fixed for the whole session. |
| Item | right-aligned, last character in column 24, 4 or 5 cells | `<i>/20`, as in Callsigns. The start pause shows `1/20`. |

- Column 8 is always blank: the speed field ends in column 7 at most. A change of the speed field width never moves
  the program name.
- Between the program and the item: 1 blank cell (column 19, x 97-101) at `10/20` to `20/20`, 2 blank cells
  (columns 19-20) at `1/20` to `9/20`.
- The longest header is `RX 50/50 Vary Speed 20/20` (or `TX`): 2 + 1 + 5 + 1 + 10 + 1 + 5 = 25 cells.
- The 1 blank cell is the most that the 25 columns allow with the fixed name and the fixed item column. The name has
  letters, and the item has digits and `/`. D-61 checks that the user reads them as two fields.
- When the pair changes: at the start of the pause before an item, in the same redraw as the item number (D-T120).
  The start pause shows the pair of item 1. The pair does not change in ITEM, in a result, at a retry, at a replay,
  in the answer state or at a skip (D-T114). The speed band changes in the same redraw (UX-103).
- The free end screen keeps the header of item 20: its pair and `20/20`.
- In a Koch or a Callsigns session, `w` is the speed setting and `e` the effective setting. So their header does not
  change (D-T125, D-T118).

Session body: the rules of Receiving and Sending apply with no change. In short:

- RX: the group keyboard with the character set of `Chars`. Random words have 3 to 8 slots, callsigns 3 to 6. With
  `Vary Length` `On`, the slot count can change from item to item. The item line places of section 5.11.2 hold for
  every length up to 8.
- RX: the item, the replay (long `enter`) and the answer replay play at the item speed `w` with the effective speed
  setting. The player uses the minimum of the two (D-T115).
- TX: the keyer runs at the item speed. It starts again in the pause before each item (D-T116). The word-space error
  uses the Farnsworth unit of the item. The bar, `Show CW Code` and the skip act as in Callsigns.
- `Max Word Length` sets only the default Length. It does not limit the words of a session (D-T111).
- No new sound. The user hears the speed change. The user sees it in the header and in the speed band under the item
  (section 5.22.9, UX-101 to UX-105).

#### 5.22.6 Free end screen (UX-100)

The free end screen of Callsigns (section 5.21.5, UX-89) with the header of the Vary Speed session:

```
    0         1         2
    0123456789012345678901234
0  |RX 17/17 Vary Speed 20/20| header of the session that ended: the pair of item 20
1  |                         | blank
2  |       Score 17/20       | column 7
3  |                         | blank
4  |                         | blank
5  |                         | blank
6  |                         | blank
7  |           OK            | 'OK' in columns 11-12, band x 52-71, y 57-63, always focused
```

| Event | Effect |
| --- | --- |
| `enter` press, or a paddle tip closure | The Vary Speed configuration screen with the same values, focus on `Start`, no message. No session starts. `Length` keeps its value: the screen is not a first opening. |
| `menu/back` press | The Free Training list, with the cursor on `Vary Speed`. No EEPROM access. |
| `prev` or `next`, press or repeat | Nothing. |
| Long `menu/back` | Nothing. The press of the same hold already opened the Free Training list. |
| Long `prev`, long `next` | Nothing. |
| Long `enter` | No event (tap mode is off). |
| Ring (P5.5) | Nothing. |

#### 5.22.7 Redraw budget (UX-99)

Section 5.23.5 replaces the rows of this table that the `Portable` row changes (UX-111).

An opening draws the whole screen. A step draws only the parts that it changes. The frame after a step must be equal
to a whole-screen draw of the new state. A page that a step changes stays dirty. A later write of the same step
that gives the old byte back does not clean it (`training_spec.md` D-T103 (1)). So the rules for the draw are:

- A row without the focus is written as a full row of 25 cells with its final pixels, with no clear first. If its
  pixels do not change, its page stays clean.
- The row that loses the focus is cleared and drawn plain. The row with the focus is cleared and drawn with its band.
  Both change in every step that draws them.
- Rows 4 and 5 are always written as full rows of 25 cells: the value rows, the `-` rows or the message rows.
- Only an opening draws the title. A blocked start draws only rows 4 and 5.

| Step | Dirty pages after the step |
| --- | --- |
| Open from the Free Training list | 0, 1, 2, 3, 4, 5 and 7. Page 6 is blank on both screens. |
| Open from the free end screen (`enter`) | 0, 1, 2, 3, 4, 5 and 7. Page 6 is blank on both screens. |
| Focus step `Mode` - `Chars` | 1 and 2 |
| Focus step `Chars` - `Content Type` | 2 and 3 |
| Focus step `Content Type` - `Length` (`Random`) | 3 and 4 |
| Focus step `Length` - `Vary Length` (`Random`) | 4 and 5 |
| Focus step `Vary Length` - `Start` (`Random`) | 5 and 7 |
| Focus step `Content Type` - `Start` (`Callsigns`, the skip) | 3 and 7 |
| Focus step `Start` - `Mode` (a wrap) | 1 and 7 |
| Start or end of edit mode | The page of the row: 1, 2, 3, 4 or 5 |
| `Mode` step | 1. Chars Learned and two different levels: also 2. Content Type `Random` and a new default that differs from the `Length` before the step: also 4. With the message: also 4 and 5. |
| `Chars` step | 2. With the message: also 4 and 5. |
| `Content Type` step | 3, 4 and 5 |
| `Length` step | 4 |
| `Vary Length` step | 5 |
| Blocked start, no message yet | 4 and 5 |
| Blocked start, message already shown | None |
| Step at a limit, a repeat at `Mode` or `Start`, or a press with no effect | None |
| Session start | The pages whose bytes change, at most 0-7 |

- The message shows only with `Callsigns`. So a `Mode` step never has both the Length change and the message.
- A step changes at most 4 pages: a `Mode` step with Learned and the message (1, 2, 4 and 5). With `Random`, a
  `Mode` step changes at most 3 pages (1, 2 and 4). A focus step changes 2 pages. D-63 measures the time.

#### 5.22.8 Contract facts that this section assumes

Source: `training_spec.md` section 24 (owner `architector`), read on 2026-11-11.

- C-8. `free_training_enter(program)` opens the screen of the program (FT-12). The rows, the focus places and the
  start action follow the program. The Callsigns screen does not change (D-T118).
- C-9. The screen state holds the focus (6 places), the edit flag and the message flag in at most 2 B of xdata
  (FT-15). The message flag is set only by a blocked start, so only with Content Type `Callsigns`.
- C-10. The row helper of D-T102 draws every row. For `Content Type`, it puts `<` in column 13 and starts the band
  at x 66 (UX-95). For the other rows, `<` is in column `21 - fw`, and the band starts at x `106 - 5 * fw`.
- C-11. `training_screen_draw_header()` shows `training_item_wpm()` and min(effective speed setting,
  `training_item_wpm()`). In a session where `training_is_vary_speed()` holds, it shows `Vary Speed` in column 9
  (24.6).
- C-12. The engine draws the item speed at the start of the pause before the item (D-T120). The mode draws the
  header at that time. So the header of a pause shows the number and the speed of the next item.
- C-13. A leave restores the list cursor on the item that opened the screen (24.7). So `menu/back` and the long
  `menu/back` show the list with the cursor on `Vary Speed` with no extra code.

#### 5.22.9 Speed band (decision UX-101 to UX-105)

Purpose: in a Vary Speed session, each item has its own item speed. The user must see the speed of the next item at
a glance, before the item starts. The header shows the speed pair, but in small text between other fields. The
speed band shows the same speed pair a second time, under the item, on a black background. Source: the user request
of 2026-11-12 and `training_spec.md` section 26 (D-T136 to D-T147, owner `architector`). This subsection is task D12.
It closes U-51 to U-58 of `training_spec.md` 26.3.

The user decisions that this subsection takes as fixed:

- The band shows only in Vary Speed sessions, in Receiving and Sending, for both content types. Koch sessions,
  Callsigns sessions, the Koch start screen, the configuration screens and the Free Training list do not change
  (D-T137).
- The header keeps its speed pair. UX-98 does not change (D-T138).
- `ui-ux-embedded-designer` decides the place of the band and what it does in Sending while row 5 holds the answer
  code (D-T141).

##### 5.22.9.1 Place (UX-101, U-51)

| Mode | Text row | Band (inverted) | Gap line (off) | LCD page |
| --- | --- | --- | --- | --- |
| Receiving | 5 | y 41-47 | y 40 | 5 |
| Sending | 6 | y 49-55 | y 48 | 6 |

The x range follows the text (section 5.22.9.2). Every pixel of the band and its gap line has y 40 or more, and each
band stays inside one LCD page.

Receiving, word item of 4 characters, item 5, item speed 23, `RX Eff. Speed` 23 or more, after two picks (`K`, `M`):

```
    0         1         2
    0123456789012345678901234
0  |RX 23/23 Vary Speed  5/20| header, inverted, no change (UX-98)
1  |                         | status
2  |                         |
3  |      K  M  #  _         | item line (illustrative)
4  |                         |
5  |       [23/23 WPM]       | speed band: inverted, band cells 7-17 (x 37-91), text cells 8-16
6  |_____ _____ ____ ________| four key bars, y 55, no change
7  |A-J    K-T  U-3       4-/| labels of the whole set, no change
```

`[` and `]` mark the two blank margin cells of the band. On the glass they are part of the black band. The mockups
are illustrative.

Sending, word item `KMRS`, item 7, item speed 50, `TX Eff. Speed` 10, the user keyed K:

```
    0         1         2
    0123456789012345678901234
0  |TX 50/10 Vary Speed  7/20| header, inverted, no change
1  |                         | status
2  |                         |
3  |      K  M  R  S         | item line (illustrative)
4  |         ==              | bar under M
5  |                         | blank: the answer code shows here after the last wrong attempt or a skip
6  |       [50/10 WPM]       | speed band: inverted, y 49-55, gap line y 48
7  |-- - --                  | keyed code: the marks of K (illustrative)
```

Why these rows:

- Receiving uses row 5. It is the only row under the item line that is free and inside one page. Page 6 holds the
  key bars at y 55. A band of 7 pixel rows in page 6 must use y 49-55 or y 48-54. The first covers the key bars. The
  second touches them, and the key bars then join the band.
- Sending uses row 6. Row 5 holds the answer code after the last wrong attempt and after a skip. Row 6 is blank in
  every state of Sending. So the band in row 6 never shares a row with another element. It never moves and never
  hides (UX-104).
- The two modes use different rows. A session has one mode, so the band has one fixed place for the whole session.
  In both modes the band is under the item and above row 7.

These elements stay where they are:

- The header (page 0) and the status row 1.
- The item line y 24-39 with its block and bar marks.
- The Receiving key bars at y 55.
- Row 7: the labels, `Next`, `Finish` and the keyed code.
- The Sending answer code in row 5 (y 43-44).

Distances to the other elements:

- Receiving: the block and the bars end at y 39. The gap line y 40 is off. So one off pixel row separates the marks
  and the band. This is the distance of UX-2 between the title bar and a selected row 1. D-65 checks that the user
  still tells the bars of the empty slots from the band.
- Sending: the item marks end at y 39. The answer code is on y 43-44, so 4 off pixel rows (y 45-48) separate the
  code and the band. The marks of row 7 are on y 59-60, so 3 off pixel rows (y 56-58) separate the band and the
  marks.

Frame of section 5.11 in a Vary Speed session:

- Receiving row 5 is not blank: it holds the band.
- Sending row 6 holds the band. This is the only exception of "rows 2 and 6 hold no text".
- Pixels x 0, 1 and 127 stay off in rows 1-7. The band uses x 37-91 at most. No exception.

The band is not a focus mark (UX-2, section 5.11):

- UX-2 defines the highlight band as the focus indicator, one per screen. The speed band is not a highlight band. It is
  an information area in inverted video, of the same kind as the header (section 5.11.1). So a training screen still
  has no highlight band, and the block stays the only focus mark of Receiving.
- The user does not read the band as a focus mark, for these reasons:
  1. It holds a measured value with its unit (`23/23 WPM`), the same numbers as the header. A focus band holds a
     command or a choice: `Start`, `OK`, a menu row.
  2. No input acts on it. No button moves it, opens it or changes it. A button press moves a focus mark. The band
     never moves in a session.
  3. The bands of `Start` and `OK` are always in row 7, the row of the buttons. The speed band is never in row 7.
  4. A session screen has nothing to select on the screen. The user meets the band only in a session.
- Accepted risk (`training_spec.md` R-T28): the band has the shape of the `Start` and `OK` bands (text with one blank
  cell on each side). D-67 asks the user.

##### 5.22.9.2 Video, shape and text (UX-101, UX-102, U-52, U-53)

Text: `<w>/<e> WPM`.

- `w` and `e` are the numbers of the header speed field (section 5.22.5): `w` = `training_item_wpm()`, `e` =
  min(`RX Eff. Speed` or `TX Eff. Speed`, `w`). Both numbers always show. Equal numbers show twice: `23/23`. No
  leading zeros. The band and the header always show the same two numbers (D-T139).
- One space, then the unit `WPM` (section 4.3). The fixed text ` WPM` is a `MEM_CODE` constant. ASCII 0x20-0x7E only.
- Font: the 5 x 8 font (`FONTS_ID_5X8`). The text uses one text row. Its cell top is y = 8r: r = 5 in Receiving,
  r = 6 in Sending.
- Length n: 7 cells (`5/5 WPM` to `9/9 WPM`), 8 cells (`10/5 WPM` to `50/9 WPM`), 9 cells (`10/10 WPM` to
  `50/50 WPM`). The longest text is `50/50 WPM`: 9 cells. A speed value is 5 to 50 WPM, and `e` <= `w`.

Why the unit `WPM`:

- The form `<a>/<b>` also shows the item number (`12/20` in the header) and the score (`Score 17/20`). A bare `12/20`
  under the word can read as an item count. `WPM` tells at a glance that the numbers are speeds.
- A value with a unit does not look like a command, so the band looks less like a button (R-T28).
- The row has room: the band uses at most 11 of 25 cells.
- The cost is a 5-byte constant and one append.

Rejected texts: the pair only (the item-count confusion above). `wpm` in lower case (section 4.3 uses `WPM`). A label
such as `Speed 23/23` (longer, and the users know the unit WPM).

Position: centered, with the rule of the status row (section 5.11). Start column c = floor((25 - n) / 2).

Shape: the band follows the text width. It is the text plus one blank cell on each side, as the `Start` and `OK`
bands (sections 5.15 and 5.16.1). It covers the cells c - 1 to c + n. Its pixels are x = 5c - 3 to 5c + 5n + 6.

| Text | n | c | Text x | Band x |
| --- | --- | --- | --- | --- |
| `5/5 WPM` to `9/9 WPM` | 7 | 9 | 47-81 | 42-86 |
| `10/5 WPM` to `50/9 WPM`, for example `23/5 WPM` | 8 | 8 | 42-81 | 37-86 |
| `10/10 WPM` to `50/50 WPM`, for example `23/23 WPM`, `50/10 WPM`, `50/50 WPM` | 9 | 8 | 42-86 | 37-91 |

Video (UX-2):

- Inside the band x range, the pixel rows 8r + 1 to 8r + 7 are inverted: background on, glyph ink off.
- Gap line: the pixel row 8r is off across the band x range, also where a glyph has ink in cell row 0. So `/` loses
  its top pixel, as `l`, `t` and `h` do in a highlight band (UX-2). `W`, `P`, `M` and the digits have no ink in cell
  row 0.
- Outside the band x range, every pixel of row r is off.

Why the shape follows the text width:

- A full-width band (x 0-127) looks like the selected row of a list (UX-2), so it reads as a focus mark. It is also a
  heavy black bar that pulls the eye away from the item.
- A fixed width of 11 cells gives a 7-cell text 2 cells of margin on each side, and an 8-cell text one and a half
  cells. The margins are not equal.
- The text width keeps one shape rule for all bands of the training screens. `training_spec.md` 26.4 allows a form
  of `training_screen_draw_band()` with a row parameter.
- The width changes only in the pause, together with the numbers. So a width change is one more sign that the speed
  changed. It changes by at most 2 cells (10 px). The center stays at x 61.5 to 64, under the center of the item line
  (x 64).

##### 5.22.9.3 Visibility in each state (UX-103, U-54)

Rule: in a Vary Speed session, the band shows from the session start to the end of the last result. It always shows
the header pair. The pair changes only at the start of a pause: the start pause and each blank moment. It changes in
the same redraw as the header (D-T120, C-12). The free end screen has no band.

| State | Receiving (row 5) | Sending (row 6) | Pair in the band |
| --- | --- | --- | --- |
| Start pause (1000 ms) | Shown | Shown | Item 1. Drawn at the session start. |
| Item: playing or waiting (RX), keying (TX) | Shown | Shown | No change |
| A narrowing tap, a pick, a long `prev` (RX). A keyed element, a correct character, a dropped event (TX) | Shown | Shown | No change |
| Replay with a long `enter` (RX, Item and the answer state) | Shown | - | No change |
| `Correct` | Shown | Shown | No change |
| `Wrong` (RX). `Wrong: <character>` and `Wrong: pause too long` (TX). Attempts left. | Shown | Shown | No change |
| Retry moment: `Try 2 of 3`, `Try 3 of 3` or `Try <N>` | Shown | Shown | No change |
| Answer state after the third wrong attempt or a skip (RX), with `Next` or `Finish` in row 7 | Shown | - | No change |
| Failed result after the last wrong attempt, and the skip result (TX). Row 5 shows the answer code (UX-104). | - | Shown | No change |
| Blank moment | Shown | Shown | The next item. Changes at the start of the blank moment, with the header. |
| Free end screen | Not shown | Not shown | None. The header keeps the pair of item 20 (UX-100). |
| After a long `menu/back` (the Free Training list) | Not shown | Not shown | None |

- No setting changes the place, the text or the visibility of the band. This holds for each value of:
  - `RX Attempts` and `TX Attempts`: `3` and `Unlimited`.
  - `Show CW Code` and `TX Char Marker`: `On` and `Off`.
  - `Prosigns`, `Content Type`, `Length` and `Vary Length`.
- With `Unlimited`, the answer state and the failed result come only after a skip (section 5.20.1). The band shows
  there too.
- Two items in a row can have the same speed pair (D-T113). Then the band shows the same pixels in the next pause.
- Koch sessions and Callsigns sessions never show the band. Receiving row 5 and Sending row 6 stay blank there, as in
  section 5.11.

Why the band shows in the pause: the user must know the speed before the item plays (RX) or before the user keys it
(TX). The header and the band change together at the start of the pause. So the user sees the new speed for the
whole pause: 500 ms in RX, 300 ms in TX, 1000 ms before item 1.

Why the band shows in the results: the user can link a result to its speed, for example "I failed this word at
45 WPM". The pair does not change before the next pause, so the band and the header agree in every result.

Why the free end screen does not change (UX-100): the session is over, and no next item has a speed. The header keeps
the pair of item 20. `OK` is the only highlight and the focus of the end screen. A second inverted band there
competes with it. The free end screens of Callsigns and Vary Speed stay one screen.

##### 5.22.9.4 Sending answer-state rule (UX-104, U-55)

Rule: in a Vary Speed Sending session, the band is in row 6 in every state. In the failed result and in the skip
result, row 5 keeps the answer code at its place of section 5.13.3. Koch and Callsigns sessions use the same place. The code is
the centered marks of one character on y 43-44. Nothing moves and nothing hides. A step that draws or clears the code does not
write row 6.

The rule is the same in each case:

| Case | Row 5 | Row 6 |
| --- | --- | --- |
| Last wrong attempt, wrong character (`TX Attempts` `3`) | The code of the expected character (section 5.14) | The band, no change |
| Last wrong attempt, pause too long (`TX Attempts` `3`) | The code of the next character (section 5.14) | The band, no change |
| Skip in Item, with no correct character or after correct characters (`3` and `Unlimited`) | The code of the character under the bar (section 5.20.4) | The band, no change |
| Skip in a `Wrong: <character>` result (`3` and `Unlimited`) | The code of the expected character at that position | The band, no change |
| Skip in a `Wrong: pause too long` result (`3` and `Unlimited`) | The code of the next character | The band, no change |
| Each case with `Show CW Code` `On` and `Off` | The code shows for both values (sections 5.14, 5.20.4). Row 7 follows the setting. | The band, no change |
| Each case with `TX Char Marker` `On` and `Off` | No change. The bar follows section 5.13.5. | The band, no change |
| The blank moment after the result | Off | The band of the next item |

Failed result after the third wrong attempt. Word `KMRS`, item speed 50, `TX Eff. Speed` 10, `Show CW Code` `On`.
The user keyed N in the place of R:

```
    0         1         2
    0123456789012345678901234
0  |TX 50/10 Vary Speed  7/20| header, inverted, no change
1  |        Wrong: N         | status
2  |                         |
3  |      K  M  R  S         | item line
4  |            ==           | bar under R, the failed character
5  |           - -- -        | the code of R, centered, as in Koch and Callsigns (illustrative)
6  |       [50/10 WPM]       | speed band, no change
7  |-- -                     | row 7: the marks of N (illustrative)
```

Reasons:

- The band and the code each keep one fixed place for the whole session: the speed in row 6, the answer code in
  row 5. The user never looks for a moved element.
- The code stays where Koch and Callsigns sessions show it (D-T137). The user does not learn a second place for it.
- The code stays right under the item, next to the character that it belongs to.
- The speed stays visible while the user reads a failed answer.
- No step of this rule writes page 6, so the rule adds no page transfer (D-T144).

Rejected options:

1. The band in row 5 in Sending too, and it hides while row 5 holds the code. The speed goes away at the moment of
   the failure, which the user then reads. One place holds two meanings. The user learns one more rule.
2. The band in row 5, and it moves to row 6 in the answer state. An element that moves is hard to follow. The fail
   step and the next pause each change two pages.
3. The answer code moves to row 6 in Vary Speed sessions only. The code place differs between programs, and the band
   stands between the item and its code.
4. The band in row 6 in both modes. The Receiving key bars are at y 55 (section 5.22.9.1).
5. The band above the item (row 2). Against D-T140 (y 40 or more) and against the user request ("under the word").

##### 5.22.9.5 Redraw budget (UX-105, U-56)

Rules:

- The byte rule holds: only a byte change makes a page dirty, and no screen code marks a page dirty by hand
  (`training_spec.md` D-T49 (1)). A clear and a redraw of the same bytes in one step keep the page dirty (D-T103 (1)).
- The band is drawn only at the session start, at the GAP step (the start of a blank moment), and by a whole-screen
  render of a session state. No other step writes a pixel of the band row (Receiving row 5, Sending row 6). So the
  clears of the other steps must not include the band row. In Sending, the clear at the ITEM and RETRY steps covers
  row 7 only, not row 6 (C-20, `training_spec.md` D-T149 (1)).
- Same pair: the new pair can equal the pair before. At the GAP step, the band page is dirty in that case too. The
  step clears the band row and draws the band again. Reasons: a check of the old pair needs a stored copy, and the xdata target
  of `training_spec.md` 26.5 is +0 B. The cost is one page transfer in a pause of 300 ms or 500 ms. The LCD gets the
  same bytes, so the glass shows no change. The draw ends inside one main-loop pass, before `lcd_flush_step()` sends a
  page, so the cleared row never reaches the glass (C-18).
- End: the free end screen clears rows 1-7, so the band page changes from the band to blank. This is one page more
  than without the band. D-T148 allows it at END and at the leave to the Free Training list (C-22).

The table gives the dirty pages after each step of a Vary Speed session. "Baseline" is the same step without the
band, from the code at commit `5c62558` (2026-11-12). It is for information. The binding rule:

- In a row marked "+5" or "+6", the dirty pages are the baseline pages and the band page.
- In every other row, the dirty pages are the baseline pages.
- A frame after a step equals a whole-screen render of the new state.

In the table, "code" means that row 5 holds an answer code before the step. "Marks" means that row 7 holds keyed
marks before the step.

| Step | RX baseline | RX with the band | TX baseline | TX with the band |
| --- | --- | --- | --- | --- |
| Session start (`enter` on `Start`) | 0-7 | 0-7. Page 5 changes in both cases (row 5 of the configuration screen to blank or to the band). | 0-5, 7 | 0-7 (+6) |
| Start pause to item 1, blank moment to item n (ITEM) | 3, 4, 7 | Same | 3, 4 | Same |
| RX narrowing tap | 7 | Same | - | - |
| RX pick, not the last one | 3, 4, 7. In a retry attempt also 1. | Same | - | - |
| RX long `prev` | 7 (group back) or 3, 4 (undo) | Same | - | - |
| RX check: `Correct`, `Wrong`, the answer state | 1, 3, 4, 7 | Same | - | - |
| RX skip (Item or `Wrong` result) | 1, 3, 4, 7 | Same | - | - |
| RX retry moment | 1, 3, 4, 7 | Same | - | - |
| Replay (RX long `enter`), a press with no effect | None | None | None | None |
| TX keyed element | - | - | 7 with `Show CW Code` `On`, none with `Off` | Same |
| TX correct character, not the last one | - | - | 3, 4 | Same |
| TX `Correct`, `Wrong: <character>`, `Wrong: pause too long` | - | - | 1, 3, 4 | Same |
| TX retry moment | - | - | 1, 3, 4. With marks: also 7. | Same |
| TX failed result and skip result (the steps of UX-104) | - | - | 1, 3, 4, 5 | Same: page 6 stays clean |
| TX dropped event, OVERFLOW | - | - | None | None |
| GAP (start of the blank moment), new pair | 0, 1, 3, 4, 7 | 0, 1, 3, 4, 5, 7 (+5) | 0, 1, 3, 4. With a code: also 5. With marks: also 7. | Baseline and 6 (+6) |
| GAP, the same pair as the item before | 0, 1, 3, 4, 7 | 0, 1, 3, 4, 5, 7 (+5) | As the row above | Baseline and 6 (+6) |
| END (the free end screen) | 0, 1, 2, 3, 4, 6, 7 | 0-7 (+5) | 0, 1, 2, 3, 4, 7. With a code: also 5. | Baseline and 6 (+6) |
| Long `menu/back` to the Free Training list | The pages whose bytes change | The pages whose bytes change, the band page included | As RX | As RX |

- The band adds a page only at the session start (TX), the GAP step and END. The steps of UX-104 add no page.
- The most pages in one step with the band: 8 at the session start and at END, 6 at a Receiving GAP, 7 at a Sending
  GAP (0, 1, 3, 4, 5, 6, 7).

##### 5.22.9.6 LCD transfer (UX-105, U-57)

Each dirty page is one page transfer of 128 bytes. `lcd_flush_step()` sends at most one page per main-loop pass
(`training_spec.md` 26.5), in a round from the page after the last one that it sent. So the count of page transfers
of a step is the count of its dirty pages:

| Step | RX without the band | RX with the band | TX without the band | TX with the band |
| --- | --- | --- | --- | --- |
| Session start | 8 | 8 | 7 | 8 |
| ITEM (the item shows) | 3 | 3 | 2 | 2 |
| GAP (new pair or same pair) | 5 | 6 | 4 to 6 | 5 to 7 |
| END | 7 | 8 | 6 or 7 | 7 or 8 |
| Every other step | 0 to 4 | Same | 0 to 4 | Same |

Limit (UX-16): the band and the header show the new pair within 100 ms of the start of the pause. The end of the
result delay is the start of the pause. In the worst case, page 0 or the band page is the last of the 6 (RX) or 7 (TX) pages of
the GAP step. The full-screen transfer time is not measured yet (O-1). D-66 measures the GAP step with the band on the
LCD pins. If a step passes 100 ms, D-66 records it for `architector` (AGENTS.md: split the transfer).

##### 5.22.9.7 Controls and contract facts

Controls: the band takes no input. The control tables of section 6.1 and sections 6.8 and 6.9 do not change. Every
button and paddle event of a Vary Speed session acts as in a Callsigns session.

Contract facts that this subsection assumes. Source: `training_spec.md` section 26 (owner `architector`), read on
2026-11-12.

- C-14. The band uses the data of the header: `training_item_wpm()`, `training_is_vary_speed()` and the effective
  speed setting of the mode (D-T142, C-11). No engine change and no new engine state.
- C-15. One `static` helper of `training_screen.c` composes the pair `<w>/<e>` for the header and for the band
  (D-T139). The band appends ` WPM`. The header pixels do not change.
- C-16. `training_screen.c` draws the band only in a Vary Speed session. Outside one, the band function returns and
  draws nothing (D-T150 (5)). `receiving.c` and `sending.c` call it in three places: the session start (the render
  functions), the GAP step and a whole-screen render of a session state (D-T143). They call it in no other step.
- C-17. The engine draws the item speed at the start of the pause before the item (D-T120, C-12). So the pair can
  change only at the session start and at the GAP step.
- C-18. The byte rule and D-T103 (1) hold (D-T144). A step and its draws end inside one main-loop pass. Then
  `lcd_flush_step()` sends at most one page (`main.c`, 26.5). A clear followed by a draw in the same step never
  reaches the glass.
- C-19. No new internal RAM, and the xdata target is +0 B: the band uses `training_screen_text` and the work bytes
  that exist (D-T145, 26.5). So the screen keeps no copy of the old pair, and the same-pair rule of section 5.22.9.5
  follows.
- C-20. In Sending, the ITEM and RETRY steps clear row 7 only, so the band in row 6 stays (D-T149).
- C-21. `free_training.c` does not change. The session start draws through the render functions of the modes
  (D-T143).
- C-22. `training_screen_draw_end()` clears rows 1-7. So the free end screen has no band, with no change of the end
  screen code. The END step and the leave to the Free Training list change the band page (section 5.22.9.5). D-T148
  allows it.

### 5.23 Free Training: portable callsigns (decision UX-106 to UX-111)

Purpose: the callsigns of Free Training can get a portable form. The forms are a portable prefix (`DL/UT2UBM`), a
portable suffix (`UT2UBM/P`), or both (`DL/UT2UBM/P`). A `Portable` row turns the forms on and off. Source: the user
decisions of 2026-11-16, the gate G4 answers of 2026-11-16 and `training_spec.md` section 28 (D-T161 to D-T177, owner
`architector`). This section is task D14. It closes U-60 to U-65 of `training_spec.md` 28.9. The terms home
callsign, portable prefix, portable suffix, portable callsign and portable form are those of `training_spec.md`
section 28.

The user decisions that this section takes as fixed:

- Items of 1 to 8 characters keep the pixels of section 5.11.2. Longer items use a smaller pitch, so that the line
  fits x 2 to 126 with the 8 x 16 font (D-T161 (1)).
- A `Portable` row with the values `On` and `Off`, default `Off`. It is on the Callsigns screen, and on the Vary Speed
  screen for Content Type `Callsigns`. The value stays in RAM until a power-off. With `Off`, the sessions do not
  change (D-T161 (2), D-T166).
- With `On`, about 1 in 4 callsigns get a portable form. The forms prefix only, suffix only and both come at 1:2:1
  (Q-T7). The suffixes `/P`, `/M`, `/MM`, `/AM` and `/QRP` come equally often (Q-T8). The portable prefix never
  equals the prefix of the home callsign (Q-T9). These are rules of the generator (`training_spec.md` 28.3). No
  screen shows them.
- With `Portable` `On`, `Chars` `Learned` and no `/` in the character set, the start is blocked with a message, as
  in the "no digit learned" rule (Q-T6, option B).

With `On`, an item has 3 to 14 characters (D-T163). Only a portable callsign has 9 or more characters.

#### 5.23.1 Item line for 9 to 14 characters (UX-106, U-60)

Rule. Slot k (0-based) of an item of n characters, n >= 2: x = x0 + p k, with x0 = 64 - (p (n - 1) + 8) / 2
(integer division). This is the formula of D-T171.

- n = 2 to 8: p = 16. So x = 68 - 8n + 16k, the x of section 5.11.2, bit for bit.
- n = 9 to 14: p comes from the table below. p is the largest pitch with p (n - 1) + 8 <= 125.
- n = 1 (a character item): x = 64 - 4m, as in section 5.11.2.

| n | p | x0 | x of the last slot | Ink of glyphs and marks | Blank px between two marks (p - 7) |
| ---: | ---: | ---: | ---: | --- | ---: |
| 9 | 14 | 4 | 116 | x 4-122 (123 with a last `T`) | 7 |
| 10 | 13 | 2 | 119 | x 2-125 (126 with a last `T`) | 6 |
| 11 | 11 | 5 | 115 | x 5-121 (122 with a last `T`) | 4 |
| 12 | 10 | 5 | 115 | x 5-121 (122 with a last `T`) | 3 |
| 13 | 9 | 6 | 114 | x 6-120 (121 with a last `T`) | 2 |
| 14 | 9 | 2 | 119 | x 2-125 (126 with a last `T`) | 2 |

| n | x of the slots |
| ---: | --- |
| 9 | 4, 18, 32, 46, 60, 74, 88, 102, 116 |
| 10 | 2, 15, 28, 41, 54, 67, 80, 93, 106, 119 |
| 11 | 5, 16, 27, 38, 49, 60, 71, 82, 93, 104, 115 |
| 12 | 5, 15, 25, 35, 45, 55, 65, 75, 85, 95, 105, 115 |
| 13 | 6, 15, 24, 33, 42, 51, 60, 69, 78, 87, 96, 105, 114 |
| 14 | 2, 11, 20, 29, 38, 47, 56, 65, 74, 83, 92, 101, 110, 119 |

These do not change:

- The font and the cell top y 24.
- The block (x to x + 6, y 26-39) and the bar (x to x + 6, y 38-39). Each mark stays under its slot, at the slot x.
- The clear of the item line (rows 3 and 4, x 0-127) and the pages 3 and 4.
- Every other row.

A glyph has ink in cell columns 0-6. Only `T` also has ink in column 7 (section 3.3.1).

Receiving, item of 14 characters, after four picks (`KH6/`). The block is on slot 4, the bars are on slots 5 to 13.
Pixels from the decoded font, illustrative until D-69:

```text
y 24 ................................................................................................................................
y 25 ..................................##............................................................................................
y 26 ..##...##..##...##...#####........##..#######...................................................................................
y 27 ..##...##..##...##..##...##......##...#######...................................................................................
y 28 ..##...##..##...##..##...........##...#######...................................................................................
y 29 ..##..##...##...##..##..........##....#######...................................................................................
y 30 ..#####....#######..######......##....#######...................................................................................
y 31 ..##..##...##...##..##...##....##.....#######...................................................................................
y 32 ..##...##..##...##..##...##....##.....#######...................................................................................
y 33 ..##...##..##...##..##...##...##......#######...................................................................................
y 34 ..##...##..##...##..##...##...##......#######...................................................................................
y 35 ..##...##..##...##...#####...##.......#######...................................................................................
y 36 .............................##.......#######...................................................................................
y 37 ......................................#######...................................................................................
y 38 ......................................#######..#######..#######..#######..#######..#######..#######..#######..#######..#######..
y 39 ......................................#######..#######..#######..#######..#######..#######..#######..#######..#######..#######..
```

Why this table. It changed the first table of `training_spec.md` 28.5 at n = 10 (12 to 13) and n = 14 (8 to 9):

- In Receiving, the marks are the only count of the slots. A bar is 7 px wide and 2 px high. At p = 8, two bars have
  1 blank px between them. On the glass, a 1 px gap in a line of 2 px can disappear, and 13 bars then read as one
  line (R-T33). The user cannot count the slots. At p = 9, two bars have 2 blank px.
- D-T161 (1) gives the line x 2 to 126. This is also the text rule of the training screens: pixels x 0, 1 and 127 stay
  off, and the key bars use x 2 to 126 (section 5.11). The first bound of 28.5 (p (n - 1) + 8 <= 124) kept x 126 blank.
  The bound 125 uses x 126 too. Only n = 10 and n = 14 change. There x0 is 2 and the last cell ends at x 126. Glyph ink
  and marks end at x 125. Only a `T` at the last slot has ink at x 126.
- The formula of D-T171 does not change, and n = 1 to 8 does not change. The rule for p and the table change.
  `architector` accepted this at gate G5 (Q-20, D-T181).
- The ink center stays at x 63 to 64, as for items of 2 to 8 characters.

Readability. These are facts of the decoded font (section 3.3.1). D-69 checks them on the glass:

- Two glyphs have p - 7 blank px between them, and 1 px less after a `T`. The font pitch is 8 (1 px between two
  glyphs). So the smallest pitch, 9, still puts more space between letters than plain text of this font has.
- `/` uses cell columns 0-6 and rows 1-12. Its top end is in column 6, its bottom end in column 0. At p = 9, 2 blank px
  separate it from the glyph before and the glyph after. It touches no letter. The top bar of `T` is in row 2 and the
  bottom end of `/` in rows 11-12, so `T/` does not touch either.
- The tail of `Q` (rows 12-13, y 36-37) is next to the bar (y 38-39) as today (D-26). The pitch does not move it.
- The block of the next slot is 7 x 14 px. It has p - 7 blank px to the picked glyph before it: 2 px at p = 9.

Rejected:

- p = 8 at n = 14 (the first table of 28.5): 1 blank px between the marks.
- The 5 x 8 font for long items: a callsign in small text is hard to read at 30-60 cm, and the item size jumps between
  items.
- Two item lines: they need more pages and move the rows of section 5.11.
- p = 9 for every n from 9 to 14: the marks of items of 9 to 12 characters come closer for no gain.

#### 5.23.2 Callsigns screen: the `Portable` row (UX-107, U-61)

First entry after a power-on. The RX level is L12. The focus is on `Start`:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                | title bar, inverted
1  |Mode                 RX  |
2  |Chars       Learned L12  |
3  |Portable            Off  | 'Portable' in columns 0-7 (x 2-41), 'Off' in columns 20-22 (x 102-116)
4  |                         | blank: message line 1 (section 5.23.4)
5  |                         | blank: message line 2
6  |                         | blank
7  |          Start          | band x 47-81, y 57-63
```

The focus on `Portable`, value `On`:

```
    0         1         2
    0123456789012345678901234
3  |Portable             On  | selected: highlight x 0-127, y 25-31. 'On' in columns 21-22 (x 107-116)
7  |          Start          | normal video, no band
```

Edit mode of `Portable` (fw 3: `<` in column 18, value in columns 20-22, `>` in column 24, band x 91-127, y 25-31,
gap line y 24 off for x 91-127). The label stays in normal video:

```
    0         1         2
    0123456789012345678901234
3  |Portable            Off >|   Off, the first value: only '>'
3  |Portable          <  On  |   On, the last value: only '<'
```

| Row | Pixels | Content | Rule |
| --- | --- | --- | --- |
| 0 | y 0-7 | `Callsigns` | No change (section 5.21.2). |
| 1 | y 8-15 | `Mode` | No change. |
| 2 | y 16-23 | `Chars` | No change. |
| 3 | y 24-31 | `Portable` and `Off` or `On` | Choice row, fw 3. The value ends in column 22 (section 4.3). |
| 4-5 | y 32-47 | A message, or blank | The "no digit learned" message (UX-87) or the "no slash learned" message (section 5.23.4). |
| 6 | y 48-55 | Blank | No change. |
| 7 | y 56-63 | `Start` | No change. |

Value texts:

| Row | Label | Values in order | fw | Default |
| --- | --- | --- | --- | --- |
| 3 | `Portable` | `Off`, `On` | 3 | `Off` (user, D-T166) |

- `Off` comes first. The default is the first value, as for `RX Attempts`, `TX Attempts`, `TX Char Marker` and
  `Vary Length` (UX-79). The value byte 0 at the C start-up gives the first value, so a power-on gives `Off` with no
  init code (D-T166). The order is that of `Show CW Code` (`Off`, `On`).
- Fit rule (section 5.3): `Portable` uses 8 of 17 allowed.
- `Portable` is the word of the user decision (D-T161 (2)). It names what the row adds: the portable forms. The
  row is under `Chars` because it changes the content, as `Chars` does. Row 3 was blank, so no row moves (D-T172).

Focus:

- Four places: `Mode`, `Chars`, `Portable`, `Start`. There is exactly one highlight band (UX-2).
- On `Portable`, the band covers the whole row (x 0-127, y 25-31).
- `next` moves the focus down: `Mode`, `Chars`, `Portable`, `Start`, then back to `Mode`. `prev` moves it up. A press
  wraps. A repeat stops at `Mode` or `Start` and does not wrap (UX-13).
- Each opening puts the focus on `Start`, with edit mode off and no message (UX-84).

Value controls: the controls of UX-85. `enter` on `Portable` starts edit mode. `prev` gives `Off`, `next` gives `On`.
A step stops at the first and the last value, with no wrap. The new value is in RAM at once. `enter` or `menu/back`
ends edit mode and keeps the value. A `Portable` step clears the message (section 5.23.4).

Life of the value (D-T172):

- The Callsigns screen has its own value. The Vary Speed screen has another one (section 5.23.3).
- The value stays over a session, the `enter` on the free end screen, a `menu/back`, a long `menu/back` and a new
  entry. A power-off sets `Off` again (D-70).
- The value changes nothing on the screen except row 3, and the message rule at the start action (section 5.23.4).

Start action (UX-85, extended): the rule of section 5.23.4 decides between a session start and a message. With `On`
and a session start, the items follow `training_spec.md` 28.3.

#### 5.23.3 Vary Speed screen: the `Portable` row (UX-108, U-62)

The row is row 6, under `Vary Length`. It has the label, the values, the field and the edit mode of the Callsigns
row (section 5.23.2). The band of its edit mode is x 91-127, y 49-55, and the gap line y 48 is off for x 91-127.

Content Type `Random` (the first entry after a power-on). The row shows `-` and is not a focus place:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               |
1  |Mode                 RX  |
2  |Chars        Learned L1  |
3  |Content Type     Random  |
4  |Length                3  |
5  |Vary Length          On  |
6  |Portable              -  | '-' in column 22: ink x 112-115, y 52. Normal video
7  |          Start          | band x 47-81, y 57-63
```

Content Type `Callsigns`. Rows 4 and 5 show `-`. Row 6 shows the value and is a focus place. The focus is on
`Portable`:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               |
1  |Mode                 TX  |
2  |Chars              Full  |
3  |Content Type  Callsigns  |
4  |Length                -  |
5  |Vary Length           -  |
6  |Portable             On  | selected: highlight x 0-127, y 49-55
7  |          Start          | normal video, no band
```

| Row | Content Type `Random` | Content Type `Callsigns` |
| --- | --- | --- |
| 4 | `Length` and its value, a focus place | `Length` and `-` (UX-94) |
| 5 | `Vary Length` and its value, a focus place | `Vary Length` and `-` (UX-94) |
| 6 | `Portable` and `-`, not a focus place | `Portable` and `Off` or `On`, a focus place |

- The `-` of row 6 follows UX-94: the label in normal video, `-` in column 22 (x 112-116, ink x 112-115 in y 52), no
  band. The stored value does not change. A step back to `Callsigns` shows it again.
- The row is under the rows that `Random` uses, because row 6 was the only blank row (D-T172). So no row moves. Each
  content type uses its own rows, and the other rows show `-`.

Focus places:

| Content Type | Places, in the order of `next` |
| --- | --- |
| `Random` | `Mode`, `Chars`, `Content Type`, `Length`, `Vary Length`, `Start` (UX-93, no change) |
| `Callsigns` | `Mode`, `Chars`, `Content Type`, `Portable`, `Start` |

- A press wraps. A repeat stops at `Mode` or `Start` (UX-13).
- With `Callsigns`, `next` on `Content Type` goes to `Portable`, and `prev` on `Start` goes to `Portable`.

Steps:

- A `Content Type` step redraws rows 4, 5 and 6 in the same frame. Rows 4 and 5 change between their values and `-`.
  Row 6 changes between `-` and the value.
- A `Mode` or a `Chars` step does not change row 6.
- A `Portable` step changes row 6 and clears the message (section 5.23.4).
- `Random` never gets the flag `TRAINING_FREE_PORTABLE`, also with a stored `On` (`training_spec.md` 28.6).

Life of the value: as on the Callsigns screen (section 5.23.2). The Vary Speed screen has its own value. A power-off
sets `Off` again (D-70).

#### 5.23.4 "No slash learned" message (UX-109, U-63)

Rule of the start action, on the Callsigns screen and on the Vary Speed screen with Content Type `Callsigns`:

| `Portable` | Check at the start action | If the check is false: no session, and this message in rows 4 and 5 |
| --- | --- | --- |
| `Off` | `callsign_is_possible(count)` | `No digit learned yet` / `Use Full or reach L25` (UX-87, UX-97, no change) |
| `On` | `callsign_portable_is_possible(count)` | `No slash learned yet` / `Use Full or reach L34` |

`Random` never blocks (UX-97). So with `On`, only the slash message can show. It also shows at L1 to L24, where the
set has no digit and no `/`.

Callsigns screen, Mode RX, RX level L25, `Portable` `On`, after `enter` on `Start`:

```
    0         1         2
    0123456789012345678901234
0  |Callsigns                |
1  |Mode                 RX  |
2  |Chars       Learned L25  |
3  |Portable             On  |
4  |  No slash learned yet   | 20 cells, column 2 (x 12-111)
5  |  Use Full or reach L34  | 21 cells, column 2 (x 12-116)
6  |                         |
7  |          Start          | the focus stays on Start: band x 47-81
```

Vary Speed screen, Content Type `Callsigns`, `Portable` `On`, the same level:

```
    0         1         2
    0123456789012345678901234
0  |Vary Speed               |
1  |Mode                 RX  |
2  |Chars       Learned L25  |
3  |Content Type  Callsigns  |
4  |  No slash learned yet   | in place of the 'Length' row
5  |  Use Full or reach L34  | in place of the 'Vary Length' row
6  |Portable             On  | the row stays: the reason of the message is in view
7  |          Start          |
```

| Item | Value |
| --- | --- |
| Text | Row 4: `No slash learned yet`. Row 5: `Use Full or reach L34`. Normal video, centered: start column floor((25 - length) / 2) = 2. ASCII 0x20-0x7E only. |
| When it shows | An `enter` press or a tip closure on `Start` with callsign content, `Portable` `On` and `callsign_portable_is_possible()` false. Only `Learned` can give this result. |
| How long | No time limit (section 6.1). |
| What clears it | A value step of `Mode`, `Chars` or `Portable`, and on Vary Speed also of `Content Type` (D-T172), or any exit from the screen. A focus step and the start or end of edit mode keep it. A second blocked start keeps it and redraws nothing. |
| State | The message flag of the screen (FT-1, FT-15). The text follows from the `Portable` value at the draw (C-26). |
| Sound | None. The two lines are the only feedback. |

Facts of the level in the text:

- `/` has Koch index 23. So the set holds `/` from a count of 24. `koch_learned_count()` gives 23 at index 32 (L33)
  and 24 at index 33 (L34). So L34 is the first shown level that starts a session with `On`. V-278 proves it.
- The digits come from index 24 (L25, Koch index 17 of `0`). So L34 also holds a digit, and the slash message is true
  at every level below L34.
- `Q` comes at index 34 (L35). At L34, the suffix `/QRP` never comes (D-T165). This is not a block: the other four
  suffixes come. The screen shows nothing for it.
- `L34` is fixed text, as `L25` (UX-87). A change of the Koch order or of `callsign_portable_is_possible()` must
  update it.

Why the slash message wins over the digit message with `On`:

- UX-87 names the level that removes the block. With `On`, L25 does not remove it: at L25 to L33 the start stays
  blocked. The digit message at L1 sends the user to L25, and there a second message sends the user to L34. The
  slash message names L34 at once, and L34 removes both reasons.
- One rule per value: `Off` checks the digit rule, `On` checks the slash rule. `callsign_portable_is_possible()`
  includes `callsign_is_possible()` (`training_spec.md` 28.3), so one check is enough.
- The flag stays one bit. A `Portable` step clears the flag, so the value at the draw is the value at the blocked
  start. The text needs no second bit and no new count.

Why this text:

- It has the pattern of the digit message, which the user knows (Q-T6: "like the no digit rule"). Both lines start in
  column 2. Line 1 has 20 cells in both messages, line 2 has 21. The two messages differ in one word of 5 letters
  (`digit`, `slash`) and in the level (`L25`, `L34`).
- `slash` is a word. A single `/` between two spaces reads as a separator: `No / learned yet` reads as "no or
  learned". The RX keyboard and the items show the glyph `/`, so the user links the word to the glyph.
- The text names two ways out, as UX-87: `Full` and the level. The third way out, `Portable` `Off`, is on the same
  screen: row 3, right above the message, or row 6, right under it. On Vary Speed, `Random` is a fourth way. The row
  shows `On` next to the message, so the user sees the reason.

The code can build the two lines of each message from shared parts (for example `No `, `digit` or `slash`,
` learned yet`). The pixels of the full texts are binding (C-26).

Rejected:

- If both reasons apply, the digit message first (`training_spec.md` D-T170 as proposed). It names L25, and L25
  does not start a session with `On` (Q-19, rejected by D-T180).
- Both messages at once: four rows. The Vary Speed screen has only rows 4 and 5 for a message.
- `No / learned yet`: 16 cells from column 4, so the two lines do not start in the same column, and the lone `/`
  reads as a separator.
- `Portable needs a slash`: a new pattern, 22 cells. The user asked for the pattern of the digit rule.
- `Portable` `Off` in the text: no room in 25 cells next to `Full` and the level.
- Plain callsigns with no message (option A), a row that cannot change (option C), `/` items without `/` on the RX
  keyboard (option D): the user chose option B.

#### 5.23.5 Redraw budget (UX-111)

The rules of UX-91 and UX-99 hold with no change. A step draws only the parts that it changes, and the frame after a
step equals a whole-screen draw of the new state. A row without the focus is written as a full row of 25 cells with
its final pixels, with no clear first. Rows 4 and 5 are always written as full rows. These tables replace the tables
of sections 5.21.6 and 5.22.7 for the steps that they name. The other steps keep their rows there.

Callsigns screen:

| Step | Dirty pages after the step |
| --- | --- |
| Open from the Free Training list | 0, 1, 2, 3 and 7 |
| Open from the free end screen (`enter`) | 0, 1, 2, 3 and 7. Pages 4-6 are blank on both screens. |
| Focus step `Mode` - `Chars` | 1 and 2 |
| Focus step `Chars` - `Portable` | 2 and 3 |
| Focus step `Portable` - `Start` | 3 and 7 |
| Focus step `Start` - `Mode` (a wrap) | 1 and 7 |
| Start or end of edit mode | The page of the row: 1, 2 or 3 |
| `Mode` step | 1. If `Chars` is Learned and the two levels differ, also 2. If a message shows, also 4 and 5. |
| `Chars` step | 2. If a message shows, also 4 and 5. |
| `Portable` step | 3. If a message shows, also 4 and 5. |
| Blocked start, no message yet | 4 and 5 |
| Blocked start, the message already shown | None |
| Step at a limit, a repeat at `Mode` or `Start`, or a press with no effect | None |
| Session start | The pages whose bytes change, at most 0-7. Page 3 changes now (row 3 to the blank start pause). |

Vary Speed screen. Only the rows that change are in this table:

| Step | Dirty pages after the step |
| --- | --- |
| Open from the Free Training list or from the free end screen | 0-7. Row 6 holds the `Portable` row on every opening. |
| Focus step `Content Type` - `Portable` (`Callsigns`) | 3 and 6 |
| Focus step `Portable` - `Start` (`Callsigns`) | 6 and 7 |
| Start or end of edit mode | The page of the row: 1, 2, 3, 4, 5 or 6 |
| `Content Type` step | 3, 4, 5 and 6 |
| `Portable` step | 6. If a message shows, also 4 and 5. |
| `Mode` step, `Chars` step | As section 5.22.7. Page 6 never changes. |

- The focus step `Content Type` - `Start` of section 5.22.7 (the skip with `Callsigns`) is gone: `Portable` is between
  them now.
- A step changes at most 4 pages. The largest steps:
  - A `Mode` step with Learned and the message: 1, 2, 4 and 5.
  - A `Content Type` step: 3, 4, 5 and 6.
  - A `Portable` step with the message: 3, 4 and 5 on Callsigns, 4, 5 and 6 on Vary Speed.
- A focus step changes 2 pages. So a step stays short in the 80 ms repeat (UX-16). D-58 and D-63 measure it.
- Session start of Vary Speed TX: the baseline of section 5.22.9.5 is now 0-7, because row 6 of the screen holds the
  `Portable` row. With the band, it is 0-7 as before. RX does not change (0-7).

#### 5.23.6 Session screens with portable items (UX-110, U-64)

From the start action to the end screen, the screens are those of a Callsigns or a Vary Speed session (sections
5.21.4, 5.22.5 and 5.22.9). Only the item line changes, and only for items of 9 to 14 characters (section 5.23.1).
The user decision gives no new element (D-T173). This list records the check of each element:

| Element | Change | Reason |
| --- | --- | --- |
| Header (row 0) | None | The program name and `<i>/20` do not depend on the item. No portable mark: the item itself shows the form. A mark such as `Callsigns/P` needs 11 cells, and the header has 25 of 25 cells at `RX 50/50 Callsigns  20/20` with 2 blank cells only. |
| Status row (row 1) | None | Every text is centered and has at most 23 cells. `Wrong: /` is the text of a wrong `/` in TX. |
| RX keyboard (rows 6 and 7) | None | The set holds `/` from a count of 24 (D-T86). The fit check of section 5.12.1 covered every word set of 2 to 40 characters, with `/`. With 24 to 40 characters, `/` is in the `enter` run. |
| RX picks | None | A pick fills the slot of the block at its new x. A 14-character item needs 14 picks, at most 42 presses. The undo, the replay, the answer state and the skip act as before. |
| TX bar and checks | None | The bar is under the slot of the next character at its new x. A portable callsign is one word (D-T87): the pause limit of UX-52 applies between every two characters, also next to `/`. This is the CW practice for `DL/UT2UBM`. |
| TX answer code (row 5) and keyed code (row 7) | None | One character at a time. `/` is `-..-.`: 5 marks, 30 px. |
| Speed band (Vary Speed) | None | It is in row 5 (RX) or row 6 (TX), under the item line pages (UX-101). The item length does not change it. |
| Free end screen | None | `Score <c>/20` (UX-89, UX-100). |
| Koch start screen, Koch sessions | None | Koch items have at most 8 characters (`KOCH_WORD_LEN_MAX`, D-T167). |

#### 5.23.7 Contract facts that this section assumes

Source: `training_spec.md` section 28 (owner `architector`), read on 2026-11-16, with the G4 answers.

- C-23. `screen_slot_x()` in `training_screen.c` gives the x of UX-106. n = 1 to 8 gives the x of today. The item
  line clear (`training_screen_clear_rows()` on rows 3 and 4) covers x 0-127, so it covers x 2 and 126. No other
  screen code limits an item to 8 characters.
- C-24. The block, the bars, the RX answer and the TX bar use the slot x of the item length
  (`training_item_length()`, 1 to 14). Receiving draws the answer with the item length (28.5).
- C-25. `free_training.c` keeps one `Portable` byte per program in xdata. 0 is `Off`. The start count gets
  `TRAINING_FREE_PORTABLE` only for callsign content with `On` (28.6).
- C-26. The message flag stays one bit per screen state. The draw picks the text from the `Portable` value of the
  program: `On` gives the slash text, `Off` the digit text. Each `Portable` step clears the flag, so the two never
  disagree. The pixels of the full texts are binding. Shared text parts in `MEM_CODE` are allowed.
- C-27. The start action checks `callsign_portable_is_possible(count)` with `On` and `callsign_is_possible(count)`
  with `Off` (UX-109). With the prefix list, the first is false for counts 0 to 23 and true from 24.
- C-28. The `Portable` row uses the row helper of D-T102 with fw 3: `<` in column 18, the band from x 91 (standard
  field, no exception of the fit rule). The `-` of row 6 uses the `-` row of UX-94.

## 6. Control mapping

### 6.1 Per state (decision plan + UX-9, UX-23, UX-24, UX-59, UX-62, UX-64, UX-69, UX-84, UX-85, UX-90, UX-93, UX-96, UX-100)

`press` = a debounced press event. `repeat` = an auto-repeat event (prev and next only, section 6.2). `long` = a
long-press event (`menu/back`, `prev` and `next`, and `enter` in tap mode only, section 6.6). Tap mode is on only in
a Receiving session, from the session start to the session end (section 6.8). The start screen and the end screen
keep it off (UX-55).

Short presses and repeats:

| State | `prev` press | `next` press | `prev`/`next` repeat | `enter` | `menu/back` |
| --- | --- | --- | --- | --- | --- |
| List, browse | Cursor up. Wraps from first to last. In CW the window follows the cursor (section 5.5). | Cursor down. Wraps from last to first. In CW the window follows the cursor. | Same as press, but stops at the first/last item (no wrap) | Mode: open the mode screen (Receiving, Sending, Free Input, Callsigns or Vary Speed). Submenu: open the list, cursor on its first item. Value/choice: enter edit mode. Action: open the dialog. Info screen: open the `About` screen (section 5.18). | Main menu: nothing (no redraw). Settings list: go to the main menu with the cursor on `Settings`. Save under the rule in section 7 (UX-15). CW or Display list: go to Settings with the cursor on `CW` or `Display`. No save. Free Training list: go to the main menu with the cursor on `Free Training`. No save. |
| List, edit | Decrease the value by one step, or the previous choice. Stops at the limit. Applies at once. | Increase, or the next choice. Stops at the limit. Applies at once. | Same as press, stops at the limit | Leave edit mode, keep the value. Cursor stays on the row. | Leave edit mode, keep the value (same as `enter`). Does not leave the list. |
| Placeholder (no screen uses it in this version) | nothing | nothing | nothing | nothing | nothing |
| Free Input | nothing | nothing | nothing | No event. The keyer owns P3.2: the `enter` button keys like the tip contact (section 6.7). | nothing |
| Receiving: Item (playing or waiting) | Run 1 (second from the left), at the release (tap mode, section 6.8). | Run 2, at the release | none (tap mode) | Run 3 (the right run), at the release. Also a short tip closure. | Run 0 (the left run), at the release |
| Receiving: start pause, `Correct` or `Wrong` result, blank moment | nothing | nothing | none (tap mode) | nothing | nothing |
| Receiving: answer state (third wrong attempt or a skip, UX-64, UX-78) | nothing | nothing | none (tap mode) | Continue, at the release: a running playback stops. Not the last item: the blank moment. The last item: the end screen. Also a short tip closure. | nothing |
| Sending: all states but the end screen | nothing | nothing | nothing | No event. The keyer owns P3.2 (section 5.13.4). | nothing |
| Training start screen (both modes, section 5.16.4) | Selected level down by one. Stops at L1. | Selected level up by one. Stops at the earned level. | Same as press, stops at the limit (no wrap) | Start a session at the selected level, at the press. The paddle tip does the same. | Main menu, cursor on the mode item, at the press. |
| Session end screen (both modes, section 5.15, UX-69) | nothing | nothing | nothing | Open the start screen at the preselected level, at the press. No session starts. The paddle tip does the same. | Main menu, cursor on the mode item, at the press. |
| Callsigns configuration screen, browse (section 5.21.2, UX-84, UX-85, UX-107) | Focus up: `Start`, `Portable`, `Chars`, `Mode`, then a wrap to `Start`. | Focus down: `Mode`, `Chars`, `Portable`, `Start`, then a wrap to `Mode`. | Same as press, but stops at `Mode` or `Start` (no wrap) | At the press. On `Mode`, `Chars` or `Portable`: edit mode. On `Start`: a session starts, or the message of section 5.21.3 or 5.23.4 shows. The paddle tip does the same. | The Free Training list, cursor on `Callsigns`, at the press. |
| Callsigns configuration screen, edit | The previous value. Stops at the first value. Applies at once. | The next value. Stops at the last value. Applies at once. | Same as press, stops at the limit | End edit mode, keep the value. The focus stays on the row. | End edit mode, keep the value (same as `enter`). The screen stays. |
| Callsigns session (RX or TX), all states but the end screen (section 5.21.4) | As Receiving or Sending in the same state. | As Receiving or Sending | As Receiving or Sending | As Receiving or Sending | As Receiving or Sending |
| Vary Speed configuration screen, browse (section 5.22.2, UX-93, UX-97) | Focus up: `Start`, `Vary Length`, `Length`, `Content Type`, `Chars`, `Mode`, then a wrap to `Start`. With Content Type `Callsigns`: `Start`, `Portable`, `Content Type`, `Chars`, `Mode`, then a wrap (UX-108). | Focus down in the opposite order, then a wrap to `Mode`. | Same as press, but stops at `Mode` or `Start` (no wrap) | At the press. On a row: edit mode. On `Start`: a session starts. With Content Type `Callsigns` only, the message of section 5.22.4 or 5.23.4 can show in its place. The paddle tip does the same. | The Free Training list, cursor on `Vary Speed`, at the press. |
| Vary Speed configuration screen, edit (UX-96) | The previous value. `Length`: minus 1. Stops at the first value (`Length` 3). Applies at once. | The next value. `Length`: plus 1. Stops at the last value (`Length` 8). Applies at once. | Same as press, stops at the limit | End edit mode, keep the value. The focus stays on the row. | End edit mode, keep the value (same as `enter`). The screen stays. |
| Vary Speed session (RX or TX), all states but the end screen (section 5.22.5) | As Receiving or Sending in the same state. | As Receiving or Sending | As Receiving or Sending | As Receiving or Sending | As Receiving or Sending |
| Free end screen (sections 5.21.5 and 5.22.6, UX-90, UX-100) | nothing | nothing | nothing | The configuration screen of the same program with the same values, focus on `Start`, at the press. No session starts. The paddle tip does the same. | The Free Training list, cursor on the program item (`Callsigns` or `Vary Speed`), at the press. |
| Dialog | Focus `No` (no wrap) | Focus `Yes` (no wrap) | Same as press | Activate the focused button. `No`: back to Settings. `Yes`: reset statistics, show the message screen. | Same as `No`. |
| Message | nothing | nothing | nothing | `Statistics reset`: back to Settings, cursor on `Reset Statistics`. `Display Defaults`: the main menu, cursor on `Receiving`. | Same as `enter`. |
| Startup screen (section 5.17) | End the startup screen. Nothing else. | Same as `prev`. | Same as a press: end the startup screen, nothing else. | End the startup screen, at the press. Nothing else. The paddle tip does the same. | Same as `enter`. |
| About (section 5.18) | nothing | nothing | nothing | The main menu, cursor on `About`. The paddle tip does the same. | Same as `enter`. |

Long presses:

| State | Long `menu/back` | Long `enter` | Long `prev` | Long `next` |
| --- | --- | --- | --- | --- |
| List (browse or edit), dialog, message | nothing | no event (tap mode off) | nothing | nothing |
| Placeholder (no screen uses it in this version) | Back to the main menu, cursor on the mode item that opened it. | no event | nothing | nothing |
| Free Input | Stop the keyer (a sounding tone falls in the `Ramp` time). Back to the main menu, cursor on `Free Input`. The text is lost. | no event (the keyer owns P3.2) | Clear the text area (section 5.9). | Draw the delimiter (section 5.9). |
| Receiving: Item | Stop the player. Drop the session. Main menu, cursor on `Receiving` (section 6.8). | Replay from the start (section 6.8). Also a tip closure of 800 ms. | Undo one step (section 6.8). | Skip the item: the answer state with `Skipped. The answer is:` (section 5.20, UX-77, UX-78). |
| Receiving: start pause, `Correct` result, blank moment | Same as above. | nothing | nothing | nothing |
| Receiving: `Wrong` result, attempts left | Same as above. | nothing | nothing | Skip the item, as in Item (UX-77). |
| Receiving: answer state (third wrong attempt or a skip, UX-64, UX-78) | Same as above. | Play the answer again from its start. The screen does not change. Also a tip closure of 800 ms. | nothing | nothing |
| Sending: all states but the end screen | Stop the keyer. Drop the session. Main menu, cursor on `Sending` (section 6.9). | no event (the keyer owns P3.2) | nothing | Item and a `Wrong` result with attempts left: skip the item, result `Skipped` (section 5.20, UX-77, UX-78). Start pause, `Correct`, the failed or skipped result, blank moment: nothing. |
| Training start screen (both modes) | Nothing: the press of the same hold already opened the main menu. | no event (tap mode off) | nothing (the repeats of the hold act) | nothing (the repeats of the hold act) |
| Session end screen (both modes) | Nothing: the press of the same hold already opened the main menu. | no event (tap mode off) | nothing | nothing |
| Callsigns configuration screen, browse | Nothing: the press of the same hold already opened the Free Training list. | no event (tap mode off) | nothing (the repeats of the hold act) | nothing (the repeats of the hold act) |
| Callsigns configuration screen, edit | The press of the same hold ends edit mode. At 800 ms: the Free Training list, cursor on `Callsigns` (D-T97). | no event (tap mode off) | nothing (the repeats of the hold act) | nothing (the repeats of the hold act) |
| Callsigns session (RX or TX), all states but the end screen | Stop the player (RX) or the keyer (TX). Drop the session. The Free Training list, cursor on `Callsigns` (D-T97). No EEPROM access. | As Receiving or Sending in the same state | As Receiving or Sending in the same state | As Receiving or Sending in the same state: the skip in Item and in a `Wrong` result |
| Vary Speed configuration screen, browse | Nothing: the press of the same hold already opened the Free Training list. | no event (tap mode off) | nothing (the repeats of the hold act) | nothing (the repeats of the hold act) |
| Vary Speed configuration screen, edit | The press of the same hold ends edit mode. At 800 ms: the Free Training list, cursor on `Vary Speed` (D-T117). | no event (tap mode off) | nothing (the repeats of the hold act) | nothing (the repeats of the hold act) |
| Vary Speed session (RX or TX), all states but the end screen | Stop the player (RX) or the keyer (TX). Drop the session. The Free Training list, cursor on `Vary Speed` (D-T117). No EEPROM access. | As Receiving or Sending in the same state | As Receiving or Sending in the same state | As Receiving or Sending in the same state: the skip in Item and in a `Wrong` result |
| Free end screen | Nothing: the press of the same hold already opened the Free Training list. | no event (tap mode off) | nothing | nothing |
| Startup screen | End the startup screen. Nothing else. In practice, the press of the same hold already ended it. | no event (tap mode off) | Same as long `menu/back`. | Same as long `menu/back`. |
| About | nothing | no event (tap mode off) | nothing | nothing |

"nothing" means: no state change, no redraw, no dirty page, no sound. In a list, the short press already acted on the
press edge. The long event of the same press must not act again (UX-24).

Other rules:

- "Applies at once": contrast goes to the LCD and the backlight level goes to the PWM at each step. The other
  values change only in memory until the save. `Ramp` also goes to the sidetone at each step
  (`sidetone_set_ramp_ms()`, UX-73), so every later sound uses it. In the menu, Tone and Ramp are the only values
  with an audible effect: the previews (section 6.5). The mode settings take effect at the next mode start:
  - Free Input: `Key Type`, `Paddle`, `TX Speed`, `TX Eff. Speed`, `Tone`, `Prosigns` (section 6.7). `Ramp` applies
    to Free Input, Receiving and Sending too: the sidetone already has it when the mode starts.
  - Receiving: `RX Speed`, `RX Eff. Speed`, `Tone`, `Prosigns`, `Max Word Length`, `RX Attempts` (section 5.12).
  - Sending: `Key Type`, `Paddle`, `TX Speed`, `TX Eff. Speed`, `Tone`, `Prosigns`, `Show CW Code`,
    `Max Word Length`, `TX Attempts` (section 5.13).
  - A new session after the end screen (through the start screen) keeps the settings of the mode start. The settings cannot change in a mode.
- Effective-speed rule (plan): an effective speed can never be higher than its base speed. Lowering a base speed
  below its effective speed lowers the effective speed in the same step. Raising a base speed never changes the
  effective speed.
- A list opened from its parent always starts with the cursor on its first item. Going back restores the cursor of
  the parent on the item that was opened.
- After power-on the startup screen shows (section 5.17). Then the main menu shows with the cursor on `Receiving`.
  On a display recovery start, the `Display Defaults` message comes between the two (section 8.1, UX-60).
- After the startup screen ends, the events of the same hold act on the next screen. Example: the repeats of a held
  `next` move the main menu cursor (UX-59).
- There is no inactivity timeout anywhere in this version. Free Input, the training start screen, a training session
  and the session end screen stay open until the user leaves. The preview timeout (section 6.5) is not a menu timeout: it ends the
  sound and changes no screen. The training delays (section 6.10) are steps of a session, not timeouts.
  The 5 s of the startup screen (section 5.17) are a step of the start-up, not a timeout.
- Long presses act only in the mode screens (section 6.6). Lists, edit mode, the dialog and the message screen keep
  their short-press behaviour without a change.
- Short presses act in the mode screens only in Receiving (the keyboard, UX-43), on the training start screen (UX-55)
  and on the session end screen. The end screen uses only `enter` and `menu/back` (UX-69). Callsigns adds two such
  screens: the configuration screen (UX-84, UX-85) and the free end screen (UX-90). Vary Speed uses the same two
  kinds of screen (UX-93, UX-96, UX-100). Free Input and the session
  states of Sending ignore them (UX-24).

### 6.2 Button timing (decision UX-12)

| Parameter | Value | Notes |
| --- | --- | --- |
| Debounce, press | Pin low without interruption for 20 ms. The press event comes at that moment. | Bounce time of the buttons and the paddle is unverified (D-4). |
| Debounce, release | Pin high without interruption for 20 ms. | A bounce on release never gives a second press. |
| Auto-repeat buttons | `prev` and `next` only | A held `enter` or `menu/back` gives one event per press. |
| First repeat | 400 ms after the press event | |
| Repeat period | 80 ms (12.5 steps per second) | Full Tone range: 60 steps, about 5.1 s. Full Contrast range: 63 steps, about 5.4 s. No acceleration. |
| Two of prev/next held | The repeat belongs to the one pressed last. Releasing it stops the repeat. The other one does not start repeating again until it is pressed again. When both presses debounce in the same poll, the repeat belongs to prev. | |
| Button held at start-up | Gives no event until it is released and pressed again. | Protects against a closed key/paddle at power-on. After the display recovery gesture (section 8.1), the held `menu/back` does not close the message screen. |
| Two press events due in the same poll | Order: `menu/back`, `enter`, `prev`, `next`. | Deterministic for tests. |
| Long press (UX-23) | `BUTTONS_LONG_PRESS_MS` = **800 ms** after the press event, while the debounced state stays pressed. One long event per press. Buttons: `menu/back`, `prev`, `next`, and `enter` in tap mode only (UX-51). The hold counts on the debounced state. Both of its edges lag the pin by 20 ms, so a pin hold and a debounced hold have the same length. Measured from the press event, the pin must still be closed at 780 ms. | With tap mode off, `enter` has no long press: it is the paddle tip, and its event comes at the press. In tap mode (Receiving), a tip closure of 800 ms is a long `enter`. A release bounce shorter than 20 ms does not end the hold (debounced state). |
| Long press and repeat | A held `prev` or `next` gives its repeats and also one long event. Each screen uses at most one of them: lists and the training start screen use repeats, the other mode screens use the long event. The session end screen uses neither (UX-69). | The repeat at 800 ms (400 + 5 x 80) and the long event fall due together. |
| Events due in the same poll | Order: press events (`menu/back`, `enter`, `prev`, `next`), then long events (`menu/back`, `enter`, `prev`, `next`), then a repeat. A later event is not lost: it comes on a later poll. | Deterministic for tests. Long `enter` comes only in tap mode (`training_spec.md` D-T28). |
| Long press and start-up | A button held at start-up gives no long event until it is released and pressed again. | Same rule as the press event. |
| Tap mode (Receiving session only, UX-43, UX-51, UX-55) | `buttons_set_tap_mode(true)`: all four buttons, `menu/back`, `enter` (button or paddle tip), `prev` and `next`, give their press event at the debounced release, and only for a release before `BUTTONS_LONG_PRESS_MS`. A hold gives only the long event (long `enter` = `BUTTON_EVENT_ENTER` with `BUTTON_EVENT_LONG_FLAG`). Nothing at the release of a hold. No repeat. A press that started before tap mode went on gives no event, also no long event (the `enter` that opens Receiving). | `training_spec.md` D-T7, D-T28. All other screens keep tap mode off, also the Receiving start screen and end screen (UX-55). |
| Timing tolerance | +/- 2 ms against the 1 ms tick | For host tests. |

### 6.3 Wrap and limits (decision UX-13)

- The list cursor wraps on a press event, so the last item is one press away from the first. In CW the wrap also
  moves the window: the last 7 or the first 7 items show (section 5.5).
- The list cursor does not wrap on a repeat event. Holding a button stops at the end of the list and does not spin.
- Values and choices never wrap. At a limit, a press or repeat changes nothing. The missing `<` or `>` marker
  shows the limit (section 5.4). No message. A step at a limit does not start or restart the Tone or Ramp preview
  (section 6.5, H3).

### 6.4 Shared enter and paddle

- In the menu, a paddle dit contact or a straight key acts as `enter`. This is a hardware fact and the menu accepts
  it.
- A key held closed gives one `enter` event only. The other three buttons keep working.
- If inserting a plug causes a short tip contact longer than 20 ms, it gives one `enter` (unverified, D-5). The
  dialog focus starts on `No`, so such an event never resets statistics. In a list it can open an item or enter
  edit mode. `menu/back` undoes that without a change. If it opens Free Input, a long `menu/back` closes it.
- In Free Input, P3.2 belongs to the keyer, not to the menu (UX-33, section 6.7). One closure of P3.2 is never both
  `enter` and a key element.
- In Receiving, the tip is `enter` in tap mode (section 6.8). A closure that opens before 800 ms is an `enter` tap:
  in Item it selects the right run. A closure of 800 ms or longer is a long `enter`: in Item it replays the item.
  The action comes at the release for a tap, and at 800 ms for a hold. In the answer state, a tap continues and a
  hold replays the answer (UX-64).
- A plug insertion in Receiving can give one `enter` tap (F-20, D-5). In Item it selects the right run. If the run
  has 2 or more characters, it narrows: a long `prev` steps out again. If the run has one character, it picks: a
  long `prev` takes the pick back. If that pick fills the last slot, the check comes at once and can use an
  attempt. No undo exists for a check. The user accepts this (`training_spec.md` D-T27, R-T7). In the answer state
  (UX-64), the tap continues: the user loses the time to read the answer, but not a point. The item already failed.
  The manual says: insert the plug before you open Receiving.
- On the start screen and the end screen of both modes, tap mode is off and P3.2 is `enter` at the press. On the
  start screen, a plug insertion can start a session at once (F-20, F-21). A long `menu/back` then drops the
  session. On the end screen, a plug insertion can open the start screen (UX-69). No session starts.
- In a Sending session, P3.2 belongs to the keyer. On the start screen and the session end screen, it is `enter`
  (section 5.13.4).

### 6.5 Tone and Ramp preview (decision UX-20, UX-73, user Q-3)

User decision (Q-3): a Tone edit plays the tone. User decision (plan 2026-10-16): a Ramp edit plays a preview in the
same way (UX-73). These two previews are the only sounds in the menu. The keyer sounds only in Free Input and in a
Sending session (section 6.7). Outside them the keyer is off, and the paddle gives no tone (UX-34).

Facts that the design uses (`sidetone_spec.md` sections 3.9, 6.3, 10.3, and the plan of 2026-10-16):

- A start rises in the `Ramp` time. A stop falls in the `Ramp` time. `Ramp` is 4-12 ms, default 6 ms. The envelope
  prevents clicks (unverified, DC-6).
- A tone change while the tone sounds goes through silence: fall in the `Ramp` time, wait for the carrier update
  (one carrier period, 1 ms at 1000 Hz to 2.5 ms at 400 Hz, at most 3 ms), rise in the `Ramp` time at the new tone.
  The dip is 2 x `Ramp` plus 1 to 3 ms: about 13-15 ms at 6 ms, 9-11 ms at 4 ms, 25-27 ms at 12 ms.
- A request for the tone that the sidetone already has does nothing.
- `sidetone_set_ramp_ms()` changes only the speed of the envelope. A change while the tone is at full level is not
  audible. A change during a rise or a fall changes the speed of the rest of that rise or fall, with no click.
  The next rise and fall use the new value.
- The PWM loads a new level only once per carrier period. At 400 Hz (2.5 ms) a 4 ms ramp has fewer than 2 level
  steps, so the user can hear more click there. This is a property of the hardware, not a defect (plan).
- The buttons give press and repeat events only. There is no release event.

#### Preview state

The preview is `running` or `stopped`. It is `stopped` after power-on and after a display recovery start. Only the
Tone EDIT screen and the Ramp EDIT screen can start it. They are never open together, so one state serves both.
While it is `running`, the menu keeps one start time.

`MENU_TONE_PREVIEW_MS` = **300** (decision UX-21), for both items. The name stays (`sidetone_spec.md` D-RM10).

#### Hook behaviour

`tone(hz)` = `sidetone_set_tone_hz(hz)`. `ramp(ms)` = `sidetone_set_ramp_ms(ms)`. `on(x)` = `sidetone_set_on(x)`.
`now` = `tick_now()`. `Tone` = the current value of the Tone setting. A preview item is Tone or Ramp.

| Hook | Event | Sidetone calls, in this order | Preview state after the hook |
| --- | --- | --- | --- |
| H1 | `enter` opens the EDIT screen on a preview item. | Tone: `tone(current value)`, `on(true)`. Ramp: `ramp(current value)`, `tone(Tone)`, `on(true)`. | `running`, start = now |
| H2 | A `prev` or `next` press or repeat in the edit of a preview item changes the value. | Tone: `tone(new value)`, `on(true)`. Ramp: `ramp(new value)`, `tone(Tone)`, `on(true)`. | `running`, start = now. This is a restart. A `stopped` preview starts again. |
| H3 | A `prev` or `next` press or repeat in the edit of a preview item changes nothing (limit). | none | unchanged: a `running` preview keeps its start time, a `stopped` preview stays `stopped` |
| H4 | `menu_poll()` while `running`, and `(uint16_t)(now - start) >= MENU_TONE_PREVIEW_MS`. | `on(false)`, once | `stopped` |
| H5 | The EDIT screen of a preview item ends by any path: `enter`, `menu/back`, or a message screen shown over it (`menu_show_message`). | `on(false)`, exactly once. A `stopped` preview gets this call too. | `stopped` |
| H6 | Every other screen, item, edit and event. This includes the Tone and Ramp rows in browse mode. | none | `stopped` |

Rules:

- A hook that starts the tone always calls `tone()` directly before `on(true)`. On the Ramp item, `ramp()` comes
  first, so that the rise of this hook already uses the new value.
- The Ramp hooks call `tone(Tone)` so that the preview always plays at the pitch of the Tone setting. The sidetone
  already has that tone in normal use, so the call does nothing audible.
- The Tone hooks do not call `ramp()`. The sidetone already has the `Ramp` value: `sidetone_init()` gets it, and
  each Ramp edit step sends it (H2).
- One menu function, `menu_preview_play(id)`, gives both call orders for H1 and H2 (`menu_subsystem_spec.md`
  section 18.5).
- `menu_poll()` while `stopped` calls nothing and reads no tick.
- H4 uses `>=`. At exactly 300 ms after the start, the stop call comes.
- The timer works across the 16-bit tick wrap.
- `menu_poll()` runs once per main-loop pass. A slow redraw delays the stop by up to one pass (unverified, D-13).
- When one main-loop pass handles several events, each event is its own hook. The newest value wins, and the start
  time is the time of the last change.
- No hook depends on the sound. The display shows the value at all times. With the volume at its minimum, the edit
  works the same.
- A `ramp()` call comes only from H1 and H2 of the Ramp item, and `sidetone_init()` gets the stored value. So the
  sidetone ramp always equals the Ramp setting. The keyer and the CW player are off in the menu, so the ramp never
  changes during a keyed or played mark.

#### What the user hears: Tone (illustrative, from the sidetone timing, `Ramp` = 6 ms)

Single press (`enter` to edit, then one `next`):

| Time (ms) | Event | Sound |
| --- | --- | --- |
| 0 | `enter` (H1) | Rise to 600 Hz |
| 6-300 | | 600 Hz at full level |
| 300-306 | timeout (H4) | Fall, then silence |
| 1000 | `next` (H2) | Rise to 610 Hz |
| 1006-1300 | | 610 Hz at full level |
| 1300-1306 | timeout (H4) | Fall, then silence |

Held `next` (press at 0, repeats at 400, 480, 560, ...):

```text
0-300     610 Hz, one beep of about 300 ms
300-400   fall, then about 94 ms silence (the repeat delay)
400-...   one step every 80 ms: a 13-15 ms dip to the next pitch, then about 65-67 ms at full level
release   the last pitch plays 300 ms after the last change, then falls
limit     the last change reaches the limit. 300 ms later the tone ends, while the button is still held
```

The silence at the limit and the missing `<` or `>` marker both show that the value cannot move further.

#### What the user hears: Ramp (illustrative, Tone 600 Hz)

The pitch does not change, so a Ramp step never gives a dip. The user hears the new value only at a rise from
silence and at a fall to silence.

Single presses about 0.5 s or more apart (`enter` on `6 ms`, then `next`, then `next`):

| Time (ms) | Event | Sound |
| --- | --- | --- |
| 0 | `enter` (H1), 6 ms | Rise in 6 ms |
| 6-300 | | 600 Hz at full level |
| 300-306 | timeout (H4) | Fall in 6 ms, then silence |
| 1000 | `next` (H2), 7 ms | Rise in 7 ms |
| 1007-1300 | | full level |
| 1300-1307 | timeout (H4) | Fall in 7 ms, then silence |
| 2000 | `next` (H2), 8 ms | Rise in 8 ms, full level, fall in 8 ms at 2300-2308 |

A press while the preview still sounds (less than 300 ms after the last change): the tone stays at full level with no
new rise. Its fall, 300 ms after this press, uses the new value.

Held `next` from `4 ms` (press at 0, repeats at 400, 480, 560, ...):

```text
0-300     5 ms: one beep, rise in 5 ms, fall in 5 ms at 300
300-400   silence (the repeat delay)
400       6 ms: rise in 6 ms
400-880   7, 8, 9, 10, 11 and 12 ms at 480 ... 880: the tone stays at full level, no dip, no new rise
880       12 ms is the maximum. Later repeats change nothing (H3)
1180      300 ms after the last change: fall in 12 ms, while the button is still held
```

During a hold the user hears only the first rise and the last fall. To compare two values by ear, the user steps
with single presses about 0.5 s apart. The display shows each value at all times (UX-16). The user manual says this
(`technical-writer`).

#### Held repeat and the retune dip (decision UX-22)

A repeat event follows the same rule as a press (H2). The retune dip during a held repeat on Tone is accepted.
Reasons:

- The user hears the pitch move while holding and can release near the wanted pitch by ear. Audio feedback is
  faster than the display during a repeat (UX-16 allows the display to skip a value).
- The dip is a shaped fall and rise, not a click. It makes each 10 Hz step audible as one short tone.
- The user decision already accepts the 80 ms repeat. The preview does not change that rhythm.

The preview needs no change of the sidetone interface for this. If the device check D-12 finds the chain
unpleasant, the options are in section 10 (UX-22, rejected alternatives). Each of them needs an `architector`
decision first.

On Ramp a held repeat gives one continuous tone (above). This is accepted (UX-73): the Ramp range has only 9 values,
so single presses reach every value fast, and a separate beep per repeat needs a forced silence between two steps,
which the sidetone interface does not offer.

#### Interruptions and recovery

The rules apply to the Tone edit and to the Ramp edit.

| Situation | Behaviour |
| --- | --- |
| Paddle dit or straight key on the shared `enter` pin in the edit | It is an `enter` event: the edit ends, the tone stops (H5). The user presses `enter` again to edit. |
| Plug insert or remove while the preview sounds | The tone continues on the old route. The next start uses the new route. During a held repeat on Tone each step passes through silence, so the route changes at the next step. During a held repeat on Ramp the tone does not pass through silence, so the route changes at the next beep. |
| Leaving Settings (save) | No sound. The edit already ended with H5. |
| Power loss | No preview state survives. The start-up is silent. A Ramp value that was not saved is lost (F-4): the sidetone starts with the stored value. |
| Display recovery start | Silent. The `Display Defaults` message screen makes no sound. |
| Volume at its minimum | No sound. The edit works as before. |
| Failed save (F-7) | The values stay active, so the sidetone keeps the new `Ramp` value until the next power-on. |

### 6.6 Long press (decision UX-23, UX-24, UX-36, user)

User decision: in every mode screen, a long `menu/back` exits, a long `prev` clears the screen and a long `next`
draws a delimiter. The placeholders use only the long `menu/back`.

The training modes follow the same rule (plan, user): a long `menu/back` exits from every training screen. In
Receiving, a long `prev` undoes one step of the answer (section 6.8). This is the clear of Receiving. Sending gives
long `prev` no action. In both training modes, a long `next` skips the current item (UX-77, section 5.20). This is
the training form of the delimiter: in both places, a long `next` goes on. On the start screen and the session end
screen, a `menu/back` press already leaves, and long events do nothing (section 5.16.4, UX-55).

Long `enter` (user decision 2026-10-06, UX-51): in Receiving, a long `enter` replays the item (section 6.8). It
exists only in Receiving, because only Receiving turns tap mode on. A tip closure of 800 ms is a long `enter` too.
On the other screens, `enter` keeps its event at the press and has no long event.

| Item | Value |
| --- | --- |
| Threshold | 800 ms after the press event (section 6.2). The user holds the button about 0.8 s: the press event and the release both lag the pin by 20 ms. |
| Moment of the action | At the threshold, while the button is still held. Not at the release. |
| Count | One action per press. A longer hold does nothing more. |
| Feedback | The result of the action is the only feedback: the main menu appears, the text area goes blank, the delimiter line appears, the answer goes back one step, the item plays again (Receiving, long `enter`), or the
skip result shows (long `next`, UX-77). There is no beep, no progress mark and no flash. |
| Short press, repeat and `enter` in a mode screen | Ignored: no state change, no redraw, no sound (section 6.1). Exceptions: the Receiving keyboard (section 6.8), the training start screen (section 5.16.4) and the session end screen (section 5.15). |

How the user learns it: hold the button until the screen changes, then release. The screen changes during the hold.
This tells the user the moment to let go.

Special cases:

- Clear on an empty text area changes nothing on the screen. That is correct: there is nothing to clear.
- After the exit, the button is still held. The menu gets no event from it: the long event comes once per press, and
  `menu/back` has no repeat.
- `prev` and `next` held together: each gives its own long event at its own 800 ms moment, in that order. In Free
  Input this gives a clear and a delimiter.
- A long press while the user keys: the keyer runs on. Only the clear drops the character in progress
  (section 5.9).
- A button held at start-up gives no long event (section 6.2).

### 6.7 Keyer from the user's view (decision plan, UX-33 to UX-35, UX-37)

The keyer runs only in Free Input and in a Sending session (section 5.13.4). The mode start starts the keyer, and
the mode end stops it. In Sending, the session start starts it, and the session end screen stops it. The start
screen does not run it. At the mode start the keyer reads `Key Type`, `Paddle`, `TX Speed`, `TX Eff. Speed` and `Tone` once. Free Input also reads `Prosigns`
once at the mode start (UX-38). The settings cannot change while the mode is open. `RX Speed`, `RX Eff. Speed`, `RX Attempts`, `TX Attempts`, `Show CW Code` and `Max Word Length` have no effect on Free Input.

#### Key Type

| Value | What the user does | What the device does |
| --- | --- | --- |
| `Straight` | Keys with a straight key, a bug, or one paddle lever as a key. | The tip contact and the ring contact both key. The tone sounds while a contact is closed. A mark shorter than 2 dits is a dit. A mark of 2 dits or longer is a dah. `Paddle` has no effect. |
| `Iambic A` | Keys with a dual-lever paddle. | The dit lever gives dits and the dah lever gives dahs, for as long as the lever is held. Lengths are exact: dah = 3 dits, gap = 1 dit, at `TX Speed`. A squeeze gives alternate elements. A squeeze from idle starts with a dit. When the user opens both levers during a squeeze, the keyer ends the current element and stops. A single tap on the other lever during an element adds that element. |
| `Iambic B` | Same as `Iambic A`. | Same as `Iambic A`, with one difference: when the user opens both levers during a squeeze, the keyer adds one more element of the other kind. |

The exact state machine is in `keyer_spec.md` (owner `architector`).

#### Speed and gaps

- `TX Speed` sets the dit length: 1200 / WPM ms (5 WPM = 240 ms, 20 WPM = 60 ms, 50 WPM = 24 ms).
- Character end: when the keyer is idle for 2 dits after the last element, the character shows on the screen.
- Word space: when the pause reaches 5 units of the `TX Eff. Speed` spacing, a word space follows. If
  `TX Eff. Speed` equals `TX Speed`, this is 5 dits. A lower `TX Eff. Speed` needs a longer pause. The exact formula
  is in `keyer_spec.md`.
- In a Sending word item, this word space is an error: the pause between two characters of a word must stay
  shorter (section 5.13.1, UX-52). Free Input and Sending use the same threshold.
- User decision: the thresholds come from the settings. The decoder does not adapt to the speed of the user.

#### Sidetone

- Pitch: the `Tone` setting. Route: automatic (O-3).
- Rise and fall: the `Ramp` setting, 4-12 ms (UX-71).
- `Straight`: the tone follows the contact. It rises in the `Ramp` time after the close and falls in the `Ramp`
  time after the open.
- `Iambic A` and `Iambic B`: the tone starts with the element. Its fall ends at the end of the element, so the
  element and the gap keep their exact lengths. At 50 WPM a dit is 24 ms. With `Ramp` = 12 ms, the dit has no time
  at full level: the rise stops one step below it (duty 499 instead of 500 permille), and the fall ends one call
  (250 us) before the mark end (`sidetone_spec.md` D-RM5). This is not audible and gives no click. At every other
  speed and ramp the dit reaches full level, and the fall ends at the mark end. The CW playback in Receiving uses
  the same rule.
- The display never delays the tone: the keyer runs in the timer interrupt.

#### Paddle (decision UX-32)

| `Paddle` | Tip (P3.2, also the `enter` button) | Ring (P5.5) |
| --- | --- | --- |
| `Normal` | dit | dah |
| `Reversed` | dah | dit |

With `Reversed`, the `enter` button keys dahs in an iambic mode. With `Straight`, both contacts key, so the setting
has no effect.

#### P3.2 ownership (decision UX-33)

The same rules apply to a Sending session (section 5.13.4). There, "mode start" means the start of a session
from the start screen, and "mode end" also means the session end screen. In Receiving, P3.2 stays with the
menu: the tip is `enter` (a tap selects the right run, a hold of 800 ms replays).

- Mode start: the `enter` press that opens Free Input gives no element and no tone. This is true for the `enter`
  button and for a dit lever that acts as `enter`. At the mode start, a closed contact stays ignored until it
  opens. After that it keys as normal. The ring contact follows the same rule, so a mono plug (ring shorted to
  the sleeve) works as a straight key on the tip.
- Inside the mode: the menu gets no `enter` event. The `enter` button keys like the tip contact.
- Mode end: after the long `menu/back`, the menu gets P3.2 back. A contact that is held at that moment gives no
  `enter` until it opens and closes again. So a held lever never opens a menu item.
- One closure of P3.2 is never both `enter` and a key element.

### 6.8 Receiving buttons (decision UX-43, UX-51, UX-64)

Receiving uses short presses as keyboard keys. This is the one mode screen where short presses act. UX-43 refines
UX-24 for Receiving. UX-51 gives the keyboard all four buttons (user decision 2026-10-06).

Tap mode (`training_spec.md` D-T7, D-T28, `buttons_set_tap_mode()`): Receiving turns it on at the session start
(the `enter` press on the start screen) and off when the end screen shows. The start screen and the
end screen have tap mode off. Their buttons act at the press (sections 5.15 and 5.16.4, UX-55, UX-69). In tap mode, all four buttons
work as follows: `menu/back`, `prev`, `next` and `enter`. `enter` includes the paddle tip (P3.2):

- A tap: a release before `BUTTONS_LONG_PRESS_MS` (800 ms after the press event). The press event comes at the
  debounced release, 20 ms after the pin opens.
- A hold: only the long event, at 800 ms. Nothing at the release.
- No repeat events.
- A press that started before tap mode went on gives no event. So the `enter` press (or tip closure) that starts a
  session gives no tap at its release and no long `enter` after 800 ms.
- Long events due in the same poll come in the order `menu/back`, `enter`, `prev`, `next` (section 6.2).

| Event | Start pause, blank moment, `Correct` or `Wrong` result | Answer state (third wrong attempt or a skip, UX-64, UX-78) | Item (playing or waiting) |
| --- | --- | --- | --- |
| `menu/back` tap | Nothing | Nothing | Run 0, the left run (section 5.12.1) |
| `prev` tap | Nothing | Nothing | Run 1 |
| `next` tap | Nothing | Nothing | Run 2 |
| `enter` tap (or a short tip closure) | Nothing | Continue (below). Also while the answer plays: the playback stops. | Run 3, the right run |
| Long `menu/back` | Exit | Exit | Exit |
| Long `enter` (or a tip closure of 800 ms) | Nothing | Replay: the answer plays again from its start | Replay: the item plays again from its start |
| Long `prev` | Nothing | Nothing | Undo one step |
| Long `next` | `Wrong` result with attempts left: skip (below). Start pause, blank moment, `Correct`: nothing | Nothing | Skip (below) |

The start screen and the end screen are not in this table: tap mode is off there (sections 5.15 and 5.16.4).

"Nothing" means: no state change, no redraw, no sound. An ignored event is not kept for later. A tap of an empty
run (section 5.12.1) is also nothing.

Why tap mode:

- A long `prev` and a long `menu/back` never act as a group press first. Without it, the press of a hold narrows a
  group or picks a character. A pick in the last slot then starts a check before the long event comes.
- A long `enter` never selects the right run first. Without tap mode, the press of the hold selects the run, and
  the replay comes only after it.
- The check can come at once at the last pick. No wait for a possible long event is necessary.
- The cost: a tap acts at the release, about 0.1 s later than at the press. Device check D-30 checks that a tap
  still feels prompt.

Replay (long `enter`):

- At 800 ms of the hold, the item plays again from its start. A running playback starts again. The release does
  nothing.
- The picks, the current group, the labels and the block stay. Replays are free (section 5.12.2).
- The replay is the only feedback: the screen does not change. The user lets go when the playback starts again.
- A replay is possible in Item (playing or waiting, in every attempt) and in the answer state (UX-64).

Continue (an `enter` tap in the answer state, UX-64):

- The tap acts at its release, as every tap in tap mode. A hold of 800 ms replays and never continues.
- A running playback stops (a sounding tone falls in the `Ramp` time). The tap is valid during the first playback and during
  a replay.
- Not the last item: the blank moment starts at once (section 5.14). Its redraw clears rows 1-5, shows the next
  item number in the header and puts the labels of the whole set back in row 7. After 500 ms, the next item shows
  and plays.
- The last item: the session end screen shows at once, with no blank moment. Tap mode goes off (section 5.15).
- The continue uses no attempt and does not change the score. The item failed at the third check.

Undo (long `prev`, `training_spec.md` section 12.2):

1. The current group is a run inside the set: step out one level. The current group becomes the run that it came
   from, and the labels of that level show.
2. Else, at least one slot is filled: the last filled slot becomes empty. The block moves to it.
3. Else: nothing.

The undo does not change the playback. One long `prev` is one step. To step out of two levels, the user holds `prev`
two times.

Skip (long `next`, UX-77, UX-78):

- The skip acts at 800 ms of the hold, in Item or in a `Wrong` result with attempts left. Tap mode gives no tap at
  the release, so the hold never selects run 2. A `next` tap (released before 800 ms) selects run 2.
- A running playback stops. The answer state shows with the status `Skipped. The answer is:`, and the answer plays
  once from its start (section 5.20.3).
- The picks and the current group are dropped. The skip uses no attempt and gives no point.
- In the start pause, a `Correct` result, the answer state and the blank moment, a long `next` does nothing.

Exit (long `menu/back`):

- The player stops (a sounding tone falls in the `Ramp` time). The session is dropped: the level does not change and the
  EEPROM is not accessed.
- The main menu shows with the cursor on `Receiving`. Tap mode goes off.

### 6.9 Sending buttons (decision UX-24, UX-45)

- Tap mode stays off in Sending.
- In all states of a session except the end screen, short presses and repeats do nothing (UX-24). `enter` gives no
  event: the keyer owns P3.2 and the `enter` button keys like the tip (section 5.13.4).
- Long `menu/back`: the keyer stops (a sounding tone falls in the `Ramp` time), the session is dropped, the main menu shows with
  the cursor on `Sending`. The level does not change and the EEPROM is not accessed.
- Long `prev`: nothing. Sending has no clear.
- Long `next` (UX-77): in Item and in a `Wrong` result with attempts left, it skips the item. The result is
  `Skipped` (section 5.20.4). In the other states it does nothing. The press event of `next` comes first, at the
  press, and its repeats come from 400 ms. The session ignores both (UX-24). The long event at 800 ms skips. The
  release does nothing.
- Start screen (section 5.16.4): the keyer is off, and P3.2 is `enter`. `prev` and `next` (press and repeat)
  change the selected level. `enter` or the tip starts a session at the selected level. A `menu/back` press opens
  the main menu, cursor on `Sending`. Long events do nothing.
- End screen (section 5.15, UX-69): the keyer is off, and P3.2 is `enter`. `enter` or the tip opens the start
  screen at the preselected level. A `menu/back` press opens the main menu, cursor on `Sending`. `prev`, `next` and
  long events do nothing.

### 6.10 Training timing and layout constants (decision UX-39 to UX-57, UX-64 to UX-70)

Names for the interface contract (`training_spec.md` section 5.10, U-1 to U-6). All times count on the 1 ms tick
with the `+/- 2 ms` tolerance of section 6.2. A visible change can lag by one main-loop pass and the LCD transfer
(unverified, D-29).

| Name | Value | Use |
| --- | --- | --- |
| `BUTTONS_LONG_PRESS_MS` | 800 ms | Existing (UX-23). Long `menu/back`, long `prev` and long `enter` (Receiving) in the training screens. Long `next` (the skip, UX-77) in both modes. The tap limit in tap mode, also for a tip closure. |
| `TRAINING_START_MS` | 1000 ms | From the session start (`Start` on the start screen) to the first item. Both modes. |
| `TRAINING_CORRECT_MS` | 600 ms | `Correct` on the screen. |
| `TRAINING_WRONG_MS` | 1200 ms | `Wrong` after attempt 1 or 2, then the retry. |
| `TRAINING_FAILED_MS` | 2500 ms | The answer after attempt 3 or a skip, Sending only. In Receiving, the answer stays until an `enter` tap, with no time limit (UX-64). |
| `TRAINING_RECEIVING_GAP_MS` | 500 ms | The blank moment before the next Receiving item. |
| `TRAINING_SENDING_GAP_MS` | 300 ms | The blank moment before the next Sending item. |
| `TX_CODE_MAX_MARKS` | 12 | Marks drawn per character in row 7. |
| Pause limit in a Sending word | 5 Farnsworth units at `TX Eff. Speed` (`KEYER_WORD_GAP_UNITS`, existing) | The WORD_GAP event. No new constant (UX-52). |

| Name | Value | Use |
| --- | --- | --- |
| Header columns | tag 0, speed 3, level 9, item ends at 24 | Section 5.11.1. |
| Status row | 1 | 5 x 8, centered. |
| `TRAINING_ITEM_Y` | 24 | Cell top of the item line, `FONTS_ID_8X16`. |
| Character item x | `64 - 4m` | `m` = cells of the text, 1 to 6. |
| Word item x | `68 - 8n + 16k` | `n` = 2 to 8 characters, `k` = 0 to `n - 1`. |
| Long item x | `x0 + p k`, `x0 = 64 - (p (n - 1) + 8) / 2` | `n` = 9 to 14 characters: `p` = 14, 13, 11, 10, 9, 9 and `x0` = 4, 2, 5, 5, 6, 2 (section 5.23.1, UX-106). |
| Block | x to x + 6, y 26-39 | Receiving, next slot. |
| Bar | x to x + 6, y 38-39 | Receiving empty slot, Sending next character of a word. |
| Answer code row | 5 | Sending, centered marks. |
| Key bars | y 55, x 2-26, 30-54, 58-82, 87-126 | Receiving, one above each label field. |
| Label fields | x 2-26 (5 cells, left), 30-54 (5, centered), 58-82 (5, centered), 87-126 (8, right) | Receiving, row 7, runs 0-3 = `menu/back`, `prev`, `next`, `enter` (section 5.12.1). |
| Answer state row 7 | `Next` at x 107, `Finish` at x 97 (last item), in the `enter` field. Other fields blank. | Receiving, third wrong attempt (section 5.14, UX-64). |
| Unlimited retry status | `Try <N>`, `N` 2 to 99, `Try 99+` from attempt 100. Centered: `Try 2` to `Try 9` from column 10, `Try 10` to `Try 99` and `Try 99+` from column 9 | Section 5.20.1, UX-76. |
| Skip texts | `Skipped. The answer is:` (Receiving, 23 cells, column 1), `Skipped` (Sending, 7 cells, column 9) | Section 5.20, UX-78. |
| Marks | dot 2 x 2, dash 6 x 2, rows `8r + 3` and `8r + 4`, gap 3 | Row 7 from x 2, row 5 centered. Also the code row of the start screen. |
| End screen | Row 0: header of the session that ended. Row 1: `Not saved` or blank. Row 2: score. Row 3: result. Rows 4-6: blank. Row 7: `OK`. | Section 5.15, UX-68. |
| End screen button | `OK` in columns 11-12 (x 57-66), band cells 10-13 (x 52-71, y 57-63), gap line y 56 off for x 52-71 | The band of the message screen (section 5.8), in row 7. |
| Start screen | Row 0: header (selected level, `1/<n>`). Row 1: selector. Row 2: label. Pages 3-4 (y 24-39): large description. Row 5: code (Sending only). Row 6: blank. Row 7: `Start` (band x 47-81, y 57-63). | Section 5.16.1, UX-65. |
| Selector line | row 1, `<` column `c`, text `L<s> of <e>` from column `c + 3`, `>` column `c + len + 5`, `c = floor((19 - len) / 2)` | Section 5.16.2. |
| Description label | row 2, centered: `New chars` (L1, columns 8-16), `New char` (character levels, columns 8-15), blank (word levels and the final word phase) | Section 5.16.3, UX-66. |
| Large description | `FONTS_ID_8X16`, cell top `TRAINING_ITEM_Y` (24), `m` cells at `x = 64 - 4m`: `K M` (x 52), the new character text (x 60, 48 or 40), `Words of <len>` (x 24) | Section 5.16.3, UX-66. |
| Start screen code row | row 5, mark rows y 43-44, centered `x0 = floor((128 - w) / 2)`. Sending only, for every `Show CW Code` value. Widest: `,` 43 px (x 42-84) | Section 5.16.3, UX-67. |
| L1 code gap | 9 px (3 mark gaps) between the code of K and the code of M. Group w = 44, x 42-85 | Section 5.16.3, UX-67. |
| Start screen step | Dirty: exactly the pages whose bytes change, inside pages 0-5. Never page 5 in Receiving, never pages 6-7. End screen to start screen: the pages whose bytes change. No page is marked dirty by hand | Section 5.16.4, UX-70, `training_spec.md` D-T49. |
| Main menu level | `L<n>` right-aligned to column 22 on the `Receiving` and `Sending` rows | Section 5.16.6. |
| `TRAINING_FREE_ITEMS` | 20 | Items of a free session (`training_spec.md` D-T84). Header item field `<i>/20`. |
| Free header | `Callsigns` in columns 9-17 in place of the level. Item `<i>/20` right-aligned to column 24 | Section 5.21.4, UX-88. |
| Configuration screen | Row 0: title `Callsigns`. Row 1: `Mode` (fw 2). Row 2: `Chars` (fw 14). Row 3: `Portable` (fw 3, UX-107). Row 6: blank. Rows 4-5: message or blank. Row 7: `Start`, band x 47-81 with the focus, plain text without it | Section 5.21.2, UX-84. |
| Blocked start message | `No digit learned yet` (row 4, column 2). `Use Full or reach L25` (row 5, column 2) | Section 5.21.3, UX-87. |
| Slash message | `No slash learned yet` (row 4, column 2). `Use Full or reach L34` (row 5, column 2). Only with `Portable` `On` | Section 5.23.4, UX-109. |
| Free end screen | Row 0: header with `20/20`. Row 2: `Score <c>/20`, column 7. Row 7: `OK`. Rows 1 and 3-6: blank | Section 5.21.5, UX-89. |
| Speed band | Vary Speed sessions only. `<w>/<e> WPM`, 5 x 8, from column c = floor((25 - n) / 2). Band cells c - 1 to c + n, inverted. Receiving: row 5, band y 41-47, gap line y 40. Sending: row 6, band y 49-55, gap line y 48 | Section 5.22.9, UX-101, UX-102. |

## 7. Feedback

| Situation | What the user sees | Decision |
| --- | --- | --- |
| Cursor moves | The highlight band moves to the new row. | UX-2 |
| Cursor moves in CW | The highlight band moves, and the `i/n` mark in the title bar changes. When the cursor passes row 1 or row 7, the window moves by one row and the band stays in that row. A wrap shows the first 7 or the last 7 items. | UX-5, UX-72 |
| Enter edit mode | The highlight shrinks to the value field. `<`/`>` appear. | UX-4 |
| Value at its min/max | The `<` or `>` marker disappears. Further presses change nothing. | UX-13 |
| Effective speed at its base speed | `>` disappears on the effective-speed row, the same as a hard maximum. The base value is in the row above on the same screen. | UX-14 |
| Base speed lowered below the effective speed | The effective-speed row changes in the same redraw as the base row. Both rows are on the CW screen. | UX-14 |
| Contrast or backlight edit | The LCD contrast or backlight changes at each step. | plan |
| Tone edit | The user hears the tone for 300 ms at the edit start and after each change. Leaving the edit stops it at once (a fall in the `Ramp` time). At a limit, nothing new sounds. | UX-20, UX-21, UX-22 |
| Ramp edit | The user hears the tone of the Tone setting for 300 ms at the edit start and after each change. The rise from silence and the fall to silence use the new value. During a held repeat the tone stays on and ends 300 ms after the last change. Leaving the edit stops it at once. At a limit, nothing new sounds. | UX-73 |
| Long press in a mode screen | The result of the action at 800 ms, during the hold. Nothing else. | UX-23 |
| Short press or repeat in a mode screen | Nothing. Exceptions: the Receiving keyboard, the training start screen and the session end screen. | UX-24, UX-43, UX-55 |
| Key element in Free Input | The sidetone, at once. The screen does not show elements. | plan, UX-26 |
| Character keyed in Free Input | The glyph, or the prosign text of section 5.9, appears after the 2-dit pause. Target: visible within 100 ms after the character gap (unverified, D-21). | UX-26 |
| Pattern not in the table | `*` in its cell. | UX-27 |
| `Prosigns` edit | The value changes in the field. Nothing else changes in the menu, and nothing sounds. The new text shows at the next Free Input start. | UX-38 |
| Word space in Free Input | No visible change until the next character, which starts one cell later. | UX-26 |
| Save on leaving Settings | Nothing extra. The main menu appears with the cursor on `Settings`. The erase and write take about 5-7 ms (datasheet: erase 4-6 ms, 15 bytes x 40 us), which the user does not notice. | UX-15 |
| Save not needed | Same screen, no EEPROM access. A save needs two conditions: at least one edit step changed a value during this Settings visit, and the current values differ from the stored record. A value changed and changed back does not cause a write. A visit without an edit step does not cause a write, also after a display recovery start. | UX-15 |
| Reset Statistics `Yes` | The message screen `Statistics reset` / `OK`. | UX-8 |
| Receiving group tap | At the release of any of the four buttons (also a short tip closure for `enter`): the labels change (narrow), or the character appears in its slot and the block moves (pick). An empty run: nothing. | UX-42, UX-43, UX-51 |
| Receiving last pick | The answer is complete, the block goes away, and the result shows at once. | UX-43 |
| Receiving long `prev` | Nothing during the hold. At 800 ms the answer goes back one step. | UX-43 |
| Receiving replay | At 800 ms of a long `enter` (or of a tip closure), the item plays again. The screen does not change. In the answer state, the answer plays again. | UX-44, UX-51, UX-64 |
| Sending element | The sidetone at once. With `Show CW Code` = `On`, a dot or dash mark in row 7 at the end of the element. | UX-45, UX-50 |
| Sending item start in a word | The bar under the first character, for both `TX Char Marker` values. With `Off`, it stays until the first correct character of the attempt. | UX-45, UX-82 |
| Sending correct character in a word | The bar moves to the next character. No text, no delay. With `TX Char Marker` = `Off`, the first correct character of the attempt turns the bar off, and a later one does not change the item line. | UX-45, UX-80, UX-82 |
| Result | `Correct` (600 ms), `Wrong`, `Wrong: N` or `Wrong: pause too long` (1200 ms) in the status line. After attempt 3 the answer: 2500 ms in Sending, until an `enter` tap in Receiving. No sound, except the answer playback in Receiving. | UX-46, UX-52, UX-64 |
| Receiving answer state | `Wrong. The answer is:`, the answer in the item line, and only `Next` (or `Finish` on the last item) above `enter`. The answer plays once. The screen stays until an `enter` tap. A long `enter` plays the answer again. The other buttons do nothing. | UX-64 |
| UX-65 | User decision 2026-10-15 (section 5.16.1). Start screen rows: row 0 header, row 1 selector, row 2 label. Pages 3-4 hold the level description in `FONTS_ID_8X16` at cell top y 24 (the item line place). Row 5 holds the code of the new character (Sending only). Row 6 is blank, and row 7 holds `Start` (band x 47-81). Replaces the rows of UX-53 and row 4 of UX-54. | The description tells the user what is new, so it gets the large font of the item line. The eye then looks at the same place before and during the session. The selector moves up to make room. The end screen has no selector, so the rows of the two screens need not match. | Selector in row 4 and the large text in rows 2-3 (the selector then sits between the description and the code). Description in the 5 x 8 font (user: big). Large text only at character levels (user: "big for all levels"). |
| UX-66 | Level description texts (section 5.16.3). Row 2 label: `New chars` at L1, `New char` at a character level, blank at a word level and in the final word phase. Large text at L1: `K M`. At a character level: the text of the new character in the `Prosigns` style. At a word level and in the final word phase: `Words of <len>`. One position rule for every kind: `m` cells at the 8 px pitch, `x = 64 - 4m`. | The label says what the large text is. At a word level, the large text says it by itself, and a blank label saves a string. `New chars` names the two characters of L1. Both labels start in column 8, so the label does not jump between L1 and L2. `K M` (x 52) lands on the slots of a word of 2. So one rule covers every kind. The widest text (`Words of 8`, 80 px) fits x 24-103. The prosign text follows the `Prosigns` setting, as the item line does. | `K and M` in the large font (7 cells, and the large `and` reads like a word to key). Label `Words` or `Word level` (repeats the large text). Label `New char` at L1 (two characters are new). The 16 px slot pitch for `Words of 4` (160 px, it does not fit). The short keyboard text `<AR>` in `Both` (the item line shows `<AR/+>`). |
| UX-67 | User decision 2026-10-15 (section 5.16.3). In Sending, row 5 of the start screen shows the code of the new character for every `Show CW Code` value. The marks are those of the answer code (UX-50, section 5.13.3): dot 2 x 2, dash 6 x 2, gap 3, y 43-44, centered. L1 shows the code of K, a code gap of 9 px, and the code of M as one centered group (x 42-85). Receiving keeps row 5 blank. The widest code is `,` (43 px, x 42-84). | The user must key the new character in the session, so Sending shows its code before the session (user: "always"). One mark geometry on all Sending screens: the user knows the marks from the answer code. The 9 px code gap is 3 mark gaps. In CW, the space between characters (3 units) is 3 times the space between elements (1 unit). | Code only with `Show CW Code` = `On` (user: always). One code under each letter of L1 (the code of K is 20 px wide, the two codes overlap). Code gap 3 px (the group reads as one character of 5 elements). Code gap 6 px (one dash wide, a weak split). Code gap 12 px or more (the group drifts away from the letters). |
| UX-68 | User decision 2026-10-15 (section 5.15). Session end screen: row 0 is the header of the session that ended. Row 1: `Not saved` or blank. Row 2: score. Row 3: result. Rows 4-6: blank. Row 7: `OK` (text columns 11-12, band cells 10-13, x 52-71, y 57-63, gap line y 56 off for x 52-71). No selector and no level description. Replaces rows 4-5 and `Start` of UX-56. | The end screen answers "how did I do". The start screen answers "what comes next", so the level description shows once, in the large font. `OK` acknowledges the result and follows the message screen (UX-8): the same text and the same band pixels, so the user knows the button. `OK` adds no string. | `Start` (no session starts at this press). `Next` (after a fail the same level comes, and `Next` is the label of the Receiving answer state). `Continue` (8 cells and a new string). A band centered on x 64 (another band position than the message screen). |
| UX-69 | User decision 2026-10-15 (sections 5.15, 5.16.4, 6.1). End screen controls: an `enter` press or a tip closure opens the start screen at the preselected level. Pass: the session level + 1, saturated at index 65535. Fail: the session level. A `menu/back` press opens the main menu, cursor on the mode item. `prev`, `next`, repeats, long events and the ring do nothing. Tap mode is off. The start screen then works as in section 5.16.4: `enter` starts the session. Replaces the end screen part of UX-55. | The user sees the new level, the new character in the large font and, in Sending, its code before the next session. A held contact gives one event per press, so it never runs through both screens. `menu/back` leaves at once, as on the start screen. | Keep the selector on the end screen (user decision). `enter` starts the session from the end screen (the user does not see the new character). `prev` or `next` on the end screen opens the start screen with a step (a hidden effect). |
| UX-70 | Redraw rule (section 5.16.4), revised by `training_spec.md` D-T49 on 2026-10-15. Only a byte change makes a page dirty. No screen code marks a page dirty by hand. A step on the start screen draws rows 0-5 again, and only the changed pages inside pages 0-5 get dirty. Pages 0 and 1: always. Page 2: at a label change. Pages 3 and 4: where the large glyph pixels differ. Page 5: in Sending, at a code change. A Receiving step never dirties page 5. No step dirties page 6 or 7. Accepted deviation (`training_spec.md` D-T50 (1)): page 0 is dirty at every step, also at the step between the indexes 65534 and 65535, where the header bytes do not change. It costs one extra page transfer, only at the earned level 65535. A press at a limit dirties nothing. The move from the end screen to the start screen dirties only the pages that change. These are pages 0-4 and 7, and page 5 in Sending at a level with a code. The session start from the start screen dirties at most pages 1-7. Page 0 stays clean. Replaces the page budget of UX-55. | Every page that goes over the software SPI costs main-loop time during the 80 ms repeat. An unchanged page carries no information: the blank page 5 of Receiving, an equal label, an equal large text. The byte rule needs no page list in the screen code and no mode branch. D-43 measures the time of a step. If a step takes longer than 80 ms during auto-repeat, the screen skips a level (UX-16). | Mark pages 0-5 dirty by hand at each step and all pages at the move from the end screen (the first version of this decision: it sends unchanged pages, `training_spec.md` D-T49). A page list per row in the screen code (more code, and it can mark a page that did not change). |
| Receiving continue (`enter` tap in the answer state) | At the release: the playback stops, then the blank moment with the labels of the whole set, or the end screen after the last item. | UX-64 |
| Sending pause too long in a word | `Wrong: pause too long` in the status line. The bar stays under the next character. With `TX Char Marker` = `Off`, it appears there. It uses an attempt. | UX-52, UX-80 |
| Retry | `Try 2 of 3` or `Try 3 of 3`. The item looks fresh: empty slots (Receiving), or the bar on the first character and row 7 off (Sending). Sending shows this bar for both `TX Char Marker` values: the bar move is the cue that the retry can start. | UX-46, UX-52, UX-82 |
| Retry with `Unlimited` attempts | `Try <N>` (`Try 2`, `Try 3` and on), `Try 99+` from attempt 100. The item looks fresh, as above. | UX-76 |
| Skip (long `next`) | The result at 800 ms of the hold. Receiving: the answer state with `Skipped. The answer is:`, the answer plays once, and `Next` or `Finish` shows above `enter`. Sending: `Skipped` and the code of the character under the bar in row 5, for 2500 ms. No sound other than the answer playback. | UX-77, UX-78 |
| `RX Attempts` or `TX Attempts` edit | The value changes in the field. Nothing else changes in the menu, and nothing sounds. The new value applies at the next start of the mode. | UX-75 |
| `TX Char Marker` edit | The value changes in the field. Nothing else changes in the menu, and nothing sounds. The new value applies at the next start of Sending. | UX-79 |
| Sending wrong check with `TX Char Marker` = `Off` | The bar appears under the failed character, in the same redraw as the status text (`Wrong: ...` or `Skipped`). If the check fails at the first character, the bar is already there and stays. It stays for the whole result. | UX-80, UX-82 |
| Next item | The item line goes blank (500 ms in Receiving, 300 ms in Sending), and the header item number changes. Then the next item appears. | UX-46 |
| Session end | The end screen with the score, the result and a focused `OK`. If the earned level went up, row 3 says `Passed, new level`. After a replay pass, it says `Passed`. `Not saved` in row 1 after a failed save. No selector. | UX-47, UX-56, UX-68 |
| `enter` or the tip on the end screen | The start screen at the preselected level, with its large description. No session starts. | UX-69 |
| Start screen | At each mode entry and after the end screen: the selector, the label, the description in the large font, in Sending the code of the new character, and `Start`. No sound. | UX-53, UX-65 to UX-67 |
| Level step (`prev`, `next`, press or repeat, start screen only) | The header level and item count, the selector number, the label, the large description and the code row change. No sound. | UX-55, UX-70 |
| Level at a limit (L1, or the earned level) | The `<` or `>` marker disappears. More presses change nothing. | UX-54 |
| Main menu | `Receiving` and `Sending` show their earned level `L<n>` at the current speed. | UX-57 |
| Power-on | The startup screen: `Putikeeg`, `CW Trainer` in the large font, `mod by UT2UBM` and the version. After 5 s, the main menu. No sound. | UX-58, UX-59 |
| Button during the startup screen | The main menu at once (or the `Display Defaults` message on a recovery start). The button has no other effect. | UX-59, UX-60 |
| `About` | The `About` screen with the name, the mod, the version and the link. `enter` or `menu/back` goes back to the main menu with the cursor on `About`. | UX-61, UX-62 |
| `Free Training` in the main menu | Row 3 with `>`. `enter` opens a list with two items, `Callsigns` and `Vary Speed`. | UX-83, UX-92 |
| Callsigns configuration screen | The title `Callsigns`, the rows `Mode` and `Chars` with their values, and `Start`. The focus is on `Start` at each opening. No sound. | UX-84 |
| Focus step on the configuration screen | The band moves between the `Mode` row, the `Chars` row and the `Start` button. | UX-84 |
| `Mode` or `Chars` edit | The band shrinks to the value field, with `<` and `>`. A step changes the value at once. With Learned, a Mode step also changes the level in `Learned L<n>`. Nothing sounds. | UX-85, UX-86 |
| Blocked start | `No digit learned yet` and `Use Full or reach L25` in rows 4 and 5. No session, no sound. A value step of `Mode` or `Chars` clears the two lines. | UX-87 |
| Free session | The Receiving or Sending session screens, with `Callsigns` in place of the level and `<i>/20` in the header. | UX-88 |
| Free session end | `Score <c>/20` and a focused `OK`. No pass or fail text, no `Not saved`. The levels do not change. | UX-89 |
| `enter` or the tip on the free end screen | The configuration screen with the same values and the focus on `Start`. A second `enter` starts the next session. | UX-90 |
| Vary Speed configuration screen | The title `Vary Speed`, five rows with their values, and `Start`. The focus is on `Start` at each opening. No sound. | UX-93 |
| `Content Type` step | To `Callsigns`: in the same redraw, `Length` and `Vary Length` show `-`, and the focus skips them. To `Random`: the two rows show their kept values again. Nothing sounds. | UX-94 |
| `Content Type` edit | The band starts one cell before `<` at x 66, so a blank stays after the label. With `Callsigns`, `<` stands next to the value. | UX-95 |
| `Mode` step on the Vary Speed screen | With Learned, the level in `Learned L<n>` changes. With `Random`, `Length` shows the default of the new mode, in the same redraw. A `Length` that the user set is lost. | UX-96 |
| Blocked start on the Vary Speed screen | Only with Content Type `Callsigns`. `No digit learned yet` and `Use Full or reach L25` in rows 4 and 5, in place of the `-` rows. No session, no sound. A step of `Mode`, `Chars` or `Content Type` removes the lines, and the rows come back. | UX-97 |
| Vary Speed session | The Receiving or Sending session screens. The header shows `Vary Speed`, the item speed pair and `<i>/20`. At the start of each pause, the pair changes with the item number. The item plays, or the keyer keys, at that speed. A replay, the answer replay and a retry keep the speed. | UX-98 |
| Vary Speed session end | The free end screen with the score and `OK`. `enter` opens the Vary Speed screen with the same values. `menu/back` opens the list, cursor on `Vary Speed`. | UX-100 |
| Response time | Target: the change is visible within 100 ms after the press event (unverified, D-6). A redraw can be slower than 80 ms during auto-repeat. Then the screen skips an intermediate value, but no step is lost. The value advances once per event, and the last value shows within 100 ms after release. | UX-16 |

## 8. Start-up, faults and recovery

Every power-on starts with the startup screen (section 5.17, F-24). In this table, "the main menu" after a power-on
means: the main menu after the startup screen.

| ID | Condition | What the user sees | Device behaviour | Recovery |
| --- | --- | --- | --- | --- |
| F-1 | First power-on, empty EEPROM | The startup screen, then the main menu, no message. Settings show the defaults. | Defaults load. Nothing is written until the user changes a value and leaves Settings. | None needed. |
| F-2 | Record with a wrong magic, a wrong CRC (for example after a power loss during a save), or a layout version other than 1 to 4 | Same as F-1, no message. | Defaults load. | The user sets the values again. |
| F-3 | Valid record with a value out of range | The clamped value. | Each field is clamped. An effective speed above its base speed becomes the base speed. | None needed. |
| F-4 | Power loss while inside Settings | After power-on, the values from before the visit. | Unsaved changes are lost (plan). | The user sets the values again. |
| F-5 | Contrast set to a value that makes the screen unreadable | Blank or black screen. | The value applies at once. If the user leaves Settings, it is saved. | During the edit: press the opposite button. After a save: the display recovery start (section 8.1). |
| F-6 | Backlight `Off` in the dark | No light. | Level 0 is a valid setting. | Same as F-5. |
| F-8 | `menu/back` held at start-up | The startup screen, the message screen `Display Defaults`, then the main menu. | Section 8.1, UX-60. | - |
| F-7 | EEPROM write fails (read-back mismatch, CMD_FAIL or low supply) | The message screen: title `Settings`, text `Not saved`, `OK`. `enter` or `menu/back` closes it to the main menu with the cursor on `Settings`. | `eeprom_write` reads back each byte. The save stops with `SETTINGS_SAVE_FAILED`. The values stay active. The magic is written last, so a stopped save leaves no valid record (`menu_subsystem_spec.md` sections 3.5 and 3.6). | The next exit from Settings tries the save again. If the user switches off first, the next power-on uses the defaults (F-2). |
| F-9 | A mono plug is inserted while Free Input is open (the ring closes after the mode start). | `Straight`: a tone without end and no new character. Iambic: a stream of dahs (`Normal`) or dits (`Reversed`) and no new character until the plug is pulled. Then `*` shows. | The keyer sees a closed contact. The entry mask works only at the mode start. | Long `menu/back`, then open Free Input again: the mask now ignores the ring. The manual says: insert the plug before you open Free Input. No stuck-key timeout (UX-37). |
| F-10 | A plug is inserted or removed while Free Input is open. | A short tone and maybe one extra character (`E`, `T` or `*`). | A short contact closure is a real element for the keyer. | Long `prev` clears the screen. |
| F-11 | The main loop falls behind and the keyer event queue overflows (more than 8 events). | `*` in place of the character in progress. The text continues after it. | The keyer drops the new event and sets an overflow flag. Sound and keying stay correct. | None needed. If it happens often, record it for `architector` (D-21). |
| F-12 | Power loss while Free Input is open. | After power-on, the main menu. The text is gone. | No mode state survives. The settings stay as stored. | Open Free Input again. |
| F-13 | No plug, or the key is not connected. | `Free Input` and a blank text area. No sound. | The keyer idles. The `enter` button still keys the tip. | Connect the key. |
| F-14 | First power-on after the update from the earlier firmware: a valid record of layout version 1. | The main menu, no message. All earlier settings stay. `Prosigns` shows `Both`. Free Input shows AR, BT, KN and AS in the `Both` text. | The record loads. `Prosigns` takes its default. Nothing is written at start-up. The first save after an edit step writes the new layout (version 2) with all current values (`keyer_spec.md` section 17.4.2). | None needed. The user can choose another value in Settings. |
| F-15 | Return to the earlier firmware after a save with this firmware. | The earlier firmware shows all its defaults, no message. | The earlier firmware does not accept a newer layout version, and it uses F-2. Layout version 2 came with `Prosigns`, 3 with `Ramp` and 4 with `Settings > Training`. | The user sets the values again. The release notes say this (`technical-writer`). |
| F-16 | Progress save fails after a passed session (read-back mismatch, CMD_FAIL or low supply). | The end screen shows `Not saved` in row 1 and `Passed, new level` in row 3. `enter` opens the start screen at the new level, and the main menu shows it. | The new level stays in RAM. The start screen, the next session and the main menu use it (plan, A-L1). | The next passed session tries the save again. If the user switches off first, the next start depends on the failed step. After a failed erase, it uses the earlier stored levels. After a failed write that followed the erase, it uses level 1 everywhere (F-17). |
| F-17 | Empty, erased or bad progress record (wrong magic, version or CRC). | Level 1 in both modes at every speed. No message. | Each level starts at index 0 (`training_spec.md`). | None needed. Same reason as UX-17. |
| F-18 | Power loss during a training session. | After power-on, the main menu. The session is gone. | The progress changes only at a passed session end. | Start the mode again. The level is the stored one. |
| F-19 | Power loss during the progress save. | After power-on: level 1 everywhere (F-17), or the old levels. | The save erases page 1, then writes the record. | The user trains the levels again. The risk window is about 6 ms per passed session. |
| F-20 | A plug is inserted or removed in Receiving. | Maybe one `enter` tap: in Item, the right run is selected (the labels narrow, or a character shows in its slot). In the last slot, the check can come and use an attempt. In the answer state (UX-64), the session continues: the blank moment and the next item, or the end screen after the last item. A tip closure of 800 ms there replays the answer. On the start screen, a session can start at the selected level. On the end screen, the start screen can open (UX-69). | In a session, a short tip closure is an `enter` tap (tap mode, section 6.4). On the start screen and the end screen, tap mode is off, and the closure is an `enter` press (UX-55). A closure of 800 ms or longer is a long `enter` (a free replay). Unverified: D-5. | A long `prev` steps out of a narrowed group or takes a pick back. A check has no undo. Accepted by the user (`training_spec.md` D-T27, R-T7). A continue from the answer state has no undo either, but it costs no point: the item already failed (`training_spec.md` R-T12). A session that started by accident: a long `menu/back` drops it, and the level does not change. The manual says: insert the plug before you open Receiving. |
| F-21 | A plug is inserted or removed in Sending, or a mono plug closes the ring after the start. | As F-9 and F-10: a tone, extra elements, maybe a wrong character that uses an attempt. On the start screen, a tip closure can start a session at the selected level. On the end screen, it can open the start screen (UX-69). | The keyer sees a real contact. | Long `menu/back` and a new start. The manual says: insert the plug first. |
| F-22 | Volume at its minimum in Receiving. | The screen works, but the playback is silent. | The player plays as usual. | Turn up the volume (C-7), then a long `enter` replays the item. |
| F-23 | `Reset Statistics` `Yes`, and the progress save fails. | The message `Not saved` (section 5.8) in place of `Statistics reset`. | If the erase failed, the stored record keeps the old levels. If a write after the erase failed, no valid record remains, and after a power cycle every level is 1 (F-17). | `OK` goes back to Settings. The user can try the reset again. After a power cycle, the stored levels apply, or level 1 everywhere. |
| F-24 | Every power-on (UX-58, UX-59) | The startup screen for 5 s, then the main menu with the cursor on `Receiving`. On a recovery start, the `Display Defaults` message comes between the two (F-8, UX-60). | Settings and progress load before the first frame. The screen is drawn once. Nothing is written to the EEPROM. The keyer is off, nothing sounds. | Any button press skips the screen. The press does nothing else. |
| F-25 | `prev`, `next`, `enter` or the paddle tip is held closed at power-on (for example a key that is closed in the socket). | The startup screen for the full 5 s, then the main menu. The held contact does not skip the screen. | The held button gives no event until it is released and pressed again (section 6.2). | Release the button or open the key. The next press acts as usual. |
| F-26 | First power-on after the update from firmware 0.1.x: a valid record of layout version 1 or 2 (`menu_subsystem_spec.md` section 5.1). | The main menu, no message. All earlier settings stay. `Ramp` shows `6 ms`. The tone edges are a little shorter than the fixed 8 ms of the earlier firmware. | The record loads. `Ramp` takes its default. Nothing is written at start-up. The first save after an edit step writes layout version 3 with all current values. | None needed. The user can set another value in Settings > CW. The release notes say this (`technical-writer`). |
| F-27 | First power-on after the update from firmware 0.1.2 or earlier: a valid record of layout version 1, 2 or 3 (`menu_subsystem_spec.md`). | The main menu, no message. All earlier settings stay. `Max Word Length` and `Show CW Code` show their stored values in `Settings > Training`. `RX Attempts` and `TX Attempts` show `3`. `TX Char Marker` shows `On` (UX-79). The sessions work as before. | The record loads. The two attempt settings and `TX Char Marker` take their default. Nothing is written at start-up. The first save after an edit step writes layout version 4 with all current values. | None needed. The user can choose `Unlimited` in Settings > Training. The release notes say where the two moved items are (`technical-writer`). |
| F-28 | Power-off with Mode TX or Chars Full. | After power-on, the configuration screen shows `RX` and `Learned`. | Mode and Chars are in RAM only (`training_spec.md` D-T75). The EEPROM holds nothing of them. | The user sets the values again. The user manual says this (`technical-writer`). |
| F-29 | A plug is inserted or removed on the configuration screen or on the free end screen. | Maybe one `enter` press. On `Mode` or `Chars`: edit mode starts or ends. On `Start`: a session starts, or the message of UX-87 shows. On the free end screen: the configuration screen opens. | Tap mode and the keyer are off there, so a tip closure is an `enter` press (`training_spec.md` FT-9). | Edit mode: press `enter` again. A session that started by accident: a long `menu/back` drops it. No level changes (D-T90). The manual says: insert the plug before you open Callsigns. |
| F-30 | Power loss during a free session. | After power-on, the main menu. The session is gone. Mode and Chars show their defaults (F-28). | A free session writes nothing (`training_spec.md` D-T90). | Open Callsigns again. |

Decision UX-17: F-1 and F-2 are silent. Reasons: the user can see and fix every value in Settings. A message on
first power-on is noise. A corruption needs a power loss inside a 6 ms window. Rejected: a one-time
`Settings reset to defaults` message (costs a state and a string for a very rare event).

F-14 and F-26 are silent for the same reasons (UX-17, UX-38, UX-71). The user keeps every earlier setting. The new item is visible in
Settings with its default. A message after the update tells the user nothing that the Settings list does not show. Each start-up loads the version 1 record again with the same result, until the first save. So an update
alone never erases the EEPROM.

### 8.1 Display recovery start (decision UX-19, user)

Purpose: a way back from a contrast or backlight setting that makes the screen unusable.

Gesture: hold `menu/back`, then switch the device on. Keep holding until the screen shows (about 0.1 s after
power-on is enough).

Detection window:

- Sampling of P0.2 starts 1 ms after the internal pull-up is on, before contrast and backlight are first applied.
- P0.2 is sampled once per 1 ms tick. If P0.2 is low in every sample from the first sample up to and including the
  sample at 50 ms, the recovery start is active.
- A high sample in that window ends the detection at once. Then the start is normal and adds no further delay.
- The check adds at most 51 ms to the start-up, and only while `menu/back` is held.
- Only P0.2 counts. `enter` (paddle tip), `prev` and `next` have no start-up function.

Effect:

- The live contrast is `LCD_DEFAULT_CONTRAST` (32) and the live backlight level is 8. The LCD and the backlight
  get these values before the first frame shows. So the user never sees the stored bad state.
- All other settings come from the stored record as usual.
- The stored record does not change at start-up. Settings > Display shows `8` and `32`.
- The record changes only under the normal save rule (UX-15): the user makes at least one edit step in Settings and
  then leaves Settings. That save writes all live values, also the default contrast and backlight. If the user
  does not do that, the next normal start uses the stored values again.

What the user sees:

1. The startup screen (section 5.17), already with the default contrast and backlight. It ends after 5 s, or at the
   first new button press. The held `menu/back` and its release give no event (section 6.2), so they do not skip it.
2. The message screen `Display Defaults` / `Default contrast and` / `backlight are in use.` / `OK` (section 5.8).
   The press that skipped the startup screen does not close it (UX-59, UX-60). The next `enter` or `menu/back`
   closes the message.
3. The main menu with the cursor on `Receiving`.

Order: decision UX-60 (section 5.17.3).

How to keep the defaults: the user manual explains it (`technical-writer`). The screen has no space for the hint.

Unverified: the effect of the `on/off` button on the MCU power (C-6). If the MCU does not start from a power-off
when the user switches on, the gesture needs a review. Device check D-9.

## 9. Acceptance scenarios for host tests

Probes (all coordinates are pixels in the framebuffer):

- `TITLE`: pixels (0, y), (1, y) and (127, y) are on for y = 0..7.
- `SEL(r)`: pixels (0, y), (1, y), (127, y) are on for y = 8r+1..8r+7, and all pixels with y = 8r are off.
- `PLAIN(r)`: pixels (0, y), (1, y), (127, y) are off for y = 8r..8r+7.
- `EDIT(r, fw)`: for y = 8r+1..8r+7: (0, y) and (1, y) are off, (105 - 5fw, y) is off, (106 - 5fw, y) is on,
  (127, y) is on. Pixels with y = 8r are off for x = 106 - 5fw..127. Pixels with y = 8r and x < 106 - 5fw are
  not checked by this probe (they belong to the normal-video label).
- `TEXT(r, c, s, inv)`: the cells from (r, c) match a reference rendering of `s` with the same font in normal
  (`inv` = false) or inverted (`inv` = true) video. Every other cell of row r that is outside a highlight band is
  blank.
- `BUTTON(x0, x1)`: in row 5, pixels (x0, y) and (x1, y) are on for y = 41..47, (x0 - 1, 44) and (x1 + 1, 44) are
  off.

Unless a scenario says otherwise, the start state is a power-on with an empty fake EEPROM, and "press X" means one
debounced press and release.

Outside section 9.5, "power-on" and "re-init" include the end of the startup screen (section 5.17). The test lets
`MENU_SPLASH_MS` (5000 ms) pass with no button event. Then the scenario starts. A test helper can end the screen with one
button event instead, because the result is the same (UX-59). Section 9.5 tests the startup screen itself.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-01 | Power-on, empty EEPROM. | `TITLE`, `TEXT(0,0,"CW Trainer",inv)`. `SEL(1)`, `TEXT(1,0,"Receiving",inv)`, `TEXT(1,21,"L1",inv)`. `TEXT(2,0,"Sending")`, `TEXT(2,21,"L1")` (UX-57), `TEXT(3,0,"Free Training")` and `TEXT(3,24,">")`, with no level in row 3 (UX-83). `TEXT(4,0,"Free Input")`, `TEXT(5,0,"Settings")` and `TEXT(5,24,">")`. `TEXT(6,0,"About")`, and cell (6,24) is blank (UX-61). Row 7 has all pixels off. No EEPROM erase or write. |
| V-02 | Power-on with a record that has a bad CRC. Open Settings > CW, Settings > Training and Settings > Display. | No message screen. CW shows `600 Hz`, `6 ms`, `32 WPM`, `32 WPM`, `20 WPM`, `20 WPM`, `Iambic B`, `Normal`. Settings shows `Both`. Training shows `3`, `3`, `5`, `On`, `On` (UX-74, UX-79). Display shows `8`, `32`. |
| V-03 | Main menu: press prev, then press next. | After prev: `SEL(6)` on `About` (UX-83), `PLAIN(1)`. After next: `SEL(1)`. |
| V-04 | Main menu: hold next for 1000 ms. | Cursor stops on `About` (`SEL(6)`, UX-83). It does not wrap to `Receiving`. |
| V-05 | Enter Settings. Enter CW. Press menu/back. | Title `Settings`, `SEL(1)` on `CW`. Then title `Settings > CW`, `SEL(1)` on `Tone`. Then title `Settings`, `SEL(1)` on `CW`. No EEPROM access. |
| V-06 | CW: enter on Tone. Next. Prev. Prev. Enter. | `EDIT(1,7)`, `TEXT(1,14,"<",inv)`, `TEXT(1,24,">",inv)`, `TEXT(1,0,"Tone")` normal video. Values 610, 600, 590 Hz in turn. After enter: `SEL(1)`, `TEXT(1,17,"590 Hz",inv)`. |
| V-07 | Tone at 1000 Hz in edit mode. Press next. Tone at 400 Hz. Press prev. | At 1000: cell (1,24) is blank inside the band, `<` shown. Next changes nothing. At 400: cell (1,14) blank inside the band, `>` shown. Prev changes nothing. |
| V-08 | Tone 600 Hz in edit mode. Hold next. Release at 1000 ms after the press event. | 1 press + 8 repeats (at 400, 480, ..., 960 ms): Tone = 690 Hz (+/- one step for the tick tolerance at the edges). |
| V-09 | RX Speed 32, RX Eff. Speed 32. Edit RX Eff. Speed. Press next. | `EDIT(4,6)`, `<` shown, cell (4,24) blank. Value stays `32 WPM`. |
| V-10 | RX Eff. Speed 25. Edit RX Speed from 32 down to 24 (8 presses). Then up to 30. | After the 8th press, the same frame shows `24 WPM` in rows 3 and 4. After raising, row 3 shows `30 WPM`, row 4 still `24 WPM`. |
| V-11 | Edit Key Type (`Iambic B`). Prev. Prev. Prev. | `EDIT(7,8)`, title mark `7/8`. `Iambic B`: only `<`. `Iambic A`: both markers. `Straight`: only `>`. The third prev changes nothing. |
| V-12 | Edit Show CW Code (`On`). Prev. Prev. | `On`: only `<`. `Off`: only `>`. The second prev changes nothing. |
| V-13 | Edit Backlight from 8 down to 0, then up to 10. | Shown values `7` .. `1`, `Off`, then `1` .. `10`. The fake backlight receives each level at once. `Off`: only `>`. `10`: only `<`. |
| V-14 | Edit Contrast to 0, then to 63. | The fake LCD receives each contrast value at once. Limits 0 and 63 hold. |
| V-15 | Change Tone 600 -> 610. Menu/back x3 (leave edit, leave CW, leave Settings). | Exactly one erase of page 0 and one record write, at the last menu/back only. Main menu, `SEL(5)` on `Settings` (UX-83). The reloaded record gives Tone 610 Hz. |
| V-16 | Open Settings, change nothing, go back to the main menu. Then change Tone 600 -> 610 -> 600 and go back. | No EEPROM erase or write in both cases. |
| V-17 | Edit Tone 600 -> 620. Press menu/back once. | Still on `Settings > CW`, `SEL(1)`, `620 Hz`. No EEPROM access. |
| V-18 | Main menu: press menu/back. | Framebuffer unchanged, no dirty page. |
| V-19 | Main menu: enter on Receiving, enter on the start screen. Long menu/back during the start pause. Then enter on Sending, enter on the start screen. Long menu/back. | Receiving opens as V-90. After the long press: main menu with `SEL(1)` on `Receiving`. The fake player was never started. Sending opens as V-110. After the long press: main menu with `SEL(2)` on `Sending`, the keyer stopped once. No EEPROM erase or write. |
| V-20 | Settings: enter on Reset Statistics. Enter. | Dialog: title `Reset Statistics`, `TEXT(3,4,"Reset statistics?")`, `BUTTON(37,56)` with `No` inverted, `Yes` normal. After enter: Settings, `SEL(5)` on `Reset Statistics` (UX-74). `stats_reset()` not called. |
| V-21 | Open the dialog. Next. Next. Enter. Enter. | `BUTTON(67,91)` after the first next. The second next changes nothing. First enter: `stats_reset()` called once. `TEXT(3,4,"Statistics reset")`, `BUTTON(52,71)` with `OK`. Second enter: Settings, `SEL(5)`. |
| V-22 | Open the dialog. Next. Menu/back. | Same as No: Settings, `stats_reset()` not called. |
| V-23 | Open the dialog. Next. Menu/back. Open the dialog again. | Focus is on `No`. |
| V-24 | Hold enter (P3.2 low) for 5 s in a list. Meanwhile press next. | Exactly one enter event. The next press works. |
| V-25 | P3.2 low and P0.2 low at `buttons_init()`. Release both. Press menu/back. | No event until the release. Then one menu/back event. |
| V-26 | Pin pulses low for 5 ms, high 3 ms, repeated for 15 ms, then stable low 20 ms, then a release with 5 ms bounce. | Exactly one press event, at the end of the 20 ms stable low. No second press. |
| V-27 | Valid record with Tone 1500, RX Eff. Speed 40 and RX Speed 30. | Tone shows `1000 Hz`, RX Eff. Speed shows `30 WPM`. |
| V-28 | Change Tone 600 -> 610 inside CW. Simulate power-off (re-init from the fake EEPROM) without leaving Settings. | Tone 600 Hz. |
| V-29 | Main menu with the cursor on row 1. | All pixels with y = 8 are off. `TITLE` holds. |
| V-30 | menu/back and next become stable in the same poll inside a list. | The menu/back event comes first. |
| V-31 | Hold next until it repeats. Press prev and hold. Release prev. Keep next held for 500 ms. | prev gives a press and then repeats. After prev is released, next gives no repeat events. |
| V-33 | Stored contrast 0, backlight 0. P0.2 low from `buttons_init()` for 60 ms and longer. | The fake LCD gets contrast 32 and the fake backlight gets level 8 before the first flush. The stored contrast 0 is never applied. The first frame is the startup screen (V-152). After `MENU_SPLASH_MS`, the screen shows: title `Display Defaults`, `TEXT(2,2,"Default contrast and")`, `TEXT(3,2,"backlight are in use.")`, `BUTTON(52,71)` with `OK`. No EEPROM erase or write. |
| V-34 | Continue V-33: hold P0.2 for 2 s, release, then press menu/back. | No event while held. After the press: main menu, `SEL(1)` on `Receiving`. Settings > Display shows `8` and `32`. |
| V-35 | Stored contrast 0, backlight 0. P0.2 low for 30 ms after the first sample, then high. | Normal start: the fake LCD gets contrast 0, the backlight gets level 0, no message screen. |
| V-36 | Recovery start as V-33. Enter Settings, open Display, leave without an edit step, go back to the main menu. Re-init without P0.2 low. | No EEPROM erase or write. After re-init: contrast 0, backlight 0. |
| V-37 | Recovery start as V-33. Change Tone 600 -> 610, leave Settings. Re-init without P0.2 low. | One save. After re-init: Tone 610 Hz, contrast 32, backlight 8. |
| V-38 | Recovery start as V-33. In Display, change Contrast 32 -> 33 -> 32, leave Settings. | One save (an edit step happened and the values differ from the stored record). After re-init: contrast 32, backlight 8. |
| V-39 | P3.2 (enter) low at start-up for 60 ms, P0.2 high. | Normal start, stored contrast and backlight, no message screen. |
| V-32 | Render every screen in this file. | No string reaches past column 24. Every value-row label satisfies `len(label) <= 20 - fw`. The `Content Type` row of the Vary Speed screen uses its marker width 8 in place of fw (UX-95). Every list with more than 7 items has `len(title) <= 24 - len("n/n")`, so no title is cut (section 5.1). Only ASCII 0x20-0x7E is used. |

### 9.1 Tone preview tests (section 6.5)

These tests use `fake_sidetone.c` (`sidetone_spec.md` section 12.2) and `fake_tick.c` with an advance of 0 per
read. They check the calls of the menu only. `sidetone_init()` from `main.c` is not part of these tests.

Probes and steps:

- `SLOG`: the ordered call log of `fake_sidetone.c` for `sidetone_set_tone_hz` and `sidetone_set_on`. An entry is
  `tone(hz)`, `on(true)` or `on(false)`.
- `ADD[...]`: since the previous check, exactly these entries came into `SLOG`, in this order. `ADD[]`: no entry.
- `AT t: X`: set the fake tick to `t` (`fake_tick_set_now`), send event `X` with `menu_handle()`, then call
  `menu_poll()` once. `AT t: poll` sends no event.
- `POLL t..u`: for each `t` to `u` in steps of 1 ms, set the fake tick and call `menu_poll()` once.
- `CWTONE(hz)`: power-on with Tone = `hz` (empty EEPROM for 600, else a valid record), open Settings > CW with the
  cursor on `Tone` in browse mode, then reset the fake sidetone log.
- `SLOG` also logs `sidetone_set_ramp_ms` as `ramp(ms)` (fake call `FAKE_SIDETONE_CALL_RAMP`, UX-73).
- Global rule for V-40 to V-53 and V-185 to V-191: each `on(true)` in `SLOG` comes directly after a `tone()` entry
  from the same event. On the Ramp item, a `ramp()` entry comes directly before that `tone()` entry. The Tone item
  gives no `ramp()` entry.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-40 | `CWTONE(600)`. `AT 10000: enter`. | `ADD[tone(600), on(true)]`. Screen EDIT on Tone. |
| V-41 | Continue V-40. `POLL 10001..10299`. `AT 10300: poll`. `POLL 10301..11000`. | `ADD[]` up to 10299. `ADD[on(false)]` at 10300. `ADD[]` after it. From 10301 to 11000 `fake_tick_read_count()` does not change. Screen still EDIT, value `600 Hz`. |
| V-42 | `CWTONE(600)`. `AT 10000: enter`. `AT 10200: next`. `POLL 10201..10499`. `AT 10500: poll`. `AT 11000: prev`. `AT 11300: poll`. | `ADD[tone(610), on(true)]` at 10200. No stop at 10300. `ADD[]` up to 10499. `ADD[on(false)]` at 10500. `ADD[tone(600), on(true)]` at 11000. `ADD[on(false)]` at 11300. |
| V-43 | `CWTONE(1000)`. `AT 10000: enter`. `AT 10100: next`. `POLL 10101..10299`. `AT 10300: poll`. `AT 10500: next`. `POLL 10501..11000`. Repeat with `CWTONE(400)` and `prev`. | `ADD[tone(1000), on(true)]` at 10000. `ADD[]` at 10100 and up to 10299: the limit press does not restart the timer. `ADD[on(false)]` at 10300. `ADD[]` from 10500 to 11000: a limit press after the stop gives no sound. Same with 400 Hz and `prev`. |
| V-44 | `CWTONE(600)`. `AT 10000: enter`. `AT 10300: poll`. `AT 11000: next`. `POLL 11001..11399`. Repeat events `REPEAT(next)` at 11400 + 80k, k = 0..7, with `POLL` on every ms between them. `POLL 11961..12259`. `AT 12260: poll`. | `ADD[on(false)]` at 10300. `ADD[tone(610), on(true)]` at 11000. `ADD[on(false)]` at 11300 (the repeat delay is longer than the preview). Each repeat k: `ADD[tone(620 + 10k), on(true)]`. No `on(false)` from 11400 to 12259. `ADD[on(false)]` at 12260 (300 ms after the last repeat at 11960, value 690 Hz). |
| V-45 | `CWTONE(980)`. `AT 10000: enter`. `AT 10100: next`. Repeat events `REPEAT(next)` at 10500, 10580, 10660, 10740, 10820, 10900, with `POLL` on every ms between them. | `ADD[tone(990), on(true)]` at 10100. `ADD[tone(1000), on(true)]` at 10500. `ADD[]` for the repeats at 10580 to 10900. `ADD[on(false)]` at 10800 exactly, while the repeats still come. |
| V-46 | `CWTONE(600)`. `AT 10000: enter`. `AT 10100: enter`. `POLL 10101..10600`. | `ADD[on(false)]` at 10100. Screen LIST, `SEL(1)` on `Tone`. `ADD[]` from 10101 to 10600. |
| V-47 | `CWTONE(600)`. `AT 10000: enter`. `AT 10100: menu`. `POLL 10101..10600`. `AT 11000: enter`. `AT 11300: poll`. `AT 11500: menu`. | `ADD[on(false)]` at 10100. Still on `Settings > CW`. `ADD[]` up to 10600. `ADD[tone(600), on(true)]` at 11000. `ADD[on(false)]` at 11300. `ADD[on(false)]` at 11500: one call on leaving, also after the timeout. |
| V-48 | `CWTONE(600)`. `AT 10000: enter`. At 10100 call `menu_show_message(MENU_MESSAGE_NOT_SAVED)`, then `menu_poll()`. `POLL 10101..10600`. Close the message with `enter`. | `ADD[on(false)]` at 10100. `ADD[]` up to 10600 and after the close. |
| V-49 | `CWTONE(600)`. `AT 10000: enter`. `AT 10100: next`. `AT 10200: enter`. `AT 11000: enter`. | `ADD[tone(610), on(true)]` at 10100. `ADD[on(false)]` at 10200. `ADD[tone(610), on(true)]` at 11000: a new edit plays the stored current value. |
| V-50 | `CWTONE(600)`. `AT 65400: enter`. `POLL 65401..65535`, then `POLL 0..163`. `AT 164: poll`. | `ADD[tone(600), on(true)]` at 65400. `ADD[]` up to 163. `ADD[on(false)]` at 164. |
| V-51 | `CWTONE(600)`. `AT 10000: enter`. At 10100: `menu_handle(next)`, `menu_handle(REPEAT(next))`, then one `menu_poll()`. `POLL 10101..10399`. `AT 10400: poll`. | `ADD[tone(610), on(true), tone(620), on(true)]` at 10100. `ADD[]` up to 10399. `ADD[on(false)]` at 10400. |
| V-52 | Power-on, empty EEPROM, reset the fake sidetone log. Call `menu_poll()` after each event. Do a `POLL` of 500 ms after each step. Steps: 1. Move in the main menu with presses and repeats. 2. Open Settings. Move the cursor onto `Tone` and past it in browse mode. 3. Edit each value and choice item except Tone and Ramp up to both limits, with presses and repeats. 4. Open the Reset Statistics dialog and answer `No`. Open it again and answer `Yes`. Close the message. 5. Change a value and leave Settings with a save. | `SLOG` is empty at the end. `fake_tick_read_count()` does not change during the `POLL` steps. The training modes have their own sound tests (section 9.4). |
| V-53 | Recovery start as V-33, then reset the fake sidetone log. Release P0.2, close the message with `menu/back`. `POLL` for 1000 ms. | `SLOG` is empty. |

### 9.2 Free Input and long-press tests (sections 5.9, 6.6, 6.7)

These tests use a fake keyer event source and the probes of section 9. Notation:

- `FI`: power-on with an empty fake EEPROM, move the cursor to `Free Input`, press `enter`.
- `KEY(s)`: for each character of `s`, the fake keyer gives the DIT and DAH events of its Morse code and then one
  CHAR_GAP. A space in `s` is one WORD_GAP. `KEYP(p)` does the same for one pattern `p` of `.` and `-`.
- `En`: the text of `n` letters `E`. `Ln(X)`: a line of 25 letters `X`.
- `LONG(X)`: hold button `X` until its long event comes, then release it.
- `BLANK(r)`: all pixels of row `r` are off.
- `LINE(r)`: pixels `(x, 8r + 3)` are on for x = 2..126. All other pixels of rows `8r` to `8r + 7` are off.
- Global rule for the Free Input tests (V-54 to V-73, V-84 to V-89): in rows 1-7, the pixels with x = 0, 1 and 127
  are off.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-54 | `FI`. | `TITLE`, `TEXT(0,0,"Free Input",inv)`. `BLANK(1)`..`BLANK(7)`. The keyer starts once with `Iambic B`, `Normal`, 20 WPM, 20 WPM. The menu `enter` is off. |
| V-55 | `FI` with P3.2 low from the `enter` press on. Keep P3.2 low for 2 s, then release. | No ENTER event. No DIT event and no sidetone request from the closed contact. The screen does not change. |
| V-56 | `FI`. `KEY("CQ DE")`. | `TEXT(1,0,"CQ DE")`. Every other cell of rows 1-7 is blank. |
| V-57 | `FI`. One WORD_GAP. `KEY("E")`. | `TEXT(1,0,"E")`: no space at the line start. |
| V-58 | `FI`. `KEY(E25)`. One WORD_GAP. `KEY("T")`. | Row 1 is `L25(E)`. `TEXT(2,0,"T")`: the space at the end of a full line is dropped. |
| V-59 | `FI`. `KEY(E24)`. One WORD_GAP. `KEY("T")`. | Row 1: 24 letters `E`, cell (1,24) blank. `TEXT(2,0,"T")`. |
| V-60 | `FI`. Key 7 lines `L25(A)` to `L25(G)`. Check. Then `KEY("H")`. | After 175 characters: rows 1-7 show `A` to `G`, no scroll yet. After `H`: rows 1-6 show `B` to `G`, `TEXT(7,0,"H")`, the rest of row 7 blank. `TITLE` holds. Page 0 is not dirty. |
| V-61 | `FI`. `KEYP("........")`. `KEYP(".......")`. A pattern with an empty table slot. Set the overflow flag, then `KEYP(".-")`. | Four cells `*`: `TEXT(1,0,"****")`. |
| V-62 | Valid record with `Prosigns` = `Punctuation`. `FI`. `KEYP(".-.-.")`, `KEYP("-...-")`, `KEYP("...-.-")`. | `TEXT(1,0,"+=<SK>")`. With the default `Both`, the same input gives V-84. |
| V-63 | `FI`. `KEY(E23)`. `KEYP("...-.-")`. Then a new `FI`: `KEY(E25)`, one WORD_GAP, `KEYP("...-.-")`. | First: `<S` in cells (1,23) and (1,24), `TEXT(2,0,"K>")`. Second: row 1 is `L25(E)`, `TEXT(2,0,"<SK>")`, no space at the line start. |
| V-64 | `FI`. `KEY("ABC")`. DIT, DIT. `LONG(prev)`. DAH, CHAR_GAP. | After the clear: `BLANK(1)`..`BLANK(7)`, `TITLE` holds, page 0 is not dirty. Then `TEXT(1,0,"T")`: the two dits are dropped. |
| V-65 | `FI`. `LONG(prev)`. One CHAR_GAP with no elements. One WORD_GAP. `KEY("A")`. | No change before `A`. `TEXT(1,0,"A")`. |
| V-66 | `FI`. `KEY("AB")`. `LONG(next)`. `KEY("C")`. | `TEXT(1,0,"AB")`, `LINE(2)`. Then `TEXT(3,0,"C")`, `BLANK(4)`. |
| V-67 | `FI`. `LONG(next)`. `KEY("C")`. Then `LONG(next)`, `LONG(next)`. | `LINE(1)`, `TEXT(2,0,"C")`, `LINE(3)`, `LINE(4)`. |
| V-68 | `FI`. Key 7 lines `L25(A)` to `L25(G)`. `LONG(next)`. `KEY("H")`. | After the delimiter: rows 1-6 show `B` to `G`, `LINE(7)`. After `H`: rows 1-5 show `C` to `G`, `LINE(6)`, `TEXT(7,0,"H")`. |
| V-69 | `FI`. DIT. `LONG(next)`. DAH, CHAR_GAP. | `LINE(1)`, then `TEXT(2,0,"A")`: the delimiter keeps the character in progress. |
| V-70 | `FI`. `KEY("AB")`. Press prev, next, menu/back. P3.2 low 100 ms, then high. Hold prev for 600 ms, release. Hold next for 600 ms, release. | No redraw, no dirty page from the buttons, still Free Input. The keyer is not stopped. P3.2 gives no ENTER event. |
| V-71 | `FI`. `KEY("AB")`. `LONG(menu)`. Press enter. | After the long press: main menu, `SEL(4)` on `Free Input` (UX-83). The keyer stops once. The menu `enter` is on. After enter: Free Input with `BLANK(1)`..`BLANK(7)`: the text is gone. |
| V-72 | `FI`. P3.2 low. `LONG(menu)` while P3.2 stays low. Keep P3.2 low 2 s more, release, then press enter. | Main menu, `SEL(4)` (UX-83). No ENTER event while P3.2 stays low. One ENTER after the new press. |
| V-73 | `FI`. Hold menu/back with its debounced state pressed for 790 ms after its press event (the pin opens 770 ms after the press event), release. Then a debounced hold of 810 ms (the pin opens 790 ms after the press event). Then `FI` and hold it for 5 s. | 790 ms: still Free Input. 810 ms: the main menu shows at 800 ms (+/- 2 ms). 5 s: one exit only. The menu gets no event during the rest of the hold and after the release. |
| V-74 | Lists with long holds: main menu, hold menu/back 2 s. Settings > CW, hold menu/back 2 s. Main menu, hold next 1000 ms. Tone edit at 600 Hz, hold next 1000 ms. Dialog, hold next 1000 ms. | Main menu: no change (as V-18). CW: Settings with `SEL(1)` on `CW`, no second step. Main menu: as V-04. Tone: 690 Hz, as V-08. Dialog: focus `Yes`, nothing else. |
| V-75 | `buttons` only: hold prev. At 800 ms after the press event, the long event and a repeat are due in the same poll. | The first poll gives the long event of prev. The next poll gives the repeat. |
| V-76 | Settings > CW. Press prev. | First window: 7 rows, `TEXT(7,0,"Key Type")`, no `Paddle` text. After prev (wrap, section 5.5): `TEXT(0,22,"8/8",inv)`, `SEL(7)`, `TEXT(7,0,"Paddle",inv)`, `TEXT(7,17,"Normal",inv)`. |
| V-77 | CW: prev (wrap to Paddle), enter on Paddle. Next. Next. Enter. Leave Settings. Re-init from the fake EEPROM. | `EDIT(7,8)` in the last window, title mark `8/8`. `Normal`: only `>`. `Reversed` (`TEXT(7,15,"Reversed",inv)`): only `<`. The second next changes nothing. One save. After re-init: `Reversed`. |
| V-78 | Valid record from the earlier firmware (layout version 1, flags bit 1 = 0). | `Paddle` shows `Normal`. `Prosigns` shows `Both` (V-83). |
| V-79 | Settings: `Key Type` = `Straight`, `Paddle` = `Reversed`, TX Speed 25, TX Eff. Speed 15. Leave Settings. `FI`-style entry from the main menu. | The keyer starts once with `Straight`, swapped, 25 WPM, 15 WPM. |

### 9.3 `Prosigns` tests (sections 5.9, 5.10, F-14)

These tests use the probes and the notation of sections 9 and 9.2. Prosign patterns: AR `.-.-.`, BT `-...-`,
KN `-.--.`, AS `.-...`, SK `...-.-`. "AR" in an action means `KEYP(".-.-.")`, and the same for the others. "A record
with `Prosigns` = X" means a valid layout version 2 record from `keyer_spec.md` section 17.4.2 with that value. The
tests agree with AC-P14 to AC-P20 of `keyer_spec.md` section 17.7.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-80 | Power-on, empty EEPROM. Open Settings. Then prev. Then next. Then next, next. | Title `Settings`. `SEL(1)` with `TEXT(1,0,"CW",inv)` and `TEXT(1,24,">",inv)`. `TEXT(2,0,"Training")`, `TEXT(2,24,">")`. `TEXT(3,0,"Prosigns")`, `TEXT(3,19,"Both")`. `TEXT(4,0,"Display")`, `TEXT(4,24,">")`. `TEXT(5,0,"Reset Statistics")`. `BLANK(6)`, `BLANK(7)`. After prev: `SEL(5)` (wrap from the first to the last item). After next: `SEL(1)`. After next, next: `SEL(3)` with `TEXT(3,0,"Prosigns",inv)` and `TEXT(3,19,"Both",inv)`. (AC-P14, UX-74) |
| V-81 | Settings, cursor on `Prosigns`. Enter. Prev. Prev. Prev. Next. Next. Next. Enter. | After enter: `EDIT(3,11)`, `TEXT(3,0,"Prosigns")` in normal video, `TEXT(3,19,"Both",inv)`, `TEXT(3,10,"<",inv)`, cell (3,24) blank inside the band. First prev: `TEXT(3,16,"Prosign",inv)`, `<` in (3,10), `>` in (3,24). Second prev: `TEXT(3,12,"Punctuation",inv)` (all 11 characters), cell (3,10) blank inside the band, `>` in (3,24). Third prev changes nothing. Next, next: `Prosign`, then `Both` with the markers above. The third next changes nothing. After enter: `SEL(3)`, `TEXT(3,19,"Both",inv)`. (AC-P15) |
| V-82 | Settings: edit `Prosigns` to `Punctuation` (enter, prev, prev, enter). Menu/back. Re-init from the fake EEPROM. Open Settings. Repeat with `Prosign` (enter, next, enter) and with `Both` (enter, next, enter). Then change `Both` -> `Prosign` -> `Both` and leave Settings. | Each of the first three exits: exactly one erase and one record write, at the menu/back from Settings. Main menu, `SEL(5)` (UX-83). After each re-init: `TEXT(3,12,"Punctuation")`, then `TEXT(3,16,"Prosign")`, then `TEXT(3,19,"Both")`. The stored record has layout version 2 and flags bits 2-3 = 0, 1, then 2. The last exit: no EEPROM erase or write (UX-15). (AC-P15) |
| V-83 | The fake EEPROM holds the version 1 record `43 57 01 58 02 20 20 14 14 02 03 05 08 20 78` (`Paddle` = `Reversed`). Power-on. Open Settings, then CW. Go back to the main menu without an edit step. Then open Settings > CW, change Tone 600 -> 610 and leave Settings. Re-init from the fake EEPROM. | No message screen (F-14). Settings shows `On`, `Both`, `5`. CW shows `Reversed` and the other default values. First exit: no EEPROM erase or write. Second exit: one save. The stored record has layout version 3, flags byte `0x6B` (Ramp 6 ms in bits 4-7, the plan layout of `menu_subsystem_spec.md` section 5.1) and Tone 610 Hz. After re-init: `Reversed`, `Both`, `610 Hz`, `6 ms`. (AC-P9, AC-P10 from the user's view) |
| V-84 | For each value: a record with `Prosigns` = that value (empty EEPROM for `Both`). `FI`. AR, BT, KN, AS, SK with no word gap. | `Punctuation`: `TEXT(1,0,"+=(&<SK>")`. `Prosign`: `TEXT(1,0,"<AR><BT><KN><AS><SK>")`. `Both`: `TEXT(1,0,"<AR/+><BT/=><KN/(><AS/&><")` and `TEXT(2,0,"SK>")`. Every other cell of rows 1-7 is blank. (AC-P18) |
| V-85 | For each value as V-84. `FI`. AR, one WORD_GAP, BT, one WORD_GAP, KN, one WORD_GAP, AS, one WORD_GAP, SK. Then a new `FI` with `Both`: `KEY("A")`, AR, one WORD_GAP, `KEY("K")`. | `Punctuation`: `TEXT(1,0,"+ = ( & <SK>")`. `Prosign`: `TEXT(1,0,"<AR> <BT> <KN> <AS> <SK>")`, cell (1,24) blank. `Both`: `TEXT(1,0,"<AR/+> <BT/=> <KN/(> <AS/")` and `TEXT(2,0,"&> <SK>")`. Last case: `TEXT(1,0,"A<AR/+> K")`: a word gap after a prosign text adds one blank cell. (AC-P20) |
| V-86 | `Both`, a new `FI` for each case. `KEY(E19)`, AR, `KEY("T")`. `KEY(E22)`, AR. `KEY(E23)`, AR. `KEY(E25)`, AR. `KEY(E23)`, KN. Then `Prosign`: `KEY(E23)`, BT. | E19: `<AR/+>` in cells (1,19) to (1,24), then `TEXT(2,0,"T")` (the column was 25). E22: `<AR` in (1,22) to (1,24), `TEXT(2,0,"/+>")`. E23: `<A` in (1,23) and (1,24), `TEXT(2,0,"R/+>")`. E25: row 1 is `L25(E)`, `TEXT(2,0,"<AR/+>")`. KN: `<K` in (1,23) and (1,24), `TEXT(2,0,"N/(>")`. `Prosign` BT: `<B` in (1,23) and (1,24), `TEXT(2,0,"T>")`. (AC-P19) |
| V-87 | `Both`. `FI`. Key rows 1-6 `L25(A)` to `L25(F)`, then 22 letters `G`. Then AR. | Rows 1-5 show `B` to `F`. Row 6 shows 22 letters `G` and `<AR` in (6,22) to (6,24). `TEXT(7,0,"/+>")`. `TITLE` holds. Page 0 is never written and never dirty. (AC-P19) |
| V-88 | Power-on, empty EEPROM. `FI`. AR. Test only: `settings_set(SETTINGS_ID_PROSIGN_STYLE, 0)`. AR. `LONG(menu)`. Then `FI` again. AR. Then `LONG(menu)`, set `Prosigns` = `Prosign` in Settings, leave Settings, `FI`, AR. | First mode: `TEXT(1,0,"<AR/+><AR/+>")`: the change during the mode has no effect. Second mode: `TEXT(1,0,"+")`. Third mode: `TEXT(1,0,"<AR>")`. (AC-P17) |
| V-89 | Run V-54 to V-61 and V-63 to V-73 once for each value of `Prosigns` (a record with that value). | The same results as with the default for every value. These tests key no AR, BT, KN or AS. (AC-P20) |

### 9.4 Training mode tests (sections 5.11 to 5.15, 6.8 to 6.10)

These tests use the probes of sections 9 and 9.2, a fake player, the fake keyer event source and a fake training
source. `architector` defines the fakes in `training_spec.md`. The tests check what the screen shows and which calls
the modes make.

Notation:

- `RX(set, kind, items)`: power-on with an empty fake EEPROM. The fake training source gives the keyboard set `set`
  (in keyboard order), the session kind (`chars` or `words`) and the items `items` in order. Move the cursor to
  `Receiving` and press `enter`: the start screen shows at the earned level (section 5.16.1). Press `enter` again
  at t = 0: the session starts at that level. `set` = `ALL` means the 43 characters of the Koch set. `TX(...)` does the same
  for `Sending`. The fake training source is `fake_koch_item`, and the keyboard set and the kind come from the level
  that `progress_fixture_write()` sets (`training_spec.md` section 15.2).
- `EARN(m, i)`: `progress_fixture_write()` gives the level index `i` to mode `m` (`RX` or `TX`) at the current speed
  of that mode. `OPEN(m)`: power-on with that fixture, move the cursor to the mode item and press `enter`. The start
  screen shows. On the start screen and the end screen, tap mode is off, so `L`, `M`, `R` and `E` act at the press.
- `L`, `M`, `R`, `E`: a tap (press and release before 800 ms) of `menu/back`, `prev`, `next`, `enter`. In Receiving
  they select the runs 0, 1, 2 and 3 from the left (section 5.12.1). The letters `L`, `M` and `R` keep their earlier
  names: `M` is `prev` and `R` is `next`, so `R` is not the right run. `E` is the right run. In Receiving, tap mode
  gives the event at the debounced release. `AT t: L` means that the event comes at t.
- `LONG(X)`: as in section 9.2. `LONG(E)` holds `enter`. "Hold `X` from t" means: the press event of `X` comes at t,
  and the long event at t + 800.
- `TIP(t, d)`: P3.2 (the paddle tip and the `enter` button) low from t for d ms, then high. The press event comes at
  t + 20. For d < 800, the tap comes at the release, t + d + 20. For d >= 800, the long `enter` comes at t + 820, and
  nothing comes at the release (`training_spec.md` D-T22).
- `AT t:` as in section 9.1. `t` is in ms after the event that starts the session.
- `PLOG`: the ordered call log of the fake player: `play("K")`, `stop()`. `PIDLE(t)`: the fake player becomes idle at
  `t`.
- `HDR(s)`: `TITLE` holds and `TEXT(0,0,s,inv)`.
- `STATUS(s)`: `TEXT(1, floor((25 - len(s)) / 2), s)`, and every other cell of row 1 is blank. `STATUS()`: all pixels
  of row 1 are off.
- `BIG(x, s)`: the cells from x, cell top y = 24, match a reference rendering of `s` in `FONTS_ID_8X16`, normal video.
  For a word, use one `BIG` per character.
- `BLOCK(x)`: pixels x to x + 6, y 26-39 are on. Pixels (x - 1, 30) and (x + 7, 30) are off.
- `BAR(x)`: pixels x to x + 6, y 38-39 are on. Pixels (x - 1, 38) and (x + 7, 38) are off.
- `ITEMLINE()`: only the listed `BIG`, `BLOCK` and `BAR` pixels are on in y 24-39.
- `KEYS(a, b, c, d)`: the four labels of section 5.12.1 in row 7, cell top y 56, 5 x 8 font, normal video. Each
  string matches a reference rendering from its pixel x: `a` at x 2, `b` at x 30 + floor(5 * (5 - len(b)) / 2), `c`
  at x 58 + floor(5 * (5 - len(c)) / 2), `d` at x 127 - 5 * len(d). An empty string means no ink in that field. All
  other pixels of row 7 are off. `KEYS` includes `KEYBARS`.
- `KEYBARS`: pixels (x, 55) are on for x 2-26, 30-54, 58-82 and 87-126. Pixels (x, 55) are off for x 0, 1, 27-29,
  55-57, 83-86 and 127. All other pixels of row 6 are off.
- "Top labels" means `KEYS` of the whole set.
- `MARKS(r, x0, p)`: for each element of the pattern `p`, from x0: a dot is 2 px wide, a dash 6 px, with a gap of
  3 px. The marks are on in y `8r + 3` and `8r + 4`. All other pixels of row r are off.
- `BODYOFF(a, b)`: all pixels of rows a to b are off.
- `STARTBTN`: `TEXT(7,10,"Start",inv)`. Pixels (47, y) and (81, y) are on for y 57-63. Pixels (46, 60) and (82, 60)
  are off. Pixels with y = 56 are off for x 47-81. All other pixels of row 7 outside x 47-81 are off.
- `OKBTN`: `TEXT(7,11,"OK",inv)`. Pixels (52, y) and (71, y) are on for y 57-63. Pixels (51, 60) and (72, 60) are
  off. Pixels with y = 56 are off for x 52-71. All other pixels of row 7 outside x 52-71 are off (UX-68).
- `LVL(s, e)`: row 1 shows the selector line of section 5.16.2 for the shown levels `s` and `e` (UX-65). With `t` =
  `L<s> of <e>`, `len` = its length and `c` = floor((19 - len) / 2): `TEXT(1, c + 3, t)`. Cell (1, c): `<` for
  s > 1, blank for s = 1. Cell (1, c + len + 5): `>` for s < e, blank for s = e. All other cells of row 1 are blank. Normal
  video. At the saturation of D-T5 the markers follow the indexes, not the shown numbers (V-148).
- `LABEL(l)`: `TEXT(2, floor((25 - len(l)) / 2), l)`, and every other cell of row 2 is blank. `LABEL("")`: all
  pixels of row 2 are off.
- `DESC(l, s)`: the level description of section 5.16.3. `LABEL(l)`, and `BIG(64 - 4 * len(s), s)` with `s` drawn as
  one text at the 8 px pitch (a space is a blank cell). `ITEMLINE()`: no other pixel is on in y 24-39. Example:
  `DESC("New chars","K M")` gives `K` at x 52 and `M` at x 68.
- `CODE(p)`: row 5 shows the marks of `p` with the rules of `MARKS`. A space in `p` is a code gap of 9 px in place
  of the 3 px mark gap. `w` = the width of all marks and gaps. The first mark starts at `x0 = floor((128 - w) / 2)`.
  All other pixels of row 5 are off. `CODE()`: all pixels of row 5 are off.
- `DIRTY(p, ...)`: exactly the listed LCD pages are dirty after the event. `DIRTY()`: no page is dirty.
- `DIRTYCHG`: exactly the pages whose bytes differ between the frame before the event and the frame after it are
  dirty. No other page is dirty. Exception for a step on the start screen: page 0 is always dirty. At the step
  between the indexes 65534 and 65535, its bytes do not change, and it is dirty all the same (UX-70,
  `training_spec.md` D-T50 (1)).
- Global rule for V-90 to V-151 and V-170 to V-172: in rows 1-7, the pixels with x = 0, 1 and 127 are off.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-90 | `RX("KM", chars, "K")`. `POLL 1..999`. `AT 1000: poll`. | `HDR("RX 32/32 L1          1/50")` from t = 0. Up to 999: `STATUS()`, `BODYOFF(2,5)`, `KEYS("K","M","","")`, `PLOG` empty. At 1000: `BLOCK(60)`, `ITEMLINE()`, `play("K")` at 32 WPM and 32 WPM. Tap mode is on. |
| V-91 | Continue V-90. `PIDLE(1500)`. `AT 2000: L`. `POLL 2001..2599`. `AT 2600: poll`. `POLL 2601..3099`. `AT 3100: poll`. | At 2000: `BIG(60,"K")`, no block, `STATUS("Correct")`, `KEYS("K","M","","")`. Unchanged up to 2599. At 2600: `BODYOFF(1,5)`, `HDR("RX 32/32 L1          2/50")`, `KEYS` unchanged. At 3100: `BLOCK(60)` and `play()` of item 2. |
| V-92 | `RX(ALL, chars, "M")`, `Prosigns` = `Both`. After the item starts: `M`, `L`, `M`. | Start: `KEYS("A-K","L-V","W-6","7-<AR>")`. After `M`: `KEYS("LMN","OPQ","RST","UV")`. After `L`: `KEYS("L","M","N","")`. After `M`: `BIG(60,"M")`, `STATUS("Correct")` at that event, top labels. Three taps for one pick. |
| V-93 | For each `Prosigns` value, `RX(ALL, chars, ...)`, three test runs: `E`, `E`, `M`. `E`, `E`, `L`. `E`, `R`, `M`. | Start: `KEYS("A-K","L-V","W-6","7-<AR>")` for `Both` and `Prosign`, `KEYS("A-K","L-V","W-6","7-+")` for `Punctuation`. After the first `E`: `KEYS("789",".,?","/<BT>","<SK><AR>")` for `Both` and `Prosign` (`<SK><AR>` at x 87), `KEYS("789",".,?","/=","<SK>+")` for `Punctuation`. After the second `E`: `KEYS("<SK>","<AR>","","")`, `KEYS("<SK>","<AR>","","")`, `KEYS("<SK>","+","","")`. First run, `M`: `BIG(40,"<AR/+>")`, `BIG(48,"<AR>")`, `BIG(60,"+")`. Second run, `L`: `BIG(48,"<SK>")` for every value. Third run, after `R`: `KEYS("/","<BT>","","")` for `Both` and `Prosign`, `KEYS("/","=","","")` for `Punctuation`. Then `M`: `BIG(40,"<BT/=>")`, `BIG(48,"<BT>")`, `BIG(60,"=")`. |
| V-94 | Run 1: `RX("KMRSUAPTLOWI.", words, "KMRS")`. After the item starts: `L`, `R`. `LONG(M)`. `L`. `LONG(M)`. `LONG(M)`. Run 2: `RX(ALL, chars, "M")`. After the item starts: `M`, `L`. `LONG(M)`. `LONG(M)`. `LONG(M)`. | Run 1. Start: `KEYS("AIKL","MOP","RST","UW.")`, `BLOCK(36)`, `BAR(52)`, `BAR(68)`, `BAR(84)`. After `L`: `KEYS("A","I","K","L")`. After `R`: `BIG(36,"K")`, `BLOCK(52)`, `BAR(68)`, `BAR(84)`, top labels. First `LONG(M)`: no change up to 800 ms, then `BLOCK(36)`, three bars, top labels. After `L`: `KEYS("A","I","K","L")`. Second `LONG(M)`: top labels, the slots unchanged. Third: nothing changes. Run 2. After `M`, `L`: `KEYS("L","M","N","")`. First `LONG(M)`: `KEYS("LMN","OPQ","RST","UV")`. Second: `KEYS("A-K","L-V","W-6","7-<AR>")`. Third: nothing changes. `BLOCK(60)` all the time. No check in both runs. |
| V-95 | `RX("KMR", chars, "M")`. After the item starts, hold `prev` for 1000 ms and release. `POLL` up to 3000 ms after the press. Then `M`. | During and after the hold: `BLOCK(60)`, `STATUS()`, `KEYS("K","M","R","")`. No pick, no check, no attempt. After `M`: `BIG(60,"M")`, `STATUS("Correct")` at that event. The item counts as correct on the first attempt. |
| V-96 | `RX(ALL, chars, ...)`. After the item starts, hold `next` with a debounced hold of 790 ms. Then `LONG(M)`. Then hold `menu/back` with a debounced hold of 790 ms. | `next`: no change during the hold and no repeat. At its release, run 2: `KEYS("WXY","Z01","234","56")`. No skip. `LONG(M)`: `KEYS("A-K","L-V","W-6","7-<AR>")`. `menu/back`: at its release, `KEYS("ABC","DEF","GHI","JK")`. Still Receiving. The skip of a longer hold is V-199. (UX-77) |
| V-97 | `RX("KM", chars, "K")`. `AT 500: E` (start pause). Hold `enter` from 1200 (playing) for 1000 ms. `PIDLE(2600)`. Hold `enter` from 3000 (waiting) for 900 ms. `PIDLE(4400)`. P5.5 low at 4500 for 100 ms, then high. `AT 5000: L`. | `PLOG`: `play("K")` at 1000, at 2000 (a restart during the playback: the long `enter` of the hold from 1200) and at 3800. Nothing from the tap at 500, nothing at the releases (2200, 3900), nothing from P5.5. The `enter` run is empty (2 characters), and the long `enter` never selects it. The replays do not change the screen: `BLOCK(60)`, `KEYS("K","M","","")`, `STATUS()` up to 5000. At 5000: `BIG(60,"K")`, `STATUS("Correct")`. The mode makes no sidetone call itself. |
| V-98 | `RX("KM", chars, "K")`. After the item starts and plays: `AT t: M`. | At t: `BIG(60,"M")`, `STATUS("Wrong")`. At t + 1200: `STATUS("Try 2 of 3")`, `BLOCK(60)`, `play("K")`. Header still `1/50`. |
| V-99 | Continue V-98. `M` (attempt 2). Then `AT u: M` (attempt 3). `PIDLE(P)` for the answer playback. `POLL` up to P + 10000. `AT w: E` (w > P + 10000). | Attempt 2: `STATUS("Wrong")`, after 1200 ms `STATUS("Try 3 of 3")`. At u: `STATUS("Wrong. The answer is:")`, `BIG(60,"K")`, no block, `play("K")`, `KEYS("","","","Next")`. Up to w: unchanged, header `1/50`. At w: `BODYOFF(1,5)`, header `2/50`, `KEYS("K","M","","")`. At w + 500: `BLOCK(60)`, `play()` of item 2. The full answer state test is V-170. (UX-64) |
| V-100 | `RX("KM", chars, "K", "K")`. Item 1: `M`, then after the retry `L`. | `STATUS("Wrong")`, then `STATUS("Try 2 of 3")`, then `STATUS("Correct")` at the `L` event. Then the blank moment and item 2 (V-91). The score does not count item 1. |
| V-101 | `RX("KMRSUAPTLOWI.", words, "KMRS")`. Pick K, M, R, S. | After each pick: the glyph at 36, 52, 68, 84 in turn, the block on the next slot, bars on the others. At the event of the 4th pick: four glyphs, no block, no bar, `STATUS("Correct")`. |
| V-102 | `RX(ALL, words, ...)`. | `KEYS("A-J","K-T","U-3","4-/")`: the word keyboard has 40 characters and no prosign (UX-48). After `E`: `KEYS("456","789",".,","?/")`. |
| V-103 | `RX("KM", chars, "K", "K")`. Pick K (`L`) at t. During `Correct` and the blank moment, each before t + 1100: `L`, `M`, `R`, `E`, `LONG(M)`, `LONG(E)`. | No change of the screen from these events, and no player call. At t + 1100: item 2 with `BLOCK(60)` and one `play("K")`. No pick shows in item 2. |
| V-104 | `RX("KM", chars, "K")`. Hold `menu/back` from 1200 (playing). New run: hold `menu/back` from 100 (start pause). | First run: no change from 1200 to 1999. At 2000: `stop()` in `PLOG`, main menu, `SEL(1)` on `Receiving`, tap mode off. Second run: main menu at 900, `PLOG` empty. No EEPROM erase or write in both runs. The stored level stays. |
| V-105 | `RX("KM", chars, 50 items)` (earned index 0). Answer 45 items right on the first attempt. Answer 5 items wrong once, then right. Then `E`. Then `E` again. | End screen right after the last `Correct` (no blank moment): `HDR("RX 32/32 L1         50/50")`, `STATUS()`, `TEXT(2,7,"Score 45/50")`, `TEXT(3,4,"Passed, new level")`, `BODYOFF(4,6)`, `OKBTN`. One erase of page 1 and one record write. Tap mode is off. At the press of the first `E` (not at its release): the start screen at L2, `HDR("RX 32/32 L2          1/50")`, `LVL(2,2)`, `DESC("New char","R")`, `CODE()`, `BLANK(6)`, `STARTBTN`, `DIRTY(0,1,2,3,4,7)`: pages 5 and 6 are blank on both screens and stay clean (UX-70). Tap mode stays off. `PLOG` is empty. At the press of the second `E`: the start pause of V-90 at L2, and page 0 is not dirty. Tap mode is on. (UX-68, UX-69, UX-70) |
| V-106 | As V-105 with 44 first-attempt correct items. | `STATUS()`, `TEXT(2,7,"Score 44/50")`, `TEXT(3,3,"Not passed, need 45")`, `BODYOFF(4,6)`, `OKBTN`. No EEPROM erase or write. At the press of the first `E`: the start screen, `HDR("RX 32/32 L1          1/50")`, `LVL(1,1)`, `DESC("New chars","K M")`, `CODE()`, `STARTBTN`, `DIRTY(0,1,2,3,4,7)`. At the press of the second `E`: the session at L1. |
| V-107 | As V-105 with a fake IAP that fails the write. Then `menu/back`. Then `OPEN(RX)`, then `E`. Then re-init from the fake EEPROM and `OPEN(RX)`. New run: the same failed write, then `E` on the end screen. | `TEXT(1,8,"Not saved")`, `TEXT(3,4,"Passed, new level")`, `BODYOFF(4,6)`, `OKBTN`. Main menu: `TEXT(1,21,"L2",inv)` (A-L1). Start screen: `LVL(2,2)`, header `L2`. After `E`: header `L2`. After re-init: `LVL(1,1)`, header `L1`. New run: after `E`, the start screen with `LVL(2,2)` and `DESC("New char","R")`, `DIRTY(0,1,2,3,4,7)`. (F-16) |
| V-108 | End screen of V-105. Run 1: `M`, `R`, then `next` held for 1000 ms, then `prev` held for 1000 ms, then P5.5 low for 100 ms. Run 2: `menu/back` held for 1000 ms. Run 3: `TIP(t, 1000)`, then `TIP(u, 100)` with u > t + 1100. Run 4: a `TX(...)` end screen with the same result, then `M`, then a `menu/back` press. Run 5: a `TX(...)` end screen, P3.2 low for 100 ms, then high. Then P3.2 low again for 100 ms. | Run 1: every event gives `DIRTY()`. The screen stays: header `L1 50/50`, `BODYOFF(4,6)`, `OKBTN`. No player call. Run 2: at the press, main menu with `SEL(1)` on `Receiving`. The long event at 800 ms changes nothing. No EEPROM access. Run 3: at t + 20, the start screen at L2: `HDR("RX 32/32 L2          1/50")`, `LVL(2,2)`, `STARTBTN`, `DIRTY(0,1,2,3,4,7)`, tap mode off. The rest of the hold gives nothing: `DIRTY()` at t + 820 and at the release, no session, `PLOG` empty. At u + 20: the session at L2, tap mode on. `PLOG` has only the `play()` of item 1 at u + 1020. Run 4: `M` gives `DIRTY()`. At the `menu/back` press: main menu with `SEL(2)` on `Sending`. Run 5: at the first press, the start screen at L2: `HDR("TX 20/20 L2          1/50")`, `DESC("New char","R")`, `CODE(".-.")`, `DIRTY(0,1,2,3,4,5,7)`. The keyer is not started. At the second press, a new Sending session at L2: the keyer starts once and gives no DIT from that closure. (UX-69) |
| V-109 | Fake progress: level index 65534 for Receiving at 50 WPM. RX Speed and RX Eff. Speed 50. A word session of 100 words. Answer 6 items. Repeat with index 65535. | `HDR("RX 50/50 L65535     1/100")`, then `HDR("RX 50/50 L65535     7/100")`. Columns 15-19 are blank. Index 65535 shows the same text (D-T5). |
| V-110 | `TX("KM", chars, "K")` with P3.2 held low from the `enter` press for 2 s. | `HDR("TX 20/20 L1          1/50")`. Up to 999: `BODYOFF(1,7)`. At 1000: `BIG(60,"K")`, `ITEMLINE()` (no bar), `STATUS()`, `BODYOFF(5,7)`. The keyer starts once with `Iambic B`, `Normal`, 20 WPM, 20 WPM. No DIT event and no tone from the held contact. |
| V-111 | `TX("KM", chars, "K", "K")`. After the item shows: `KEY("K")`, the CHAR_GAP at t. | At t: `STATUS("Correct")`, `BIG(60,"K")`. At t + 600: `BODYOFF(1,7)`, `HDR("TX 20/20 L1          2/50")`. At t + 899: still `BODYOFF(1,7)`. At t + 900: `BIG(60,"K")` (item 2, the same character). |
| V-112 | `TX("KM", chars, "K")`, `Show CW Code` = `On`. After the item shows: `KEYP("-.")` with the CHAR_GAP at t. At t + 1300: `KEY("K")`. | After the first DAH: `MARKS(7,2,"-")`. At t: `STATUS("Wrong: N")`, `MARKS(7,2,"-.")`, `BIG(60,"K")`. At t + 1199: unchanged, also `MARKS(7,2,"-.")`. At t + 1200: `STATUS("Try 2 of 3")`, `BODYOFF(7,7)` (UX-52), `BIG(60,"K")`, `BODYOFF(5,5)`. At the first DAH of K: `MARKS(7,2,"-")`. At its CHAR_GAP: `STATUS("Correct")`, `MARKS(7,2,"-.-")`. |
| V-113 | `TX("KM", chars, "K", "M")`. Three times `KEYP("-.")`, each after the retry starts. | At each of the two retries: `BODYOFF(7,7)`, then the marks of the new attempt from x 2. Third CHAR_GAP at t: `STATUS("Wrong: N")`, `MARKS(5,54,"-.-")`, `BIG(60,"K")`. At t + 2500: `BODYOFF(1,7)`, header `2/50`. At t + 2800: `BIG(60,"M")`. |
| V-114 | As V-112 and V-113 with `Show CW Code` = `Off`. | Row 7 is off in every step. After the third wrong: `MARKS(5,54,"-.-")` all the same. |
| V-115 | `TX("KM", chars, "K", "M")`. `KEY("K")` with the CHAR_GAP at t. DIT at t + 100, DIT at t + 400. DAH at t + 1000, CHAR_GAP at t + 1100. Then WORD_GAP. Then DIT, OVERFLOW, CHAR_GAP. Then `KEY("M")`. | Item 2 shows at t + 900. The DIT events in the delay, and the DAH and CHAR_GAP after it, give no check: `STATUS()`, no attempt used. WORD_GAP: nothing (a character item, UX-52). OVERFLOW: no check, no attempt, `STATUS()`. `KEY("M")`: `STATUS("Correct")`, and the score counts item 2 as first-attempt correct. |
| V-116 | `TX("KMRSUAPTLOWI.", words, "KMRS")`, `Show CW Code` = `On` (the default). `KEY("K")`, `KEY("N")` with the CHAR_GAP at t. After the retry: `KEY("K")`, `KEY("M")`, `KEY("R")`, `KEY("S")`. | Start: the glyphs at 36, 52, 68, 84 and `BAR(36)`. After K: `BAR(52)`, `STATUS()`. After N: `STATUS("Wrong: N")`, `BAR(52)`, `MARKS(7,2,"-.")` up to t + 1199. Retry at t + 1200: `STATUS("Try 2 of 3")`, `BAR(36)` (D-T6: the whole word again), `BODYOFF(7,7)` (UX-52). After S: `STATUS("Correct")`, no bar. The score does not count the item. |
| V-117 | `TX(ALL, chars, AR)` for each `Prosigns` value. `KEYP("-...-")` (BT). After the retry: `KEYP(".-.-.")`. | `Both`: `BIG(40,"<AR/+>")`, `STATUS("Wrong: <BT/=>")`. `Prosign`: `BIG(48,"<AR>")`, `STATUS("Wrong: <BT>")`. `Punctuation`: `BIG(60,"+")`, `STATUS("Wrong: =")`. Then `STATUS("Correct")` for every value. |
| V-118 | `TX("KM", chars, 50 items)`, all correct. P3.2 low from 100 ms before the last CHAR_GAP, held 2 s after the end screen shows. Release. Press `enter`. Press `enter` again. | At the end screen: the keyer stops once, the menu `enter` is on. No ENTER event while P3.2 stays low: the end screen stays, `OKBTN`. First press: the start screen at L2, the keyer is not started. Second press: a new session, the keyer starts once, no DIT event from that press. |
| V-119 | `TX("KM", chars, "K")`. `L`, `M`, `R`, `next` held for 700 ms (press and repeats, no long event), `LONG(M)`. Then `LONG(L)`. | The first events change nothing: no redraw, no dirty page. The long `next` skips (V-202). `LONG(L)`: the keyer stops once, main menu, `SEL(2)` on `Sending`. No EEPROM erase or write. Tap mode is never on in Sending. |
| V-120 | `RX(ALL, chars, ...)` with `Prosigns` = `Both`. Test only: `settings_set(SETTINGS_ID_PROSIGN_STYLE, 0)`. Then `LONG(L)` and a new `RX(...)`. | First session: `KEYS("A-K","L-V","W-6","7-<AR>")` stays. New session: `KEYS("A-K","L-V","W-6","7-+")`. |
| V-121 | Render every training screen of this section, with the longest texts: `Wrong. The answer is:`, `Not passed, need 80`, `Wrong: <KN/(>`, an 8-character word, `<AR/+>`, 12 dash marks, and the labels `<SK><AR>`, `<BT><SK>`, `7-<AR>`, `AEFIJ`. Also render `Wrong: pause too long` (UX-52) and the answer state with `Next` and `Finish` (UX-64). | No 5 x 8 text reaches past column 24. Item line pixels are inside x 4-123. Marks are inside x 2-126. Every label is inside its field (section 5.12.1): row 7 pixels in x 27-29, 55-57 and 83-86 are off. `KEYBARS` on every Receiving screen except the start screen and the end screen. Also render the start screen with `LVL(65534,65535)` (`<  L65534 of 65535  >`, row 1, columns 2-22) and `STARTBTN`. Render it with `DESC("New char","<AR/+>")`, `DESC("New chars","K M")` and `DESC("","Words of 8")`. Render it with `CODE("--..--")` (x 42-84) and `CODE("-.- --")` (x 42-85). Render the end screen with `Passed, new level`, `Not saved` and `OKBTN`, and the main menu with `L65535` (columns 17-22): no text past column 24. Only ASCII 0x20-0x7E. No sidetone call comes from the training screens other than the player and the keyer. |
| V-122 | `RX("KMRSUAPTLOWI.", words, "KMRS")`. After the item starts: `L`, `R`, `L`. Hold `enter` for 1000 ms while the item plays. `PIDLE(P)`. Then hold `enter` for 1000 ms (waiting). | Each hold: one `play("KMRS")` at 800 ms of the hold, a restart for the first hold. Nothing at each release. Through both holds: `BIG(36,"K")`, `BLOCK(52)`, `BAR(68)`, `BAR(84)`, `KEYS("A","I","K","L")`, `STATUS()`. The current group and the pick stay. No check, no attempt. |
| V-123 | `RX("KMRS", chars, "S")`. `TIP(1500, 100)`. New run: `AT 1500: E`. | Start: `KEYS("K","M","R","S")`. Run 1: nothing at 1520 (the press). At 1620: `BIG(60,"S")`, `STATUS("Correct")`, and `PLOG` is `play("S")` at 1000, then `stop()` at 1620. No replay. Run 2: the same result at 1500. |
| V-124 | `RX("KMRS", chars, "S")`. `TIP(1500, 800)`. `PIDLE(3000)`. `TIP(3500, 700)`. | At 2320: `play("S")` (a restart). Nothing else at 2320, and no pick. Up to 4219: `BLOCK(60)`, `KEYS("K","M","R","S")`, `STATUS()`. At 4220: `BIG(60,"S")`, `STATUS("Correct")`. |
| V-125 | `RX("KMRS", chars, "S")` with `enter` (P3.2) low from the menu press at t = 0 up to 300. New run: P3.2 low from t = 0 up to 1500. Then `E` at 2000 in both runs. | Run 1: no event at the release. Run 2: no long `enter` at 800 and no event at the release. In both runs: `PLOG` has one `play("S")` at 1000 and no restart. `BLOCK(60)`, `KEYS("K","M","R","S")`, `STATUS()` up to 1999. At 2000: `BIG(60,"S")`, `STATUS("Correct")`. |
| V-126 | `RX("KM", chars, "K", "K")`. Hold `enter` from 100 for 1000 ms (start pause). `AT t: L` (item 1, correct). Hold `enter` from t + 10 for 1000 ms (long event at t + 810, blank moment). Item 2: `AT u: M` (wrong). Hold `enter` from u + 100 for 1000 ms (long event at u + 900, result). | `PLOG`: `play("K")` at 1000, `stop()` at t, `play("K")` at t + 1100, `stop()` at u, `play("K")` at u + 1200 (the retry). No other call. No screen change from the holds: at t + 810 `BODYOFF(1,5)`, at u + 900 `STATUS("Wrong")`. The end screen case is in V-108. |
| V-127 | `RX("KM", chars, "K")`. After the item starts: `E`, `R`. Then `L`. New run: `RX("KMR", chars, "K")`. After the item starts: `E`. Then `L`. | Run 1: `KEYS("K","M","","")`. `E` and `R` (empty runs) change nothing: no redraw, no dirty page, no player call. Run 2: `KEYS("K","M","R","")`. `E` changes nothing. In both runs, `L` then gives `BIG(60,"K")`, `STATUS("Correct")`. |
| V-128 | `TX("KMRSUAPTLOWI.", words, "KMRS")`, `Show CW Code` = `On`. `KEY("K")`, `KEY("M")`. One WORD_GAP at t. `POLL` up to t + 1200. Then `KEY("KMRS")`. | After M: `BAR(68)`, `STATUS()`, `MARKS(7,2,"--")`. At t: `STATUS("Wrong: pause too long")` (start column 2), the glyphs at 36, 52, 68, 84 unchanged, `BAR(68)`, `BODYOFF(5,5)`, `MARKS(7,2,"--")`. At t + 1199: unchanged. At t + 1200: `STATUS("Try 2 of 3")`, `BAR(36)`, `ITEMLINE()`, `BODYOFF(5,5)`, `BODYOFF(7,7)`, header unchanged. After `KEY("KMRS")`: `STATUS("Correct")`. Attempt 1 is used: the score does not count the item. (UX-52) |
| V-129 | Run 1: `TX("KMRSUAPTLOWI.", words, "KMRS")`. After the item shows: one WORD_GAP. Then `KEY("KMRS")`. Run 2: the same setup. `KEY("K")`, `KEY("N")` with the CHAR_GAP at t. One WORD_GAP at t + 1300 (after the retry, before the first character). Then `KEY("KMRS")`. | Run 1: the WORD_GAP changes nothing: no redraw, no dirty page, `STATUS()`, `BAR(36)`, no attempt. `KEY("KMRS")` gives `STATUS("Correct")`, and the score counts the item as first-attempt correct. Run 2: at t + 1200 `STATUS("Try 2 of 3")`, `BAR(36)`. The WORD_GAP at t + 1300 changes nothing. `KEY("KMRS")` gives `STATUS("Correct")`. One attempt is used, not two. (UX-52) |
| V-130 | `TX("KMRSUAPTLOWI.", words, "KMRS", "KMRS")`. `KEY("KMRS")` with the last CHAR_GAP at t. One WORD_GAP at t + 180. | At t: `STATUS("Correct")`, no bar. At t + 180: unchanged, no attempt. At t + 600: `BODYOFF(1,7)`, header `2/<n>`. At t + 900: item 2 with `BAR(36)`, `STATUS()`. The score counts item 1 as first-attempt correct. (UX-52) |
| V-131 | `TX("KMRSUAPTLOWI.", words, "KMRS", "UAPT")`, `Show CW Code` = `On`. Attempt 1: `KEY("K")`, one WORD_GAP. Attempt 2, after the retry: `KEY("K")`, one WORD_GAP. Attempt 3, after the retry: `KEY("KM")`, one WORD_GAP at t. One more WORD_GAP at t + 1000. Repeat with `Show CW Code` = `Off`. | Attempts 1 and 2: `STATUS("Wrong: pause too long")`, `BAR(52)`, `BODYOFF(5,5)`. Then `STATUS("Try 2 of 3")` and `STATUS("Try 3 of 3")`, each with `BAR(36)` and `BODYOFF(7,7)`. At t: `STATUS("Wrong: pause too long")`, `BAR(68)`, `MARKS(5,56,".-.")` (the code of R, the character under the bar), `MARKS(7,2,"--")`. The WORD_GAP at t + 1000 changes nothing. At t + 2499: unchanged. At t + 2500: `BODYOFF(1,7)`, header `2/<n>`. At t + 2800: item 2 `UAPT` with `BAR(36)`. The score does not count item 1. With `Off`: row 7 is off in every step, and `MARKS(5,56,".-.")` shows all the same. (UX-52) |
| V-132 | `TX("KMRSUAPTLOWI.", words, "KMRS", "KMRS")`. One WORD_GAP at 500 (start pause). Item 1: `KEY("K")`, `KEY("N")` with the CHAR_GAP at t. One WORD_GAP at t + 180 (wrong delay). After the retry: `KEY("KMRS")` with the last CHAR_GAP at u. One WORD_GAP at u + 700 (blank moment). | At 500: no change. At 1000: item 1, `BAR(36)`, `STATUS()`. At t + 180: `STATUS("Wrong: N")` stays, no attempt. At t + 1200: `STATUS("Try 2 of 3")`, not `Try 3 of 3`. At u: `STATUS("Correct")`. At u + 700: `BODYOFF(1,7)` stays. At u + 900: item 2 with `BAR(36)` and `STATUS()`: attempt 1 of item 2. (UX-52) |
| V-133 | Part A (mode, fake keyer): `TX("KMRSUAPTLOWI.", words, "KMRS")`. `KEY("K")`, then `KEY("M")` with no WORD_GAP between them (the space stayed below 5 units). Part B (keyer, the AC-K15 test setup of `keyer_spec.md`, real `keyer_service()`, fake pins): `TX Speed` 20, `TX Eff. Speed` 20. A mark, then a space that ends one call before `keyer_word_gap_ticks` (1200 calls), then the next mark. Again with a space that reaches 1200 calls. Repeat at 20 / 10 (4360 calls). | Part A: after K `BAR(52)`, after M `BAR(68)`, `STATUS()` all the time, no attempt. Part B: the short space gives one CHAR_GAP (at 480 calls at 20 / 20) and no WORD_GAP. The long space gives one CHAR_GAP and one WORD_GAP on the call where the space reaches `keyer_word_gap_ticks`. The same at 20 / 10. (UX-52) |
| V-134 | Run 1: `TX("KM", chars, "K")`, `Show CW Code` = `On`. `KEYP("--")` (M) with the CHAR_GAP at t. DIT at t + 1100 (in the delay). DAH at t + 1300 (after the retry, the same dropped character). CHAR_GAP at t + 1500. Then `KEY("K")`. Run 2: the same with `Show CW Code` = `Off`. | Run 1: at t `STATUS("Wrong: M")`, `MARKS(7,2,"--")`. Up to t + 1199: `MARKS(7,2,"--")`, also after the dropped DIT. At t + 1200: `STATUS("Try 2 of 3")`, `BIG(60,"K")`, `BODYOFF(5,5)`, `BODYOFF(7,7)`. At t + 1300 and t + 1500: row 7 stays off, no check, `STATUS("Try 2 of 3")`. First DAH of K: `MARKS(7,2,"-")`. Its CHAR_GAP: `STATUS("Correct")`, `MARKS(7,2,"-.-")`. Run 2: the same status texts. Rows 5 and 7 are off in every step. (UX-52) |
| V-135 | `TX("KMRSUAPTLOWI.", words, "KMRS")`. Run 1: `KEY("K")`, DIT, OVERFLOW, CHAR_GAP, WORD_GAP, then `KEY("MRS")`. Run 2: `KEY("K")`, DIT, OVERFLOW, WORD_GAP, then `KEY("M")` (dropped up to its CHAR_GAP), then `KEY("MRS")`. | Both runs: `STATUS()` and `BAR(52)` up to the M that counts. No attempt is used. Run 1: the WORD_GAP after the OVERFLOW does nothing. Run 2: the drop flag is still set, so the WORD_GAP is dropped with the character. Then `STATUS("Correct")`, and the score counts the item as first-attempt correct. (UX-52, D-T16, D-T31) |
| V-136 | Fixture: a Receiving word session of 10 items. Answer 7 items right on the first attempt, the rest wrong three times (in Receiving, an `E` closes each answer state, UX-64). New run: 8 items right. Then a word session of 100 items with 79 right, and a new run with 80 right. Repeat the first two runs with `TX(...)`. | 7 of 10: `TEXT(2,7,"Score 7/10")`, `TEXT(3,3,"Not passed, need 8")`, no EEPROM erase or write. 8 of 10: `TEXT(3,4,"Passed, new level")` (each session at the earned level), one erase of page 1 and one record write. 79 of 100: `TEXT(2,6,"Score 79/100")`, `TEXT(3,3,"Not passed, need 80")`. 80 of 100: `TEXT(3,4,"Passed, new level")`. Sending gives the same texts. A character session still needs 45 (V-105, V-106). |
| V-137 | Power-on, empty EEPROM. Cursor on `Receiving`, press `enter`. Then `prev`, `next`, `next` held for 1000 ms, `prev` held for 1000 ms. Repeat with `Sending`. | `HDR("RX 32/32 L1          1/50")`, `LVL(1,1)` (no marker), `DESC("New chars","K M")`, `CODE()`, `BLANK(6)`, `STARTBTN`. `PLOG` empty, tap mode off, no EEPROM erase or write. Every later event: `DIRTY()`. Sending: `HDR("TX 20/20 L1          1/50")`, the same rows, but `CODE("-.- --")`: dash 42-47, dot 51-52, dash 56-61, dash 71-76, dash 80-85. The keyer is not started. (UX-53, UX-54, UX-65 to UX-67) |
| V-138 | `EARN(RX, 19)`, `Max Word Length` 5. `OPEN(RX)`. Then `R`, `M`, `M`, `R`, `R`. | Start: `HDR("RX 32/32 L20         1/50")`, `LVL(20,20)`, `DESC("New char","J")`, `CODE()`. `R`: `DIRTY()`. First `M`: `HDR("RX 32/32 L19         1/50")`, `LVL(19,20)`, `DESC("New char","N")`, `CODE()`, `DIRTY(0,1,3,4)`: the label stays. Second `M`: `HDR("RX 32/32 L18         1/10")`, `LVL(18,20)`, `DESC("","Words of 4")`, `DIRTY(0,1,2,3,4)`. The two `R`: back to the start rows, first `DIRTY(0,1,2,3,4)`, then `DIRTY(0,1,3,4)`. Page 5 is never dirty in Receiving. (UX-54, UX-55, UX-66, UX-70) |
| V-139 | `EARN(RX, 19)`. `OPEN(RX)`. Hold `prev` from 0, release at 1000. Hold `prev` from 2000 for 3000 ms. Hold `next` from 6000 for 3000 ms. | First hold: steps at 0 and at 400, 480, ..., 960: `LVL(11,20)` after the release. Second hold: steps at 2000 and at 2400 + 80k up to `LVL(1,20)` at 3040. Then `DIRTY()` up to the release, also at the long event (2800). No wrap. Third hold: `LVL(20,20)` at 7760 (the press and 18 repeats). Then `DIRTY()`. (UX-55) |
| V-140 | For each row: `EARN(RX, i)`, `OPEN(RX)`. i = 0, 1, 2, 17, 58, 60, 61 for each `Prosigns` value. i = 62, 63, 64 with `Max Word Length` 5 and 8. | 0: `DESC("New chars","K M")`. 1: `DESC("New char","R")`. 2: `DESC("","Words of 2")`. 17: `DESC("","Words of 4")` (max 5). 58: `DESC("New char","<BT/=>")` (`Both`, x 40), `DESC("New char","<BT>")` (`Prosign`, x 48), `DESC("New char","=")` (`Punctuation`, x 60). 60: `DESC("New char","<SK>")` for every value. 61: `DESC("New char","<AR/+>")`, `DESC("New char","<AR>")`, `DESC("New char","+")`. 62: `DESC("","Words of 5")` or `DESC("","Words of 8")`, `HDR("RX 32/32 L63         1/10")`. 63: the same text, `HDR("RX 32/32 L64         1/10")`. 64: `HDR("RX 32/32 L65         1/11")`. `CODE()` in every row. (UX-54, UX-66) |
| V-141 | `EARN(RX, 19)`. `OPEN(RX)`. `M` 15 times. P3.2 low from t = 0 for 1500 ms. | Before t: `LVL(5,20)`, `HDR("RX 32/32 L5          1/50")`. At 20 (the press): the session starts at L5. Page 0 is not dirty, and the header stays. Tap mode on. `STATUS()`, `BODYOFF(2,5)`, `KEYS("KM","R","S","U")`. At 1020: `play()` of item 1. Nothing at 820 and nothing at the release (1520). (UX-55) |
| V-142 | `EARN(TX, 19)` at `TX Speed` 20. `OPEN(TX)`. `M`. P3.2 low from t = 0 for 2000 ms. | Start screen: `HDR("TX 20/20 L20         1/50")`, `DESC("New char","J")`, `CODE(".---")` (x 49-77). The keyer is not started. After `M`: `HDR("TX 20/20 L19         1/50")`, `DESC("New char","N")`, `CODE("-.")` (x 58-68), `DIRTY(0,1,3,4,5)`: the label stays. At 20: the keyer starts once with the settings of the mode entry. No DIT event and no tone from the held contact. At 1020: item 1. (UX-55, UX-67, section 5.13.4) |
| V-143 | `EARN(RX, 19)`. `OPEN(RX)`. `M` 3 times. Hold `menu/back` for 1000 ms. Then `OPEN(RX)` again. Repeat with `EARN(TX, 19)` and `OPEN(TX)`. | At the press: main menu, `SEL(1)` on `Receiving`, `TEXT(1,20,"L20",inv)`. The long event at 800 ms changes nothing. No player call, no EEPROM erase or write. After the second `OPEN(RX)`: `LVL(20,20)`. Sending: `SEL(2)`, the keyer was never started. (UX-55) |
| V-144 | V-105 setup. Press `next` 100 ms after the release of the last pick (during `Correct`) and hold it for 2000 ms. Then `R`. | At the end screen: tap mode off. The held `next` gives no event: `OKBTN` stays, `DIRTY()`. After the release, `R`: `DIRTY()` (the end screen has no selector, UX-69). Repeat with `M` held: the same result. (UX-55, UX-69) |
| V-145 | `EARN(RX, 19)`. `OPEN(RX)`. `M` 15 times (L5). `E`. Answer 47 of 50 right on the first attempt. Then `R` 3 times. Then `E`. Then `R` 15 times. Then `menu/back`. | End screen: `HDR("RX 32/32 L5         50/50")`, `STATUS()`, `TEXT(2,7,"Score 47/50")`, `TEXT(3,9,"Passed")`, `BODYOFF(4,6)`, `OKBTN`. No EEPROM erase or write. The fake progress keeps index 19. The three `R`: `DIRTY()`. `E`: the start screen, `HDR("RX 32/32 L6          1/10")`, `LVL(6,20)`, `DESC("","Words of 2")`, `DIRTY(0,1,2,3,4,7)`. After 14 `R`: `LVL(20,20)`. The steps L7 to L8, L10 to L11, L13 to L14, L16 to L17 and L19 to L20 (two character levels) give `DIRTY(0,1,3,4)`. All other steps give `DIRTY(0,1,2,3,4)`. The 15th `R`: `DIRTY()`. Main menu: `TEXT(1,20,"L20",inv)`. (UX-56, UX-69, plan example) |
| V-146 | As V-145 with 44 first-attempt correct items. Then `E`. Then `E`. | `TEXT(3,3,"Not passed, need 45")`, `OKBTN`. No EEPROM erase or write. After the first `E`: `HDR("RX 32/32 L5          1/50")`, `LVL(5,20)`, `DESC("New char","U")`, `DIRTY(0,1,2,3,4,7)`. After the second `E`: the session at L5, and page 0 is not dirty. |
| V-147 | `EARN(TX, 19)`. `OPEN(TX)`. Hold `prev` until `LVL(1,20)`. `E`. Pass the session. `E`. New run: `OPEN(TX)`, `E` at L20, pass with `Max Word Length` 5, `E`. | Run 1 end screen: `TEXT(3,9,"Passed")`, `OKBTN`, no EEPROM erase or write. After `E`: `LVL(2,20)`, `DESC("New char","R")`, `CODE(".-.")`, `DIRTY(0,1,2,3,4,5,7)`. Run 2 end screen: `HDR("TX 20/20 L20        50/50")`, `TEXT(3,4,"Passed, new level")`, `OKBTN`, one erase of page 1 and one record write. After `E`: `LVL(21,21)`, `DESC("","Words of 5")`, `CODE()`, `DIRTY(0,1,2,3,4,7)`. (UX-56, UX-67, UX-69) |
| V-148 | `EARN(RX, 65535)`, RX Speed 50. `OPEN(RX)`. Pass a session at L65535 (80 of 100). `E`. New run: `OPEN(RX)`, `M` (index 65534), `E`, pass, `E`. | Start screen: `LVL(65535,65535)` with `<` in column 2 and no `>`. Run 1 end screen: `TEXT(3,9,"Passed")`, `OKBTN`, no EEPROM erase or write (D-T17). After `E`: `LVL(65535,65535)`. Run 2 start screen after `M`: `<  L65535 of 65535  >` (both markers, D-T5), `DIRTY(0,1)`. The header bytes do not change, but page 0 is dirty (UX-70, `training_spec.md` D-T50 (1)). Page 1 changes: the `>` marker appears. End screen: `TEXT(3,9,"Passed")` (a replay). After `E`: `LVL(65535,65535)`, no `>`. (A-L5) |
| V-149 | Fixture: Receiving index 11 at 32 WPM and index 4 at 20 WPM. Sending index 0 at 20 WPM and index 65534 at 25 WPM. Power-on. `next`. Then in Settings > CW: `RX Speed` 32 -> 20, `TX Speed` 20 -> 25. Back to the main menu. | Power-on: `TEXT(1,0,"Receiving",inv)`, `TEXT(1,20,"L12",inv)`, `TEXT(2,0,"Sending")`, `TEXT(2,21,"L1")`. Rows 3 and 4 as V-01: no level. After `next`: `SEL(2)`, `TEXT(1,20,"L12")`, `TEXT(2,21,"L1",inv)`, `DIRTY(1,2)`. Back from Settings (cursor on `Settings`): `TEXT(1,21,"L5")`, `TEXT(2,17,"L65535")`. No EEPROM access other than the Settings save. (UX-57) |
| V-150 | V-105, then `menu/back`. New run: Reset Statistics `Yes`, `OK`, back to the main menu. | First run: `TEXT(1,21,"L2",inv)`. After the reset: `TEXT(1,21,"L1")` and `TEXT(2,21,"L1")`. (UX-57) |
| V-151 | Every start screen at every selected level from L1 to L65 (`EARN(RX, 64)` and `EARN(TX, 64)`), each `Prosigns` value, `Max Word Length` 4 and 8. Every end screen result text. | Every selector line fits columns 2-22 of row 1. Every label fits columns 8-16 of row 2. Every large text is inside x 24-103 and y 25-37. Every Sending code is inside x 42-85 and y 43-44. Receiving row 5 is blank. Row 6 is blank on the start screen. Rows 4-6 are blank on the end screen. Only ASCII 0x20-0x7E. |
| V-170 | Run 1: `RX("KM", chars, "K", "M")`. Item 1: `M` in all three attempts, the third at u. `PIDLE(P)`. `POLL` up to P + 10000. Then `L`, `M`, `R`, `LONG(M)`, `LONG(R)`. Hold `enter` from v for 1000 ms (long event at v + 800). `AT w: E` with w = v + 1500 (the replay still plays). Run 2: the same setup. `AT u + 100: E` (the first answer playback still plays). Run 3: `RX("KM", chars, 50 items)`. Items 1-49 right on the first attempt. Item 50 (K): `M` in all three attempts, the third at u. `PIDLE(P)`. `AT w: E` (w > P + 5000). Run 4: the Run 1 setup up to P. `TIP(P + 1000, 900)`. `PIDLE(P + 3000)`. `TIP(P + 4000, 100)`. Run 5: the Run 1 setup up to u. Hold `menu/back` from u + 100 for 1000 ms. | Run 1. At u: `STATUS("Wrong. The answer is:")`, `BIG(60,"K")`, `ITEMLINE()` (no block, no bar), `play("K")`, `KEYS("","","","Next")`: `Next` from x 107, row 7 pixels in x 0-106 and x 127 are off, `KEYBARS`. Up to P + 10000: unchanged, no dirty page, no player call, header `1/50`. `L`, `M`, `R`, `LONG(M)`, `LONG(R)`: no redraw, no dirty page, no player call. At v + 800: `play("K")`, the screen is unchanged. Nothing at the release (v + 1000). At w: `stop()` in `PLOG`, `BODYOFF(1,5)`, `HDR("RX 32/32 L1          2/50")`, `KEYS("K","M","","")` (the labels of the whole set). At w + 499: still `BODYOFF(1,5)`. At w + 500: `BLOCK(60)`, `play("M")`. The score does not count item 1. Run 2. At u + 100: `stop()`, then the blank moment as at w in Run 1. At u + 600: `BLOCK(60)`, `play("M")`. Run 3. At u: header `50/50`, `STATUS("Wrong. The answer is:")`, `BIG(60,"K")`, `KEYS("","","","Finish")`: `Finish` from x 97, row 7 pixels in x 0-96 and x 127 are off. Unchanged up to w. At w: the session end screen at once (no blank moment), `HDR("RX 32/32 L1         50/50")`, `TEXT(2,7,"Score 49/50")`, `OKBTN`, tap mode off. The player is idle after w. Run 4. At P + 1820: `play("K")`, the screen is unchanged, nothing at the release. At P + 4120: the blank moment as at w in Run 1. Run 5. At u + 900: `stop()`, main menu, `SEL(1)` on `Receiving`, tap mode off, no EEPROM erase or write. (UX-64) |
| V-171 | `EARN(TX, i)`, `OPEN(TX)` for i = 0, 1, 19, 24, 27, 58, 60, 61, 62, 63, with `Prosigns` = `Both`. Each with `Show CW Code` = `On` and `Off`. | 0: `CODE("-.- --")`, the group x 42-85. 1: `CODE(".-.")` (R). 19: `CODE(".---")` (J, x 49-77). 24: `CODE("-----")` (`0`, x 43-84). 27: `CODE("--..--")` (`,`, x 42-84, the widest). 58: `CODE("-...-")` (BT). 60: `CODE("...-.-")` (SK, x 46-80). 61: `CODE(".-.-.")` (AR, x 49-78) with `DESC("New char","<AR/+>")`. 62 and 63: `CODE()`. `On` and `Off` give the same marks. The keyer is never started. (UX-67) |
| V-172 | Run 1: `EARN(RX, 22)` (L23, `F`). `OPEN(RX)`. `M`, then `R`. Run 2: the same with `EARN(TX, 22)` and `OPEN(TX)`. Run 3: `EARN(RX, 64)`, `Max Word Length` 5. `OPEN(RX)`. `M`, `M`, `R`, `R`. Run 4: Run 3 with `TX`. Run 5: `EARN(RX, 64)` and `EARN(TX, 64)`, each `Prosigns` value, `Max Word Length` 4 and 8. A walk of 200 random `prev` and `next` presses and repeats. | Run 1: `M` gives `DESC("New char","E")`, `DIRTY(0,1,4)`: the top halves of the large `E` and `F` are equal, so page 3 stays clean. `R` gives `DIRTY(0,1,4)`. Run 2: `DIRTY(0,1,4,5)` for each step. Run 3: L64 and L63 show `DESC("","Words of 5")`. Each of the four steps gives `DIRTY(0,1)`. Run 4: the same, `DIRTY(0,1)`. Run 5: every step gives `DIRTYCHG`, with page 0 dirty at every step (the `DIRTYCHG` exception). Pages 6 and 7 are never dirty. In Receiving, page 5 is never dirty. A press at a limit gives `DIRTY()`. No code marks a page dirty by hand (`training_spec.md` D-T49). (UX-70) |

### 9.5 Startup screen and About tests (sections 5.17, 5.18)

In this section, "power-on" does not skip the startup screen. The tests use `fake_tick.c` and send button events to
the menu. `t` is in ms after `menu_init()`. A fake tick is exact, so the `+/- 2 ms` tolerance does not apply.

Probes:

- `TEXT5(x, y, s)`: the 5 x 8 cells from the pixel (x, y) match a reference rendering of `s`, normal video.
- `BIG16(x, y, s)`: the 8 x 16 cells from the pixel (x, y) match a reference rendering of `s` in `FONTS_ID_8X16`,
  normal video. It uses the golden pixels of the 8 x 16 font, as the training screen tests do.
- `SPLASH(v)`: `TEXT5(82, 8, "Putikeeg")`, `BIG16(7, 16, "CW Trainer")`, `TEXT5(7, 32, "mod by UT2UBM")` and
  `TEXT5(122 - 5 * len(v), 56, v)`. All other pixels of the screen are off. This includes pages 0, 5 and 6, and
  x = 0, 1 and 127 in every row.
- `ABOUT(v)`: `TITLE`, `TEXT(0,0,"About",inv)`, `TEXT(1,0,"Putikeeg CW Trainer")`, `TEXT(2,0,"mod by UT2UBM")`,
  `TEXT(3,0,"Version " + v)`, all pixels of row 4 off, `TEXT(5,0,"https://github.com/Quard/")`,
  `TEXT(6,0,"putikeeg_cw_trainer__")`, `TEXT(7,0,"ut2ubm")`. `PLAIN(r)` for r = 1..7: no highlight band.
- `MAIN(r)`: the main menu of V-01 with the cursor on row `r`: `SEL(r)`, and `PLAIN` on the other item rows.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-152 | Power-on, empty EEPROM. No button event. Poll up to t = 4999. | `SPLASH("v0.1.0")`: `v0.1.0` from (92, 56). The menu reports the startup screen. No sidetone call, no keyer start, no EEPROM erase or write. After the first flush, no page is dirty up to t = 4999. |
| V-153 | Continue V-152. Poll at t = 5000. Then poll up to t = 8000. | At t = 5000: `MAIN(1)`. All pages 0-7 change and are dirty: `About` is in row 6 (UX-83). After that, no change and no dirty page. |
| V-154 | Power-on. At t = 500, one press event of `menu/back`. Repeat the test with `prev`, `next` and `enter`. | Each run: `MAIN(1)` at t = 500. No item opens, no edit mode, no cursor move, no EEPROM access, no sidetone call. At t = 5000 nothing changes and no page is dirty. |
| V-155 | Power-on. At t = 500, send one repeat event of `next` as the first event. Repeat the test with a repeat of `prev`, and with the long event of `menu/back`, `prev` and `next`. | Each run: the same as V-154. The event ends the startup screen and does nothing else. |
| V-156 | Power-on. P3.2 (paddle tip) low from t = 500 for 50 ms. | One `enter` press event. `MAIN(1)`. Receiving does not open. |
| V-157 | Power-on. Hold `next` from t = 500 (press event) for 1000 ms. | At t = 500: `MAIN(1)`. The repeats of the hold move the cursor after the skip (UX-59): `SEL(2)` at t = 900, and the cursor stops on `About` (`MAIN(6)`, UX-83), as V-04. The long event at t = 1300 changes nothing. |
| V-158 | Power-on. Hold `prev` from t = 500 (press event) for 1000 ms. | `MAIN(1)` from t = 500 to the end. The repeats do not wrap (section 6.3). No page is dirty after t = 500. |
| V-159 | P3.2 low from `buttons_init()`, P0.2 high. Keep P3.2 low for 6000 ms, then release. Then press `enter`. | `SPLASH("v0.1.0")` up to t = 4999. `MAIN(1)` at t = 5000. Nothing opens while P3.2 stays low or at the release. The new press opens the Receiving start screen. |
| V-160 | Recovery start as V-33. Release P0.2 at t = 300. Press `enter` at t = 1000. Press `enter` again. Repeat the test with `next` and with `menu/back` as the first press. | Up to t = 999: `SPLASH("v0.1.0")`. The release gives no event. First press: the `Display Defaults` message of V-33. It stays open. Second press: `MAIN(1)`. |
| V-161 | Recovery start as V-33. Release P0.2 at t = 300. No other button event. | `SPLASH("v0.1.0")` up to t = 4999. At t = 5000 the `Display Defaults` message of V-33. It stays open at t = 15000. |
| V-162 | Main menu (`MAIN(1)`). Press prev. | `MAIN(6)` (UX-83): `TEXT(6,0,"About",inv)`. Cell (6,24) is inside the band and has no `>` (UX-61). |
| V-163 | Main menu, cursor on `About`. Press `enter`. | `ABOUT("0.1.0")`. No sidetone call, no keyer start, no EEPROM access. |
| V-164 | Open `About` as V-163. Press `enter`. Open it again and press `menu/back`. Open it again and close P3.2 for 50 ms. | Each time: `MAIN(6)` with the cursor on `About` (UX-83). No EEPROM access. |
| V-165 | Open `About`. Press prev. Press next. Hold next for 1000 ms. Long `menu/back`, long `prev`, long `next`. | After each event: the framebuffer is unchanged, no page is dirty, the `About` screen stays open, no sidetone call. |
| V-166 | Check the version macro. | `FIRMWARE_VERSION` is `"0.1.0"`. `SPLASH` uses `v0.1.0` from column 18 (x 92). `ABOUT` row 3 is `Version 0.1.0`, columns 0-12. |
| V-167 | Test build with `FIRMWARE_VERSION` = `10.12.3`, then with the 17-character `12345.12345.12345`. | `10.12.3`: `TEXT5(82, 56, "v10.12.3")`, `TEXT(3,0,"Version 10.12.3")`. 17 characters: `TEXT5(32, 56, "v12345.12345.12345")`, and `About` row 3 ends in column 24. No ink at x 0, 1 or 127. |
| V-168 | Build with an 18-character version, for example `123456.12345.12345`. | The build stops (UX-63). |
| V-169 | Render the startup screen and the `About` screen. | No 5 x 8 text reaches past column 24. The 8 x 16 line is inside x 7-86 and y 16-31. Only ASCII 0x20-0x7E. |

### 9.6 CW scroll and Ramp tests (sections 5.3, 5.5, 6.5)

These tests use the probes of section 9. The Ramp preview tests V-185 to V-191 use the notation and the global
`SLOG` rule of section 9.1.

- `CW`: power-on with an empty fake EEPROM, open Settings, then CW.
- `WIN(t)`: rows 1-7 show the items `t` to `t + 6` of the CW order (section 5.5) with their labels in column 0 and
  their values right-aligned to column 22. `WIN(1)`: `Tone` to `Key Type`. `WIN(2)`: `Ramp` to `Paddle`.
- `MARK(s)`: `TEXT(0,0,"Settings > CW",inv)`, the cells (0,13) to (0,24 - len(s)) are blank inside the title bar,
  and `TEXT(0,25 - len(s),s,inv)`.
- `CWRAMP(ms)`: power-on with Ramp = `ms` (empty EEPROM for 6, else a valid layout version 3 record), Tone 600 Hz,
  open Settings > CW, press `next` once (cursor on `Ramp`, browse mode), then reset the fake sidetone log.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-173 | `CW`. | `TITLE`, `MARK("1/8")`, `WIN(1)`, `SEL(1)`. `TEXT(2,0,"Ramp")`, `TEXT(2,19,"6 ms")`. `TEXT(7,0,"Key Type")`. No `Paddle` text on the screen. |
| V-174 | `CW`. Press next 6 times. | After press k (k = 1..6): `MARK("<k+1>/8")`, `WIN(1)`, `SEL(k+1)`, `PLAIN(k)`. Each press changes the pixels of exactly pages 0, k and k+1. |
| V-175 | Continue V-174. Press next. | `MARK("8/8")`, `WIN(2)`, `SEL(7)` with `TEXT(7,0,"Paddle",inv)`, `TEXT(1,0,"Ramp")`. The pixels of pages 0-7 change. |
| V-176 | Continue V-175. Press prev 6 times. Then press prev once more. | After the 6 presses: `MARK("2/8")`, `WIN(2)`, `SEL(1)` with `TEXT(1,0,"Ramp",inv)`. The window did not move: no press changed the pixels of more than 3 pages. After the 7th press: `MARK("1/8")`, `WIN(1)`, `SEL(1)` with `TEXT(1,0,"Tone",inv)`. The pixels of pages 0-7 change. |
| V-177 | `CW`. Press prev. Then press next. | After prev: `MARK("8/8")`, `WIN(2)`, `SEL(7)` on `Paddle`. After next: `MARK("1/8")`, `WIN(1)`, `SEL(1)` on `Tone`. |
| V-178 | `CW`. Hold next for 1500 ms. Then hold prev for 1500 ms. | During the next hold the cursor reaches `Paddle` (`MARK("8/8")`, `WIN(2)`, `SEL(7)`) and stays there: no wrap. During the prev hold it reaches `Tone` (`MARK("1/8")`, `WIN(1)`, `SEL(1)`) and stays there. |
| V-179 | `CW`. Next (cursor on `Ramp`). Enter. Next 6 times. Next. Prev 8 times. Prev. Enter. | After enter: `EDIT(2,5)`, `TEXT(2,0,"Ramp")` in normal video, `TEXT(2,16,"<",inv)`, `TEXT(2,19,"6 ms",inv)`, `TEXT(2,24,">",inv)`, `MARK("2/8")`. Values `7 ms` .. `12 ms` in turn. At `12 ms`: `TEXT(2,18,"12 ms",inv)`, cell (2,24) blank inside the band. The 7th next changes nothing. Values `11 ms` .. `4 ms` in turn. At `4 ms`: `TEXT(2,19,"4 ms",inv)`, cell (2,16) blank inside the band. The 9th prev changes nothing. After enter: `SEL(2)`, `TEXT(2,19,"4 ms",inv)`, `WIN(1)`. |
| V-180 | `CW`. Change Ramp 6 -> 9. Menu/back x3. Re-init from the fake EEPROM. Then change Ramp 9 -> 10 and re-init without leaving Settings. | One erase and one record write, at the last menu/back only. After re-init: `9 ms`, and `sidetone_init()` gets 9 ms (`main.c`). After the second re-init: `9 ms` (F-4). |
| V-181 | `CW`. Press prev (last window). Prev 5 times (cursor on `RX Speed`, row 2). RX Eff. Speed 25. Edit RX Speed from 32 down to 24 (8 presses). | `MARK("3/8")`, `WIN(2)`, `EDIT(2,6)`. After the 8th press, the same frame shows `24 WPM` in rows 2 and 3 (UX-14 in the last window). The window does not move. |
| V-182 | Power-on. Look at the main menu, Settings, Settings > Training and Settings > Display. | No `i/n` mark: in each title bar, the cells after the title up to column 24 are blank. A cursor step changes the pixels of only the two row pages. |
| V-183 | `CW`. Press prev (cursor on `Paddle`, `WIN(2)`). Menu/back. Enter on `CW`. | Settings with `SEL(1)` on `CW`. Then CW opens with `MARK("1/8")`, `WIN(1)`, `SEL(1)` on `Tone`. |
| V-184 | Valid layout version 2 record (`Prosigns` = `Prosign`). Power-on. Open Settings > CW. Repeat with a version 1 record. | No message screen (F-26). `TEXT(2,19,"6 ms")`. The other values are those of the record. No EEPROM erase or write. |
| V-185 | `CWRAMP(6)`. `AT 10000: enter`. `POLL 10001..10299`. `AT 10300: poll`. | `ADD[ramp(6), tone(600), on(true)]` at 10000. `ADD[]` up to 10299. `ADD[on(false)]` at 10300. |
| V-186 | `CWRAMP(6)`. `AT 10000: enter`. `AT 10100: next`. `POLL 10101..10399`. `AT 10400: poll`. `AT 11000: prev`. `AT 11300: poll`. | `ADD[ramp(7), tone(600), on(true)]` at 10100. No stop at 10300. `ADD[on(false)]` at 10400. `ADD[ramp(6), tone(600), on(true)]` at 11000. `ADD[on(false)]` at 11300. |
| V-187 | `CWRAMP(12)`. `AT 10000: enter`. `AT 10100: next`. `POLL 10101..10299`. `AT 10300: poll`. `AT 10500: next`. `POLL 10501..11000`. Repeat with `CWRAMP(4)` and `prev`. | `ADD[ramp(12), tone(600), on(true)]` at 10000. `ADD[]` at 10100 and up to 10299. `ADD[on(false)]` at 10300. `ADD[]` from 10500 to 11000. Same with 4 ms and `prev`. |
| V-188 | `CWRAMP(4)`. `AT 10000: enter`. `AT 10300: poll`. `AT 11000: next`. `POLL 11001..11399`. Repeat events `REPEAT(next)` at 11400 + 80k, k = 0..7, with `POLL` on every ms between them. `POLL 11961..12179`. `AT 12180: poll`. | `ADD[on(false)]` at 10300. `ADD[ramp(5), tone(600), on(true)]` at 11000. `ADD[on(false)]` at 11300. Repeat k = 0..6: `ADD[ramp(6 + k), tone(600), on(true)]`. Repeat k = 7 (11960, at 12 ms): `ADD[]`. No `on(false)` from 11400 to 12179. `ADD[on(false)]` at 12180 (300 ms after the last change at 11880). |
| V-189 | `CWRAMP(6)`. Run the leave paths of V-46, V-47 and V-48 on the Ramp item (enter, menu/back, `menu_show_message`). | Each leave: `ADD[on(false)]` exactly once, also after a timeout. Then `ADD[]` for 500 ms. |
| V-190 | Power-on, reset the fake sidetone log. Open CW. Move the cursor over `Ramp` and past it with presses and repeats, and wrap twice. | `SLOG` is empty. |
| V-191 | `CWRAMP(6)`. Change Ramp 6 -> 10, enter. `POLL` 500 ms. Prev (cursor on `Tone`). `AT t: enter`. | The last `ramp()` entry is `ramp(10)`. At the Tone edit: `ADD[tone(600), on(true)]`, no `ramp()` entry. |

### 9.7 Training settings, unlimited attempts and skip tests (sections 5.19, 5.20)

These tests use the probes of sections 9, 9.2 and 9.4. The setting ids are the names of the plan
(`SETTINGS_ID_RX_UNLIMITED`, `SETTINGS_ID_TX_UNLIMITED`). `menu_subsystem_spec.md` gives the final names.

- `TRAINING`: power-on with an empty fake EEPROM, open Settings, press `next` once (cursor on `Training`), press
  `enter`.
- `UNL(m)`: before the power-on of `RX(...)` or `TX(...)`, the fake EEPROM holds a valid layout version 4 record. In
  it, the attempt setting of mode `m` (`RX` or `TX`) is `Unlimited`. All other values are the defaults.
- "Hold `next` from t" as in section 9.4. In Receiving (tap mode), the long event comes at t + 800, and the release
  gives no event. In Sending, the press event comes at t, the repeats from t + 400, and the long event at t + 800.
- `SKIPRX`: `STATUS("Skipped. The answer is:")`, that is `TEXT(1,1,"Skipped. The answer is:")`.
- `SKIPTX`: `STATUS("Skipped")`, that is `TEXT(1,9,"Skipped")`.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-192 | Power-on, empty EEPROM. Open Settings. `next`. `enter`. `menu/back`. | Settings: `TEXT(0,0,"Settings",inv)`, `SEL(1)` on `CW`, `TEXT(2,0,"Training")`, `TEXT(2,24,">")`, `TEXT(3,0,"Prosigns")`, `TEXT(3,19,"Both")`, `TEXT(4,0,"Display")`, `TEXT(4,24,">")`, `TEXT(5,0,"Reset Statistics")`, `BLANK(6)`, `BLANK(7)`. After `next`: `SEL(2)`. After `enter`: `TEXT(0,0,"Settings > Training",inv)`. The cells (0,19) to (0,24) are blank inside the title bar (no `i/n`). `SEL(1)`, `TEXT(1,0,"RX Attempts",inv)`, `TEXT(1,22,"3",inv)`, `TEXT(2,0,"TX Attempts")`, `TEXT(2,22,"3")`, `TEXT(3,0,"Max Word Length")`, `TEXT(3,22,"5")`, `TEXT(4,0,"Show CW Code")`, `TEXT(4,21,"On")`. Row 5 and below: `TEXT(5,0,"TX Char Marker")`, `TEXT(5,21,"On")`, `BLANK(6)`, `BLANK(7)` (UX-81). After `menu/back`: Settings, `SEL(2)` on `Training`. No EEPROM access. (UX-74) |
| V-193 | `TRAINING`. `enter`. `prev`. `next`. `next`. `enter`. Then `next`, `enter`, `next`, `enter` (`TX Attempts` to `Unlimited`). `menu/back` twice. Re-init from the fake EEPROM, then `TRAINING`. | After the first `enter`: `EDIT(1,9)`, `TEXT(1,0,"RX Attempts")` in normal video, `TEXT(1,22,"3",inv)`, the cell (1,12) is blank inside the band, `TEXT(1,24,">",inv)`. `prev`: nothing changes. First `next`: `TEXT(1,14,"Unlimited",inv)`, `TEXT(1,12,"<",inv)`, the cell (1,24) is blank inside the band. Second `next`: nothing changes. `enter`: `SEL(1)`, `TEXT(1,14,"Unlimited",inv)`. After the `TX Attempts` edit: `TEXT(2,14,"Unlimited",inv)`. Leaving Settings: one erase of page 0 and one record write. After re-init: `TEXT(1,14,"Unlimited",inv)`, `TEXT(2,14,"Unlimited")`. Both attempt settings read 1. (UX-75) |
| V-194 | `TRAINING`. Edit `Max Word Length` 5 -> 7 and `Show CW Code` `On` -> `Off`. Leave Settings. Re-init, then `TRAINING`. | `EDIT(3,1)` and `EDIT(4,3)` during the edits. One save. After re-init: `TEXT(3,22,"7")`, `TEXT(4,20,"Off")`. `SETTINGS_ID_MAX_WORD_LEN` reads 7 and `SETTINGS_ID_SHOW_CW_CODE` reads 0. The Settings list shows neither label. (UX-74) |
| V-195 | Power-on with a valid layout version 3 record: Tone 700 Hz, `Max Word Length` 7, `Show CW Code` `Off`, `Prosigns` `Prosign`. Open Settings, then Training. Then change Tone 700 -> 710 in CW and leave Settings. Re-init. | No message screen. No EEPROM erase or write at start-up. Settings: `TEXT(3,16,"Prosign")`. Training: `TEXT(1,22,"3")`, `TEXT(2,22,"3")`, `TEXT(3,22,"7")`, `TEXT(4,20,"Off")`, `TEXT(5,21,"On")` (UX-79). Leaving Settings: one save, layout version 4. After re-init: Tone 710 Hz, the same Training values, `Prosign`. (F-27) |
| V-196 | `UNL(RX)`. `RX("KM", chars, "K", "K")`. Item 1: `M` five times, each after the retry (`AT t_k: M`, k = 1 to 5). Then `L`. New run: `UNL(TX)` and the same Receiving steps. | After each `M` at t_k: `BIG(60,"M")`, `STATUS("Wrong")`. At t_k + 1200: the retry with `BLOCK(60)` and `play("K")`, and in turn `TEXT(1,10,"Try 2")`, `"Try 3"`, `"Try 4"`, `"Try 5"`, `"Try 6"`. No `Wrong. The answer is:` and no `Next` in row 7. After `L`: `STATUS("Correct")`, then the blank moment and item 2. The score does not count item 1. New run: `TEXT(1,7,"Try 2 of 3")` after the first `M`, and the answer state after the third `M` (V-99). (UX-76) |
| V-197 | Status of a fake engine in phase ITEM, attempt setting `Unlimited`, wrong attempts w = 1, 9, 98, 99, 200, 255. Then the setting `3` with w = 1, 2. Then the real engine: `UNL(TX)`, `TX("KM", chars, "K")`, 300 wrong characters (`KEYP("-.")`, each after the retry). | `Unlimited`: `TEXT(1,10,"Try 2")`, `TEXT(1,9,"Try 10")`, `TEXT(1,9,"Try 99")`, `TEXT(1,9,"Try 99+")`, `TEXT(1,9,"Try 99+")`, `TEXT(1,9,"Try 99+")`. Every other cell of row 1 is blank. `3`: `TEXT(1,7,"Try 2 of 3")`, `TEXT(1,7,"Try 3 of 3")`. Real engine: the wrong-attempt counter stops at 255. Every retry from attempt 100 on shows `Try 99+`. No answer shows. (UX-76) |
| V-198 | `UNL(TX)`. `TX("KMRSUAPTLOWI.", words, "KMRS")`, `Show CW Code` = `On`. `KEY("K")`, `KEY("N")` with the CHAR_GAP at t. After the retry: `KEY("K")`, one WORD_GAP at u. After the retry: `KEY("K")`, `KEY("N")` with the CHAR_GAP at v. After the retry: `KEY("KMRS")`. | At t: `STATUS("Wrong: N")`, `BAR(52)`, `BODYOFF(5,5)`. At t + 1200: `TEXT(1,10,"Try 2")`, `BAR(36)`, `BODYOFF(7,7)`. At u: `STATUS("Wrong: pause too long")`, `BAR(52)`. At u + 1200: `TEXT(1,10,"Try 3")`. At v: `STATUS("Wrong: N")`, `BODYOFF(5,5)` (no answer). At v + 1200: `TEXT(1,10,"Try 4")`. Then `STATUS("Correct")`. The score does not count the item. (UX-76) |
| V-199 | `RX("KMRSUAPTLOWI.", words, "KMRS", "UAPT")`. While the item plays: `L`, `R` (pick K), `L` (narrow). Hold `next` from t for 1000 ms. Then `L`, `M`, `R`, `LONG(M)`, `LONG(R)`. Hold `enter` from v for 1000 ms. `AT w: E` (w > v + 1000). | Up to t + 799: `BIG(36,"K")`, `BLOCK(52)`, `BAR(68)`, `BAR(84)`, `KEYS("A","I","K","L")`, `STATUS()`. At t + 800: `stop()`, then `play("KMRS")` in `PLOG`. `SKIPRX`, `BIG(36,"K")`, `BIG(52,"M")`, `BIG(68,"R")`, `BIG(84,"S")`, `ITEMLINE()` (no block, no bar), `KEYS("","","","Next")`, `KEYBARS`, header `1/<n>`. Nothing at the release (t + 1000): no run-2 pick. `L`, `M`, `R`, `LONG(M)`, `LONG(R)`: no redraw, no dirty page, no player call. At v + 800: `play("KMRS")`, and the screen does not change. At w: `stop()`, `BODYOFF(1,5)`, header `2/<n>`, `KEYS("AIKL","MOP","RST","UW.")`. At w + 500: item 2 with `BLOCK(36)` and `play("UAPT")`. The score does not count item 1. (UX-77, UX-78) |
| V-200 | Run 1: `RX("KM", chars, "K", "M")` (setting `3`). `AT t: M` (attempt 1 wrong). Hold `next` from t + 100 for 1000 ms. `POLL` up to t + 3000. `AT w: E`. Run 2: `UNL(RX)`, `RX("KM", chars, "K", "M")`. `M` four times, each after the retry. In attempt 5, hold `next` from u for 1000 ms. Run 3: `RX("KM", chars, 50 items)`. Items 1-49 right on the first attempt. In item 50, hold `next` from u for 1000 ms. `AT w: E`. | Run 1. At t: `STATUS("Wrong")`, `BIG(60,"M")`. At t + 900: `play("K")`, `SKIPRX`, `BIG(60,"K")`, `ITEMLINE()`, `KEYS("","","","Next")`. Up to t + 3000: no change. No retry and no `Try 2 of 3` at t + 1200. At w: `BODYOFF(1,5)`, header `2/50`, `KEYS("K","M","","")`. At w + 500: `BLOCK(60)`, `play("M")`. Run 2. At u + 800: `SKIPRX`, `BIG(60,"K")`, `KEYS("","","","Next")`. Run 3. At u + 800: header `50/50`, `SKIPRX`, `KEYS("","","","Finish")`. At w: the end screen at once, `TEXT(2,7,"Score 49/50")`, `OKBTN`, tap mode off. (UX-77, UX-78) |
| V-201 | `RX("KM", chars, "K", "K", "K")`. Run 1: hold `next` from 100 (long event at 900, start pause). Item 1: `AT t: L` (correct). Hold `next` from t - 300 (long event at t + 500, `Correct`). Hold `next` from t + 100 (long event at t + 900, blank moment). Item 2: `M` in all three attempts, the third at v. Hold `next` from v + 100. Run 2: item 1 `AT t: L`. Hold `next` from t + 400 (long event at t + 1200, item 2 started at t + 1100). | Run 1: each long `next` gives no redraw, no dirty page and no player call. Item 1 counts as correct on the first attempt. The answer state of item 2 keeps `STATUS("Wrong. The answer is:")`. Run 2: at t + 1100, item 2 starts with `play("K")`. At t + 1200: `stop()`, `play("K")`, `SKIPRX`, `KEYS("","","","Next")`: the state at the long event decides. Item 2 gives no point. (UX-77) |
| V-202 | Run 1: `TX("KMRSUAPTLOWI.", words, "KMRS", "UAPT")`, `Show CW Code` = `On`. `KEY("K")`. One DAH. Hold `next` from t for 1000 ms. DAH at t + 850, CHAR_GAP at t + 900. Run 2: `TX("KM", chars, "K")`. Hold `next` from 1500 for 1000 ms. Run 3: Run 2 with `Show CW Code` = `Off`. | Run 1. From t to t + 799: the press and the repeats give no redraw and no dirty page. `STATUS()`, `BAR(52)`, `MARKS(7,2,"-")`. At t + 800: `SKIPTX`, the glyphs at 36, 52, 68, 84 do not change, `BAR(52)`, `MARKS(5,56,"--")` (the code of M), `MARKS(7,2,"-")` does not change. The DAH at t + 850 draws no mark. The CHAR_GAP at t + 900 gives no check: `SKIPTX` stays. At t + 3299: no change. At t + 3300: `BODYOFF(1,7)`, header `2/<n>`. At t + 3600: item 2 `UAPT`, `BAR(36)`, `STATUS()`. The score does not count item 1. Run 2. At 2300: `SKIPTX`, `BIG(60,"K")`, `ITEMLINE()` (no bar), `MARKS(5,54,"-.-")`, `BODYOFF(7,7)`. At 4800: `BODYOFF(1,7)`, header `2/50`. Run 3: the same rows 1-5. Row 7 is off in every step. (UX-77, UX-78) |
| V-203 | `TX("KMRSUAPTLOWI.", words, "KMRS")`, `Show CW Code` = `On`. Run 1: `KEY("K")`, `KEYP("-.")` (N in the place of M) with the CHAR_GAP at t. Hold `next` from t. Run 2: `KEY("K")`, `KEY("M")`, one WORD_GAP at t. Hold `next` from t + 100. Run 3 (setting `3`): in each of three attempts `KEY("K")`, `KEY("N")`, the third CHAR_GAP at t. Hold `next` from t + 100. | Run 1. At t: `STATUS("Wrong: N")`, `BAR(52)`, `MARKS(7,2,"-.")`. At t + 800: `SKIPTX`, `BAR(52)`, `MARKS(5,56,"--")` (M, the expected character at the wrong position), `MARKS(7,2,"-.")` with no change. At t + 1200: no retry, `SKIPTX` stays. At t + 3300: the blank moment. Run 2. At t + 900: `SKIPTX`, `BAR(68)`, `MARKS(5,56,".-.")` (R), `MARKS(7,2,"--")`. At t + 3400: the blank moment. Run 3. At t: `STATUS("Wrong: N")`, `MARKS(5,56,"--")`. The long event at t + 900 changes nothing: no redraw, no dirty page. At t + 2500: the blank moment, as with no hold. (UX-77, UX-78) |
| V-204 | `TX("KM", chars, "K", "K")`. Run 1: hold `next` from 100 for 1000 ms (long event at 900, start pause). Run 2: `KEY("K")` with the CHAR_GAP at t. Hold `next` from t - 300 for 850 ms (long event at t + 500, `Correct`). Run 3: `KEY("K")` with the CHAR_GAP at t. Hold `next` from t + 50 (long event at t + 850, blank moment). Run 4: hold `next` from 1500 (skip at 2300). Hold `next` from 2400 (long event at 3200). | Runs 1 to 3: each long `next` gives no redraw and no dirty page. Item 1 counts as correct on the first attempt. Item 2 shows at t + 900 with `STATUS()`. Run 4: at 2300 `SKIPTX`. The long event at 3200 changes nothing. The blank moment comes at 4800, as with one hold. (UX-77) |
| V-205 | Run 1: `TX("KM", chars, 50 items)`. Items 1-49 correct. In item 50, hold `next` from u for 1000 ms. Run 2: `UNL(TX)` with the same steps. | Both runs: at u + 800, header `50/50`, `SKIPTX`, row 5 shows the code of the item. At u + 3300: the end screen at once, with no blank moment: `TEXT(2,7,"Score 49/50")`, `OKBTN`. The keyer stops once. (UX-78) |
| V-206 | Render the Training list with both values, in browse mode and in edit mode. Render `SKIPRX` with `Next` and with `Finish`. Render `SKIPTX` with the widest code (`,`: `MARKS` in x 42-84). Render `Try 99+` and `Try 10`. | No text goes past column 24. `RX Attempts` and `TX Attempts` keep the fit rule `len(label) <= 20 - fw` (11 <= 11). The label ink ends at x 55, and the band starts at x 61. `TX Char Marker` keeps it with 14 <= 17, and its band starts at x 91 (UX-79). Only ASCII 0x20-0x7E. `Unlimited` fits the menu value text buffer (12 bytes, D-P7). (UX-74 to UX-78) |

### 9.8 `TX Char Marker` tests (sections 5.3, 5.13.5, 5.19, UX-80, UX-82)

These tests use the probes and the notation of sections 9, 9.4 and 9.7. `menu_subsystem_spec.md` section 20 gives
the setting id and the stored bit. `training_spec.md` D-T63 and D-T64 give the Sending contract.

- `MARKER(v)`: before the power-on of `TX(...)`, the fake EEPROM holds a valid layout version 4 record. In it,
  `TX Char Marker` is `v` (`On` or `Off`). All other values are the defaults. `MARKER(On)` gives the same screens as
  an empty EEPROM.
- "No bar" means `ITEMLINE()` with only the listed `BIG` glyphs: no pixel of y 38-39 is on outside the glyph ink.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-207 | `TRAINING`. `next` four times. Then `next`. Then `prev`. | After four `next`: `SEL(5)`, `TEXT(5,0,"TX Char Marker",inv)`, `TEXT(5,21,"On",inv)`, `PLAIN(4)`, `BLANK(6)`, `BLANK(7)`. The cells (0,19) to (0,24) stay blank inside the title bar (no `i/n`), and no pixel of page 0 changes at a step. After `next`: `SEL(1)` (wrap). After `prev`: `SEL(5)` (wrap). (UX-81) |
| V-208 | `TRAINING`. `next` four times. `enter`. `prev`. `next`. `next`. `enter`. `menu/back` twice. Re-init, then `TRAINING` and `next` four times. `enter`, `prev`, `enter`, `menu/back` twice. Re-init, then `TRAINING`. | After the first `enter`: `EDIT(5,3)`, `TEXT(5,0,"TX Char Marker")` in normal video, `TEXT(5,21,"On",inv)`, the cell (5,18) is blank inside the band, `TEXT(5,24,">",inv)`. `prev`: nothing changes. First `next`: `TEXT(5,20,"Off",inv)`, `TEXT(5,18,"<",inv)`, the cell (5,24) is blank inside the band. Second `next`: nothing changes. `enter`: `SEL(5)`, `TEXT(5,20,"Off",inv)`. Leaving Settings: one erase of page 0 and one record write. After the first re-init: `TEXT(5,20,"Off")`, and rows 1-4 show `3`, `3`, `5`, `On`. After `prev` and `enter`: `TEXT(5,21,"On",inv)`. One more save. After the second re-init: `TEXT(5,21,"On")`. (UX-79) |
| V-209 | `MARKER(Off)`. `TX("KMRSUAPTLOWI.", words, "KMRS")`, `Show CW Code` = `On`. `KEY("K")`, `KEY("N")` with the CHAR_GAP at t. After the retry: `KEY("K")`, `KEY("M")`, `KEY("R")`, `KEY("S")`. | At 1000: the glyphs at 36, 52, 68, 84, `BAR(36)`, `STATUS()`. After K: no bar, no pixel of page 3 changes, `MARKS(7,2,"-.-")`. At t: `STATUS("Wrong: N")`, `BAR(52)`, `ITEMLINE()` with the four glyphs and `BAR(52)` only, `MARKS(7,2,"-.")`, up to t + 1199. At t + 1200: `STATUS("Try 2 of 3")`, `BAR(36)`, `BODYOFF(7,7)`. After K: no bar. After M and R: no bar, no pixel of pages 3 and 4 changes. After S: `STATUS("Correct")`, no bar. Compare V-116 (`On`): the screens at 1000 and at t + 1200 are the same for both values. (UX-80, UX-82) |
| V-210 | `MARKER(Off)`. `TX("KMRSUAPTLOWI.", words, "KMRS", "UAPT")`, setting `3`. Attempt 1: `KEY("K")`, one WORD_GAP at u. Attempt 2, after the retry: `KEY("K")`, `KEY("N")` with the CHAR_GAP at v. Attempt 3, after the retry: `KEY("KM")`, one WORD_GAP at w. | At u: `STATUS("Wrong: pause too long")`, `BAR(52)`, `BODYOFF(5,5)`. At u + 1200: `STATUS("Try 2 of 3")`, `BAR(36)`. At v: `STATUS("Wrong: N")`, `BAR(52)`. At v + 1200: `STATUS("Try 3 of 3")`, `BAR(36)`. At w: `STATUS("Wrong: pause too long")`, `BAR(68)`, `MARKS(5,56,".-.")` (the code of R). No change up to w + 2499. At w + 2500: `BODYOFF(1,7)`, header `2/<n>`. At w + 2800: item 2 `UAPT`, `BAR(36)`, `STATUS()`. (UX-80, UX-82) |
| V-211 | `MARKER(Off)`, `Show CW Code` = `On`. Run 1: `TX("KMRSUAPTLOWI.", words, "KMRS", "UAPT")`. Hold `next` from t (t >= 1000, nothing keyed). Run 2: as run 1, but `KEY("K")` before the hold. Run 3: as run 1, but `KEY("K")`, `KEYP("-.")` with the CHAR_GAP at t, and the hold from t + 100. Run 4: `TX("KM", chars, "K")`. Hold `next` from 1500. | Run 1: up to t + 799: `BAR(36)`. At t + 800: `SKIPTX`, `BAR(36)` with no pixel change of page 4, `MARKS(5,54,"-.-")` (the code of K), `BODYOFF(7,7)`. Run 2: after K, no bar. At t + 800: `SKIPTX`, `BAR(52)`, `MARKS(5,56,"--")` (M), `MARKS(7,2,"-.-")` with no change. Run 3: at t: `STATUS("Wrong: N")`, `BAR(52)`. At t + 900: `SKIPTX`, `BAR(52)`, `MARKS(5,56,"--")`, `MARKS(7,2,"-.")` with no change. Run 4: at 2300: `SKIPTX`, no bar, `MARKS(5,54,"-.-")`. In every run, the blank moment comes 2500 ms after the skip, as in V-202 and V-203. (UX-78, UX-80, UX-82) |
| V-212 | Regression. Run V-110, V-116, V-198, V-202 and V-203 once with an empty EEPROM and once with `MARKER(On)`. Run V-101, V-110 and V-199 with `MARKER(Off)`. | Every vector gives its listed result with no change. `MARKER(Off)` changes no Receiving screen and no character item in Sending. (UX-80) |
| V-213 | Run 1: `MARKER(Off)`. `TX("KMRSUAPTLOWI.", words, "KMRS", "KMRS")`. `KEY("K")`. `LONG(L)`. Open Settings, then Training. Set `TX Char Marker` to `On`. Leave Settings. Open Sending, and press `enter` on the start screen at u. `KEY("K")` after u + 1000. Run 2: `MARKER(Off)`. `TX("KMRSUAPTLOWI.", words, 10 items)`, all keyed correctly. On the end screen, `E`, then `E` at v. `KEY` the first character of the first item after v + 1000. | Run 1: at 1000, `BAR(36)`. After `KEY("K")` in the first session: no bar. At u + 1000: `BAR(36)`. After `KEY("K")` in the new session: `BAR(52)`. Run 2: the new session shows `BAR(36)` at v + 1000, and no bar after its first correct character. The mode reads the setting once at the mode start, and the end screen does not read it again. (UX-49, UX-80, UX-82) |
| V-214 | `MARKER(Off)`, `Show CW Code` = `On`. `TX("KMRSUAPTLOWI.", words, "KMRS")`. One WORD_GAP at 1500, before any element. Then DAH at a, DIT at b, DAH at c, and the CHAR_GAP of `-.-` at t. Then `KEY("M")`. | At 1000: the glyphs at 36, 52, 68, 84, `BAR(36)`, `STATUS()`, `BODYOFF(7,7)`. At 1500: no redraw and no dirty page (UX-52). At a: `MARKS(7,2,"-")`. At b: `MARKS(7,2,"-.")`. At c: `MARKS(7,2,"-.-")`. At a, b and c: `BAR(36)`, and no pixel of pages 3 and 4 changes. At t: `STATUS()`, no bar, `MARKS(7,2,"-.-")`. No pixel of page 3 changes. In page 4, only the pixels of `BAR(36)` go off. No dirty-page rule applies at t: the item-line redraw draws pages 3 and 4 again, as at every correct character with `On` (`training_spec.md` D-T72). After M: no pixel of pages 3 and 4 changes, `MARKS(7,2,"--")`. With `MARKER(On)`, the screens at 1000 and at a, b and c are the same. (UX-82) |
| V-215 | Run 1: `MARKER(Off)`, `UNL(TX)`, `Show CW Code` = `Off`. `TX("KMRSUAPTLOWI.", words, "KMRS")`. `KEY("N")` with the CHAR_GAP at t. After the retry: `KEY("N")` with the CHAR_GAP at v. After the retry: `KEY("KMRS")`. Run 2: `MARKER(Off)`, setting `3`. `TX("KMRSUAPTLOWI.", words, "KMRS")`. `KEY("N")` three times, each after the retry, the last CHAR_GAP at w. Run 3: `MARKER(Off)`. `TX("KM", chars, "K")`. | Run 1: at t: `STATUS("Wrong: N")`, `BAR(36)`, and no pixel of page 4 changes. At t + 1200: `TEXT(1,10,"Try 2")`, `BAR(36)`, `BODYOFF(7,7)`. At v: `STATUS("Wrong: N")`, `BAR(36)`. At v + 1200: `TEXT(1,10,"Try 3")`, `BAR(36)`. After K: no bar. After S: `STATUS("Correct")`, no bar. Run 2: each retry shows `STATUS("Try 2 of 3")` or `STATUS("Try 3 of 3")` and `BAR(36)`. At w: `STATUS("Wrong: N")`, `BAR(36)`, `MARKS(5,54,"-.-")` (the code of K), up to w + 2499. Run 3: at 1000: `BIG(60,"K")`, `ITEMLINE()` with no bar. (UX-80, UX-82) |

### 9.9 Free Training and Callsigns tests (section 5.21)

These tests use the probes of sections 9, 9.2 and 9.4 and the fakes of `training_spec.md` section 23.8. Free items
come from the real `callsign.c`. A test that checks the item text reads it from `training_item_text()` or from the
reference model of `training_spec.md` section 23.8.

UX-83 moves `Free Input`, `Settings` and `About` down by one row. So V-01, V-03, V-04, V-15, V-71, V-72, V-82,
V-153, V-157, V-162 and V-164 now give the new rows (`training_spec.md` AC-T67 (2)). Their other checks do not change.

Notation:

- `FTL`: power-on with an empty fake EEPROM. Press `next` twice (`MAIN(3)`), then `enter`. The Free Training list
  shows.
- `CFG`: `FTL`, then `enter`. The configuration screen shows.
- `EARN(m, i)`, `TIP(t, d)`, `LONG(X)`, `HDR(s)`, `STATUS(s)`, `BODYOFF(a, b)`, `STARTBTN`, `OKBTN`, `KEYS` and
  `PLOG`: as in sections 9.2 and 9.4. `EARN` comes before the power-on of `FTL`.
- `FTLIST`: `TITLE`, `TEXT(0,0,"Free Training",inv)`, and the cells (0,13) to (0,24) are blank inside the title bar.
  `SEL(1)`, `TEXT(1,0,"Callsigns",inv)`, the cells (1,9) to (1,24) are blank inside the band. `PLAIN(2)`,
  `TEXT(2,0,"Vary Speed")`, the cells (2,10) to (2,24) are blank. `BODYOFF(3,7)` (UX-92).
- `CROW(r, l, v, s)`: `TEXT(r,0,l)` and `TEXT(r, 23 - len(v), v)`. If `s` is true, both are inverted. Every other
  cell of row r is blank. `s` true: `SEL(r)`. `s` false: `PLAIN(r)`.
- `CFGV(m, c, f)`: `TITLE`, `TEXT(0,0,"Callsigns",inv)`, and the cells (0,9) to (0,24) are blank inside the title
  bar. `CROW(1,"Mode",m, f = MODE)`, `CROW(2,"Chars",c, f = CHARS)`, `BODYOFF(3,6)`. If `f` = `START`: `STARTBTN`.
  Else `STARTTXT`.
- `STARTTXT`: `TEXT(7,10,"Start")` in normal video. All other pixels of row 7 are off.
- `NODIGIT`: `TEXT(4,2,"No digit learned yet")` and `TEXT(5,2,"Use Full or reach L25")`, normal video. Every other
  cell of rows 4 and 5 is blank. With `NODIGIT`, `CFGV` checks `BODYOFF(3,3)` and `BODYOFF(6,6)` in place of
  `BODYOFF(3,6)`.
- `DIRTY(p, ...)`: after the step, the dirty mask holds exactly the pages `p, ...`. `DIRTY()`: no page is dirty.
- `NOIAP`: no IAP erase and no IAP write. The progress record bytes do not change.
- `MODE TX`: on the configuration screen with the focus on `Start`: `next`, `enter`, `next`, `enter`, `next`,
  `next`. The focus is on `Start` again. `CHARS FULL`: `prev`, `enter`, `next`, `enter`, `next`. The focus is on
  `Start` again. A vector that uses them adds no focus step after them.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-216 | `FTL`. Then `prev`, `next`, `next` held for 1000 ms. Then `menu/back`. | After `enter` on `Free Training`: `FTLIST`. `prev`: `FTLIST2` (a wrap). `next`: `FTLIST` (a wrap). The hold: `FTLIST2` at the press. The repeats and the long event: no change, `DIRTY()`. After `menu/back`: `MAIN(3)` with `TEXT(3,0,"Free Training",inv)` and `TEXT(3,24,">",inv)`. No EEPROM access. `FTLIST2`: section 9.10. (UX-83, UX-92) |
| V-217 | `CFG`, as the first entry of the test process. | `CFGV("RX","Learned L1",START)`: the start-up values of Mode and Chars (D-T75). The step from `FTLIST` gives `DIRTY(0,1,2,7)`. Engine phase IDLE. No player call, no keyer start, no sidetone call, no EEPROM access. Tap mode off. (UX-84, UX-91) |
| V-218 | `CFG`. `next`, `next`, `next`. Then `prev`, `prev`, `prev`. | `next`: `CFGV("RX","Learned L1",MODE)`, `DIRTY(1,7)`. `next`: `CHARS`, `DIRTY(1,2)`. `next`: `START`, `DIRTY(2,7)`. `prev`: `CHARS`, `DIRTY(2,7)`. `prev`: `MODE`, `DIRTY(1,2)`. `prev`: `START` (a wrap), `DIRTY(1,7)`. (UX-84) |
| V-219 | `CFG`. `next` (focus `Mode`). Hold `next` from t = 0 for 1000 ms. Release. Hold `prev` from t = 2000 for 1000 ms. | At 0: `CHARS`. At 400: `START`. The repeats from 480 and the long event at 800: no change, `DIRTY()`. At 2000: `CHARS`. At 2400: `MODE`. The later repeats: no change, no wrap. (UX-84, UX-13) |
| V-220 | `CFG`. `next` (focus `Mode`). `enter`. `prev`. `next`. `next`. `enter`. | After `enter`: `EDIT(1,2)`, `TEXT(1,0,"Mode")` in normal video, `TEXT(1,21,"RX",inv)`, cell (1,19) blank inside the band, `TEXT(1,24,">",inv)`, `DIRTY(1)`. `prev`: no change, `DIRTY()`. `next`: `TEXT(1,21,"TX",inv)`, `TEXT(1,19,"<",inv)`, cell (1,24) blank inside the band. Row 2 stays `Learned L1` (the TX level is index 0), `DIRTY(1)`. Second `next`: `DIRTY()`. `enter`: `CROW(1,"Mode","TX",true)`, `DIRTY(1)`. (UX-85) |
| V-221 | `EARN(RX, 30)`, TX index 0 at `TX Speed`. `CFG`. `next`, `enter`, `next`, `prev`, `menu/back`. | Before the edit: `CROW(2,"Chars","Learned L31",false)`. After `next` in edit mode: `TEXT(1,21,"TX",inv)` and `CROW(2,"Chars","Learned L1",false)` in the same frame, `DIRTY(1,2)`. After `prev`: `RX` and `Learned L31`, `DIRTY(1,2)`. After `menu/back`: `CROW(1,"Mode","RX",true)`, the configuration screen stays. No EEPROM access. (UX-85, UX-86) |
| V-222 | `CFG`. `prev` (focus `Chars`). `enter`. `next`. `next`. `prev`. `next`. `enter`. Then `MODE TX`. | After `enter`: `EDIT(2,14)` (band x 36-127), `TEXT(2,0,"Chars")` in normal video, `TEXT(2,13,"Learned L1",inv)`, cell (2,7) blank inside the band, `TEXT(2,24,">",inv)`. `next`: `TEXT(2,19,"Full",inv)`, `TEXT(2,7,"<",inv)`, cell (2,24) blank inside the band, `DIRTY(2)`. Second `next`: `DIRTY()`. `prev`: `Learned L1`. `next`, `enter`: `CROW(2,"Chars","Full",true)`. `MODE TX`: row 2 stays `Full`. The Mode step gives `DIRTY(1)`. (UX-85, UX-86) |
| V-223 | `CFG`. `MODE TX`, `CHARS FULL` (the focus is on `Start`). `menu/back`. `enter`. `LONG(menu/back)`. `enter`. | After `menu/back`: `FTLIST`. After `enter`: `CFGV("TX","Full",START)`. The long `menu/back` leaves at the press: `FTLIST`. The long event changes nothing. After `enter`: `CFGV("TX","Full",START)`. No EEPROM erase or write in the whole test. A host power-on keeps the C variables, so the reset at a power-off is device check D-59. V-217 checks the start-up values. (D-T75, UX-84) |
| V-224 | `CFG` (RX index 0). `enter`. `enter`. `next`. `enter`. `next`. `enter`. `next`, `next` (focus `Start`). `enter`. | First `enter`: `CFGV("RX","Learned L1",START)` with `NODIGIT`, `DIRTY(4,5)`. Engine phase IDLE. No player call, no keyer start. Tap mode off. Second `enter`: `DIRTY()`. `next`, edit mode start: `NODIGIT` stays. `next` (TX): `BODYOFF(4,5)`, row 2 stays `Learned L1`, `DIRTY(1,4,5)`. `enter`, focus steps, then `enter` on `Start`: `NODIGIT` again (TX index 0 blocks too). (UX-87) |
| V-225 | `CFG`. `CHARS FULL` (the focus is on `Start`). `enter` at t = 0. | At 0: `HDR("RX 32/32 Callsigns   1/20")`, `STATUS()`, `BODYOFF(2,5)`, `KEYS` of the whole set of 40 characters. Tap mode on. At 1000: the first item. One `player_start()` at 32/32 WPM with the item text. The item line shows one slot per character of the callsign (3 to 6), with the block on the first slot. The header stays `1/20`. (UX-88, D-T86) |
| V-226 | `EARN(RX, 24)`. `CFG`. `enter`. New run: `EARN(RX, 23)`. `CFG`. `enter`. | First run: `CROW(2,"Chars","Learned L25",false)` before the press. The session starts: `HDR("RX 32/32 Callsigns   1/20")`, `KEYS` of the whole set of 18 characters. Second run: `Learned L24`, then `NODIGIT`, no session. (UX-86, UX-87, D-T77) |
| V-227 | `CFG`. `MODE TX`, `CHARS FULL` (the focus is on `Start`). `enter` at t = 0. Answer items 1 to 11. New run: `TX Speed` 5 and `TX Eff. Speed` 5, the same start. New run: `RX Speed` 50, `RX Eff. Speed` 50, Mode RX, Full, answer all 20 items. | First run: `HDR("TX 20/20 Callsigns   1/20")`. The keyer starts once with the TX settings. `enter` is disabled. Row 7 is off. At item 12: `HDR("TX 20/20 Callsigns  12/20")`. Second run: `HDR("TX 5/5   Callsigns   1/20")`. Third run, item 20: `HDR("RX 50/50 Callsigns  20/20")`. (UX-88) |
| V-228 | `CFG`, `CHARS FULL` (the focus is on `Start`), `enter`. RX: answer items 1 to 17 right on the first attempt. Answer items 18 to 20 wrong once, then right. New runs: all 20 items wrong 3 times (`RX Attempts` = `3`), and all 20 right. | After the last check: `HDR("RX 32/32 Callsigns  20/20")`, `STATUS()`, `TEXT(2,7,"Score 17/20")`, `BODYOFF(3,6)`, `OKBTN`. Tap mode off. `NOIAP`. The other runs: `TEXT(2,7,"Score 0/20")` and `TEXT(2,7,"Score 20/20")`. No run shows `Not saved`, `Passed` or `Not passed`. (UX-89, D-T89, D-T90) |
| V-229 | End screen of V-228. Run 1: `prev`, `next`, `next` held for 1000 ms, `prev` held for 1000 ms, P5.5 low for 100 ms. Then `enter`. Run 2: `menu/back`. Run 3: `menu/back` held for 1000 ms. Run 4: `TIP(t, 100)`. | Run 1: the first events change nothing, `DIRTY()`. `enter`: `CFGV("RX","Full",START)`, `DIRTY(0,1,2,7)`. Engine phase IDLE. No player call after the press. Run 2: `FTLIST`. Run 3: `FTLIST` at the press. The long event changes nothing. Run 4: as `enter` in run 1. (UX-90) |
| V-230 | `CFG`, `CHARS FULL`. A long `menu/back` in each state, each in a new run. The states: the configuration screen in browse mode and in edit mode, and the start pause. Also Item (RX playing, TX keying), a `Wrong` result, the RX answer state and the TX failed result. Also the blank moment and the free end screen. After each: `enter`. | Browse mode and the end screen: `FTLIST` at the press. Edit mode: edit mode ends at the press, `FTLIST` at 800 ms. The session states: `FTLIST` at the long event. RX: `stop()` in `PLOG`, tap mode off. TX: the keyer stops once, `enter` enabled. No EEPROM access. After `enter`: `CFGV("RX","Full",START)`. No session. (D-T97, UX-84) |
| V-231 | TX free session as V-227, all items correct. P3.2 low from 100 ms before the last CHAR_GAP. Keep it low for 2 s after the end screen shows. Release. Press `enter`. Press `enter` again. | The held contact opens nothing: the end screen stays. First press: `CFGV("TX","Full",START)`, no session. Second press: a session starts, `HDR("TX 20/20 Callsigns   1/20")`. (UX-90, `training_spec.md` FT-9 and F9) |
| V-232 | `EARN(RX, 30)`, `EARN(TX, 5)`. Free sessions in both modes, with Learned and with Full. Cover all correct, all wrong and skips. Then go back to the main menu. Then `Reset Statistics` `Yes`, `OK`, and `CFG` again. | After the sessions: `MAIN(3)` with `TEXT(1,20,"L31")`, `TEXT(2,21,"L6")`. Row 3 shows no level. `NOIAP`. After the reset: `TEXT(1,21,"L1")`, `TEXT(2,21,"L1")`. The configuration screen shows the Mode and Chars of before the reset. (D-T90, D-T91, UX-83) |
| V-233 | Render every screen of section 5.21 with the longest texts: `EARN(RX, 65534)` for `Learned L65535`, the header at 50/50 WPM with `20/20`, `Score 20/20`, the message, and the `Chars` edit with `Learned L65535`. | `TEXT(2,9,"Learned L65535")`. In edit mode: `EDIT(2,14)`. `TEXT(2,0,"Chars")` in normal video uses only cells 0-4 (x 2-26), and the pixels of x 27-35 in y 16-23 are off. No string reaches past column 24. Only ASCII 0x20-0x7E. (V-32) |
| V-234 | For each mode `m` (RX, TX): `EARN(m, 23)` and `EARN(m, 24)` in two runs. `CFG` with Mode `m`, then `enter` on `Start`. New run: index 0 with `CHARS FULL`. New run: RX index 30 and TX index 0. | Index 23: `Learned L24`, `NODIGIT`. Index 24: `Learned L25`, a session starts. Full at index 0: a session starts. RX index 30 starts in RX and blocks in TX. So `L25` in `NODIGIT` is the shown level of the first index that starts. (UX-87, D-T77, `training_spec.md` AC-T64 (3)) |

### 9.10 Vary Speed tests (section 5.22)

These tests use the probes and the notation of sections 9, 9.2, 9.4 and 9.9, and the seams of `training_spec.md`
section 24.9. Item texts and item speeds come from the real engine. A test that checks them reads
`training_item_text()` and `training_item_wpm()`, or the reference model of `training_spec.md` 24.9.

The Callsigns vectors V-217 to V-234 do not change. V-216 and `FTLIST` show the second list item (UX-92).

Notation:

- `FTLIST2`: `TITLE`, `TEXT(0,0,"Free Training",inv)`, and the cells (0,13) to (0,24) are blank inside the title
  bar. `PLAIN(1)`, `TEXT(1,0,"Callsigns")`, the cells (1,9) to (1,24) are blank. `SEL(2)`,
  `TEXT(2,0,"Vary Speed",inv)`, the cells (2,10) to (2,24) are blank inside the band. `BODYOFF(3,7)`.
- `VSL`: `FTL`, then `next`. `FTLIST2` shows.
- `VCFG`: `VSL`, then `enter`. The Vary Speed screen shows.
- `VCFGV(m, c, t, l, v, f)`: `TITLE`, `TEXT(0,0,"Vary Speed",inv)`, and the cells (0,10) to (0,24) are blank inside
  the title bar. `CROW(1,"Mode",m, f = MODE)`, `CROW(2,"Chars",c, f = CHARS)`, `CROW(3,"Content Type",t, f = TYPE)`,
  `CROW(4,"Length",l, f = LENGTH)`, `CROW(5,"Vary Length",v, f = VARY)`, `BODYOFF(6,6)`. If `f` = `START`:
  `STARTBTN`. Else `STARTTXT`. With `t` = `"Callsigns"`, `l` and `v` are `"-"`.
- `DASH(r)`: `TEXT(r,22,"-")`. The pixels (x, 8r + 4) are on for x 112-115. All other pixels of x 112-116 in row r
  are off.
- `VNODIGIT`: `NODIGIT` of section 9.9 in rows 4 and 5. With `VNODIGIT`, `VCFGV` checks rows 0-3, 6 and 7 only.
- `CTEDIT(t)`: the edit field of `Content Type` (UX-95). `TEXT(3,0,"Content Type")` in normal video. The pixels x 62-65
  in y 24-31 are off. For y 25-31: (65, y) is off, and (66, y) and (127, y) are on. The pixels with y = 24 are off for
  x 66-127. This is `EDIT(3,8)`. `TEXT(3, 23 - len(t), t, inv)`. `t` = `"Random"`: the cell (3,13) is blank inside
  the band, and `TEXT(3,24,">",inv)`. `t` = `"Callsigns"`: `TEXT(3,13,"<",inv)`, and the cell (3,24) is blank inside
  the band.
- `VHDR(m, i)`: `HDR(s)`. Let `w` = `training_item_wpm()` and `e` = min(the effective speed setting of the mode, `w`).
  `s` starts with `m`, a blank and `<w>/<e>`. Blanks follow up to column 9. Then come `Vary Speed`, blanks, and
  `<i>/20` with its last character in column 24.
- Focus macros on the Vary Speed screen. Each starts and ends with the focus on `Start`:
  - `VMODE TX`: `next`, `enter`, `next`, `enter`, `prev`.
  - `VCHARS FULL`: `next`, `next`, `enter`, `next`, `enter`, `prev`, `prev`.
  - `VTYPE CS` (from `Random`): `prev`, `prev`, `prev`, `enter`, `next`, `enter`, `next`.
  - `VTYPE RANDOM` (from `Callsigns`): `prev`, `enter`, `prev`, `enter`, `next`, `next`, `next`.
  - `VLEN(n)` (with `Random`): `prev`, `prev`, `enter`, then `next` or `prev` presses up to `n`, `enter`, `next`,
    `next`.
  - `VVARY OFF` (with `Random`): `prev`, `enter`, `next`, `enter`, `next`.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-235 | `VSL`, as the first entry of the test process. Then `enter`. Then `menu/back`. Then `prev`, `enter`, `menu/back`. | After `VSL`: `FTLIST2`. After `enter`: `VCFGV("RX","Learned L1","Random","3","On",START)`, `DIRTY(0,1,2,3,4,5,7)`. Engine phase IDLE. No player call, no keyer start, no sidetone call, no EEPROM access. Tap mode off. After `menu/back`: `FTLIST2`. After `prev`: `FTLIST`. After `enter`: `CFGV("RX","Learned L1",START)`: the Callsigns screen does not change. After `menu/back`: `FTLIST`. (UX-92, UX-93, D-T106, D-T107) |
| V-236 | `VCFG`. `next` 6 times. Then `prev` 6 times. | `next`: `MODE`, `DIRTY(1,7)`. `CHARS`, `DIRTY(1,2)`. `TYPE`, `DIRTY(2,3)`. `LENGTH`, `DIRTY(3,4)`. `VARY`, `DIRTY(4,5)`. `START`, `DIRTY(5,7)`. `prev`: `VARY`, `DIRTY(5,7)`. `LENGTH`, `DIRTY(4,5)`. `TYPE`, `DIRTY(3,4)`. `CHARS`, `DIRTY(2,3)`. `MODE`, `DIRTY(1,2)`. `START` (a wrap), `DIRTY(1,7)`. Each frame is `VCFGV("RX","Learned L1","Random","3","On",f)` with the named focus. (UX-93, UX-99) |
| V-237 | `VCFG`. `next` (focus `Mode`). Hold `next` from t = 0 for 1000 ms. Release. Hold `prev` from t = 2000 for 1000 ms. | At 0: `CHARS`. At 400: `TYPE`. At 480: `LENGTH`. At 560: `VARY`. At 640: `START`. The repeats from 720 and the long event at 800: no change, `DIRTY()`. At 2000: `VARY`. At 2400: `LENGTH`. At 2480: `TYPE`. At 2560: `CHARS`. At 2640: `MODE`. The later repeats: no change, no wrap. (UX-93, UX-13) |
| V-238 | `VCFG`. `next`, `next`, `next` (focus `Content Type`). `enter`. `prev`. `next`. `next`. `enter`. `next`. `prev`. | After `enter`: `CTEDIT("Random")`, `DIRTY(3)`. `prev`: no change, `DIRTY()`. `next`: `CTEDIT("Callsigns")`, `CROW(4,"Length","-",false)`, `CROW(5,"Vary Length","-",false)`, `DASH(4)` and `DASH(5)` in the same frame, `DIRTY(3,4,5)`. Second `next`: `DIRTY()`. `enter`: `CROW(3,"Content Type","Callsigns",true)`, `DIRTY(3)`. `next`: `VCFGV("RX","Learned L1","Callsigns","-","-",START)` (the skip), `DIRTY(3,7)`. `prev`: `TYPE`, `DIRTY(3,7)`. (UX-94, UX-95, D-T109) |
| V-239 | `VCFG`. `VTYPE CS`. `next` 4 times. `prev` 4 times. Hold `next` from t = 0 for 1000 ms. Release. Hold `prev` from t = 2000 for 1000 ms. Release. Then `VTYPE RANDOM`. | `next`: `MODE`, `DIRTY(1,7)`. `CHARS`, `DIRTY(1,2)`. `TYPE`, `DIRTY(2,3)`. `START`, `DIRTY(3,7)`. `prev`: `TYPE`, `DIRTY(3,7)`. `CHARS`, `DIRTY(2,3)`. `MODE`, `DIRTY(1,2)`. `START` (a wrap), `DIRTY(1,7)`. Hold `next`: at 0 `MODE` (a press wraps), at 400 `CHARS`, at 480 `TYPE`, at 560 `START`. Later: no change, `DIRTY()`. Hold `prev`: at 2000 `TYPE`, at 2400 `CHARS`, at 2480 `MODE`. Later: no change. The focus is never on row 4 or 5: no `SEL(4)`, no `SEL(5)`. After `VTYPE RANDOM`: `VCFGV("RX","Learned L1","Random","3","On",START)`. Its `Content Type` step gives `DIRTY(3,4,5)`. (UX-93, UX-94, FT-15, `training_spec.md` M30) |
| V-240 | `VCFG`. `prev`, `prev` (focus `Length`). `enter`. `prev`. `next` 5 times. `next`. Hold `prev` from t = 0 for 1000 ms. Release. `enter`. | After `enter`: `EDIT(4,1)` (band x 101-127, y 33-39, the pixels with y = 32 off for x 101-127). `TEXT(4,0,"Length")` in normal video. `TEXT(4,22,"3",inv)`, the cell (4,20) is blank inside the band, `TEXT(4,24,">",inv)`. `DIRTY(4)`. `prev`: `DIRTY()`. The 5 `next`: `4`, `5`, `6`, `7`, `8`, each `DIRTY(4)`. At `4` to `7`: `TEXT(4,20,"<",inv)` and `TEXT(4,24,">",inv)`. At `8`: `TEXT(4,20,"<",inv)`, and the cell (4,24) is blank inside the band. Sixth `next`: `DIRTY()`. Hold: at 0 `7`, at 400 `6`, at 480 `5`, at 560 `4`, at 640 `3`, later no change. `enter`: `CROW(4,"Length","3",true)`, `DIRTY(4)`. Rows 1-3 and 5 never change. (UX-96, FT-16) |
| V-241 | `VCFG`. `prev` (focus `Vary Length`). `enter`. `next`. `next`. `prev`. `next`. `menu/back`. | After `enter`: `EDIT(5,3)` (band x 91-127, y 41-47, the pixels with y = 40 off for x 91-127). `TEXT(5,0,"Vary Length")` in normal video. `TEXT(5,21,"On",inv)`, the cell (5,18) is blank inside the band, `TEXT(5,24,">",inv)`, `DIRTY(5)`. `next`: `TEXT(5,20,"Off",inv)`, `TEXT(5,18,"<",inv)`, the cell (5,24) is blank inside the band, `DIRTY(5)`. Second `next`: `DIRTY()`. `prev`: `On`. `next`: `Off`. `menu/back`: `CROW(5,"Vary Length","Off",true)`, `DIRTY(5)`. The screen stays. No EEPROM access. (UX-96, UX-79) |
| V-242 | `EARN(RX, 14)`, TX index 0 at `TX Speed`. `VCFG`, as the first entry of the test process. `VLEN(7)`. `next` (focus `Mode`), `enter`, `next`, `prev`, `enter`, `prev`. `VTYPE CS`. `next`, `enter`, `next`, `enter`, `prev`. `VTYPE RANDOM`. | Opening: `VCFGV("RX","Learned L15","Random","4","On",START)`. Index 14 is a word level with Koch word length 4. After `VLEN(7)`: `CROW(4,"Length","7",false)`. Mode `next`: `TEXT(1,21,"TX",inv)`, `CROW(2,"Chars","Learned L1",false)` and `CROW(4,"Length","3",false)` in the same frame, `DIRTY(1,2,4)`. `prev`: `RX`, `Learned L15` and `Length` `4` (not `7`), `DIRTY(1,2,4)`. `enter`: `DIRTY(1)`. After `VTYPE CS`: rows 4 and 5 show `-`. The Mode step to TX: `Learned L1`, rows 4 and 5 stay `-`, `DIRTY(1,2)`. After `VTYPE RANDOM`: `CROW(4,"Length","3",false)`, the default of TX, and `CROW(5,"Vary Length","On",false)`. (UX-96, D-T108, FT-14, `training_spec.md` M26) |
| V-243 | Default `Length` at the first entry of a test process, Mode RX. Each line is a new run: `EARN(RX, 0)`. `EARN(RX, 2)`. `EARN(RX, 14)`. `EARN(RX, 29)` with `Max Word Length` 5, and with 8. `EARN(RX, 30)` with `Max Word Length` 8, and with 4. `EARN(RX, 31)` with `Max Word Length` 8. `EARN(RX, 61)` with `Max Word Length` 8. `EARN(RX, 65534)` with `Max Word Length` 8, and with 4. New run: `EARN(TX, 20)`, `EARN(RX, 0)`, `VCFG`, `VMODE TX`. | `CROW(4,"Length",l,false)`. Index 0: `l` = `3` (a character level with no word level below it). Index 2: `3` (word length 2, the floor of 3). Index 14: `4`. Index 29: `5`, and `6` with 8. Index 30 (a character level, length level 29): `6` with 8, and `4` with 4. Index 31 (a character level, two steps down to 29): `6`. Index 61 (a character level, length level 59, word length 11): `8`. Index 65534: `8`, and `4` with 4. `Chars` shows `Learned L1`, `L3`, `L15`, `L30`, `L31`, `L32`, `L62` and `L65535`. Last run: `3` at the opening, `5` after `VMODE TX`. (FT-14, D-T108, D-T155, `training_spec.md` AC-T88, M27, M53, M55, M56) |
| V-244 | `VCFG`. `VMODE TX`, `VCHARS FULL`, `VLEN(6)`, `VVARY OFF`. `menu/back`. `enter`. `menu/back`. `prev`. `enter`. `MODE TX` (Callsigns). `menu/back`. `next`. `enter`. `VTYPE CS`. `menu/back`. `enter`. | First `menu/back`: `FTLIST2`. `enter`: `VCFGV("TX","Full","Random","6","Off",START)`. `menu/back`: `FTLIST2`. `prev`: `FTLIST`. `enter`: `CFGV("RX","Learned L1",START)`. After `MODE TX` and `menu/back`: `FTLIST`. `next`, `enter`: `VCFGV("TX","Full","Random","6","Off",START)`: the Callsigns step changed no Vary Speed value. Last `enter`: `VCFGV("TX","Full","Callsigns","-","-",START)`. No EEPROM erase or write. D-64 checks the reset at a power-off. (D-T107, FT-13, `training_spec.md` M29) |
| V-245 | Each run starts in a new test process. `VCFG` (RX index 0). `VTYPE CS`. `enter`. `enter`. `prev`. `enter`. `prev`. `enter`. `next`, `next`, `next`. `enter`. Run 2: `VCFG`, `VTYPE CS`, `enter`. `next`, `enter`, `next`. `enter`, `prev`, `enter`. Run 3: `VCFG`, `VTYPE CS`, `enter`. `next`, `next`, `enter`, `next`. `enter`, `prev`, `prev`, `enter`. | First `enter`: rows 0-3 as `VCFGV("RX","Learned L1","Callsigns","-","-",START)`, `VNODIGIT`, `STARTBTN`, `DIRTY(4,5)`. Engine phase IDLE. No player call, no keyer start. Tap mode off. Second `enter`: `DIRTY()`. `prev`: focus `TYPE`, `VNODIGIT` stays, `DIRTY(3,7)`. `enter`: `CTEDIT("Callsigns")`, `VNODIGIT` stays, `DIRTY(3)`. `prev`: `CTEDIT("Random")`, `CROW(4,"Length","3",false)`, `CROW(5,"Vary Length","On",false)`, `DIRTY(3,4,5)`. `enter`: `DIRTY(3)`. The `enter` on `Start`: a session starts (`Random` never blocks). `VHDR("RX",1)`, `KEYS("K","M","","")`. Tap mode on. Run 2: the Mode step to TX: rows 4 and 5 show `-` again, row 2 stays `Learned L1`, `DIRTY(1,4,5)`. The `enter` on `Start`: `VNODIGIT`, `DIRTY(4,5)` (TX index 0 blocks too). Run 3: the `Chars` step to `Full`: rows 4 and 5 show `-`, `DIRTY(2,4,5)`. The `enter` on `Start`: a session with callsign items starts, `VHDR("RX",1)`, `KEYS` of the whole set of 40 characters. (UX-97, D-T112, FT-16, FT-17, `training_spec.md` F13, M25) |
| V-246 | Each run starts in a new test process. For each mode `m` (RX, TX): `EARN(m, 23)` and `EARN(m, 24)` in two runs. `VCFG`, Mode `m`, `VTYPE CS`, then `enter` on `Start`. New run: `EARN(m, 23)` with `Random`, `enter`. | Index 23: `Learned L24`, `VNODIGIT`. Index 24: `Learned L25`, a session starts. Index 23 with `Random`: a session starts. So `L25` in `NODIGIT` holds for Vary Speed too. (UX-97, D-T112) |
| V-247 | `RX Speed` 5, `RX Eff. Speed` 5. `VCFG`, `VCHARS FULL`. `enter` at t = 0. Answer the 20 items, 17 right on the first attempt. | At 0: `HDR("RX 5/5   Vary Speed  1/20")`, `STATUS()`, `BODYOFF(2,4)`, `SPEEDBAND(5,5,5)` (section 9.11, UX-103), `KEYS` of the whole set of 40 characters. Tap mode on. At 1000: the first item, one `player_start()` at 5 WPM and 5 WPM, 3 slots (`Length` 3). Item 12: `HDR("RX 5/5   Vary Speed 12/20")`. After the last check: `HDR("RX 5/5   Vary Speed 20/20")`, `STATUS()`, `TEXT(2,7,"Score 17/20")`, `BODYOFF(3,6)`, `OKBTN`. No `Not saved`, `Passed` or `Not passed`. Tap mode off. `NOIAP`. (UX-98, UX-100, D-T113, `training_spec.md` F10) |
| V-248 | `RX Speed` 50, `RX Eff. Speed` 10. `VCFG`, `VCHARS FULL`. `enter` at t = 0. Item 1: one wrong answer, then a long `enter` (replay) in the retry, then the right answer. Items 2 to 20: right. | From 0 to the end of the `Correct` result of item 1: `VHDR("RX",1)` and `VBAND("RX")` (section 9.11), and pages 0 and 5 do not change. `e` = 10 for `w` > 10, and `e` = `w` for `w` <= 10. Every `player_start()` of item 1 (the item, the retry, the replay) gets the same `w` and the effective speed 10. At the RESULT to GAP step: `VHDR("RX",2)` in the same frame as `BODYOFF(1,4)` and `VBAND("RX")` with the pair of item 2 (UX-103). The same for each item. Every `w` is in 5..50 and equals the reference model for the seed. (UX-98, D-T114, D-T115, D-T120, `training_spec.md` F11, M20, M21) |
| V-249 | `TX Speed` 20, `TX Eff. Speed` 20. `VCFG`, `VMODE TX`, `VCHARS FULL`. `enter` at t = 0. Key item 1 wrong once, then right. Key items 2 and 3 right. | At 0: `VHDR("TX",1)` with `e` = `w`, and `VBAND("TX")` (section 9.11). One `keyer_start()` with the `w` of item 1 and 20. The retry gives no `keyer_start()`, and page 0 does not change. At the GAP before item 2: `VHDR("TX",2)`, `VBAND("TX")` of item 2 and one `keyer_start()` with the `w` of item 2 in the same poll. The same before item 3. `enter` is disabled. Row 7 is off. (UX-98, D-T116, `training_spec.md` M22) |
| V-250 | `RX Speed` 50, `RX Eff. Speed` 50. A seed for which the reference model gives 50 WPM to item 20. `VCFG`, `VCHARS FULL`, `VLEN(8)`, `VVARY OFF`. `enter`. Answer all 20 items right. | Each item line has 8 slots at the x of section 5.11.2 (n = 8). At item 20: `HDR("RX 50/50 Vary Speed 20/20")`: 25 cells, and the cell (0,19) is blank inside the title bar. The end screen: the same header, `STATUS()`, `TEXT(2,7,"Score 20/20")`, `BODYOFF(3,6)`, `OKBTN`. `NOIAP`. (UX-98, UX-100) |
| V-251 | End screen of V-250 (`Length` 8, `Vary Length` `Off`). Run 1: `prev`, `next`, `next` held for 1000 ms, `prev` held for 1000 ms, P5.5 low for 100 ms. Then `enter`. Run 2: `menu/back`. Run 3: `menu/back` held for 1000 ms. Run 4: `TIP(t, 100)`. | Run 1: the first events change nothing, `DIRTY()`. `enter`: `VCFGV("RX","Full","Random","8","Off",START)`, `DIRTY(0,1,2,3,4,5,7)`. The RX default is 3, but `Length` keeps 8 (FT-18). Engine phase IDLE. No player call after the press. Run 2: `FTLIST2`. Run 3: `FTLIST2` at the press. The long event changes nothing. Run 4: as `enter` in run 1. (UX-100, D-T117) |
| V-252 | `VCFG`, `VCHARS FULL`. A long `menu/back` in each state, each in a new run. The states: browse mode and the edit mode of `Content Type`. The start pause and Item (RX playing, TX keying). A `Wrong` result, the RX answer state and the TX failed result. The blank moment and the free end screen. After each: `enter`. | Browse mode and the end screen: `FTLIST2` at the press. Edit mode: edit mode ends at the press, `FTLIST2` at 800 ms. The session states: `FTLIST2` at the long event. RX: `stop()` in `PLOG`, tap mode off. TX: the keyer stops once, `enter` enabled. No EEPROM access. After `enter`: `VCFGV("RX","Full","Random","3","On",START)`. No session. (D-T117, UX-93, `training_spec.md` F14) |
| V-253 | `RX Speed` 50, `RX Eff. Speed` 50. A Vary Speed RX session to item 3, then a long `menu/back`. `prev`, `enter` (Callsigns), `CHARS FULL`, `enter`. Answer 2 items. Then a long `menu/back`, `menu/back`, `menu/back`, and `enter` on `Receiving`. | Callsigns: `HDR("RX 50/50 Callsigns   1/20")`. Each `player_start()` at 50 and 50 WPM. Receiving: the start screen with `HDR("RX 50/50 L1          1/50")`. (D-T118, D-T125, `training_spec.md` F15, M32) |
| V-254 | Render every screen of section 5.22 with the longest texts. `EARN(RX, 65534)` gives `Learned L65535`: render it in browse mode and in the `Chars` edit. Also render `CTEDIT("Callsigns")`, the `Length` edit at `8`, the `Vary Length` edit at `Off`, `VNODIGIT` and the header of V-250. | `TEXT(2,9,"Learned L65535")`. In the `Chars` edit: `EDIT(2,14)`, and the pixels x 27-35 in y 16-23 are off. In `CTEDIT("Callsigns")`: the label uses cells 0-11 only, and the pixels x 62-65 in y 24-31 are off. No string reaches past column 24. Only ASCII 0x20-0x7E. (V-32, UX-95) |

### 9.11 Speed band tests (section 5.22.9)

These tests use the probes and the notation of sections 9, 9.4, 9.9 and 9.10. Item texts and item speeds come from
the real engine. A test that needs a given item speed picks a seed with the reference model of `training_spec.md`
24.9, as V-250 does. The V-vectors and the dirty pages are binding for T23 and Q14 (`training_spec.md` 26.3).

Notation:

- `SPEEDBAND(r, w, e)`: the speed band of section 5.22.9.2 in row r. Let `t` = `<w>/<e> WPM`, `n` = len(`t`) and
  `c` = floor((25 - n) / 2). Let `x0` = 5c - 3 and `x1` = 5c + 5n + 6. Then all of these hold:
  - `TEXT(r, c, t, inv)` for the pixel rows 8r + 1 to 8r + 7.
  - The pixels (x0, y) and (x1, y) are on for y = 8r + 1 to 8r + 7.
  - The pixels (x0 - 1, 8r + 4) and (x1 + 1, 8r + 4) are off.
  - The pixels with y = 8r are off for x0 to x1.
  - All other pixels of row r outside x0 to x1 are off.
  - Values: n = 7 gives c = 9, x 42-86. n = 8 gives c = 8, x 37-86. n = 9 gives c = 8, x 37-91.
- `VBAND(m)`: `SPEEDBAND(5, w, e)` for `m` = `"RX"` and `SPEEDBAND(6, w, e)` for `m` = `"TX"`. `w` and `e` are the
  numbers of `VHDR` in the same frame. So the band text is the speed field of the header, a space and `WPM`.
- `NOBAND(m)`: `BODYOFF(5,5)` for `"RX"` and `BODYOFF(6,6)` for `"TX"`.
- `VRX(s, f)`: `RX Speed` s, `RX Eff. Speed` f, `VCFG`, `VCHARS FULL`, then `enter` on `Start` at t = 0.
- `VTX(s, f)`: `TX Speed` s, `TX Eff. Speed` f, `VCFG`, `VMODE TX`, `VCHARS FULL`, then `enter` on `Start` at t = 0.
- `BANDSAME`: the band row has the same bytes as in the frame before the event.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-255 | `VRX(50, 10)`, `RX Attempts` 3, `VLEN(4)`, `VVARY OFF` before `Start`. A narrowing tap and a pick in item 1. Then a wrong answer. After the retry, a long `enter`. Then two more wrong answers (the answer state). A long `enter` there. Then `E` at w. | At 0: `VHDR("RX",1)`, `VBAND("RX")`, `STATUS()`, `BODYOFF(2,4)`, `KEYS` of the whole set, `DIRTY(0,1,2,3,4,5,6,7)`. At 1000: the slots and the block, `BANDSAME`, `DIRTY(3,4,7)`. Narrowing tap: `DIRTY(7)`. Pick: `DIRTY(3,4,7)`. Wrong answer: `STATUS("Wrong")`, `BANDSAME`, `DIRTY(1,3,4,7)`. Retry moment: `STATUS("Try 2 of 3")`, `BANDSAME`, `DIRTY(1,3,4,7)`. Long `enter`: replay, `DIRTY()`. Third wrong answer: `STATUS("Wrong. The answer is:")`, `KEYS("","","","Next")`, `BANDSAME`, `DIRTY(1,3,4,7)`. Long `enter`: `DIRTY()`. At w: `VHDR("RX",2)`, `VBAND("RX")` with the pair of item 2, `STATUS()`, `BODYOFF(1,4)`, top labels, `DIRTY(0,1,3,4,5,7)`. From 0 to w, every frame has the band of item 1, equal to the header pair. (UX-101, UX-103, UX-105) |
| V-256 | `VRX(40, 40)`, `RX Attempts` `Unlimited`. Item 1: four wrong answers, then a long `next` in Item. `E`. Item 2: one wrong answer, then a long `next` in the `Wrong` result. `E`. | Item 1: `STATUS("Try 5")` after the fourth retry. The skip: `STATUS("Skipped. The answer is:")`, `KEYS("","","","Next")`, `DIRTY(1,3,4,7)`. From the first frame of item 1 to the `E` tap, the band does not change and page 5 is never dirty. The `E` tap: page 5 dirty, the band of item 2. Item 2: the same rule. The band text equals the header pair in every frame. (UX-103, UX-105) |
| V-257 | Run 1: `VRX(50, 50)`, a seed that gives 50 WPM to item 20, as V-250. Items 1-19 right. Item 20: three wrong answers, then `E`. Run 2: the same seed. All 20 items right. | Run 1: the answer state of item 20 has `KEYS("","","","Finish")` and `SPEEDBAND(5,50,50)`: `TEXT(5,8,"50/50 WPM",inv)`, band x 37-91. At `E`: the free end screen of V-250 with `TEXT(2,7,"Score 19/20")`, `BODYOFF(3,6)`, `OKBTN`. Row 5 is all off. `DIRTY(0,1,2,3,4,5,6,7)`. Run 2: the end screen comes after the last `Correct`, row 5 is all off, and page 5 is dirty. The end screen equals the end screen of V-250 bit for bit. (UX-103, UX-100, C-22) |
| V-258 | Run 1: `VTX(40, 10)`, `TX Attempts` 3, `Show CW Code` `On`, `TX Char Marker` `On`, `VLEN(4)`, `VVARY OFF`. A DIT in the start pause. Item 1: one correct character, then a wrong character (attempt 1). After the retry: one correct character, then a pause too long (attempt 2). After the retry: a wrong character at the first position (attempt 3). Run 2: `VTX(20, 20)`, `Show CW Code` `On`. In Item, key 14 elements of one character. One OVERFLOW event. | Run 1. At 0: `VHDR("TX",1)`, `VBAND("TX")`, `STATUS()`, `BODYOFF(1,5)`, `BODYOFF(7,7)`, `DIRTY(0,1,2,3,4,5,6,7)`. The DIT in the start pause: dropped, `DIRTY()`. At 1000: the item and `BAR` under the first character, `DIRTY(3,4)`. First element: `DIRTY(7)`. Correct character: `DIRTY(3,4)`. Wrong character: `STATUS("Wrong: <text>")`, `DIRTY(1,3,4)`. Retry moment: `STATUS("Try 2 of 3")`, `BODYOFF(7,7)`, `DIRTY(1,3,4,7)`. Pause too long: `STATUS("Wrong: pause too long")`, `DIRTY(1,3,4)`. Third wrong attempt: `CODE` of the expected character in row 5, `DIRTY(1,3,4,5)`. At the GAP 2500 ms later: `VHDR("TX",2)`, `VBAND("TX")` of item 2, `BODYOFF(1,5)`, `BODYOFF(7,7)`, `DIRTY(0,1,3,4,5,6,7)`, one `keyer_start()` with the `w` of item 2. In every frame of item 1, `BANDSAME` and the band equals the header pair. Run 2: the marks stop at 12 (`TX_CODE_MAX_MARKS`). No keyer event writes row 6: page 6 is never dirty between two GAP steps. (UX-101, UX-103, UX-105) |
| V-259 | The rule of UX-104 in each case. Checked values: `Show CW Code` `On` or `Off`, `TX Char Marker` `On` or `Off`, `TX Attempts` `3` or `Unlimited`. Each of the 8 combinations is a new run of `VTX(30, 30)` with `VLEN(4)` and `VVARY OFF`. Each case uses its own item. Case (a): the third wrong attempt is a wrong character at the third position (`3` only). Case (b): the third wrong attempt is a pause too long after two correct characters (`3` only). Case (c): a long `next` in Item before a correct character. Case (d): a long `next` in Item after two correct characters. Case (e): a long `next` in a `Wrong: <character>` result. Case (f): a long `next` in a `Wrong: pause too long` result. Reference frame: the same item and actions under the rules of sections 5.13.5, 5.14 and 5.20.4, without the band. | In each case and each combination: row 5 shows `CODE` of the reference character of section 5.14 or 5.20.4, at the centered x of section 5.13.3. Rows 1-5 and 7 equal the reference frame. Row 6 is `VBAND("TX")` with `BANDSAME`. The step gives `DIRTY(1,3,4,5)`: page 6 stays clean. Row 7 follows `Show CW Code`. The bar follows `TX Char Marker` (section 5.13.5). After `TRAINING_FAILED_MS` (2500 ms): `BODYOFF(5,5)`, page 6 dirty, the band of the next item. (UX-104, AC-T83) |
| V-260 | Pair equality and the text widths. Each line is a new run, in RX and in TX: (1) speed 5, eff. speed 5. (2) speed 23, eff. speed 23, a seed with `w` = 23 for item 1. (3) speed 50, eff. speed 10, a seed with `w` = 50 for item 1. (4) speed 50, eff. speed 50, a seed with `w` = 50 for item 1. (5) speed 23, eff. speed 5, a seed with `w` = 23 for item 1. | (1) Every item: `SPEEDBAND(r,5,5)`, `TEXT(r,9,"5/5 WPM",inv)`, band x 42-86. (2) Item 1: `TEXT(r,8,"23/23 WPM",inv)`, band x 37-91. (3) Item 1: `TEXT(r,8,"50/10 WPM",inv)`, band x 37-91. (4) Item 1: `TEXT(r,8,"50/50 WPM",inv)`, band x 37-91. (5) Item 1: `TEXT(r,8,"23/5 WPM",inv)`, band x 37-86. In every run and every frame, the band text equals the header speed field followed by ` WPM`. `r` = 5 in RX and 6 in TX. Only ASCII 0x20-0x7E. (UX-102, D-T139) |
| V-261 | Width change and the same pair. In RX and in TX: speed 10, eff. speed 10. Pick a seed with these item speeds in the reference model: `w` = 10 for item 1, and a `w` below 10 for item 2. Two items k and k + 1 in a row have the same `w`. | GAP before item 2: `SPEEDBAND(r,w,w)` with n = 7: the pixels x 37-41 and x 87-91 of row r are off. No pixel of the 9-cell band stays. GAP before item k + 1: the band row has the same bytes as before, and the band page is dirty (UX-105, the same-pair rule). (UX-101, UX-105) |
| V-262 | Koch and Callsigns sessions draw no band. Runs: the Koch Receiving setup of V-90, the Koch Sending setup of V-110, a Callsigns RX session and a Callsigns TX session (section 9.9). In each run: Item, a wrong result, a retry, the answer state or the failed result, a skip, the blank moment and the end screen. | Every frame: `NOBAND` of the mode. RX row 5 and TX row 6 stay off in every state. The frames and the dirty pages are bit-identical to the baseline goldens. The Vary Speed configuration screen and the free end screen also stay bit-identical. (D-T137, AC-T84) |
| V-263 | Whole-screen render, for RX and TX in a Vary Speed session. States: the start pause, Item, a `Wrong` result, the retry, the RX answer state, the TX failed result, the skip result, the blank moment. In each state, clear the framebuffer and call the render of the mode. | The frame after the render equals the frame after the step, the band page included. Two exceptions come from the baseline, not from the band (`training_spec.md` D-T154): pages 3 and 4 in the RX blank moment (the render draws the last answer), and row 7 in TX with `Show CW Code` `On` (the render draws no keyed marks). The session start through `free_training.c` gives the same frame as V-255 and V-258 at 0. (C-16, C-21) |
| V-264 | Ranges of the band. Render the band for every possible pair, `w` 5 to 50 and `e` 5 to `w`, in rows 5 and 6. | Each band uses only x 37-91 and only its own row. No pixel at x 0, 1 or 127. Each text has 7 to 9 cells and no cut. RX row 5 never writes y 55 (the key bars). (UX-101, UX-102) |

Updated vectors of section 9.10 (UX-103): V-247, V-248 and V-249 now show the band. Their changes are in their rows.
V-252 does not change: `FTLIST2` checks `BODYOFF(3,7)`, so the band is gone after the leave.

### 9.12 Default `Length` tests (section 5.22.2, U-59)

These tests use the probes and the notation of sections 9, 9.4, 9.9 and 9.10. The rule is `training_spec.md` D-T155
(user decision 2026-11-13). V-243 has more first-opening values. The vectors and the dirty pages are binding for T24
and Q15 (`training_spec.md` 27.5).

The other vectors of sections 9.10 and 9.11 do not change. Except V-243, they check `Length` only at index 0 and 14,
and at no character level from index 15 to 61. V-246 opens index 24, a character level, but with Content Type
`Callsigns`, so `Length` shows `-` there. V-242 keeps its values: index 14 and index 0 do not change.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-265 | The user report (`training_spec.md` AC-T89 (1) and (2)). `Max Word Length` 8. Each run starts in a new test process. Run 1: `EARN(RX, 29)`, TX index 30 at `TX Speed`. `VCFG`. `next` (focus `Mode`), `enter`, `next`, `prev`, `enter`, `prev`. Run 2: `EARN(RX, 0)`, TX index 30 at `TX Speed`. The same steps. | Run 1. Opening: `VCFGV("RX","Learned L30","Random","6","On",START)`. Mode `next`: `TEXT(1,21,"TX",inv)`, `CROW(2,"Chars","Learned L31",false)` and `CROW(4,"Length","6",false)` in the same frame, `DIRTY(1,2)`. Index 30 is a character level. Its length level is 29, with word length 6. Row 4 keeps its bytes, so page 4 stays clean. `prev`: `TEXT(1,21,"RX",inv)`, `Learned L30` and `Length` `6`, `DIRTY(1,2)`. `enter`: `DIRTY(1)`. Run 2. Opening: `VCFGV("RX","Learned L1","Random","3","On",START)`. Mode `next`: `TX`, `Learned L31` and `Length` `6` in the same frame, `DIRTY(1,2,4)`. `prev`: `RX`, `Learned L1` and `Length` `3`, `DIRTY(1,2,4)`. `enter`: `DIRTY(1)`. The D-T108 rule gives `3` at index 30, so a firmware with that rule fails both runs. (UX-96, D-T155, D-T156, `training_spec.md` AC-T89) |

### 9.13 Portable callsign tests (section 5.23)

These tests use the probes and the notation of sections 9, 9.4, 9.9, 9.10 and 9.11, and the seams of
`training_spec.md` D-T177. Items come from the real generator. A test that needs an item of a given length or form
picks a seed with the reference model of `training_spec.md` 28.3. It can also set the item through the session seam. The
vectors and the dirty pages are binding for T25 and Q16 (`training_spec.md` 28.9).

Notation:

- `SLOTX(n, k)`: the x of slot k of an item of n characters (section 5.23.1, UX-106). n = 1 to 8: section 5.11.2.
- `LINE(s)`: for each character k of the item `s` of n characters: `BIG(SLOTX(n, k), s[k])`.
- `CFGP(m, c, p, f)`: `TITLE`, `TEXT(0,0,"Callsigns",inv)`, and the cells (0,9) to (0,24) are blank inside the title
  bar. `CROW(1,"Mode",m, f = MODE)`, `CROW(2,"Chars",c, f = CHARS)`, `CROW(3,"Portable",p, f = PORT)`,
  `BODYOFF(4,6)`. If `f` = `START`: `STARTBTN`. Else `STARTTXT`. With `NODIGIT` or `NOSLASH`, `CFGP` checks
  `BODYOFF(6,6)` in place of `BODYOFF(4,6)`.
- `CFGV(m, c, f)` of section 9.9 is now `CFGP(m, c, "Off", f)`.
- `VCFGP(m, c, t, l, v, p, f)`: `VCFGV` of section 9.10, with `CROW(6,"Portable",p, f = PORT)` in place of
  `BODYOFF(6,6)`. With `t` = `"Random"`, `p` is `"-"` and `DASH(6)` holds. `VCFGV(m, c, t, l, v, f)` of section 9.10
  is now `VCFGP` with `p` = `"-"` for `"Random"` and `p` = `"Off"` for `"Callsigns"`. With `VNODIGIT` or `VNOSLASH`,
  `VCFGP` checks rows 0-3, 6 and 7 only.
- `NOSLASH`: `TEXT(4,2,"No slash learned yet")` and `TEXT(5,2,"Use Full or reach L34")`, normal video. Every other
  cell of rows 4 and 5 is blank. `VNOSLASH`: `NOSLASH` on the Vary Speed screen.
- `PORT ON` on the Callsigns screen, from the focus on `Start`: `prev`, `enter`, `next`, `enter`, `next`. The focus is
  on `Start` again. `PORT OFF`: `prev`, `enter`, `prev`, `enter`, `next`. `VPORT ON` and `VPORT OFF`: the same keys on
  the Vary Speed screen with Content Type `Callsigns`.
- Changed macros (the `Portable` place):
  - `MODE TX`: `next`, `enter`, `next`, `enter`, `prev`.
  - `CHARS FULL`: `prev`, `prev`, `enter`, `next`, `enter`, `next`, `next`.
  - `VTYPE CS` (from `Random`): `prev`, `prev`, `prev`, `enter`, `next`, `enter`, `next`, `next`.
  - `VTYPE RANDOM` (from `Callsigns`): `prev`, `prev`, `enter`, `prev`, `enter`, `next`, `next`, `next`.
  - Each starts and ends with the focus on `Start`, as before.
- `PRX(n)` and `PTX(n)`: `CFG`, `CHARS FULL`, `PORT ON` (and `MODE TX` for `PTX`), then `enter` on `Start` at t = 0,
  with a seed that gives an item of n characters to item 1.

| ID | Setup / action | Expected result |
| --- | --- | --- |
| V-266 | Item line x for every length. Render two states for items of n = 1 to 14 characters: the RX Item state with no pick, and the TX Item state with the bar under the first character. Use the session seam. The items are `K`, `KM` and so on up to 8 characters, then portable callsigns of 9 to 14 characters. | n = 1 to 8: the frames are bit-identical to the baseline goldens of commit `c070856` (section 5.11.2). n = 9 to 14: `LINE(s)`, and in RX `BLOCK(SLOTX(n,0))` and `BAR(SLOTX(n,k))` for k = 1 to n - 1, `ITEMLINE()`. The x lists of section 5.23.1. In TX `BAR(SLOTX(n,0))` only. For every n: the pixels x 0, 1 and 127 are off in y 24-39. (UX-106, D-T171, `training_spec.md` AC-T98, M65, M66) |
| V-267 | Marks and edge glyphs. n = 10 and n = 14: an item with `T` as its last character, and an item with `/` next to `T`. RX before the first pick, and the RX answer state of the same item. | n = 14: two neighbor bars have 2 blank px between them. So for each slot k below 13, the pixels (SLOTX(14,k) + 7, y) and (SLOTX(14,k) + 8, y) are off for y 38-39. The `T` at the last slot has ink at x 126, and no pixel at x 127 is on. The answer state: `LINE(s)` at the item slots, no block, no bar, `STATUS("Wrong. The answer is:")`, `KEYS("","","","Next")`. n = 10: the same with SLOTX(10,k), 6 blank px between two bars. (UX-106) |
| V-268 | `PRX(9)`, `PRX(11)`, `PRX(14)`, each a new run, `RX Attempts` 3. Pick the first 4 characters right. Then answer the rest wrong. Retry. Answer wrong twice more. | After 4 picks: `LINE` of the 4 characters, `BLOCK(SLOTX(n,4))`, `BAR` at slots 5 to n - 1, `DIRTY(3,4,7)` per pick (as today). The check: `STATUS("Wrong")`, `DIRTY(1,3,4,7)`. The retry: `STATUS("Try 2 of 3")`, the block on slot 0, bars on slots 1 to n - 1. The answer state: `LINE(item)` at the item slots, `KEYS("","","","Next")`. Each `player_start()` gets the whole item of n characters. (UX-106, C-24) |
| V-269 | `PTX(9)`, `PTX(11)`, `PTX(14)`, each a new run, `TX Attempts` 3, `TX Char Marker` `On`. Key 3 characters right, then a wrong character. Retry: key 5 characters right, then a pause too long. New runs with `TX Char Marker` `Off`. | `On`: `BAR(SLOTX(n,0))` at the item start, then `BAR(SLOTX(n,3))` after 3 right characters. The wrong character: `STATUS("Wrong: <text>")`, `BAR(SLOTX(n,3))`, `DIRTY(1,3,4)`. The retry: `BAR(SLOTX(n,0))`. The pause: `STATUS("Wrong: pause too long")`, `BAR(SLOTX(n,5))`. `Off`: the bar under slot 0 until the first right character, then no bar, then `BAR(SLOTX(n,3))` at the wrong result (UX-82). (UX-106, UX-110) |
| V-270 | `CFG`, as the first entry of the test process. Then `next` 4 times, then `prev` 4 times. | Opening: `CFGP("RX","Learned L1","Off",START)`, `DIRTY(0,1,2,3,7)`. `next`: `MODE`, `DIRTY(1,7)`. `CHARS`, `DIRTY(1,2)`. `PORT`, `DIRTY(2,3)`. `START`, `DIRTY(3,7)`. `prev`: `PORT`, `DIRTY(3,7)`. `CHARS`, `DIRTY(2,3)`. `MODE`, `DIRTY(1,2)`. `START` (a wrap), `DIRTY(1,7)`. (UX-107, UX-111, D-T166) |
| V-271 | `CFG`. `prev` (focus `Portable`). `enter`. `prev`. `next`. `next`. `prev`. `next`. `menu/back`. Then `enter`, `prev`, `enter`. | After `enter`: `EDIT(3,3)`. The band is x 91-127, y 25-31, and the pixels with y = 24 are off for x 91-127. `TEXT(3,0,"Portable")` in normal video, `TEXT(3,20,"Off",inv)`, the cell (3,18) blank inside the band, `TEXT(3,24,">",inv)`, `DIRTY(3)`. `prev`: `DIRTY()`. `next`: `TEXT(3,21,"On",inv)`, `TEXT(3,18,"<",inv)`, the cell (3,24) blank inside the band, `DIRTY(3)`. Second `next`: `DIRTY()`. `prev`: `Off`. `next`: `On`. `menu/back`: `CROW(3,"Portable","On",true)`, `DIRTY(3)`, the screen stays. `enter`, `prev`, `enter`: `CROW(3,"Portable","Off",true)`. Rows 1, 2 and 4-7 never change. No EEPROM access. (UX-107) |
| V-272 | `CFG`. `PORT ON`, `CHARS FULL`. `enter` on `Start`: a session. Answer the 20 items. `enter` on the end screen. `menu/back`. `next`, `enter` (Vary Speed), `VTYPE CS`. `menu/back`, `prev`, `enter`. `LONG(menu/back)`, `enter`. | After `enter` on the end screen: `CFGP("RX","Full","On",START)`, `DIRTY(0,1,2,3,7)`. The Vary Speed screen: `VCFGP("RX","Learned L1","Callsigns","-","-","Off",START)`: its own value. Back on Callsigns, and after the long `menu/back` and `enter`: `CFGP("RX","Full","On",START)`. No EEPROM erase or write. D-70 checks the power-off. (UX-107, D-T172, `training_spec.md` F43, M69) |
| V-273 | `VCFG`, as the first entry of the test process. `next` 6 times. Then `VTYPE CS`, `next` 5 times, `prev` 5 times. Hold `next` from t = 0 for 1000 ms. Release. Hold `prev` from t = 2000 for 1000 ms. | Opening: `VCFGP("RX","Learned L1","Random","3","On","-",START)`, `DASH(6)`, `DIRTY(0,1,2,3,4,5,6,7)`. The 6 `next`: as V-236, the focus never on row 6, no `SEL(6)`. After `VTYPE CS`: `VCFGP(...,"Callsigns","-","-","Off",START)`. `next`: `MODE` (1,7), `CHARS` (1,2), `TYPE` (2,3), `PORT` (3,6), `START` (6,7). `prev`: `PORT` (6,7), `TYPE` (3,6), `CHARS` (2,3), `MODE` (1,2), `START` (1,7). Hold `next`: at 0 `MODE`, at 400 `CHARS`, at 480 `TYPE`, at 560 `PORT`, at 640 `START`, later no change. Hold `prev`: at 2000 `PORT`, at 2400 `TYPE`, at 2480 `CHARS`, at 2560 `MODE`, later no change. (UX-108, UX-111) |
| V-274 | `VCFG`. `VTYPE CS`, `VPORT ON`. Then `prev`, `prev` (focus `Content Type`), `enter`, `prev`, `next`, `enter`. Then `next` (focus `Portable`), `enter`, `prev`, `enter`. | After `VPORT ON`: `CROW(6,"Portable","On",false)`. The `Content Type` step to `Random`: `CTEDIT("Random")`, `CROW(4,"Length","3",false)`, `CROW(5,"Vary Length","On",false)`, `CROW(6,"Portable","-",false)`, `DASH(6)` in the same frame, `DIRTY(3,4,5,6)`. Back to `Callsigns`: `CROW(6,"Portable","On",false)`, rows 4 and 5 show `-`, `DIRTY(3,4,5,6)`. The `Portable` edit: `EDIT(6,3)` (band x 91-127, y 49-55, the pixels with y = 48 off for x 91-127), `TEXT(6,21,"On",inv)`, `TEXT(6,18,"<",inv)`. `prev`: `TEXT(6,20,"Off",inv)`, `DIRTY(6)`. A `Random` session with the stored `On` gets no flag (`training_spec.md` F42). (UX-108, UX-94) |
| V-275 | Callsigns screen, each line a new run, `Portable` `On` by `PORT ON`: `EARN(RX, 24)`. `EARN(RX, 0)`. `EARN(RX, 32)`. `EARN(RX, 33)`. `CHARS FULL` at index 0. Then `enter` on `Start`. In the run of index 24: `enter` again, `next` (focus `Mode`), `prev` (focus `Start`), then `PORT OFF`, then `enter` on `Start`. | Index 24: `CFGP("RX","Learned L25","On",START)` with `NOSLASH`, `DIRTY(4,5)`. Engine phase IDLE, no player call, no keyer start, tap mode off, `NOIAP`. Second `enter`: `DIRTY()`. Focus steps: `NOSLASH` stays. The value step of `PORT OFF` gives `BODYOFF(4,5)` and `DIRTY(3,4,5)`. After `PORT OFF`: `CROW(3,"Portable","Off",false)`. `enter` on `Start`: a session starts, `HDR("RX 32/32 Callsigns   1/20")`. Index 0: `NOSLASH`, not `NODIGIT`. Index 32: `Learned L33`, `NOSLASH`. Index 33: `Learned L34`, a session starts. Full: a session starts. (UX-109, D-T170, C-27) |
| V-276 | The same as V-275 with `Portable` `Off` (no `PORT ON`). | Index 0: `NODIGIT` (UX-87). Index 24, 32 and 33: a session starts, every item a home callsign of 3 to 6 characters. (UX-109, D-T166) |
| V-277 | Vary Speed screen, Content Type `Callsigns`, `VPORT ON`, each line a new run: `EARN(RX, 24)`, `EARN(RX, 0)`, `EARN(RX, 33)`. `enter` on `Start`. In the run of index 24: `prev` (focus `Portable`), `enter`, `prev`, `enter`, `next`, then `enter` on `Start`. New run: index 24 with `VTYPE RANDOM` after `VPORT ON`, `enter` on `Start`. | Index 24: rows 0-3 as `VCFGP("RX","Learned L25","Callsigns","-","-","On",START)`, `VNOSLASH`, `CROW(6,"Portable","On",false)`, `STARTBTN`, `DIRTY(4,5)`. The `Portable` step to `Off`: rows 4 and 5 show `-` again, `DIRTY(4,5,6)`. Then `enter` on `Start`: a session starts. Index 0: `VNOSLASH`. Index 33: a session starts. `Random` with the stored `On`: a session starts with Random words (`Random` never blocks). (UX-109, UX-97) |
| V-278 | The proof of `L34`. For each mode `m` (RX, TX) and each program (Callsigns, Vary Speed with `Callsigns`), with `Portable` `On`: `EARN(m, 32)` and `EARN(m, 33)` in two runs, then `enter` on `Start`. New run: RX index 33 and TX index 32, Mode TX. | Index 32: `Learned L33`, `NOSLASH` or `VNOSLASH`. Index 33: `Learned L34`, a session starts. The mixed run blocks in TX. So `L34` in `NOSLASH` is the shown level of the first index that starts with `On`. (UX-109, D-T165) |
| V-279 | Render the screens of section 5.23 with the longest texts: `EARN(RX, 65534)` (`Learned L65535`) with `Portable` `On` in browse mode, the `Portable` edit of both screens, `NOSLASH` and `VNOSLASH`. | `TEXT(3,0,"Portable")` uses cells 0-7 (x 2-41). In the edit of row 3 and of row 6, the pixels x 42-90 of the row are off. `TEXT(2,9,"Learned L65535")`. No string reaches past column 24. Only ASCII 0x20-0x7E. (V-32, UX-107, UX-108) |
| V-280 | Runs: `PRX(14)`, `PTX(14)`, and Vary Speed with `Callsigns` and `VPORT ON` in `VRX(40,40)` and `VTX(40,10)`. The Vary Speed runs use the setup of V-255 and V-258. Each run has a seed that gives a 14-character item to item 1. Cover one wrong result, the RX answer state or the TX failed result, a skip, the blank moment and the end screen. | Callsigns: `HDR("RX 32/32 Callsigns   1/20")` and `HDR("TX 20/20 Callsigns   1/20")`, `KEYS` of the whole set of 40 characters, the status texts of section 5.14. TX: the code of the expected character in row 5. Vary Speed: `VHDR`, `VBAND` and `BANDSAME` as in V-255 and V-258. The dirty pages of each step equal those of a 3-character item, except the item line content of pages 3 and 4. The free end screen equals that of V-228 or V-250 bit for bit. (UX-110, D-T173, AC-T100) |
| V-281 | `Off` keeps the sessions (`training_spec.md` AC-T93). Callsigns and Vary Speed with `Callsigns`, RX and TX, `Portable` `Off`, `Learned` at index 33 and 60, and `Full`. | Every frame of the session, from the start pause to the end screen, is bit-identical to the baseline goldens of commit `c070856`. The dirty pages of each session step equal the baseline. The one exception is the session start of Callsigns: it also has page 3, because row 3 of the screen before it holds the `Portable` row (UX-111). (UX-111, D-T166) |

Changed vectors of sections 9.9 to 9.11. They change only for the reasons (a) to (c) of `training_spec.md` AC-T101:

| Vector | Change |
| --- | --- |
| All vectors with `CFGV`, `VCFGV`, `NODIGIT`, `VNODIGIT`, `MODE TX`, `CHARS FULL`, `VTYPE CS` or `VTYPE RANDOM` | The new definitions above. Row 3 of the Callsigns screen and row 6 of the Vary Speed screen hold the `Portable` row. |
| V-217 | `DIRTY(0,1,2,3,7)` in place of `DIRTY(0,1,2,7)`. |
| V-218 | Replaced by V-270 (four focus places). |
| V-219 | At 0: `CHARS`. At 400: `PORT`. At 480: `START`. The repeats from 560 and the long event at 800: no change, `DIRTY()`. At 2000: `PORT`. At 2400: `CHARS`. At 2480: `MODE`. Later: no change, no wrap. |
| V-222 | `prev`, `prev` (focus `Chars`) in place of `prev`. |
| V-224 | `next`, `next`, `next` (focus `Start`) in place of `next`, `next`. |
| V-229 | `DIRTY(0,1,2,3,7)` in place of `DIRTY(0,1,2,7)`. |
| V-235, V-251 | `DIRTY(0,1,2,3,4,5,6,7)` in place of `DIRTY(0,1,2,3,4,5,7)`. |
| V-238 | The `Content Type` step to `Callsigns`: also `CROW(6,"Portable","Off",false)`, `DIRTY(3,4,5,6)`. Then `next`: focus `PORT`, `DIRTY(3,6)`. `prev`: `TYPE`, `DIRTY(3,6)`. |
| V-239 | Replaced by the `Callsigns` part of V-273 (five focus places). Its `VTYPE RANDOM` step gives `DIRTY(3,4,5,6)`. |
| V-245 | Run 1: `prev`, `prev` in place of `prev`: the first gives `PORT`, `DIRTY(6,7)`, the second `TYPE`, `DIRTY(3,6)`. The step to `Random`: also `CROW(6,"Portable","-",false)`, `DIRTY(3,4,5,6)`. Runs 2 and 3: no change. |
| V-262 | The Vary Speed configuration screen is no longer bit-identical to the baseline: row 6 holds the `Portable` row. The session frames and the free end screen stay bit-identical. |

## 10. Durable decisions

| ID | Decision | Reason | Rejected alternatives |
| --- | --- | --- | --- |
| UX-1 | 8 x 25 grid, x origin 2, 2 px left margin and 2 px right margin (glyph column + x 127). | Symmetric margins. Probes at x 0, 1, 127 never hit text. | x origin 0 (text touches the glass edge in a highlight). |
| UX-2 | Inverted title bar 8 rows. Highlight band 7 rows (`8r+1`..`8r+7`) with an off gap line at `8r` across the width of the band. | Keeps the title bar and a selected row 1 apart while keeping 7 visible items and page-aligned rows. | Full 8-row highlight: merges with the title bar. 10-row title with 6 items: breaks page alignment, loses a row. Title in normal video: weak separation. Clipping cell row 0: cuts `l`, `t`, `h`. |
| UX-3 | Labels and value formats in section 5.3, fixed field width per item. `RX`/`TX` labels decided by the user. | Fits 25 columns with edit markers. Value does not jump while it changes. | Full words `Receive`/`Send` (do not fit with markers). `Recv`/`Send` short forms. |
| UX-4 | Edit mode = highlight shrinks to the value field, `<`/`>` markers show the possible directions. | Two cues (shape and markers) for the mode. Markers also show the limits. | Blinking value (needs a timer, weak on slow LCD). `*` marker only (too small). |
| UX-5 | UX-72 applies this rule to the CW list and gives the exact window rule. Scroll window of 7, minimum movement, `i/n` in the title bar. | No extra pixels. Testable as text. | Scroll bar (needs a column). |
| UX-6 | Placeholder: title + `Not ready`. Only a long menu/back works (UX-31). No menu item opens it in this version: Free Input, Receiving and Sending are real modes. | Plan, user. | - |
| UX-7 | Dialog `No`/`Yes`, focus `No` at every open, menu/back = `No`. | Plan. Also protects against a spurious `enter` from the paddle socket. | - |
| UX-8 | `Statistics reset` / `OK` message after `Yes` (accepted by the user). | Gives a completion signal for an action that cannot be undone. | Silent return (the user cannot tell `Yes` from `No`). |
| UX-9 | Control mapping in section 6.1. Menu/back at the root does nothing. In lists, short menu/back goes back. In mode screens, long menu/back exits. | One rule for back in each screen family. No hidden function at the root. | menu/back at the root toggles something (hidden mode). |
| UX-10 | Title Case for labels and titles, sentence case for sentences. | Matches the names the user gave to the items. | - |
| UX-11 | ASCII 0x20-0x7E only. | Avoids `char` signedness in the glyph search. | Latin-1 arrows such as `»`. |
| UX-12 | Debounce 20 ms stable. Repeat 400 ms / 80 ms on prev and next only. Held-at-start buttons ignored. | Plan values. One event per press for enter keeps a held key harmless. | Edge-triggered press with lockout (more sensitive to plug-insertion glitches). |
| UX-13 | The list cursor wraps on press only. Values never wrap. | Fast reach of the last item without spinning on a held button. No jump from 50 WPM to 5 WPM. | Wrap on repeat. Wrapping choices. |
| UX-14 | No extra message for the effective-speed clamp. | The base value is visible on the same screen. The marker already shows the limit. | A hint text (no space in the row). |
| UX-15 | Silent save on leaving Settings. Condition: at least one edit step in the visit, and the values differ from the stored record. | The stall is about 6 ms. A message only slows the user. The edit-step condition keeps a display recovery start temporary until the user edits. | `Saving...` / `Saved` text. Compare-only rule (saves the recovery defaults without an edit). |
| UX-16 | Response target 100 ms. No lost steps during repeat. | The user counts steps by the value, not by frames. | - |
| UX-17 | Silent defaults on an empty or corrupted record. | See section 8. | One-time message. |
| UX-18 | No driver change for the font y offset. `gfx` draws at the row top minus the font y offset. ASCII only. | User decision. Keeps `firmware/drivers/` unchanged. | Driver arithmetic fix. |
| UX-19 | Display recovery start: `menu/back` held for 50 ms from the first sample at start-up gives default contrast and backlight for the session, with a message screen. | User decision (Q-1). Without it, a bad contrast or backlight save locks the user out. | No recovery. Limiting the contrast range (the plan fixes 0-63). Recovery without a message (the user cannot tell the gesture worked). |
| UX-20 | UX-73 adds the Ramp preview with the same hooks: the previews of Tone and Ramp are the two sounds of the menu. Tone preview (section 6.5): the tone plays at the start of a Tone edit and after each change. A step at a limit plays nothing new. Leaving the edit by any path stops it at once. No other sound in the menu. | User decision (Q-3). The user hears the value that the display shows. The stop on leave ties the sound to the edit: `enter` means "done". Silence at a limit keeps UX-13. | A sound for the Tone row in browse mode (noise during a cursor move). Tone continues after leaving until the timeout (sound without a visible owner). A beep at a limit (a second limit signal next to the marker, and noise during a held repeat). A beep on save or on other items (no user request). |
| UX-21 | UX-73 uses the same time for the Ramp preview. UX-71 replaces the fixed 8 ms rise of the reason with the `Ramp` time (4-12 ms), and the reason still holds. `MENU_TONE_PREVIEW_MS` = 300 ms, counted from the hook that starts or restarts the tone. | 300 ms is one dah at 12 WPM, a familiar length for the user. It is long enough to judge the pitch after the 8 ms rise. Single presses about 0.5 s apart give one separate beep each. It is shorter than the 400 ms repeat delay, so a hold gives one beep, a short silence and then the chain. | 150 ms (short for a low tone, and the rise and fall take 16 ms of it). 1000 ms or continuous while in edit (tiring in long sessions, and the user cannot stop it without leaving the edit). |
| UX-22 | UX-71 makes the dip 2 x `Ramp` plus 1 to 3 ms (13-15 ms at the default 6 ms). UX-73: on Ramp, a held repeat gives one continuous tone. A repeat event uses the same rule as a press. The retune dip (about 17-19 ms each 80 ms) during a held repeat is accepted. | The user hears the pitch move and can release by ear. The dip is shaped, not a click. No interface change. | Silence during repeats and one tone after the release. There is no release event. It needs a buttons change, or a new hook where `menu_poll()` starts the tone after a pause in the repeats. Sound on press events only (the user cannot hear the final value of a hold without one more step). Sound on every n-th repeat only (the sound lags the display). Glide without silence (needs an ARR change during a ramp, a sidetone interface change). Each alternative needs an `architector` decision. |
| UX-23 | UX-51 adds a long `enter` in tap mode (Receiving only). Long press: 800 ms after the press event, on `menu/back`, `prev` and `next`. One action per press, at the threshold while the button is held. No feedback other than the result of the action. | The user decided on long presses. 800 ms is twice the repeat delay, so a normal press or a short hold never triggers it. Exit and clear destroy the text, so the hold must be deliberate. The screen changes during the hold. This is the signal to release. | 500 ms (close to a slow press, risk of lost text). 1500 ms or more (slow for a frequent clear). Action at the release (the user cannot see that the hold is long enough). A beep (mixes with the sidetone during practice). A progress bar (pixels and code for a 0.8 s wait). A separate value per button (more to learn, no gain). |
| UX-24 | UX-43, UX-47 and UX-55 refine this decision: the Receiving keyboard and the session end screen act on short presses. In mode screens, short presses, repeats and `enter` do nothing. In lists, dialogs and message screens, long events do nothing. | The other hand rests near the buttons during keying: an accidental short press must not lose the text. Each screen family uses one gesture set, so one press never acts twice. | Short menu/back exits Free Input (the user asked for long). Short prev/next scroll the text (needs a text buffer). |
| UX-25 | Free Input screen: `FONTS_ID_5X8`, the grid of section 4.1, title bar `Free Input` in row 0, text in rows 1-7 (7 x 25 cells). No status, no cursor mark, no hint. | Same font, grid and title rule as every other screen. 175 visible characters keep about 30 words of context. One text row is one LCD page, so a scroll is a page copy. The settings are one menu level away, and the sound shows the speed and the key type at once. | `FONTS_ID_8X16` (16 x 3 with a title: 48 characters, a scroll every 16 characters, a second grid, a scroll moves 2 pages per line). No title (one more line, but the screen does not say which mode is open). Key type or speed in the title (code and strings for a value the user just set). A blinking or static cursor (code and a timer, small gain). |
| UX-26 | Text rules of section 5.9. A character comes at the character gap. A word space is a blank cell. The wrap is per character and lazy. A scroll moves the text up by one line. A line never starts with a space. No text buffer. | Cheapest in RAM and flash: the framebuffer is the only store. The lazy wrap never shows an empty last line. Dropped edge spaces keep the left edge aligned. | Word wrap (needs a buffer of the current word). Clear a full screen (loses all context at once). Show the elements of the character in progress (code, and the sidetone already gives this feedback). |
| UX-27 | Unknown glyph: `*`. One cell for any pattern that is not in the table, more than 6 elements, the 8-dit error sign, or a lost event. | User decision: one unknown glyph. `*` has no Morse code, so it never looks like a correct character. ASCII, no ink in cell column 4. | `?` (a valid Morse character). An inverted cell (heavy in running text, more code). `#` (touches its neighbours). Nothing (hides the error from the student). A separate glyph for the error sign (the user decided against it). |
| UX-28 | UX-38 refines this decision: AR, BT, KN and AS follow the `Prosigns` setting, and the rule below is its value `Punctuation`. Prosigns: AR = `+`, BT = `=`, SK = `<SK>` (four cells, per-character wrap). Prosigns with the code of a punctuation mark show that mark (KN = `(`, AS = `&`). Others are `*`. | User decision (Q-9). SK has no punctuation mark. The brackets show a prosign, not the letters `S` and `K`. `<` and `>` are edit markers only in lists, and Free Input has no edit mode, so there is no conflict. Per-character wrap needs no extra rule. | `SK` (looks the same as `S` then `K`). Keep `<SK>` on one line (needs a look-ahead rule for one token). A rare ASCII sign such as `%` (the student must learn a code for it). `*` for SK (a correct prosign must not look like an error). |
| UX-29 | Delimiter: a 1 px line at `y = 8r + 3`, x 2-126, in its own text row. The next character starts a new row. | Clear separation of practice blocks for about 30 bytes of code. A continuous line cannot look like keyed text. | A blank row (looks like unused space). A row of `-` glyphs (looks like keyed `-` characters). A dashed line (more code, no gain). |
| UX-30 | Clear: rows 1-7 off, cursor home, the character in progress dropped. Title not redrawn. No question to the user. | Practice text has a low value, and the 800 ms hold protects it. Dropping the partial character gives a clean restart. | A Yes/No dialog (slow for a frequent action). Keep the partial character (its first elements are from before the clear). |
| UX-31 | Receiving and Sending placeholders: `Not ready`, only a long menu/back exits. The training modes replace them and keep the long menu/back exit (UX-43, UX-45, UX-49). | User decision: long menu/back exits any mode. The placeholders follow the same rule as the real modes. The real modes later keep the same gesture. | Short menu/back in placeholders only (two exit rules for the same screen family). |
| UX-32 | UX-71 moves `Paddle` to the 8th CW item, and the CW list scrolls (UX-72). `Paddle` setting in CW, 7th item: choice `Normal`, `Reversed`, fw 8, default `Normal`. `Normal`: tip = dit, ring = dah. It applies at the next Free Input start. | User decision: a setting. `Normal`/`Reversed` say what changes better than `Off`/`On`. Fit rule: 6 <= 12. The CW list fills all 7 rows without a scroll. Old records read as `Normal`. | `Paddle Swap` with `Off`/`On` (less clear which side is the dit). `Swap Paddle` (a verb as a label). A swap gesture at the mode start (hidden function). |
| UX-33 | UX-45 extends this decision to Sending (section 5.13.4). P3.2 belongs to the keyer while Free Input is open, and to the menu at all other times. A contact closed at the mode start is ignored until it opens. A contact held at the mode end gives no `enter` until it opens and closes again. | The `enter` press that opens Free Input must not key a dit. A held lever at the exit must not open a menu item. A mono plug then works as a straight key. | Ignore the paddle for a fixed time after the start (a held contact still keys after the delay). Use a different button to open Free Input (the hardware has none free). |
| UX-34 | UX-45 refines this decision. The keyer and its sidetone run only in Free Input and in a Sending session (UX-45). In the menu the paddle gives no tone. | The tip acts as `enter` in the menu: a tone on each menu `enter` is noise. One clear place for practice. | A practice tone in the menu (noise, and conflicts with the Tone preview). |
| UX-35 | Key Type semantics of section 6.7. The thresholds come from `TX Speed` and `TX Eff. Speed`. A straight-key mark of 2 dits or longer is a dah. | User decision: no adaptive decoding. The student practises at the speed of the settings. | Adaptive speed tracking (more code, and the student gets no feedback on the speed). |
| UX-36 | No hint about the long `menu/back` on the placeholders or in Free Input. The user manual explains it. | User decision (Q-7). No string and no code. Free Input has no free row. | A `Hold menu to exit` line in row 5 of the placeholders. |
| UX-37 | No stuck-key timeout. A contact that closes after the mode start keys until it opens or the user exits (F-9). The manual tells the user to insert the plug before opening Free Input. | User decision (Q-8). The state is harmless, and the recovery is one long `menu/back`. No keyer code. | Mute or mask a contact that stays closed for some seconds (keyer code, and a new rule for a real long mark). |
| UX-38 | UX-74 changes the neighbors of `Prosigns`: it stays index 2, now between `Training` and `Display`. `Prosigns` setting (sections 5.9 and 5.10). Label `Prosigns`, `Settings` index 2 after `Show CW Code`, choice `Punctuation`, `Prosign`, `Both` in this order, fw 11, default `Both`. AR, BT, KN and AS show `+` `=` `(` `&`, or `<AR>` `<BT>` `<KN>` `<AS>`, or `<AR/+>` `<BT/=>` `<KN/(>` `<AS/&>`. SK is `<SK>` for every value. A record of the earlier firmware gives `Both` and keeps the other settings, with no message (F-14). A text of up to 6 cells wraps per cell (UX-26). The value applies at the next Free Input start. | User decisions: the values, their order, the default, SK unchanged, the item in Settings. Label: `Prosigns` names what the setting changes and fits (8 of 9). Position: next to `Show CW Code`, the other item about how characters show. The CW list is full, and Display holds screen hardware settings. A setting is read once per mode start, as `Paddle` (UX-32), because the settings cannot change while Free Input is open. Per-cell wrap keeps one wrap rule for all text. The brackets bound every prosign text, so the inner `/` of `Both` stays readable next to a keyed `/`. | Label `Prosign` (the same word as a value: the row reads `Prosign  Prosign`). `Prosign Style`, `Prosign As` (do not fit: 13 and 10 of 9). `AR Style` (names one prosign). Index 1 before `Show CW Code`, or after `Max Word Length` (splits the two character-display items). Keep a prosign text on one line (a look-ahead rule, and an empty cell run at a line end). A space inside the `Both` text (`<AR +>`: looks like a word space). A message after the update (UX-17). A live preview of the text in the menu (no free row, and it needs a second draw path). |
| UX-39 | UX-53 adds the start screen header: the selected level and `1/<n>` of that level. Training header in row 0, inverted: `RX`/`TX` in columns 0-1, `<speed>/<eff>` from column 3, `L<level>` from column 9, `<i>/<n>` right-aligned to column 24. The worst case `RX 50/50 L65535   100/100` fills 25 columns, so there is no short form. | The header takes the place of the title bar and keeps its look (UX-2). `RX`/`TX` name the mode and the speed settings with the user's terms (UX-3). Fixed start columns keep the fields still while the numbers change. `i/n` at the right edge matches the list position of section 5.1. | The mode name `Receiving` in the title (no room for the numbers). Leading zeros `07/50` (section 4.3 forbids them). One speed for two equal speeds (the format then changes with the settings). A normal-video header (weak separation from the status line). |
| UX-40 | UX-51 splits the key bar line into four segments, one per label field. Training frame: the status line is row 1 and the item line is pages 3-4. Row 5 holds the Sending answer code. The key bar line is at y 55. Row 7 holds the labels or the keyed code. Rows 2 and 6 hold no text. No highlight band in a session. | Each area has its own LCD pages, so a change dirties few pages. The status text is above the item, so `Wrong. The answer is:` reads before the answer. The labels are at the bottom edge, next to the buttons. | Status below the item (the answer text reads after the answer). Labels as inverted key caps (four highlight bands break UX-2). |
| UX-41 | UX-80 and UX-82 hide the Sending bar in Item with `TX Char Marker` = `Off` after the first correct character of the attempt. Item line in `FONTS_ID_8X16` at cell top y 24. A character item is centered (`64 - 4m`). A word uses a 16 px pitch (`68 - 8n + 16k`). Receiving marks the next slot with a 7 x 14 block and empty slots with a 7 x 2 bar. Sending marks the next character of a word with the bar. | The item is the thing the user looks at, so it gets the large font. One blank cell between letters keeps the slots countable. The block is the input focus, the only focus mark on the screen (UX-2). The bar sits under the glyph rows of the Koch set. | `FONTS_ID_5X8` for the item (small for a glance at 30-60 cm). `_` glyphs for empty slots (1 px, weak). An inverted glyph for the Sending cursor (the large plain glyph reads best, and a character item needs no cursor). |
| UX-42 | UX-51 replaces the three runs, their split rule, the label fields, the key bar line and the full text for one character. The narrowing presses, the list and range labels and the `-` range mark stay. Group keyboard: the set in keyboard order splits into three runs by the rule of `training_spec.md` section 8 (left `(c + 2) / 3`, middle `(c - left + 1) / 2`, right the rest). A run of 1 picks, of 2 or more narrows, of 0 does nothing. Labels in fields of 8, 7 and 8 cells. One character: its full text. More characters: a list of short texts, or a range `first-last` for a list that does not fit. Short texts of prosigns: `<BT>` `<SK>` `<AR>`, or the marks in `Punctuation`. A 1 px key bar line at y 55. | User decision: three groups in the case order, and narrowing presses. Equal runs give 3 or 4 presses for 43 characters. A list shows exactly what a run holds. A range uses the alphabet order the user knows. `-` is not in the Koch set. The field sizes fit every label (script check over all Koch prefixes and all three `Prosigns` values). The line marks row 7 as key labels, not content. | A fixed split by class (letters, digits, other: 4 presses for a letter, and empty groups in early levels). Labels in the full `Both` text in lists and ranges (up to 13 cells). A list with separators (does not fit). |
| UX-43 | UX-77 gives long `next` the skip. UX-55 limits tap mode to the session: the start screen and the end screen keep it off. UX-51 extends this decision to `enter`: tap mode covers all four buttons, an `enter` tap selects the right run, and a long `enter` replays. Receiving buttons (section 6.8): tap mode for the whole Receiving screen (`training_spec.md` D-T7). A tap of `menu/back`, `prev` or `next` acts at its release. A hold gives only the long event. Repeats and long `next` do nothing. `enter` replays in Item, also during a playback. The check comes at once at the last pick. A long `prev` undoes one step: out of one group level, else the last pick. Refines UX-24 for Receiving. | The user decision gives long `prev` = undo. With an action at the press, the press of that hold first narrows or picks, and a pick in the last slot starts a check. Tap mode removes that, so a hold never acts as a tap. The check needs no wait. One step per hold is easy to predict. | Picks at the press with a restore at the long event. The screen then changes twice in one hold, and every check must wait 850 ms. Delay only `prev` picks (the middle button is slow). Step out to the whole set at once (two undo meanings). |
| UX-44 | UX-64 refines this decision: after the third wrong attempt, the answer stays until an `enter` tap, and a long `enter` plays it again. UX-51 refines this decision: the replay is a long `enter` (or a tip closure of 800 ms). Receiving flow: a 1000 ms start pause before the first item (`TRAINING_START_MS`). Picks work during the playback. The check stops a running playback. A retry clears the slots and plays the item again at once. After the third wrong attempt, the answer shows and plays once more. Replays are free, and a replay during a playback starts it again. | The start pause gives the user time to look at the screen after `enter`. Fast users copy while the item plays. The replay on a retry saves one press. Hearing and seeing the answer together supports the learning. A free replay matches the plan. A restart is the simplest rule for `enter`. | A pause before every item (slower sessions, and the blank moment already marks a new item). `enter` ignored during a playback (one more state rule, little gain). A replay costs an attempt (no user decision for it). |
| UX-45 | UX-77 gives long `next` the skip in Sending. Sending: each character is checked at its CHAR_GAP by code. A wrong character ends the attempt. The retry starts again at the first character of the item (`training_spec.md` D-T6). Events in the start pause, a delay or a gap are dropped, also the whole character that they start. WORD_GAP in Item: UX-52 (a pause error in a word item, else nothing). OVERFLOW drops the character without an attempt. Long `prev` and long `next` do nothing. P3.2 ownership as UX-33. | Plan: check at once. The whole-item retry matches CW practice: after an error, the operator sends the word again. One attempt rule for both modes. The drop rule never judges a character that the user started during a delay. A lost event is a device fault. A clear has no use in Sending. | Continue at the failed character (a second retry rule, different from Receiving). Judge a character that started in a delay (unfair, it misses its first elements). OVERFLOW as a wrong character (the user pays for a device fault). |
| UX-46 | UX-76 adds the status `Try <N>` for `Unlimited`. UX-78 adds the skip results. UX-64 replaces the Receiving answer delay of this decision: the Receiving answer stays until an `enter` tap, and `TRAINING_FAILED_MS` applies to Sending only. Result feedback in the status line: `Correct` (`TRAINING_CORRECT_MS` 600 ms), `Wrong` (Receiving), or `Wrong: <text>` or `Wrong: pause too long` (Sending, UX-52) (`TRAINING_WRONG_MS` 1200 ms), then `Try 2 of 3` or `Try 3 of 3` during the retry. At the retry moment the item looks fresh in both modes: Receiving empties the slots, Sending moves the bar to the first character and clears row 7 (UX-52). After the third wrong attempt (`TRAINING_FAILED_MS` 2500 ms): Receiving `Wrong. The answer is:` with the answer in the item line, Sending the code of the character as marks in row 5. A blank item line before every next item, also for the same character: `TRAINING_RECEIVING_GAP_MS` 500 ms, `TRAINING_SENDING_GAP_MS` 300 ms. `TRAINING_START_MS` 1000 ms before the first item. No result sound. | Short delays keep a 50-item session moving. A wrong result needs time to read. The answer needs time to learn. The blank moment shows every new item, also a repeat of the same item. The Receiving gap gives the ear a rest before the next sound. In Sending, the user needs to know what they keyed (`Wrong: N`), and the answer of Sending is the code. A result beep mixes with the CW. | A result tone (mixes with the sidetone and the playback). An inverted `Wrong` band (breaks UX-2, and the text is clear). A blank moment only for the same character (two transition looks). Delays as settings (more menu items, no user request). |
| UX-47 | UX-56 replaces the level row, `Not saved` in row 5, `Next` and the Receiving tap rule of this decision: rows 4-5 hold the level selector, `Not saved` is in row 1, the button is `Start`, and tap mode is off on the end screen. UX-51 refines this decision for Receiving: the `enter` tap acts at the release, and a long `enter` does nothing. Session end screen: `Score c/n`, `Passed` or `Not passed, need t`, `New level`, `Repeat level` or `Top level`, `Not saved` after a failed save, a focused `Next` in row 7. `enter` or the tip starts the next session. A short or long `menu/back` opens the main menu. No timeout. | The score, the threshold and the new level answer the questions after a session. `Next` follows the message-screen pattern (one focused button, `menu/back` leaves). The tip as `enter` lets the user start from the paddle. | A `Yes`/`No` dialog (two presses for a frequent action). Auto start of the next session (no rest, and a missed score). Only a long `menu/back` on the end screen (the session is over, and nothing is lost). |
| UX-48 | User decision (Q-11). Word items and the word keyboard hold no prosign (BT, SK, AR). Prosigns appear only in character sessions. | A prosign text is 4 or 6 cells. A word of 8 slots with prosign texts needs up to 48 cells, which no line of the screen holds. In CW a prosign is sent as a word of its own. A smaller word keyboard needs fewer presses. | Prosigns in words with a 5 x 8 fallback line (two fonts, a reflow after a wrong prosign pick). Prosigns as one-cell marks in words (SK has no mark). |
| UX-49 | A session left with a long `menu/back` is dropped with no question: the level and the EEPROM do not change. The settings are read once at the mode start, and a next session keeps them. | The 800 ms hold is the protection (UX-23). Progress changes only at a passed session end, so an exit cannot damage it. The settings cannot change inside a mode. | A `Leave session?` dialog (slow, and the loss is one session). A partial score. |
| UX-50 | `Show CW Code` in Sending: row 7 shows a mark per element (dot 2 x 2 px, dash 6 x 2 px, gap 3 px) from x 2. The marks stay until the next character starts, the retry or the blank moment (UX-52). At most 12 marks. The answer code in row 5 shows for every value of the setting. No effect in Receiving. | The plan gives this use of the setting. Graphic marks sit on one line. The `.` and `-` glyphs sit at different heights. Keeping the marks after the character shows what a wrong character was. The answer shows for both values of the hint. | `.` and `-` glyphs (different heights, small dot). The code of the expected character as a hint before keying (not the plan). |
| UX-51 | UX-77 gives long `next` the skip. UX-64 adds the answer state: there, an `enter` tap continues and a long `enter` plays the answer again. User decision 2026-10-06: the Receiving keyboard uses all four buttons (sections 5.12.1, 6.8). Four runs in the case order `menu/back`, `prev`, `next`, `enter`. Run `k` of a group of `c` characters has `(c + 3 - k) / 4` characters (`training_spec.md` D-T27). Tap mode covers all four buttons. An `enter` tap (or a tip closure shorter than 800 ms) selects the right run. A long `enter` (or a tip closure of 800 ms) replays in Item and does nothing in the other states and on the end screen. Long `menu/back` exits, long `prev` undoes one step, long `next` does nothing. Labels in row 7 only, in fields x 2-26 (5 cells, left-aligned), 30-54 (5 cells, centered), 58-82 (5 cells, centered) and 87-126 (8 cells, right-aligned), with a key bar segment at y 55 above each field. Label text of a character: `morse_format()` in `MORSE_STYLE_NAME` (`Prosign`, `Both`) or `MORSE_STYLE_PUNCTUATION` (`Punctuation`). One character: its text. More characters: a list if it fits the field, else a range `first-last`. Refines UX-42, UX-43, UX-44 and UX-47. | User: three groups for four buttons were confusing. One run per button puts each label above its own button. The balanced split keeps the keyboard order and gives 3 presses for every pick with 43 or 40 characters, at most 2 up to 16 characters and 1 up to 4. The pick is the frequent action, so it gets the tap. The replay is rare, so it gets the hold of the same button. Tap mode keeps a hold from selecting first. On the end screen, a hold never acts as a tap (UX-43), and the user taps again. The field widths fit every label of every Koch prefix for all three `Prosigns` values (script check, section 5.12.1) and keep at least 4 blank pixels between two labels. Only the right run can hold two prosigns, so only its field is wider. One text per character keeps the labels short. The user hears the name, so `<AR>` is enough to find AR. The brackets stay, so a prosign never reads as two letters. The key bars show four keys and the field limits, also for a blank label. | Keep three runs and `enter` for replay only (the user found it confusing). `enter` tap = replay and long `enter` = right run (every pick on the right run then costs 800 ms). Four equal fields of 6 cells (1 blank pixel between fields, so four adjacent lists read as one string). Labels in two rows, rows 6 and 7 (LC-2 allows it only when no one-row rule fits, and the key bar must move). Prosign names without brackets in lists and ranges (`SKAR`, `SK-AR` read as letters). The marks `+` and `=` in the labels for `Prosign` (the user chose names). The full `Both` text for one character (`<BT/=>` and `<AR/+>` need 6 cells). One unbroken key bar line (no field limits). Long `enter` starts the next session on the end screen (a second gesture for one action). |
| UX-52 | UX-76 adds the status `Try <N>` for `Unlimited`. With `TX Char Marker` = `Off`, the retry also moves the bar to the first character (UX-82). User decision 2026-10-07 (sections 5.13, 5.14). (1) The retry clears row 7. The retry moment comes `TRAINING_WRONG_MS` after the check. Its redraw shows `Try 2 of 3` or `Try 3 of 3`, moves the bar to the first character and turns row 7 off. This applies to both `Show CW Code` values. Before that moment, row 7 keeps the wrong code. (2) Pause limit in a Sending word item. Rule: a WORD_GAP in Item counts when it ends the space right after a correct character that is not the last one of the item. It ends the attempt like a wrong character. It uses an attempt. The retry is the whole item (D-T6). The third one is the failed path. The status is `Wrong: pause too long` (21 cells, 1200 ms, or 2500 ms after attempt 3). The bar stays under the next character. After attempt 3, row 5 shows the code of that next character. A WORD_GAP does nothing before the first correct character of the attempt, in a character item and in a delay. After OVERFLOW it also does nothing: a lost event is a device fault (D-T16). The limit is the keyer word space, 5 Farnsworth units at `TX Eff. Speed`. Refines UX-45, UX-46 and UX-50. | The user wants the retry to look like a fresh item, with the same `Try N of 3` status in both modes. The wrong code must stay readable for the whole delay, so the clear waits for the retry. In CW the space inside a word must be shorter than a word space. Otherwise the receiver hears two words. The keyer already measures this space for Free Input, so both modes use one rule and one threshold. The `Wrong: ` prefix keeps the UX-46 grammar: the user first reads that the attempt failed, then why. A keyed character text has no space, so the three words never read as a character. The bar marks where the pause came. A long pause often means the user did not recall the next code, so the failed path shows that code: the same rule as a wrong character (the expected character at the failed position). | Clear the status at the retry (the user chose to keep `Try N of 3`, as in Receiving). Clear row 7 at the check (the user cannot read the wrong code). `Wrong: KM` plus a space mark (the font has no space glyph, `_` and `-` are keyable characters, and the text does not say why). `Gap too long` (`gap` has other meanings in this file: the start pause and the blank moment) or `Pause too long` without the prefix (breaks the UX-46 grammar). A blank row 5 after a third pause error (no help for a user who did not recall the code). A limit of 3 or 7 units, or an own setting (the user chose 5 units, the Free Input point). A pause error before the first character (nothing to measure from: the space after the item start is not inside the word). |
| UX-53 | UX-65 replaces the rows of this decision (user decision 2026-10-15). The selector is in row 1 and a label in row 2. Pages 3-4 hold the level description in the 8 x 16 font. In Sending, row 5 holds the code of the new character. The end screen has no selector (UX-68), so the reason "the rows match the end screen" is void. The rest stays: the start screen at each entry, the header with the selected level and `1/<n>`, the `Start` band. User decision 2026-10-07 (section 5.16.1). Receiving and Sending open with a start screen at each entry, also at L1. The selected level is the earned level. Header: the selected level and `1/<n>` of that level. Rows 1-3 blank, selector in row 4, description in row 5, a focused `Start` in row 7 (band x 47-81). No session, no player, no keyer, no sound. | The user can repeat a done level before a session starts. The rows match the end screen, so the selector is in one place. `1/<n>` is the start pause header (rule of 5.11.1), so the session start does not redraw page 0, and the item count shows the size of a final word level. | Skip the start screen at L1 (the screen then changes with the level, and the user loses the moment to get ready). Item field `0/<n>` (a new format) or blank (hides the size of a final level). Selector in rows 3-4 on the start screen (other rows than the end screen). |
| UX-54 | UX-65 moves the selector line to row 1. UX-66 replaces the description line of row 5: a label in row 2 and the description in the 8 x 16 font. The selector rules stay: the text, the markers, the centering. Selector line `<  L<s> of <e>  >` in row 4, centered with the markers, `c = floor((19 - len) / 2)`. `<` only when `prev` can step, `>` only when `next` can step, as the edit markers (UX-4). Normal video, no band. Description in row 5: `K and M` (L1), `New char <text>` (character levels, full `Prosigns` text), `Words of <len>` (word levels and the final word phase). | User decisions 2026-10-07: the selector style and short words. The markers show the possible directions and the limits with no extra pixels. `of <e>` shows the earned level, so a replay never looks like a lost level. The final phase needs no own text: the header shows the item count. One text per level kind keeps the code and the strings small. | A highlight band on the selector (two bands on one screen, UX-2). Markers at fixed columns 2 and 22 (far from a short number). `Final words of 8` or `11 words of 8` for the final phase (new strings, the count is in the header). The short label text of the keyboard for a prosign (`<AR>` in `Both`): the item line shows the full text, and the description names the same character. |
| UX-55 | UX-69 replaces the end screen part of this decision: the end screen has no selector, `prev` and `next` do nothing there, and `enter` or the tip opens the start screen. UX-70 replaces the page budget: a step dirties only the pages whose bytes change, inside pages 0-5. The start screen part stays. Selector controls on the start screen and the end screen, both modes: `prev` and `next` press and repeat step by one, stop at L1 and at the earned level, no wrap. `enter` or the tip starts a session at the selected level. A `menu/back` press opens the main menu, cursor on the mode item. Long events do nothing. Tap mode is off on both screens (Receiving turns it on at the session start, off when the end screen shows). A step redraws pages 0, 4 and 5 on the start screen and pages 4 and 5 on the end screen. A press at a limit redraws nothing. | User decision 2026-10-07: press and auto-repeat both act. Repeats need tap mode off. All buttons then act at the press, as in the lists. The limits match the value edit (UX-13). The page budget keeps a step fast during the 80 ms repeat. | Long `prev`/`next` = step of 10 (the fallback of the plan, only if the repeat costs too much flash). Wrap from L1 to the earned level (a surprise at a limit, UX-13). Tap mode on the end screen (no repeats). A long `menu/back` to leave (the screen holds no work to lose). |
| UX-56 | UX-68 replaces rows 4-5 (the selector and the description) and the `Start` button of this decision: rows 4-6 are blank, and the button is `OK`. UX-69: `enter` opens the start screen, not the session. The rows 0-3, the preselect rule and the replay rule stay. Session end screen with the selector (section 5.15). Row 1 `Not saved` after a failed save. Row 2 score. Row 3 `Passed, new level` (the earned level went up), `Passed` (a replay pass, or a pass at index 65535), or `Not passed, need t`. Rows 4-5 the selector, preselected: pass = session level + 1, fail = session level. Row 7 `Start` (replaces `Next`). The header keeps the session that ended. A replay pass never changes the store. | User decision 2026-10-07: the same selector as the start screen, the preselect rule and the replay rule. The selector shows the next level, so the rows `New level L13` and `Repeat level L12` only repeated its number. Row 3 keeps the reward of a pass that advanced. `Not saved` goes to the status line of the frame. One button text for both screens saves a string, and `Start` is right for every selected level. The header still names the level that the score belongs to. | Keep `New level L<n>` and add the selector in rows 5-6 (a full screen and the same number twice). `Not saved` in row 6, next to the button. `Passed (replay)` or `Passed, level kept` (a new string, and `of <e>` already shows that the earned level stays). The header follows the selection (the score then has no level). `Next` on the end screen. |
| UX-57 | UX-83 adds the `Free Training` row with `>` and no level. Main menu: `Receiving` and `Sending` show the earned level `L<n>` at the current `RX Speed` or `TX Speed`, right-aligned to column 22, inverted with the selected row like any value. `Free Input` and `Settings` show nothing new. Read at each row draw from the progress image in RAM. | User decision 2026-10-07. Column 22 is the value column of every list (section 4.3), so the level reads as the value of the row. The band shows the selected row as a whole. The draw needs no EEPROM access (D-T9). | A level after the label in column 10 (a new column rule). The level of the effective speed (the progress key uses the character speed). A level in normal video inside the band (a hole in the highlight). |
| UX-58 | Startup screen layout (section 5.17.1). No title bar, normal video. `Putikeeg` 5 x 8 at (82, 8), row 1, right-aligned to column 23. `CW Trainer` 8 x 16 at (7, 16), pages 2 and 3. `mod by UT2UBM` 5 x 8 at (7, 32), row 4, column 1. `v` + version 5 x 8 at (122 - 5n, 56), row 7, right-aligned to column 23. Pages 0, 5 and 6 blank. Drawn once. | Follows the mockup of the user. The 8 x 16 line fills whole pages, as the item line does. Columns 1 and 23 give the same 7 px margin on both sides. The version sits at the bottom, apart from the name. | Text at columns 0 and 24 (margins of 2 px: the text sits at the edge of the glass, and the mockup shows blank cells at both edges). `Putikeeg` in row 0 (no top margin). 8 x 16 line at y 15 (crosses a page edge). A title bar (the screen is not a menu). |
| UX-59 | Startup screen time and skip (section 5.17.2). `MENU_SPLASH_MS` = 5000 ms from `menu_init()`. The first button event of any kind (press, repeat or long, any of the four buttons, also the tip) ends it and does nothing else. The later events of the same hold act on the next screen. A button held at power-on does not skip it. | User decisions: any button skips (plan), and 5 s (2026-10-08, it replaces the 2 s of the plan). The skip never changes a setting or opens an item. A held `next` that scrolls the main menu after 400 ms is a normal list hold. | Swallow the whole press up to the release (needs a new buttons function and flash for a rare case). Skip on `enter` only (the user asked for any button). A countdown or progress bar (redraws and noise for 5 s). 2 s (the value of the plan, replaced by the user on 2026-10-08). |
| UX-60 | Display recovery start order (section 5.17.3): the startup screen, then the `Display Defaults` message, then the main menu. The press that skips the startup screen does not close the message. | The defaults apply before the first frame, so the startup screen shows that the screen works. The message stays until the user closes it. One start sequence for every start. | Message first, then the startup screen (5 s of delay after `OK`). No startup screen on a recovery start (two sequences, no version). |
| UX-61 | UX-83 makes `About` the sixth main menu item, in row 6. Six items also fit with no scroll. `About` is the fifth main menu item, after `Settings`, in row 5. No marker, no value. Kind: info screen. | `>` means "opens a list". Items that open a screen have no marker. Five items fit with no scroll. | `>` on `About` (promises a list). A `...` suffix (not used anywhere else). |
| UX-62 | `About` screen (section 5.18). Title `About`. Rows 1-3: the name, the mod and `Version ` + version. Row 4 blank. Rows 5-7: the link in three parts. All text is left-aligned in column 0, in normal video. No band and no `OK`. `enter` or `menu/back` goes to the main menu with the cursor on `About`. `prev`, `next`, repeats and long events do nothing. | User layout. The link needs three rows, and one left edge keeps it readable as one text. Closing with `enter` or `menu/back` matches the message screen. | Centered text (the link parts lose their common edge). An `OK` button (no free row). A hyphen at the link breaks (changes the link). |
| UX-63 | Version text (section 5.17.4): `FIRMWARE_VERSION` is digits and dots, at most 17 characters. The startup screen shows `v` + version right-aligned to column 23. `About` shows `Version ` + version from column 0. A longer version stops the build. | 17 characters keep `Version ` + version inside 25 columns. A cut text is a defect. A build check finds it before the device does. | No limit (a cut on the glass). A run-time cut or a short form (hides the real version). |
| UX-64 | UX-78 adds the same answer state after a skip, with the status `Skipped. The answer is:`. UX-71 replaces the 8 ms fall of this decision with the `Ramp` time. User decision 2026-10-15 (sections 5.12.2, 5.14, 6.8). Receiving answer state: after the third wrong attempt, the screen shows `Wrong. The answer is:` and the answer, and the answer plays once. Then the state waits with no time limit. An `enter` tap (or a short tip closure) continues: a running playback stops (8 ms fall), then the blank moment and the next item, or the end screen after the last item. The tap also acts while the answer plays. A long `enter` (or a tip closure of 800 ms) plays the answer again from its start, with no screen change. The other taps, long `prev` and long `next` do nothing. Long `menu/back` exits. Row 7: only the `enter` field shows text, `Next` (x 107), or `Finish` (x 97) on the last item, right-aligned as every `enter` label. The other three fields are blank. The key bars stay. The blank moment puts the labels of the whole set back. Sending keeps the 2500 ms answer delay (`TRAINING_FAILED_MS`). Refines UX-44, UX-46 and UX-51. Engine side: `training_spec.md` D-T44. | A fixed delay after the playback gave the user too little time to read the answer and to compare it with what they picked. On every other screen (menu, start screen, end screen), `enter` accepts and goes on. It is also the paddle tip, so a user who answers with the paddle continues without moving the hand. A long `enter` already replays in Item, so tap = go on and hold = listen again is one pair on one button. `next` is a keyboard run in Receiving and a cursor key in the menu, and never accepts. The blank fields follow the empty-run rule: no text, and a tap does nothing. The text above `enter` names the result of the tap. Sending has no button input in a session (the tip is the keyer), so it keeps the timed answer. | `next` continues (it never accepts on other screens). Keep the 2500 ms delay (too short to study the answer). Keep the keyboard labels in the answer state (they promise picks that do nothing). Wait for a key in Sending too (the tip keys elements, so it cannot accept). |
| UX-71 | User decision (plan 2026-10-16): the `Ramp` setting (section 5.3). Label `Ramp`, value item, `4 ms` .. `12 ms`, step 1, fw 5, default `6 ms`, CW item 2 directly after `Tone`. One value sets the rise time and the fall time of every tone: the previews, Free Input, Receiving and Sending. It goes to the sidetone at each edit step and at `sidetone_init()`. A record of layout version 1 or 2 gives `6 ms` (F-26). The fixed 8 ms of earlier decisions (UX-21, UX-22, UX-64) becomes the `Ramp` time. | `Ramp` is short and is the term of the plan. Fit rule: 4 <= 15. Next to `Tone`, the two sound items form one group, and both play a preview. Item 2 keeps `Ramp` in the first window, so the user finds the new item without a scroll. The item that leaves the first window is `Paddle`, which the user sets once. Both windows keep each base speed next to its effective speed (UX-14). | `Tone Ramp` (9 characters, repeats the item above it). `Rise Time` (names only the rise, but the value also sets the fall). `Ramp Time` (longer, no gain). `Envelope` (less known to the user). `Ramp` as item 8 after `Paddle` (the existing rows stay, but the new item is hidden below the first window and far from `Tone`). Leading zero `04 ms` (section 4.3). Separate rise and fall settings (no user request, two items and one more scroll row). |
| UX-72 | The CW list scrolls with UX-5 (section 5.5, user decision 2026-10-16). Window of 7 items in rows 1-7. Rule after each cursor change: `c < t` gives `t = c`, `c > t + 6` gives `t = c - 6`. A wrap shows the first 7 or the last 7 items. A list opens with `c = t = 1`. Back in the parent, its cursor and window come back. `i/n` (for example `1/8`) right-aligned to column 24, inverted, with no leading zeros. The title keeps at most `24 - len(i/n)` characters, and no title is cut in this version. Lists with 7 items or fewer show no mark. | Minimum movement keeps 6 of the 7 rows in view at each window move, so the user does not lose the place. The rule needs one byte of state per list level and no table. `1/8` tells the user that more items exist, without a column for a scroll bar. Only on the scrolling list do the pixels of page 0 change at each cursor step. | Move by a page of 7 (the cursor jumps, and the context is lost). Keep the cursor in the middle row (the window moves at each step, so the pixels of all pages change at each step during a repeat). `i/n` on every list (the pixels of page 0 change at each step, and noise on lists that show everything). Scroll marks `^` or `v` in column 23 or 24 (column 24 holds the `>` markers, and the mark looks like an edit marker). Keep the window on a wrap and move it step by step (the wrapped cursor is off the screen). |
| UX-73 | User decision (plan 2026-10-16): the Ramp edit plays a preview (section 6.5). Hooks H1-H6 apply to Tone and Ramp. A Ramp hook that starts the tone calls `ramp(value)`, `tone(Tone)`, `on(true)` in this order. The preview plays the pitch of the Tone setting for `MENU_TONE_PREVIEW_MS` (300 ms) from the last change. A step at a limit plays nothing new. Leaving the edit by any path stops it at once. During a held repeat the tone stays on (no dip, the pitch does not change) and ends 300 ms after the last change. | The user hears the value that the display shows, as in the Tone edit: one rule for both sound items. `ramp()` first, so the rise already uses the new value. `tone(Tone)` keeps the pitch of the setting and costs no sound when the sidetone already has it. One timer and one constant for both items. 9 values are fast to step with single presses, and each single press gives a full beep with the new rise and fall. | A short CW pattern (dits at `TX Speed`) as the preview (needs the player or the keyer in the menu). A beep of one dit length at `TX Speed` (a second time rule and more code). A forced silence between two repeat steps, so each step rises again (needs a new sidetone function or a menu wait state; an `architector` decision first). No preview (user decision). A continuous tone during the whole edit (rejected in UX-21). |
| UX-74 | UX-81 adds `TX Char Marker` as item 5 of the Training list. User decision (plan 2026-11-02, sections 5.3, 5.5, 5.19). The Settings list is `CW`, `Training`, `Prosigns`, `Display`, `Reset Statistics` (5 items, rows 6-7 blank). The new submenu `Training` has the title `Settings > Training` and the items `RX Attempts`, `TX Attempts`, `Max Word Length`, `Show CW Code` (4 items, no scroll, no `i/n`). `Max Word Length` and `Show CW Code` keep their ids, values and field widths. `menu/back` in Training opens Settings with the cursor on `Training`. The save comes on the exit from Settings (UX-15). This decision changes the Settings order of UX-38: `Prosigns` stays index 2, now between `Training` and `Display`. | The settings that change how a session runs are in one place. The attempt items are new, so they come first, and `RX` comes before `TX`, as in the CW list. `Max Word Length` acts in both modes and `Show CW Code` only in Sending, so they follow in that order. `Training` is next to `CW`: the two submenus of the training content are together. `Prosigns` stays a single item, because Free Input uses it too. The list fits with no scroll. | The title `Settings > Session` (the user named the section `Training`). The attempt items in the CW list (CW has 8 items and scrolls, and the attempts are not CW timing). `Max Word Length` and `Show CW Code` in Settings (the user chose to move them). `Prosigns` in Training (Free Input uses it too). |
| UX-75 | User decision (plan 2026-11-02, sections 5.3, 5.19). `RX Attempts` and `TX Attempts`: choice, the values `3` and `Unlimited` in this order, fw 9, default `3`. Browse mode: `3` in column 22, `Unlimited` in columns 14-22. Edit mode: `<` in column 12, band x 61-127. The mode reads its setting once at the mode start (UX-49). A record of layout version 1, 2 or 3 gives `3` (F-27). | `Attempts` is the word of the plan and of this file. `RX` and `TX` follow UX-3. `3` is the number in the status `Try 2 of 3`, so the user connects the two. `Unlimited` gives the rule in one word. The fit rule holds with no spare column: 11 of 11. `Unlimited` (9) is shorter than `Punctuation` (11), so the value buffer of D-P7 holds it. One setting per mode lets the user practise one mode with no limit and keep the limit in the other. | `RX Tries` (a second term for the same thing). `3 tries` (longer, no gain). `No limit` (reads as a missing value). A number range 1-9 and `Unlimited` (no user request). `inf` or an infinity glyph (not plain English, or not ASCII, UX-11). One setting for both modes (the user chose one per mode). |
| UX-76 | Sections 5.14, 5.20.1. With `Unlimited`, every wrong check gives the `Wrong` result (1200 ms) and the retry. The retry status is `Try <N>`: `N` = the wrong attempts + 1, from 2 to 99, then `Try 99+` from attempt 100. Centered: column 10 for 5 cells, column 9 for 6 and 7 cells. With `3`, the status stays `Try 2 of 3` and `Try 3 of 3`. Refines UX-46 and UX-52. | The retry cue of UX-52 stays: only the status tells a retry from a fresh item. `of 3` has no meaning with no limit, so it goes. The number shows the user how hard the item is. Two digits are enough, and `99+` is true for every larger count. The cap is far below the engine stop at 255, so the screen never shows a wrong count. | `Try 2 of -` or `Try 2 of *` (a dash or a star reads as a CW character, UX-27). `Retry` with no number (the user loses the count). A cap at 255 with `Try 255` (3 digits for no gain, and the text stays at 255 after the counter stops). A cap at 9 with `Try 9+` (too low: a long word can need 10 attempts). |
| UX-77 | User decision (plan 2026-11-02, sections 5.20.2, 6.1, 6.6, 6.8, 6.9). A long `next` skips the current item in Receiving and in Sending, with every attempt setting. It acts in Item and in a `Wrong` result with attempts left. It does nothing in the start pause, a `Correct` result and the blank moment. It also does nothing in the answer state, the failed result, the start screen and the end screen. The state at the long event decides. Receiving: tap mode gives only the long event, so the hold never selects run 2. Sending: the session ignores the press and repeat events of `next`, as every short press (UX-24). The skip gives no point and uses no attempt. Accepted risk: a hold that starts in the `Correct` result or the blank moment and reaches 800 ms in the next item skips that item (D-52). This decision replaces "long `next` does nothing" in UX-43, UX-45, UX-51 and section 6.6. | A long `next` is the "go on" gesture of the device: it draws the delimiter in Free Input, and here it goes on to the next item. Both modes had no use for a long `next`, and the 800 ms hold protects against a slip (UX-23). The skip also acts in a `Wrong` result. The user often gives up just after a wrong answer, and the 1200 ms delay is longer than the hold. After a result that ends the item, a skip has nothing to end. | Long `prev` (it undoes a pick in Receiving). Long `enter` (it replays in Receiving, and it is the keyer in Sending). A short `next` press (it selects run 2 in Receiving). A `Skip?` question (slow, and the loss is one point). A guard that drops a hold from before the item (tap mode gives no press time for a hold). Skip only in Item (it drops a hold that the user starts in the `Wrong` result). |
| UX-78 | With `TX Char Marker` = `Off`, a skip in Item draws the bar at the reference character (UX-80). Before the first correct character of the attempt, the bar is already there (UX-82). Sections 5.14, 5.20.3, 5.20.4. The skip result. Receiving: the answer state of UX-64 with the status `Skipped. The answer is:` (23 cells, column 1). It shows the correct item with no marks and `Next` or `Finish` above `enter`. The answer plays once from its start, and the state waits for an `enter` tap. Sending: the status `Skipped` (7 cells, column 9) for `TRAINING_FAILED_MS` (2500 ms) from the skip. The bar does not move. Row 5 shows the code of the character under the bar (in a character item, the item), for every `Show CW Code` value. Row 7 does not change. A character in progress is dropped. | The user did not answer wrong and often did not answer at all. `Skipped` names what the user did and shows that the long press acted. Receiving keeps `The answer is:` of UX-64, so the two failed states read alike and share the code. Sending keeps the form of its failed result: a short status and one code in row 5. The character under the bar is where the user stopped, as in the pause error rule of UX-52. One code fits the row, and the rest of a word does not. | `Wrong. The answer is:` after a skip (it judges an answer that does not exist). `Skipped: <item>` in the status (it repeats the item line). The code of the rest of the word (up to about 40 marks, more than 128 px). The code of the first character of the item (the user keyed it already in many cases). Clear row 7 at the skip (the user loses what they keyed). Move the bar after a skip in a `Wrong` result (the bar leaves the error position). |
| UX-79 | User decision (plan 2026-11-03, sections 5.3, 5.19). `Settings > Training` gets the last item `TX Char Marker`, after `Show CW Code`: choice, the values `On` and `Off` in this order, fw 3, default `On`. Browse mode: `On` in columns 21-22, `Off` in columns 20-22. Edit mode: `<` in column 18, band x 91-127. Fit rule 14 <= 17. The edit gives no effect in the menu and no sound. A record of layout version 1, 2 or 3 gives `On` (F-27). The stored bit means "marker hidden", so the stored value 0 is `On` (`menu_subsystem_spec.md` section 20). | The label, the texts, the default and the place are user decisions. `TX` follows UX-3: the setting acts in Sending only. `Char` keeps the label inside the fit rule. The default is the first value, as for `RX Attempts` and `TX Attempts`. The choice index equals the stored value, so the menu needs no new mapping code. With two values, the edit marker shows the only direction that changes the value. | The order `Off`, `On` of `Show CW Code` (Q-17, the user kept `On`, `Off`). The menu steps the stored value up with `next`. So this order needs an inverted map in the menu or the settings, and more code for one item. `TX Char Cursor` (`cursor` is the word for the input focus of the menu, UX-2). `TX Next Char Bar` (15 characters, and `bar` names the shape, not the purpose). `Hide TX Marker` with `On` meaning hidden (a negative label is easy to read wrong). |
| UX-80 | UX-82 changes the Item rule: with `Off`, the bar shows under the first character until the first correct character of the attempt, so also at the item start and after a retry. User decision (plan 2026-11-03, sections 5.11.2, 5.13.5, 5.14, 5.20.4). With `TX Char Marker` = `Off`, Sending shows no bar in Item: at the start of a word item, after each correct character and after a retry. A result with a wrong check shows the bar for both values, at the same place as with `On`. After a wrong character, the bar is under the wrong position. After `Wrong: pause too long`, it is under the next character. The third wrong attempt uses the same two rules. After a skip, the bar is under the reference character (UX-78). The bar appears in the redraw of the status text and goes off at the retry moment. A `Correct` result and a character item show no bar. Row 5, row 7, the status texts, Receiving and the start screen do not change. The mode reads the setting once at the mode start (UX-49). | The user practises keeping the place in a word with no help, as on the air. After an error, the user must see which character failed, so the bar comes back where the help is needed. One place rule for both values keeps one rule to learn and one result branch in the code. | No bar also in the result (the user does not see which character failed, and the user chose the bar). The bar after a correct character for a short time (a timed hint is the help that `Off` removes). An inverted glyph for the failed character (a new mark, and the bar already means "this character"). Live change during a session (UX-49 reads settings once). |
| UX-81 | Sections 5.1, 5.5, 5.19. The Training list has 5 items: `RX Attempts`, `TX Attempts`, `Max Word Length`, `Show CW Code`, `TX Char Marker`. 5 items fit the window of 7 rows, so the list does not scroll and shows no `i/n` mark (UX-72). Rows 1-5 show the items, rows 6-7 stay blank. A cursor step changes the pixels of only the two row pages. The title stays `Settings > Training` (19 characters). If a later change gives the list 8 or more items, the title needs 19 + 1 + `len(i/n)` columns: 23 for `8/8`, so it fits with no cut. | Same rule as every short list (UX-72). The new item is last, so the earlier items keep their rows, and a user who knows the list finds them at the same place. | A scroll mark on a list that shows everything (UX-72 rejects it). `TX Char Marker` next to `TX Attempts` (the user chose the last place). |
| UX-82 | User decision 2026-11-04 after a device test (sections 5.11.2, 5.13.1, 5.13.5, 5.14, 5.19, 5.20.4). Refines UX-80. With `TX Char Marker` = `Off`, Sending shows the bar under the first character of a word item while the attempt has no correct character yet (Item, empty answer). This covers the start of every word item and every retry after a wrong result: the retry moment moves the bar to the first character for both values. The check of the first correct character of the attempt turns the bar off. Then the bar stays off for the rest of the attempt, as in UX-80. The elements of the first character and a WORD_GAP before it do not turn the bar off. A wrong check at the first character keeps the bar where it is. `On`, the result rules of UX-80 (the bar under the failed character after a wrong check, no bar after `Correct`), character items, Receiving and the start screen do not change. | User feedback, verbatim: "At least for me not really clear when I can start my retry of wrong sending, moving the char indicator to the first char was totally clear for me. I suggest to always show the indicator for the first char." With UX-80, the retry changed only the status text and row 7, and with `Show CW Code` = `Off` only the status text, in row 1, away from the item. The bar move to the first character is a change at the place where the user looks, and it is the same cue as with `On`. So both values share one start screen and one retry screen. The bar under the first character gives no help inside the word: every attempt starts with the first character. So `Off` keeps its purpose after the first character. | No bar at the retry (UX-80: the user did not see when the retry starts). The bar for a fixed time after the retry, then off (a timed cue that the user can miss, and one more timer). A flash of the item line or a tone at the retry (a new signal, and a tone mixes with the sidetone). `Try 2 of 3` as the only cue (the user found it not clear). The bar off at the first element instead of the first correct check (a wrong first character then brings the bar back at the same place: a flicker). |
| UX-83 | UX-92 adds `Vary Speed` as the second item of the Free Training list. User decision (plan 2026-11-03, `training_spec.md` D-T74, D-T96, sections 5.16.6, 5.21.1). Main menu order: `Receiving`, `Sending`, `Free Training`, `Free Input`, `Settings`, `About` in rows 1-6. Row 7 is blank, and there is no `i/n` mark. `Free Training` is a submenu with `>` and no level. Its list has the title `Free Training` and one mode item, `Callsigns`, with no marker and no level. `menu/back` in the list opens the main menu with the cursor on `Free Training`. | The `>` marker means "opens a list" (UX-61). The program name is the item label, so a later program is one more row. Six items fit the 7 rows with no scroll. | `Callsigns` in the main menu (no room for later programs, user decision). A level on `Callsigns` (a free session has no level, D-T96). A path title such as `CW Trainer > Free Training` (26 characters do not fit, and the path rule is for Settings). |
| UX-84 | Configuration screen layout and focus (U-38, section 5.21.2). Title `Callsigns`. Row 1 `Mode`, row 2 `Chars`. Rows 3-6 blank, or the message in rows 4-5. Row 7 `Start` with the band of the training start screen (x 47-81). The focus has three places: `Mode`, `Chars` and `Start`. There is one band. `prev` and `next` move the focus. A press wraps, a repeat does not. Each opening puts the focus on `Start` with edit mode off. | The most frequent task is a new session with the kept values. From the end screen, it takes `enter` and `enter`. The values change rarely and are one press away: `next` wraps to `Mode`, and `prev` goes to `Chars`. The rows look and act as Settings rows, and `Start` is the button of the training start screen. So the user knows both. | Focus on `Mode` at each opening, as a list does (three presses to start). `Start` as a third row in row 3 (it reads as a setting). A start with a long `enter` (tap mode is off, so `enter` has no long event). |
| UX-85 | User decision (plan 2026-11-03): the rows act as the choice rows of Settings (U-38, section 5.21.2). `enter` on a row starts edit mode (UX-4). `prev` and `next` step the value and stop at the limits, with no wrap. The new value is in RAM at once. `enter` or `menu/back` ends edit mode and keeps the value. `enter` (or the tip) on `Start` starts a session at the press, or shows the message of UX-87. A `menu/back` press in browse mode opens the Free Training list. | One grammar for every choice in the device. The press acts at once, as on the training start screen (UX-55). | `prev` and `next` change the value with no edit mode (a focus step and a value step then look alike). A `menu/back` in edit mode that leaves the screen (Settings keeps the user in the list). |
| UX-86 | `Chars` shows the level (U-40, section 5.21.2). Learned shows as `Learned L<n>`. `n` is the shown level of the mode of row 1, at the speed of that mode. Full shows as `Full`. fw 14. A Mode step changes the level in the same redraw. | The user knows levels from the main menu, the start screen and the header. The learned count shows nowhere else. The message of UX-87 names a level (`L25`), so the user compares two levels on one screen. The level follows Mode at once, so the user sees that RX and TX have their own levels. | The learned count `Learned 18` (a number the user does not know, and `18` can read as a level). No level (the user cannot see why a start blocks). A read-only row `Level L12` (it looks like a row that the focus can reach). |
| UX-87 | "No digit learned" message (U-39, section 5.21.3). Rows 4 and 5, centered, normal video: `No digit learned yet` and `Use Full or reach L25`. A blocked start shows it. It has no time limit. A value step of `Mode` or `Chars`, or an exit, clears it. A focus step and edit mode keep it. No sound. | The text gives the reason and the two ways out. It stays while the user moves to `Chars`, so the user can read it during the fix. A value step can remove the reason, so it removes the text. The device has no timeout (section 6.1). | A message screen with `OK` (one more press, and the user loses the values from view). A timed text (a timer state, and a slow reader misses it). A text before the start press (the user decision: a message at the start). `Learn more chars` (it does not say which level). |
| UX-88 | Header of a free session (U-41, section 5.21.4). `Callsigns` in columns 9-17 in place of `L<level>`. The item field is `<i>/20`. The worst case `RX 50/50 Callsigns  20/20` has 25 cells and 2 blank cells before the item. | The full program name fits, so no short form is necessary. The header tells the user that this is not a Koch session and that no level is at stake. | `CS` or `Calls` (new short forms). `FT` (unclear). The level of the mode (the session trains no level). |
| UX-89 | Free end screen (U-42, section 5.21.5). The frame of UX-68: the header with `20/20`, row 2 `Score <c>/20` from column 7, rows 1 and 3-6 blank, row 7 `OK` (band x 52-71). No pass or fail text. No `Not saved`. | User decision: the score with no pass or fail. The frame and the button of the Koch end screen, so the user knows them. A blank row 3 adds no string. | A row 3 text such as `Level not changed` (the same text after each session, and the header already says `Callsigns`). A percent value (a new format). A `Start` band (no session starts at this press). |
| UX-90 | `menu/back` on the free end screen (U-43, section 5.21.5): the Free Training list, cursor on `Callsigns`. `enter` (or the tip) opens the configuration screen. Long events, `prev`, `next` and the ring do nothing. | The Koch end screen works the same way (UX-69). `enter` means "again" and opens the screen before the session. `menu/back` leaves the mode to the list that holds it. Two buttons give two different results. The long `menu/back` has the same target (D-T97). | `menu/back` to the configuration screen (the same result as `enter`, and the user needs a second press to leave). |
| UX-91 | C-1 of section 5.21.7 and UX-99 correct the byte rule: a clear and a new draw of the same pixels make a page dirty (`training_spec.md` D-T103 (1)). The vectors do not change. Redraw budget of the configuration screen (U-38, section 5.21.6). The byte rule of UX-70. A step can redraw only the rows that it changes, but the frame must equal a whole-screen draw of the new state. A focus step changes 2 pages. A value step changes 1 to 4 pages. An opening changes pages 0, 1, 2 and 7. A press with no effect changes no page. | The rule needs no page list in the code. A step stays short during the 80 ms repeat. | Pages marked by hand (rejected in UX-70). |
| UX-92 | User decision (2026-11-11, `training_spec.md` D-T106, U-45, section 5.22.1). The Free Training list has 2 items: `Callsigns` in row 1 and `Vary Speed` in row 2. Both are mode items with no marker and no level. No `i/n` mark. The list opens with the cursor on `Callsigns`. A press moves the cursor and wraps. A repeat stops at the first or the last item. A leave from a program shows the list with the cursor on that program. | The list rules of section 5.2 and 6.3 apply with no change, so the user knows them. The cursor on the program that the user left makes "again with other values" one `enter` away. | A `>` on the items (the `>` means "opens a list", UX-61). The cursor always on `Callsigns` at a return (one more press after each Vary Speed session). |
| UX-93 | Vary Speed configuration screen (U-46, section 5.22.2). Title `Vary Speed`. Rows 1-5: `Mode` (fw 2), `Chars` (fw 14), `Content Type` (fw 9), `Length` (fw 1), `Vary Length` (fw 3), in the order of D-T107. Row 6 blank, row 7 `Start` with the band of the training start screen (x 47-81). Six focus places. With Content Type `Callsigns`, four places: `Mode`, `Chars`, `Content Type`, `Start`. A press wraps, a repeat stops at `Mode` or `Start`. Each opening puts the focus on `Start` with edit mode off and no message. | The layout of Callsigns with three more rows, so the user knows the screen. Rows 1-2 are equal on both screens. `Start` stays in row 7. From the end screen, a new session is `enter` and `enter`, as in Callsigns. All rows fit in rows 1-5 with no scroll. | A scrolled list of rows (a hidden row and a scroll mark on a mode screen). `Start` in row 6 (the band of the start screen is in row 7). The focus on `Mode` at each opening (UX-84). |
| UX-94 | Rows that the content type does not use (U-46, section 5.22.2, D-T109). With Content Type `Callsigns`, `Length` and `Vary Length` keep their label in normal video. They show `-` in column 22 (x 112-116, ink x 112-115 in y `8r + 4`). The focus skips them. The stored values stay. `-` is not a value of the edit order. | The rows keep their place, so the screen does not jump at a `Content Type` step. `-` says "not used" with one cell and no new word. The skip makes the rows unreachable, so `-` never looks like a value to edit. | A blank value (looks like a draw fault). `Off` (reads as a real value of `Vary Length`). `n/a` (a new lower-case text). Rows that go away (the rows below move, and `Start` moves). |
| UX-95 | `Content Type` row (U-46, D-T124, section 5.22.3): the only exception of the fit rule of section 5.3. Browse mode as every row: label in cells 0-11, value right-aligned to column 22. Edit mode: the markers and the band of fw 8. `<` in column 13 (x 67-71), band x 66-127, y 25-31, gap line y 24 off for x 66-127. The pixels x 62-65 in y 24-31 stay off. The value keeps fw 9: `Callsigns` in cells 14-22, `Random` in cells 17-22. `<` (only with `Callsigns`) stands next to the value with 1 px of band between their ink. | The fit rule keeps the label apart from the band. Here it keeps 5 px of blank between the label ink (x 60) and the band (x 66). The cost moves to the marker, which is inside the band and shows only for one value. `<C` reads as a marker before a word. The label is a user decision (Q-T4). | The standard fw 9 field: band from x 61, which touches the `e` of `Type` (the label and the band merge). A band from x 62 with `<` in column 12: 1 px between the label and the band. A shorter label such as `Content` or `Items` (a user decision, Q-T4). A short value such as `Calls` (a new short form). |
| UX-96 | Value controls of the Vary Speed screen (U-46, section 5.22.2, FT-16). The rows act as the choice rows of Callsigns (UX-85). `Length` steps by 1 in 3..8. `Vary Length` steps `On`, `Off`. No wrap. The markers follow UX-4. A `Mode` step redraws the `Mode` value, the level of `Learned L<n>` (Learned) and `Length` (`Random`) in one frame. `Length` gets the default of the new mode (section 5.22.2, D-T155). A `Content Type` step redraws rows 4 and 5 in the same frame. | One grammar for every choice in the device. The user sees each effect of a step in the frame of the step, so a changed `Length` is never a surprise later. | A `Length` that keeps the user value at a `Mode` step (the user decision D-T108). A wrap from `8` to `3` (values never wrap, UX-13). |
| UX-97 | "No digit learned" message on the Vary Speed screen (U-47, section 5.22.4). The two lines of UX-87 with no change, in rows 4 and 5, in place of the `Length` and `Vary Length` rows. It shows only with Content Type `Callsigns`. Then those rows show only `-` and are not focus places. A value step of `Mode`, `Chars` or `Content Type`, or an exit, clears it. Then the rows show again. A focus step and edit mode keep it. No sound. | The same rows and text as in Callsigns. The message hides only rows with no information and no focus. It stays next to the three rows that can remove its reason. | Row 6 only (one line, and the text keeps two lines). A message screen with `OK` (rejected in UX-87). Rows 1-2 (they hide the values that the user must change). A shorter text (fixed by the user decision). |
| UX-98 | Header of a Vary Speed session (U-48, section 5.22.5). `Vary Speed` in columns 9-18 in place of `L<level>`. The speed field from column 3 shows `<w>/<e>`: the item speed and min(effective speed setting, item speed), 3 to 5 cells. The item field `<i>/20` ends in column 24. Between the name and the item: 1 blank cell at `10/20` to `20/20`, 2 at `1/20` to `9/20`. The longest header `RX 50/50 Vary Speed 20/20` has 25 cells. The pair changes at the start of each pause, with the item number. | The program name keeps the place of Callsigns and the level, so the user finds it at the same place. A change of the speed field width does not move the program column. The pair is the speed that the user hears. 25 columns with the fixed name and item column give 1 blank cell at most. | The program name directly after the speed field (it moves from item to item). A short form `VarySpeed` or `Vary Spd` (the user fixed `Vary Speed`). The speed setting in place of the item speed (not the speed that plays). |
| UX-99 | Redraw budget of the Vary Speed screen (U-49, section 5.22.7). The table of 5.22.7 is binding. A page that a step changes stays dirty. A later write of the step that gives the old byte back does not clean it (`training_spec.md` D-T103 (1)). So a step writes the parts with no change with their final pixels only, with no clear. Only the rows that gain or lose the focus are cleared. An opening changes pages 0-5 and 7. A step changes at most 4 pages. | The page list follows from the pixels, with no page list in the code. A step stays short during the 80 ms repeat. The same rule as Callsigns (UX-91, C-1). | A full clear and redraw at each step (all content pages dirty). Pages marked by hand (rejected in UX-70). |
| UX-100 | Free end screen and leave of Vary Speed (U-50, D-T117, section 5.22.6). The free end screen of UX-89 with the header of the session (the pair of item 20, `20/20`). `enter` or the tip opens the Vary Speed screen with the same values, focus on `Start`. `Length` keeps its value. `menu/back` opens the Free Training list with the cursor on `Vary Speed`. A long `menu/back` in every state does the same. | The end screen and its buttons equal those of Callsigns (UX-90), so the user knows them. | A level or a speed summary on the end screen (new strings, and the user decision is the score only). |
| UX-101 | Place, video and shape of the speed band (U-51, U-52, section 5.22.9.1, 5.22.9.2). Only in Vary Speed sessions. Receiving: row 5, band y 41-47, gap line y 40 off. Sending: row 6, band y 49-55, gap line y 48 off. Inverted video. The band is the text plus one blank cell on each side, centered: cells c - 1 to c + n, x 5c - 3 to 5c + 5n + 6 (x 42-86, 37-86 or 37-91). The band is an information area like the header, not a highlight band. So UX-2 (one highlight band, the focus) and the frame of section 5.11 (no highlight band) still hold. Frame exceptions: Receiving row 5 and Sending row 6 hold the band. | Receiving row 5 is the only free one-page row under the item. Page 6 has the key bars at y 55. Sending row 6 is never used, so the band never moves or hides there. A value with a unit, no input and no place in row 7 keep it apart from the `Start` and `OK` buttons. The shape follows the text, so the margins stay equal, and one band rule serves all training bands. | Row 6 in both modes (covers or touches the key bars). Row 5 in both modes (Sending row 5 holds the answer code). A full-width band (looks like a selected list row, too heavy). A fixed width of 11 cells (unequal margins). Two pages with the 8 x 16 font (D-T140: one page). |
| UX-102 | Text of the speed band (U-53, section 5.22.9.2). `<w>/<e> WPM`, the numbers of the header speed field, both always, no leading zeros. 5 x 8 font. Centered: column floor((25 - n) / 2). n = 7, 8 or 9. The longest text is `50/50 WPM`. ` WPM` is a `MEM_CODE` constant. | The form `<a>/<b>` also shows the item number and the score. `WPM` tells at a glance that the numbers are speeds, and a value with a unit does not look like a command. The row has room. | The pair only (reads as an item count). `wpm` (section 4.3 uses `WPM`). `Speed 23/23` (longer, and the users know WPM). |
| UX-103 | Visibility of the speed band (U-54, section 5.22.9.3). Shown from the session start to the end of the last result, in every state of RX and TX. No setting changes it: not the attempts, `Show CW Code`, `TX Char Marker` or the content values. It always shows the header pair. The pair changes only at the start of a pause, in the same redraw as the header. Not on the free end screen, which does not change (UX-100). Koch and Callsigns sessions show no band. | The user sees the new speed for the whole pause, before the item. The user can link each result to its speed. The end screen has no next item, and its only highlight is `OK`. | Hide the band in the results (the user loses the speed of a failure). The band on the free end screen (a second inverted band next to the focus `OK`). |
| UX-104 | Sending answer-state rule (U-55, D-T141, section 5.22.9.4). In a Vary Speed Sending session, the band is in row 6 in every state. Row 5 keeps the answer code at the place of section 5.13.3 in the failed result and the skip result. This holds in every case: the third wrong attempt by a wrong character or a pause, and a skip in Item or in a `Wrong` result. It holds for each value of `Show CW Code`, `TX Char Marker` and `TX Attempts`. Nothing moves and nothing hides. These steps do not write row 6. | Two fixed places for the whole session. The code stays at its Koch and Callsigns place, right under its character. The speed stays visible during a failure. No page transfer added. | The band in row 5 that hides in the answer state. The band in row 5 that moves to row 6. The code moves to row 6 in Vary Speed only. The band in row 6 in both modes. The band above the item. |
| UX-105 | Redraw budget and transfer of the speed band (U-56, U-57, sections 5.22.9.5, 5.22.9.6). The band is drawn only at the session start, at the GAP step and in a whole-screen render. No other step writes the band row. The band adds its page only at the session start (Sending only: page 6), at the GAP step (page 5 or 6) and at END (page 5 or 6). At the GAP step the band page is dirty also with the same pair as before. The steps of UX-104 add no page. The table of 5.22.9.5 is binding. D-66 measures the GAP step against the 100 ms limit. | Only the pair change needs the band redraw. A same-pair check needs a stored copy, and the xdata target is +0 B. One more page in a pause of 300 ms or 500 ms. The draw ends before the flush, so the glass shows no change. END must remove the band because the end screen does not change. | A stored copy of the old pair to keep the page clean (1 B xdata and more flash for no visible gain). A band redraw at every step (a page at each step, against D-T144). |
| UX-106 | Item line for 9 to 14 characters (U-60, D-T171, section 5.23.1). Slot k of an item of n characters: x = x0 + p k, x0 = 64 - (p (n - 1) + 8) / 2. n = 2 to 8: p = 16, the x of section 5.11.2 bit for bit. n = 9 to 14: p = 14, 13, 11, 10, 9, 9, the largest p with p (n - 1) + 8 <= 125. x0 = 4, 2, 5, 5, 6, 2. The marks keep their size and stay under each slot. The ink stays in x 2-126. | In Receiving, the marks are the slot count. p = 9 keeps 2 blank px between two bars, so 14 slots stay countable. The bound 125 uses the whole range x 2-126 of D-T161 (1) and of the training screens. The smallest pitch 9 is still wider than the font pitch 8. | The table of `training_spec.md` 28.5 (p = 12 at n = 10, p = 8 at n = 14: 1 blank px between two bars). The 5 x 8 font for long items. Two item lines. p = 9 for all long items. |
| UX-107 | `Portable` row of the Callsigns screen (U-61, D-T172, section 5.23.2). Row 3, label `Portable`, values `Off`, `On` in this order, fw 3, default `Off`. Value byte 0 is `Off`. Edit band x 91-127, `<` in column 18. Four focus places: `Mode`, `Chars`, `Portable`, `Start`. A `Portable` step clears the message. Own value, RAM only. | The default is the first value, as in every choice of the device that has its default first (UX-79). Row 3 was blank, so no row moves. The label is the word of the user decision and fits with 9 cells to spare. | `On` first (the default is then the last value). A row under the message (row 6: far from `Chars`, and the message then stands between the two rows that it names). |
| UX-108 | `Portable` row of the Vary Speed screen (U-62, D-T172, section 5.23.3). Row 6, the same row as UX-107. With `Random`: `-` in column 22, not a focus place. With `Callsigns`: the value, a focus place. Places with `Callsigns`: `Mode`, `Chars`, `Content Type`, `Portable`, `Start`. A `Content Type` step redraws rows 4, 5 and 6 in one frame. Own value. | Row 6 was the only blank row, so no row moves. The `-` rule of UX-94 gives one look for every row that the content type does not use. The rows 4 and 5 stay free for the message. | Row 4 for `Portable` and rows 5-6 for `Length` and `Vary Length` (rows move, and the message covers `Portable`). A hidden row 6 with `Random` (a blank row looks like a draw fault, UX-94). |
| UX-109 | "No slash learned" message (U-63, Q-T6 option B, section 5.23.4). With `Portable` `On`, the start action checks `callsign_portable_is_possible()`. If false: no session, rows 4 and 5 show `No slash learned yet` and `Use Full or reach L34`, column 2, normal video. With `Off`, the digit rule of UX-87 holds with no change. So with `On`, the slash message also shows at L1 to L24. It clears as the digit message, and also at a `Portable` step. The text follows from the `Portable` value at the draw. | The message names the level that removes the block, as UX-87. With `On`, L25 does not remove it, and L34 removes both reasons. The text has the pattern and the columns of the digit message. `slash` reads better than a lone `/`. One flag bit is enough. | The digit message first (`training_spec.md` D-T170 as proposed, Q-19). Both messages (four rows). `No / learned yet`. `Portable needs a slash`. `Off` in the text. Options A, C and D of Q-T6. |
| UX-110 | Session screens with portable items (U-64, D-T173, section 5.23.6). These do not change: the header, the status row, the RX keyboard and its labels, and the TX code rows. The speed band, the free end screen and the Koch screens do not change either. Only the item line changes for 9 to 14 characters (UX-106). | The item is the only element with a new length. Every other element shows one character, a fixed text or a number. The fit check of section 5.12.1 already covers every word set with `/`. | A portable mark in the header (no room, and the item shows the form). |
| UX-111 | Redraw budget with the `Portable` rows (U-61, U-62, section 5.23.5). The rules of UX-91 and UX-99. Callsigns: an opening changes pages 0-3 and 7, a focus step 2 pages, a `Portable` step page 3 (and 4, 5 with the message). Vary Speed: an opening changes pages 0-7, a `Content Type` step pages 3-6, a `Portable` step page 6 (and 4, 5 with the message). A step changes at most 4 pages. | The byte rule gives the pages with no page list in the code. A step stays short in the 80 ms repeat. | A full redraw at each step. Pages marked by hand. |

## 11. Device checks (unverified until the user tests on the device)

| ID | Check | Pass condition |
| --- | --- | --- |
| D-1 | Legibility of the font, the highlight, the gap line, `<` and `>`. Conditions: contrast 32, backlight 8 and 0, 30-60 cm, indoor light, straight and at an angle. | All labels and values readable. The gap line between the title bar and a selected row 1 is visible. |
| D-2 | Contrast range 0-63. | Record the lowest and highest readable values and whether 0 or 63 make the screen blank or black. |
| D-3 | Backlight levels 0-10. | No visible flicker. Levels are distinguishable. The screen is readable in room light with level 0. |
| D-4 | Bounce time of the four buttons and of the paddle tip. | All bounce trains are shorter than 20 ms. |
| D-5 | Plug insertion into the paddle socket while the menu shows, and in Receiving: in Item, on the start screen and on the end screen (UX-51, UX-55, `training_spec.md` DC-T7). | Record whether a spurious `enter` occurs and how long the tip stays closed. In Item, a closure shorter than 800 ms is an `enter` tap: record whether the right run is selected. A closure of 800 ms or longer replays. On the start screen, record whether a session starts (an `enter` press). On the end screen, record whether the start screen opens (UX-69). |
| D-6 | Time from a button press to the change on the glass. Full-screen redraw time. Behaviour during auto-repeat. | Within 100 ms. Values step at 12.5 per second. |
| D-7 | Save on leaving Settings. | No visible glitch. A button pressed during the save is not lost. |
| D-8 | Physical order of the buttons on the case. | Closed by user facts (section 3.1): `menu/back`, `prev`, `next`, `enter` from left to right (2026-10-06). |
| D-9 | Display recovery start: set contrast 0 and backlight 0, save, switch off. Hold `menu/back` and switch on. | The `Display Defaults` message is readable. The `on/off` button powers the MCU up from off. |
| D-10 | Tone preview at the edit start. Speaker and headphones. Tone 400, 600 and 1000 Hz. Volume at its middle. | The tone starts with no audible delay after `enter`. It lasts about 0.3 s. No click at the start or at the end. The user can judge the pitch. |
| D-11 | Single presses about 0.5 s apart from 600 Hz up and down. | Each press gives one clear beep at the new pitch. |
| D-12 | Hold `next` from 400 Hz to 1000 Hz, then hold `prev` back. | The chain sounds as a series of pitch steps, not as clicks or a buzz. The user can release near a target pitch. The tone ends about 0.3 s after the release, and at the limit also while the button is held. If the chain is unpleasant, record it for `architector` (UX-22 alternatives). |
| D-13 | Stop timing on a logic analyzer (P1.1 or P1.2) while the screen redraws. Leave with `enter` and with `menu/back`. Let a preview time out. | After a leave, the output is quiet within the `Ramp` time plus about 2 ms of the event (8 ms at the default 6 ms). A timeout ends 300 ms after the hook, plus at most one main-loop pass, plus the fall in the `Ramp` time. Repeat at `Ramp` 4 and 12 ms. |
| D-14 | Insert and remove the headphone plug during a single preview and during a held repeat. | The route changes at the next silence. No click on either output. A spurious `enter` from the socket (D-5) ends the edit and stops the tone. |
| D-15 | Long press feel: hold `menu/back`, `prev` and `next` in Free Input. Also use the menu with normal presses and holds of `prev`/`next` for a few minutes. | The action comes while the button is held, about 0.8 s after the press. It never comes by accident during normal menu use. The user finds 800 ms neither slow nor too easy. |
| D-16 | Open Free Input with the `enter` button, and with the dit lever as `enter` (keep it closed for 2 s). Repeat with a straight key on the tip. | No tone and no character until the contact opens and closes again. Then it keys as normal. |
| D-17 | Hold the dit lever (or the straight key) and leave Free Input with a long `menu/back`. Keep the lever closed for 2 s, then release. | The main menu shows. No item opens. After the release, a new `enter` works. |
| D-18 | Iambic A and Iambic B at 20 and 30 WPM: single elements, held levers, squeeze, and squeeze release at different moments. Listen, and capture P1.1 or P1.2 with a logic analyzer. | Dah = 3 dits and gap = 1 dit within 1 ms. On a squeeze release, B gives one more element than A. A squeeze from idle starts with a dit. |
| D-19 | Straight key at TX Speed 15 and 20 WPM, by an operator who keys well. Repeat with TX Eff. Speed 10. | Characters decode as keyed. Word spaces appear at normal word pauses. With TX Eff. Speed 10, a normal character pause does not give a word space. Record the error rate for `architector`. |
| D-20 | `Paddle` = `Reversed` in Iambic B. Key both levers and the `enter` button. | The ring lever gives dits. The tip lever and the `enter` button give dahs. |
| D-21 | Legibility and speed of the Free Input text: 5 x 8 font at 30-60 cm during keying. Key a full screen at 50 WPM with long words, so that the screen scrolls. Measure the 7-page flush time. | The text is readable at a glance. A character appears within about 100 ms after the character gap. No character is lost or turns into `*` during a scroll (F-11). The sidetone has no gap or click during the flush. |
| D-22 | Mono plug with a straight key: insert it before Free Input opens, then key. Then insert it while Free Input is open. | Before: the tip keys, the ring short has no effect. During: record the behaviour (F-9). A long `menu/back` stops the tone. |
| D-23 | Delimiter and clear on the glass. Key text with `-` and `_` characters around a delimiter. | The delimiter line is clearly different from the `-` and `_` glyphs. Clear leaves the title bar intact and gives no flicker of the title. |
| D-24 | Receiving and Sending: a user who has not read the manual tries to leave a session. | Record whether the user finds the long `menu/back`. If not, record it for the user. Decision UX-36: no hint on the screen. The start screen and the session end screen also leave with a short `menu/back`. |
| D-25 | Prosign texts on the glass (UX-38, `keyer_spec.md` DC-P1). In Free Input with `Both`, key AR, KN and AS. Also key KN and then a keyed `)` (`-.--.-`). Key a `/` (`-..-.`) next to AR. Key AR with the cursor in column 22, so that `<AR` and `/+>` split. Repeat with `Prosign` and `Punctuation`. Contrast 32, backlight 8 and 0, 30-60 cm, indoor light, straight and at an angle. | The user reads `<AR/+>`, `<KN/(>` and `<AS/&>` correctly at a glance. The user tells `(` from `<` in `<KN/(>`. The user tells the inner `/` of `<AR/+>` from a keyed `/` beside it. The user joins a split text across the line end. No glyph pair looks joined (`+>`, `&>`, `/(`). If a text fails, record it for the user: the options are the `Prosign` or `Punctuation` value, or a new text (a user decision, then `architector` changes `keyer_spec.md` section 17). |
| D-26 | Item line on the glass (UX-41): 8 x 16 letters, digits, `. , ? /`, `<SK>`, `<AR/+>`, an 8-letter word, the block and the bars. Also `Q` with the Sending bar under it. Contrast 32, backlight 8 and 0, 30-60 cm, straight and at an angle. | The user reads the item at a glance. The block and the bars are clearly different. The slots of an 8-letter word are countable. `Q` stays readable above the bar. |
| D-27 | Blank moment (300 ms) in Sending with the same character twice in a row, and in Receiving. If possible, repeat it at a low room temperature. | The user sees each new item start. If the LCD is too slow to show 300 ms, record the shortest visible time for `architector`. |
| D-28 | Group keyboard with four labels (UX-51, `training_spec.md` DC-T3): labels and key bars against the four button positions. A user picks 20 random characters with all 43 learned (also AR, SK and BT), 10 with 40 (a word session) and 10 with a few learned. Contrast 32, backlight 8 and 0, 30-60 cm. | Each label and key bar sits above its own button: `menu/back`, `prev`, `next`, `enter` from left to right. The user presses the button under each label without looking twice. Two labels never read as one, also four lists of 5 characters (`AEFIJ`, `KLMNO`, `PRSTU`, `WY0.,`). Ranges such as `A-K` and `7-<AR>` and the list `<SK><AR>` are clear. Record the time per pick and the wrong picks. |
| D-29 | Training timing feel and lag. Times: the 1000 ms start pause and the result delays 600 and 1200 ms. Also the 2500 ms answer delay of Sending and the gaps 500 ms (Receiving) and 300 ms (Sending). Measure the time from a tap release to the change on the glass. | The rhythm feels steady and not slow. The user can read `Wrong. The answer is:` and the answer. Changes show within 100 ms (UX-16). Record values the user wants changed. |
| D-30 | Tap mode in Receiving (`training_spec.md` DC-T4, DC-T7): taps of normal speed on all four buttons, a long `prev` inside a group, after a pick and with no pick, a long `menu/back`, and a long `enter` while the item plays and after it. Repeat the `enter` tap and the long `enter` with the dit lever of a paddle and with a straight key on the tip. The start screen and the end screen have tap mode off (UX-55): D-35 and D-36 cover them. | A tap feels prompt, although it acts at the release. A long `prev` undoes one step with no group change first. A long `menu/back` exits with no pick first. A long `enter` replays with no group change or pick first. A short tip closure selects the right run, a tip closure of 800 ms replays. |
| D-31 | Code marks in rows 5 and 7 at 30-60 cm: dots and dashes at 20 and 40 WPM. | The user tells dots from dashes at a glance and reads the pattern of a wrong character. |
| D-32 | Sending: hold the dit lever across the last character and the session end. Open the start screen with the dit lever, then start the next session with the dit lever. Repeat with `enter`. | The end screen shows. Nothing happens until the lever opens and closes. Then the start screen shows, and a held lever does not start the session. The start gives no element and no tone. |
| D-33 | Receiving playback (speaker and headphones, Tone 600 Hz, 20 WPM and 50 WPM). Results with the playback running. | No click at element edges and at a stop by the check or the exit. The playback timing checks of `training_spec.md` pass. |
| D-34 | Sending word sessions (UX-52) at 20 / 20, 13 / 13 and 20 / 10, with `Iambic B` and with a straight key. Key words at a normal rhythm, then with one pause of about 4 units and one of about 6 units inside a word. Also read a wrong code in row 7 during the 1200 ms delay, and watch the retry. | A normal rhythm never gives `Wrong: pause too long`. The 6-unit pause gives it, the 4-unit pause does not. The user understands the text and finds the bar under the next character. The user reads the wrong code before row 7 clears, and sees the retry as a fresh start. Report false pause errors at 20 / 20 with a straight key to `architector`. The 5-unit limit is a user decision. |
| D-35 | Level selector feel (UX-55), Receiving and Sending: on the start screen, single `prev` and `next` presses, and holds over 20 or more levels. Try to stop on a given level. Measure the time from the release to the last change on the glass. | The number follows the hold at about 12.5 levels per second. The last level shows within 100 ms after the release (UX-16). The user stops on the target, or one level off, in 2 or 3 tries. At L1 and at the earned level, the marker disappears and nothing moves. |
| D-36 | Session start from the start screen (UX-55), and the move from the end screen to the start screen (UX-69): the `enter` button, the dit lever and a straight key on the tip, in Receiving and Sending. Hold the contact for 2 s after the start, and for 2 s after the press on the end screen. Insert a plug while the start screen shows. | One session per closure on the start screen. On the end screen, one closure opens the start screen and never starts a session, also with a held contact. Receiving: no pick, no narrowed group and no replay from the held contact. Sending: no element and no tone from the held contact. Record whether the plug insertion starts a session (F-20, F-21). |
| D-37 | Legibility of the selector and the main menu level (UX-54, UX-57) at 30-60 cm, contrast 32, backlight 8 and 0: `<` and `>` next to `L5 of 20` in row 1. The large `.`, `,` and `<AR/+>` under the label `New char` (UX-66). `L12` inverted on the selected main menu row. | The user reads the level, the markers and the new character at a glance. The large `.` and `,` are visible as characters. The inverted `L12` is as readable as the label. |
| D-38 | Startup screen on the glass (UX-58, UX-59). Contrast 32, backlight 8 and 0, 30-60 cm, straight and at an angle. Switch on 5 times. Measure the time from power-on to the first frame and from the first frame to the main menu. Press each of the four buttons once during the screen. | The user reads `Putikeeg`, `CW Trainer`, `mod by UT2UBM` and `v0.1.0` at a glance. The two right lines end at the same x, and the two left lines start at the same x. The screen shows for about 5 s. Each button press shows the main menu at once and changes nothing else. Record the time to the first frame for `architector`. |
| D-39 | Display recovery start with the startup screen (UX-60). Set contrast 0 and backlight 0, save, switch off. Hold `menu/back` and switch on. Release it during the startup screen. Repeat, and press `enter` during the startup screen. | The startup screen is readable at once. The `Display Defaults` message follows and stays open. A press during the startup screen does not close the message. The next press closes it. |
| D-40 | `About` screen on the glass (UX-62). Contrast 32, backlight 8 and 0, 30-60 cm. | The user reads all rows. The two `_` characters at the end of `putikeeg_cw_trainer__` show as two marks. The user can type the link from the three rows with no error. The `About` row in the main menu reads well inverted and normal. |
| D-41 | Receiving answer state (UX-64, `training_spec.md` DC-T10). Answer an item wrong three times, in a character session and in a word session at a low `RX Eff. Speed`. Wait 10 s. Hold `enter` for 1 s, then tap `enter`. Repeat with a tap during the playback, with the dit lever of a paddle, and on the last item. Contrast 32, backlight 8 and 0, 30-60 cm. | The answer stays for the full 10 s. The hold replays the answer. The tap gives the blank moment and the next item, or the end screen on the last item. A tap during the playback stops it with no click. The user reads `Next` and `Finish` and taps `enter`, not the `next` button. Record whether a user presses `next` because of the text `Next`. |
| D-42 | Start screen on the glass (UX-65 to UX-67), Receiving and Sending. Levels: L1 (`New chars`, `K M`, the L1 code group), L20 (`J`), L25 (`0`) and L28 (`,`). L62 in all three `Prosigns` styles (`<AR/+>`, `<AR>`, `+`). A word level (`Words of 4`) and the final word phase. Contrast 32, backlight 8 and 0, 30-60 cm, straight and at an angle. | The user reads the label, the large text and the code at a glance. The label in row 2 and the large text (2 or 3 off pixel rows between them) read as two lines. `Words of 4` reads as a description, not as a word to key. The user tells the dots from the dashes and finds the 9 px gap between the codes of K and M. The `f` of `of` in row 1 stays readable next to the inverted header. |
| D-43 | Redraw time of a start screen step (UX-70). Hold `next` from L1 to L20 and back, in Receiving and in Sending. Measure the transfer of the dirty pages of each step on a logic analyzer (the LCD pins P2.0-P2.4) during the 80 ms repeat. The longest step sends 6 pages in Sending and 5 in Receiving (UX-70). Also measure the full redraw of the move from the end screen to the start screen. | Record the time of one step and of the full redraw. If a step takes longer than 80 ms, the screen skips levels, but the last level shows within 100 ms after the release (UX-16). The keyer, the sidetone and the button timing stay correct during the transfer. Report the times to `architector`. |
| D-44 | End screen flow (UX-68, UX-69), Receiving and Sending: pass, fail, replay and `Not saved`. Press `enter` on the end screen, read the start screen, press `enter` again. Use the dit lever as `enter` in both steps. Also press `prev` and `next` on the end screen. | The user understands that `OK` leads to the start screen and that a second press starts the session. `prev` and `next` do nothing, and the user does not expect a level change there. Record whether a user presses `enter` twice by habit and starts a session without reading the start screen. |
| D-45 | CW list scroll on the glass (UX-72). Contrast 32, backlight 8 and 0, 30-60 cm. Single presses through all 8 items and both wraps. Hold `next` from `Tone` to `Paddle` and `prev` back. Measure the transfer time of the window move (pages 0-7) on a logic analyzer (P2.0-P2.4). | The user reads `1/8` to `8/8` and knows that an item is below or above the window. The window move is visible within 100 ms (UX-16). During a hold no step is lost. If the full-screen transfer takes longer than 80 ms, record it for `architector` (AGENTS.md: split the transfer). |
| D-46 | Ramp preview by ear (UX-73), speaker and headphones, volume at its middle. Tone 400, 600 and 1000 Hz. Single presses about 0.5 s apart from `4 ms` to `12 ms` and back. Also a hold of `next` from `4 ms`. | Each single press gives one beep. The user hears the edges get softer as the value goes up. Record whether `4 ms` at 400 Hz clicks (expected, plan fact) and the lowest value with no click at each tone. During the hold the tone stays on and ends about 0.3 s after the last change. If the user cannot compare values, record it for `architector` (UX-73 alternatives). |
| D-47 | Ramp in use: Free Input with `Iambic B` and Receiving playback at 50 WPM with `Ramp` 12 ms and 4 ms. Also 20 WPM with 6 ms. Capture P1.1 or P1.2. | Dits stay audible and separate at 50 WPM with 12 ms. Each dit rises to index 31 of 32, one step below full level (duty 499 instead of 500 permille), and falls with no click. The fall ends at or one call before the mark end, and the element and gap times hold (`sidetone_spec.md` D-RM5, DC-5, DC-14). Record whether the dits sound weaker than the dahs at 12 ms. |
| D-48 | `Settings > Training` on the glass (UX-74, UX-75, UX-79, UX-81). Contrast 32, backlight 8 and 0, 30-60 cm. Open Settings, then Training. Edit `RX Attempts` to `Unlimited` and back. Edit `TX Char Marker` to `Off` and back. All five items show with no scroll. | The user finds `Max Word Length` and `Show CW Code` under Training with no help. If not, record where the user looked first. The user reads `RX Attempts` and `Unlimited` as a label and a value. In edit mode, the `<` in column 12 stays clear of the `s` of `Attempts`. |
| D-49 | Settings upgrade (F-27). On firmware 0.1.2, set `Max Word Length` 7, `Show CW Code` `Off`, `Prosigns` `Prosign` and Tone 700 Hz. Flash the new firmware and switch on. Then change one value, leave Settings, and switch off and on. | No message. All four values stay. `RX Attempts` and `TX Attempts` show `3`. `TX Char Marker` shows `On`, and Sending words show the bar as in 0.1.2. The sessions show `Try 2 of 3`. After the save and the power cycle, all values stay. |
| D-50 | Unlimited attempts (UX-76). Set `RX Attempts` and `TX Attempts` to `Unlimited`. Receiving: answer a character item wrong 5 times, then right. Sending: key a word wrong, then with a pause error, then right. Then set both settings to `3` and do the same once. | The status counts `Try 2`, `Try 3` and on. The answer never shows by itself. The right answer gives `Correct` and the next item. The score does not count these items. With `3`, the behaviour does not change. Record whether the user notices the setting from the missing `of 3`. |
| D-51 | Skip key (UX-77, UX-78). Contrast 32, backlight 8 and 0, 30-60 cm. Receiving: hold `next` for 1 s in Item during the playback, after some picks, and in a `Wrong` result. Also tap `next` fast once. Sending: hold `next` in a word with a character half keyed (the other hand on the paddle), and in a `Wrong: N` result. In both modes, also skip the last item. | At about 0.8 s, Receiving shows `Skipped. The answer is:`, plays the answer from its start and shows `Next` (`Finish` on the last item). The fast tap selects run 2 and does not skip. Sending shows `Skipped`, the bar under the character where the user stopped, and its code in row 5. The half-keyed character gives no `Wrong:`. After the last item, the end screen follows. Record whether a user expects a short `next` to skip, and whether `Next` above `enter` makes the user press `next`. |
| D-52 | Skip at the item change (UX-77, accepted risk). In both modes, after a right answer, hold `next` for 1 s from the `Correct` result into the next item. Then practise for 10 minutes and record each skip that the user did not want. | The rule holds: if the long event comes in the new item, that item is skipped. Record how often an unwanted skip happens. If it happens in normal use, report it to `architector` (UX-77, rejected alternatives). |
| D-53 | `TX Char Marker` in use (UX-80). Contrast 32, backlight 8 and 0, 30-60 cm. Set `TX Char Marker` to `Off`, `Show CW Code` to `On`, then to `Off`. Sending word session at 20 / 20: key some words right. Then key one word with a wrong character and one with a pause of about 6 units inside the word. Then skip one word with a long `next` after its first character. Then set `On` and key one word. | With `Off`, the bar shows under the first character at the item start and goes off at the first correct character (UX-82). At each error and at the skip, the bar appears under the failed character with the status text. The user reads which character failed with no help. The retry moves the bar to the first character. With `On`, the bar works as in 0.1.2. Record whether the user loses the place in long words (7 or 8 characters) with both settings `Off`. Also record whether the user sees the new bar at once. |
| D-54 | Retry cue with `TX Char Marker` = `Off` (UX-82). Contrast 32, backlight 8 and 0, 30-60 cm. `Show CW Code` `Off`, then `On`. Sending word session at 20 / 20, `TX Attempts` `3`, then `Unlimited`. Key one word wrong at its third character, one word wrong at its first character, and one word with a pause error. After each wrong result, start the retry as soon as you see that you can. | The user sees the bar move to the first character and starts the retry after it, with no help from the status text. The user does not read the bar off at the first correct character as an error. Record each start before the retry moment (elements in the 1200 ms are dropped, section 5.13.2), and whether the user notices it. |
| D-55 | Main menu and the Free Training list on the glass (UX-83). Contrast 32, backlight 8 and 0, 30-60 cm. | The user reads all six main menu rows and the `>` on `Free Training`. The user finds `Callsigns` in the list with no help. |
| D-56 | Configuration screen on the glass (UX-84 to UX-87). Contrast 32, backlight 8 and 0, 30-60 cm. Move the focus through the three places. Edit both rows. Press `Start` with Learned at L1. | The user sees at a glance which place has the focus: a row band or the `Start` band. The plain `Start` reads as a button that the focus can reach. The wide band of the `Chars` edit (x 36-127) reads as the edit of the value. The two message lines are readable. The user understands `Learned L1` and `reach L25` with no manual. |
| D-57 | Free session header and end screen (UX-88, UX-89). RX and TX sessions at 20/20 and 50/50 WPM. | `Callsigns` and the item number read as two fields, also at `12/20` with 2 blank cells. The end screen with only the score does not look like an error. |
| D-58 | Response time on the configuration screen (UX-91, D-6). Hold `next` from `Mode` in browse mode. Step `Mode` in edit mode with Learned and the message on the screen. | Each change shows within 100 ms after the press event. The repeat steps show at 12.5 per second. |
| D-59 | Mode and Chars after a power-off (D-T75, F-28). Set Mode TX and Chars Full. Switch the device off and on. Open Callsigns. | The configuration screen shows `RX` and `Learned L<n>`. Host tests cannot show it, because a host power-on keeps the C variables (V-223). |
| D-60 | Free Training list and the Vary Speed screen on the glass (UX-92 to UX-95). Contrast 32, backlight 8 and 0, 30-60 cm. Open the list, move to `Vary Speed`, open it. Move the focus through all places with `Random` and with `Callsigns`. Edit `Content Type` to `Callsigns` and back. | The user finds `Vary Speed` with no help. The user reads `Content Type` and its value as two parts in browse and in edit mode. In edit mode, the band (from x 66) reads as the edit of the value. `<` before `Callsigns` reads as a marker, not as part of the word. The `-` rows read as "not used". If `<Callsigns` is hard to read, report it to `architector` with Q-T4. |
| D-61 | Vary Speed header (UX-98). RX and TX sessions at 20/20 and at 50/10. Look at the header in each pause. | `Vary Speed` and `12/20` read as two fields with 1 blank cell. The user sees the new speed pair in the pause before the item. The speed that the user hears matches the header (`training_spec.md` DC-T16). Record whether the user wants a larger gap. |
| D-62 | The message on the Vary Speed screen (UX-97). Learned at L1, Content Type `Callsigns`, `Start`. Then step `Content Type` to `Random`. | The two lines are readable in rows 4 and 5. The user does not think that the `Length` and `Vary Length` rows are lost. After the step, the rows come back with their values. Record whether the user finds `Random` as a way out with no help. |
| D-63 | Response time on the Vary Speed screen (UX-99, D-6). Hold `next` from `Mode` in browse mode. Step `Mode` in edit mode with Learned, `Random` and a level that changes the default Length. Step `Content Type` with the message on the screen. | Each change shows within 100 ms after the press event. The repeat steps show at 12.5 per second. |
| D-64 | Vary Speed values after a power-off (D-T107, FT-13). Set Mode TX, Chars Full, Content Type `Callsigns`, then `Random`, Length 7, Vary Length `Off`. Switch the device off and on. Open Vary Speed. | The screen shows `RX`, `Learned L<n>`, `Random`, the default Length of RX and `On`. Host tests cannot show it, because a host power-on keeps the C variables (V-244). |
| D-65 | Readability of the speed band (UX-101, UX-102, `training_spec.md` DC-T17). Contrast 32, backlight 8 and 0, 30-60 cm, straight and at an angle. RX and TX Vary Speed sessions at `RX Speed` and `TX Speed` 40, with the effective settings 40 and 10. Word items of 8 characters with `Vary Length` `Off`. Look at the band in each pause and during the items. | The user reads the pair in the band at a glance in each pause. The user tells `5/5 WPM` from `50/50 WPM`, and `50/10 WPM` from `50/50 WPM`. `/` without its top pixel reads as `/`. RX: the user tells the bars of the empty slots and the block from the band, with one off pixel row between them. TX: the answer code in row 5 and the marks in row 7 read as apart from the band. If the RX gap is too small, record it for `architector`. |
| D-66 | Pause redraw time with the band (UX-105, U-57, `training_spec.md` DC-T17). Logic analyzer on P2.0 (CS1), P2.2 (A0), P2.3 (SCLK) and P2.4 (SDA). Decode the page address of each transfer. RX and TX Vary Speed sessions at 40/40 and 40/10. Answer an item right. The `Correct` burst marks the check. The pause starts 600 ms (`TRAINING_CORRECT_MS`) after it. Measure two times from the start of the pause: to the last byte of page 0, and to the last byte of the band page (5 in RX, 6 in TX). Both pages are in the GAP burst. Measure 10 pauses in each mode, also pauses with the same pair as the item before. Also measure the session start (8 pages) and the time of one page transfer. TX: key each item at once after it shows. | The header and the band show the new pair within 100 ms of the start of the pause in every measured pause. Record the page transfer time (it gives the missing value of O-1) and the gap between two pages. TX: no item that the user keyed right gives `Wrong` (no lost element). A pause over 100 ms goes to `architector` (AGENTS.md: split the transfer). |
| D-67 | The speed band in use (UX-101, UX-103, `training_spec.md` R-T28). The user practises one RX and one TX Vary Speed session of 20 items. Then the user answers three questions. (1) Does the band help to track the speed of each item? (2) Does the band look like a button or a selected item? (3) Is `WPM` useful, or is it noise? | (1) yes and (2) no. Record the answer to (3). A "no" to (1) or a "yes" to (2) goes to `architector` and the user. |
| D-68 | Sending answer state with the band (UX-104). Contrast 32, backlight 8 and 0, 30-60 cm. TX Vary Speed session, `TX Attempts` 3, then `Unlimited`. A third wrong attempt by a wrong character and by a pause. A skip in Item and in a `Wrong` result. Each with `Show CW Code` `On` and `Off` and `TX Char Marker` `On` and `Off`. | The user reads the code in row 5 and the speed in row 6 at once. Nothing moves. The code looks the same as in a Callsigns session. |
| D-69 | Readability of long items (UX-106, U-65, `training_spec.md` DC-T19). Contrast 32, backlight 8 and 0, 30-60 cm, straight and at an angle. Callsigns sessions with `Full` and `Portable` `On`, RX and TX. Look at items of 9 to 14 characters. Include items with `/` next to a letter, a digit and `T` (`DL/T...`, `.../QRP`, `KH6/...`). RX: count the empty slots of a 14-character item before the first pick and after a few picks. TX: follow the bar through a 14-character item. | The user reads the item at a glance at every length. The user counts 14 slots with no error: the bars of p = 9 read as separate marks. `/` reads as a slash and never as a part of a letter. `Q` stays readable above the bar. Record whether p = 9 (13 and 14 characters) is harder to read than p = 11 or 14. If the bars join, record it for `architector`. |
| D-70 | `Portable` rows and the slash message on the glass (UX-107 to UX-109). Contrast 32, backlight 8 and 0, 30-60 cm. Callsigns and Vary Speed: move the focus through all places, edit `Portable`, step `Content Type` with `Portable` `On`. Start with `Learned` at L25 and at L1 with `On`, then step `Portable` to `Off`. Then switch the device off and on, and open both screens. | The user reads `Portable` and its value, and `-` on Vary Speed with `Random` reads as "not used". The two message lines are readable. The user understands `No slash learned yet` and `reach L34` with no manual. Record whether the user finds `Portable` `Off` as a way out with no help. After the power-off, both screens show `Off` (host tests cannot show it, V-272). |
| D-71 | Portable callsigns in use (UX-110, U-65, `training_spec.md` DC-T21). One RX and one TX Callsigns session of 20 items with `Full` and `Portable` `On`, `TX Speed` 20 and then 40. In RX, pick `/` on the keyboard. In TX, key `/` (`-..-.`) inside a callsign with the normal character space. | RX: the user finds `/` in the labels (the `enter` run) with no help. TX: a callsign keyed with normal spaces gives no `Wrong: pause too long` at `/`. Record whether the user wants a longer pause next to `/` (a user decision, then `architector`). |

## 12. Open questions

Resolved by the user: Q-1 (UX-19), Q-2 (UX-3), Q-3 (a Tone edit plays the tone, see UX-20 to UX-22 and section 6.5),
Q-6 (UX-18), the `Statistics reset` screen (UX-8). From the keyer plan: long presses in modes (UX-23), straight-key
thresholds from the TX settings (UX-35), one unknown glyph (UX-27), the `Paddle` setting (UX-32).
Resolved by the user during the keyer specification:

- Q-7: no hint on the mode screens. The manual explains the long `menu/back` (UX-36).
- Q-8: no stuck-key timeout. The manual tells the user to insert the plug before opening Free Input (UX-37).
- Q-9: SK shows as `<SK>` (UX-28).

Resolved by the user for the prosign display setting (`keyer_spec.md` section 17.1): AR, BT, KN and AS follow a
setting with the values `Punctuation`, `Prosign` and `Both`, default `Both`, also for an old record. SK stays `<SK>`.
The item is in the Settings list (UX-38).

Resolved by `architector`: Q-4 (`eeprom_write` reads back each byte, and a failed save shows `Not saved` / `OK`, see
F-7 and `menu_subsystem_spec.md` sections 3.5 and 3.6).

Resolved by the user for the training modes (approved plan, 2026-10):

- Session sizes and pass rules. "Correct" for the score means correct on the first attempt. The word pass rate
  changed on 2026-10-07 (below).
- 3 attempts per item, and the answer shows after the third wrong attempt.
- The Koch order, the word length, the progress key. A manual level choice came later (2026-10-07, below).
- Receiving input: narrowing presses, long `prev` undo, `enter` replay. Changed on 2026-10-06 (below).
- The button order on the case (closes D-8).

Resolved by the user on 2026-10-06 (`training_spec.md` D-T27, D-T28, UX-51):

- The order of the four buttons on the case, from left to right: `menu/back`, `prev`, `next`, `enter` (`enter` is
  right of `next`). This closes the open note on the position of `enter` (C-4).
- The Receiving keyboard uses all four buttons: four groups, one per button, in the case order. Three groups were
  confusing.
- In Receiving: long `menu/back` exits, long `enter` replays, long `prev` undoes, long `next` does nothing.
- The paddle tip shares P3.2 with `enter`: a short closure selects the right run, a closure of 800 ms replays, and a
  plug insertion can select a run (accepted risk, F-20).

Resolved by the user on 2026-10-07 (Sending, UX-52):

- A Sending retry clears row 7, so the screen looks like a fresh item. The bar goes back to the first character.
  The status keeps `Try 2 of 3` or `Try 3 of 3`, the same as Receiving. Receiving does not change.
- Row 7 keeps the wrong code for the whole `Wrong: ...` delay (1200 ms). The clear comes at the retry moment.
- In a Sending word item, a pause of 5 Farnsworth units at `TX Eff. Speed` between two characters is an error,
  like a wrong character. It counts only after the first correct character of the attempt and before the item is
  complete. Character sessions do not change.
- Word sessions pass at 80 % of the count, rounded up: 8 of 10, 80 of 100. This applies to every word session,
  also the final word levels with 10 to 100 words. Character sessions stay at 45 of 50 (90 %).

Resolved by the user on 2026-10-07 (level selection, section 5.16, UX-53 to UX-57):

- Receiving and Sending open with a start screen that selects the level. The session end screen has the same
  selector. The user can select L1 up to the earned level.
- `prev` and `next` step by one, by press and by auto-repeat, and stop at the limits. Receiving keeps tap mode off on
  these two screens. Long events do nothing there.
- Selector line `<  L5 of 20  >` and a description in short words: `New char F`, `K and M`, `Words of 4`.
- After a pass, the end screen preselects the next level. After a fail, the same level. A pass below the earned level
  does not change the stored level.
- The main menu shows the earned level next to `Receiving` and `Sending`, at the current `RX Speed` or `TX Speed`.

Resolved by the user on 2026-10-08 (startup screen and `About`, sections 5.17 and 5.18, UX-58 to UX-63):

- A startup screen shows for about 5 s after power-on, close to the mockup of the user, with `CW Trainer` in the
  8 x 16 font. Any button skips it to the main menu and does nothing else.
- Later on 2026-10-08, the user changed the time of the startup screen from 2 s to 5 s (`MENU_SPLASH_MS` 2000 ms
  to 5000 ms, UX-59). The skip rules, the held button at power-on and the recovery order (UX-60) do not change.
- The main menu has the item `About` after `Settings`. Its screen shows the name, the mod, the version and the link
  in the layout that the user chose.
- The version comes from the build macro `FIRMWARE_VERSION`. It is `0.1.0` in this version.

Resolved by the user on 2026-10-15 (UX-64, `training_spec.md` D-T44):

- After the third wrong attempt in Receiving, the answer stays until an `enter` tap. A long `enter` plays it again.
  Row 7 shows `Next`, or `Finish` on the last item, above `enter`. Sending keeps its timed answer.

Resolved by the user on 2026-10-15 (start screen and split end screen, UX-65 to UX-70). These decisions replace parts
of the decisions of 2026-10-07 above:

- The level description of the start screen uses the 8 x 16 font at every level kind, in the place of the item
  line. The selector moves to row 1, and a label shows in row 2.
- In Sending, the start screen always shows the code of the new character in row 5, also with `Show CW Code` =
  `Off`. Receiving keeps row 5 blank.
- The end screen shows only the score and the result. An `enter` press there opens the start screen at the
  preselected level. A second `enter` starts the session. The end screen has no selector.
- `ui-ux-embedded-designer` chose the texts: the labels `New chars` and `New char`, no label at a word level, the
  large texts `K M`, the character text and `Words of <len>`, the end screen button `OK`, and the L1 code gap of
  9 px.

Resolved by the user on 2026-10-16 (plan "Sidetone ramp duration setting", UX-71 to UX-73):

- A `Settings > CW` item sets the rise and fall time of the tone: 4 ms to 12 ms, step 1 ms, default 6 ms.
- The CW list gets the eighth item and scrolls with the rule of section 5.5 (UX-5).
- The Ramp edit plays a preview, as the Tone edit does.
- `ui-ux-embedded-designer` chose the label `Ramp`, the value text `4 ms` .. `12 ms`, fw 5, the place after `Tone`,
  the window rule and the preview hooks.

Resolved by the user on 2026-11-02 (plan "Unlimited attempts and word skip in the training modes", UX-74 to UX-78):

- A new `Settings > Training` section holds `RX Attempts`, `TX Attempts`, `Max Word Length` and `Show CW Code`. The
  last two move from `Settings` and keep their stored values.
- Each training mode has its own attempt setting: 3 attempts, or no limit.
- A long `next` skips the current item in both modes, with every attempt setting. The skip ends the item as the third
  wrong attempt does.
- The score and the level logic do not change.
- `ui-ux-embedded-designer` chose the labels, the choice texts `3` and `Unlimited`, the status `Try <N>` with the cap
  `Try 99+`, the skip texts `Skipped. The answer is:` and `Skipped`, and the Sending skip screen.

Resolved by the user on 2026-11-03 (plan "`TX Char Marker` setting for the Sending bar", UX-79 to UX-81):

- `Settings > Training` gets the last item `TX Char Marker`, with the choice texts `Off` and `On`, default `On`.
- With `Off`, Sending shows no bar while the user keys a word (changed on 2026-11-04, UX-82). A result with a wrong check (a wrong character, a pause
  error, the third wrong attempt, a skip) always shows the bar under the failed character.
- Sending only. The setting is read once at the mode start.
- `ui-ux-embedded-designer` chose the choice order `On`, `Off`, the field width 3 and the screens of section 5.13.5.
- Q-17 (answered on 2026-11-03): the edit order of `TX Char Marker` stays `On`, then `Off`. `Show CW Code` keeps
  `Off`, `On` (UX-79). `architector` approved D8 (`training_spec.md` D-T66).

Resolved by the user on 2026-11-04 after a device test (UX-82), a change of the 2026-11-03 rule above:

- With `TX Char Marker` = `Off`, Sending shows the bar under the first character of a word item while the user has
  keyed no correct character of the attempt: at the start of every word item and at every retry. After the first
  correct character, the bar goes off for the rest of the attempt.
- `On`, the result rules, character items and Receiving do not change.
Resolved by the user on 2026-11-03 (plan "Free Training section with the Callsigns program", `training_spec.md`
section 23, UX-83 to UX-91):

- A new main menu item `Free Training`, after `Sending`, holds programs that never change the learning progress. The
  first program is `Callsigns`.
- The configuration screen has `Mode` (RX or TX) and `Chars` (Learned or Full), and a start action. The rows act as
  the choice rows of Settings. The values stay in RAM until a power-off.
- Learned with no digit learned shows a message and does not start.
- A session has 20 callsigns. The end screen shows the score with no pass or fail. `enter` there opens the
  configuration screen. `menu/back` on the configuration screen opens the Free Training list. A long `menu/back`
  opens the Free Training list from every state.
- `ui-ux-embedded-designer` chose the focus on `Start` at each opening and the value `Learned L<n>` (U-40). The
  designer also chose the message `No digit learned yet` / `Use Full or reach L25` and the header text `Callsigns`.
  The free end screen shows only the score. `menu/back` on the end screen opens the Free Training list (U-43). Gate
  G2: the user approves this screen specification before T20 Part B starts.

Resolved by the user on 2026-11-11 (grilling session, `training_spec.md` section 24, UX-92 to UX-100):

- Free Training gets the second program `Vary Speed`, under `Callsigns`. Each item has its own item speed, from 5 WPM
  to the speed setting of the mode. A replay and a retry keep the speed of the item.
- The configuration screen has `Mode`, `Chars`, `Content Type` (`Random`, `Callsigns`), `Length` (`3` to `8`) and
  `Vary Length` (`On`, `Off`), then `Start`. The values stay in RAM until a power-off, separate from Callsigns.
- With Content Type `Callsigns`, `Length` and `Vary Length` show `-`, and the focus skips them.
- The default Length comes from the Koch word length of the Mode, at least 3. Each `Mode` step sets it again. The
  user changed the rule at a character level on 2026-11-13 (below).
- With Learned and no digit, Callsigns content blocks with the message of Callsigns. Random never blocks.
- The session, the free end screen and the leave paths are those of Callsigns. The header shows `Vary Speed` and the
  item speed pair.
- `ui-ux-embedded-designer` chose the layout, the `-` text, the message place in rows 4 and 5, the header columns
  and the pixels of the `Content Type` row (UX-95).

Resolved by the user on 2026-11-12 (`training_spec.md` section 26, UX-101 to UX-105):

- A Vary Speed session shows the speed pair a second time, under the item, on a black background. The header keeps
  its pair. Koch and Callsigns sessions do not change.
- `ui-ux-embedded-designer` chose the rows (Receiving row 5, Sending row 6), the text `<w>/<e> WPM`, the shape and the
  rule of the Sending answer state (UX-104).

Resolved by the user on 2026-11-13 (`training_spec.md` section 27, D-T155 to D-T157, U-59):

- At a character level, the default Length of Vary Speed comes from the last word level below that level.
  `Max Word Length` clamps it, and it is at least 3. L1 and L2 give 3. Word levels and the final word phase do not
  change. The `Mode` step and power-on rules do not change (section 5.22.2, V-243, V-265).

Resolved by the user after the training specification:

- Q-11: word items and the word keyboard hold no prosign (UX-48, `training_spec.md` D-T4).
- Q-12: the Koch set has 43 characters. The 44 of the plan was a counting error (`training_spec.md` D-T3).

Resolved by `architector` for the training modes (`training_spec.md`): the shown level is the index plus 1,
saturated at 65535 (D-T5, was Q-13). Tap mode on the Receiving screen (D-T7, U-11). A Sending retry starts the whole
item again (D-T6, U-15). A failed reset shows `Not saved` (D-T11, U-17). Also:

- Q-14 (replaced in Receiving by UX-64 and `training_spec.md` D-T44: the answer waits for an `enter` tap):
  `training_hold_result()` holds RESULT while the answer plays. `TRAINING_FAILED_MS` starts at the first poll
  that sees the player idle (`training_spec.md` D-T14).
- Q-15: the Sending event rules of section 5.13.2 are adopted as proposed (`training_spec.md` D-T15 and D-T16).

Resolved by `architector` on 2026-10-08: Q-16. `firmware/cmake/firmware_version.cmake` stops the configure step
when the version has more than 17 characters, and a compile-time check in `menu_tree.c` stops the build too
(`menu_subsystem_spec.md` D-A15).

| ID | Question | Impact | Owner |
| --- | --- | --- | --- |
| Q-5 | The datasheet advises against EEPROM writes at low supply voltage. The board has no documented battery-voltage input. | A save at a low battery can corrupt the record (then F-2 applies). | `architector` |
| Q-10 | `Show CW Code` has no effect on Free Input. Does the user want the dots and dashes of each character there later? | A second line per character halves the text area. Not in this plan. | user |
| Q-T4 | `training_spec.md` 24.12: the label `Content Type` breaks the fit rule of section 5.3 for fw 9. Keep it with the layout of UX-95, or use a label of 11 characters or fewer? | Until the user answers, UX-95 holds. A shorter label removes the exception and uses the standard field of fw 9. D-60 gives the user the evidence. | user (through `architector`) |
| Q-18 | `training_spec.md` D-T144 lets the speed band add a page only at the session start and the GAP step. The END step opens the free end screen, and a long `menu/back` opens the Free Training list. Both must remove the band, so both change the band page (section 5.22.9.5, C-22). | One more page transfer at END and at the leave. Both are screen changes with 7 or 8 pages already. The end screen does not change (UX-100). | Answered by `architector` at gate G3: `training_spec.md` D-T148 allows the band page at END and at the leave. |
| Q-19 | If both reasons apply, `training_spec.md` D-T170 (provisional) shows the "no digit" message first. UX-109 shows only the slash message with `Portable` `On`, at every level below L34. | With D-T170, `On` at L1 to L24 shows `reach L25`, and at L25 a second message shows `reach L34`. UX-109 names L34 at once and needs one flag bit only. The check at the start action changes (28.6, C-27). F39 then also covers counts 0 to 17. | Answered by `architector` at gate G5: `training_spec.md` D-T180 accepts the message rule of UX-109. F39 covers the counts 0 to 23. |
| Q-20 | `training_spec.md` 28.5 has the bound p (n - 1) + 8 <= 124. It gives p = 12 at n = 10 and p = 8 at n = 14. UX-106 gives p = 13 and p = 9, with the bound 125. The formula of D-T171 does not change. | At p = 8, two bars have 1 blank px, so the slots of a 14-character item can read as one line (R-T33). The bound 125 uses x 126, which D-T161 (1) allows. AC-T98 and M65 use the table. | Answered by `architector` at gate G5: `training_spec.md` D-T181 accepts the bound 125 and the table of UX-106. |
