# User manual

This manual is for the custom firmware of the Putikeeg CW Trainer (board `CW_MINI_V2.0D`). It tells you how to use
the menu, the settings, the Free Input mode, the training modes `Receiving` and `Sending`, and Free Training. The
[release notes](release_notes.md) list the changes of each version. To find the version of your firmware, see
[Firmware version](#firmware-version).

## What this version does

This version has the menu, the settings, the display controls, the [Free Input](#free-input) mode and the
[Koch training](#koch-training) modes:

- In `Free Input`, you key Morse code with a paddle or a straight key. You hear the sidetone, and the screen shows
  the decoded text. The keyer has three key types: `Straight`, `Iambic A` and `Iambic B`.
- In `Receiving`, the device plays Morse code and you pick the characters with the buttons. In `Sending`, the
  device shows characters and words and you key them. Both modes teach the characters in Koch order, one level at
  a time. Before each session, you choose the level. You can repeat each level up to the level that you reached.
  Each mode has its own attempt setting: 3 attempts for each item, or unlimited attempts. In both modes, a hold of
  `next` skips the current item (see [Skip an item](#skip-an-item)). In Sending, you can hide the bar under the
  next character of a word after the first correct character (see
  [TX Char Marker setting](#tx-char-marker-setting)).
- In [Free Training](#free-training), the program `Callsigns` gives sessions of 20 callsigns in Receiving or in
  Sending. The program `Vary Speed` gives sessions of 20 items, and each item has its own speed. With the
  `Portable` row, the callsigns can have a portable form, for example `DL/UT2UBM/P`. Free Training never changes
  your training levels.
- The device makes these sounds: the sidetone in Free Input and Sending, the Morse playback in Receiving, and the
  preview of the `Tone` and `Ramp` settings (see [Tone and Ramp preview](#tone-and-ramp-preview)). `Ramp` sets how
  fast each tone starts and stops (see [Ramp setting](#ramp-setting)). The volume knob sets the loudness. With
  headphones plugged in, the headphones play instead of the speaker.
- The device stores your training level for each mode and each speed. It stores no other statistics.
- `Backlight` and `Contrast` change the display. The other settings set Free Input and the training modes (see
  [Settings for training](#settings-for-training)).
- At each start, the [startup screen](#startup-screen) shows the name and the firmware version for 5 s. The main
  menu item [`About`](#about) shows the name, the version and the link to the project.

## Buttons

The device has four control buttons and an `on/off` button.

| Button | In a list | While you edit a value |
| --- | --- | --- |
| `menu/back` | Goes back one level. In the main menu it does nothing. | Ends editing and keeps the value. |
| `prev` | Moves the cursor up. | Decreases the value, or selects the previous choice. |
| `next` | Moves the cursor down. | Increases the value, or selects the next choice. |
| `enter` | Opens the selected item. | Ends editing and keeps the value. |

Notes:

- **`enter` is shared with the paddle socket.** The tip contact of the key/paddle socket is connected to `enter`.
  In the menu and in Receiving, a paddle dit contact or a straight key acts as `enter`. This is also true on the
  [start screen](#choose-a-level) and the [session end screen](#session-end-screen) of Sending. In the menu, a key
  that stays closed gives only one `enter`. The other buttons continue to work. In Free Input and in a Sending
  session, the keyer uses this contact. Then `enter` keys like the tip contact (see
  [The enter button in Free Input](#the-enter-button-in-free-input)).
- If you insert a plug into the paddle socket while the menu shows, the device can see one `enter`. Then it can
  open an item or start editing. Press `menu/back` to go back. Nothing changes. If it opens `Receiving` or
  `Sending`, the start screen shows. If it opens `Callsigns` or `Vary Speed`, the configuration screen shows.
  Press `menu/back` to go back. If it opens Free Input, hold `menu/back` to go
  back (see [Hold a button in a mode screen](#hold-a-button-in-a-mode-screen)). On the start screen, a plug
  insertion can start a session (see [Choose a level](#choose-a-level)). On the session end screen, it can open the
  start screen (see [Session end screen](#session-end-screen)). In Receiving, a plug insertion can select the
  `enter` group of the keyboard (see [Key or paddle in Receiving](#key-or-paddle-in-receiving)).
- **Hold for auto-repeat.** To repeat the action of `prev` or `next`, hold the button. The first repeat comes
  after 0.4 s. After that, the action repeats every 0.08 s (12.5 steps per second). `enter` and `menu/back` do
  not repeat. In the menu lists, a longer hold does nothing more. The level selector of the training modes also
  repeats (see [Choose a level](#choose-a-level)).
- **Wrap in lists.** A press of `next` on the last item moves the cursor to the first item. A press of `prev` on
  the first item moves it to the last item. When you hold the button, the cursor stops at the end of the list.
- A button that is held while you switch on the device does nothing until you release it and press it again.
  It does not skip the [startup screen](#startup-screen). The only exception is the
  [display recovery start](#display-recovery-start).
- From left to right on the case, the four buttons are `menu/back`, `prev`, `next` and `enter`. `prev` means up or
  decrease, and `next` means down or increase.

## Screens

- The top row is the title bar. It shows the name of the current menu, for example `Settings > CW`.
- A highlight band shows the selected item.
- An item with `>` at the right edge opens a submenu.
- A value item shows its value at the right side of the row.
- In the main menu, `Receiving` and `Sending` show your level at the right side of the row, for example `L12` (see
  [Level in the main menu](#level-in-the-main-menu)).
- The screen has room for 7 items. A list with more items scrolls (see [Scroll in a long list](#scroll-in-a-long-list)).

### Scroll in a long list

In this version, only `Settings > CW` has more than 7 items. It has 8 items, and the screen shows 7 of them at a
time. The other lists show all their items.

In `Settings > CW`, the title bar also shows the position of the cursor at its right end, for example `1/8`. The
first number is the item of the cursor. The second number is the number of items. The mark has the same
inverted colors as the title.

```text
Settings > CW         1/8
Tone             600 Hz
Ramp               6 ms
RX Speed         32 WPM
RX Eff. Speed    32 WPM
TX Speed         20 WPM
TX Eff. Speed    20 WPM
Key Type       Iambic B
```

- When the cursor moves down past the last row, the list moves up by one row. `Paddle` then shows in the last row,
  and `Tone` goes out of view. The cursor stays in the last row.
- When the cursor moves up past the first row, the list moves down by one row.
- When the cursor wraps from `Paddle` to `Tone`, the first 7 items show. When it wraps from `Tone` to `Paddle`, the
  last 7 items show.
- A speed and its effective speed always show together.
- When you open `Settings > CW`, the cursor is on `Tone`, and the first 7 items show.

## Startup screen

Each time you switch on the device, the startup screen shows for about 5 s. The startup screen shows:

```text

                Putikeeg
 CW Trainer

 mod by UT2UBM


                 v<version>
```

- `CW Trainer` shows in large characters.
- The bottom row shows `v` and the [firmware version](#firmware-version), at the right side.
- The screen does not change while it shows. It has no countdown and makes no sound.

After 5 s, the main menu shows with the cursor on `Receiving`.

To skip the startup screen, press any of the four buttons. The main menu shows at once. The press only ends the
startup screen: it does not move the cursor and does not open an item. A closure of the tip contact of the
key/paddle socket is an `enter` press, so it also skips the screen. A plug insertion can do the same.

If you keep the button held after the skip, the main menu acts on the hold as usual. For example, a held `next`
moves the cursor after 0.4 s.

On a [display recovery start](#display-recovery-start), the `Display Defaults` message comes after the startup
screen, before the main menu.

## Menu structure

After the [startup screen](#startup-screen), the main menu `CW Trainer` shows. The cursor is on `Receiving`. The
main menu has six items.

```text
CW Trainer
├── Receiving           Koch training: listen and pick the characters
├── Sending             Koch training: read and key the characters
├── Free Training
│   ├── Callsigns       listen to or key callsigns, with no level change
│   └── Vary Speed      listen to or key items, each at its own speed
├── Free Input          key and decode Morse code
├── Settings
│   ├── CW
│   │   ├── Tone
│   │   ├── Ramp
│   │   ├── RX Speed
│   │   ├── RX Eff. Speed
│   │   ├── TX Speed
│   │   ├── TX Eff. Speed
│   │   ├── Key Type
│   │   └── Paddle
│   ├── Training
│   │   ├── RX Attempts
│   │   ├── TX Attempts
│   │   ├── Max Word Length
│   │   ├── Show CW Code
│   │   └── TX Char Marker
│   ├── Prosigns
│   ├── Display
│   │   ├── Backlight
│   │   └── Contrast
│   └── Reset Statistics
└── About               name, firmware version and project link
```

`RX` means receive. `TX` means send.

- When you open a submenu, the cursor is on its first item.
- When you go back with `menu/back`, the cursor is on the item that you opened.
- The menu has no timeout. It stays on the current screen until you press a button.

## Hold a button in a mode screen

`Receiving`, `Sending` and `Free Input` are mode screens. In Free Input and in a Sending session, a short press of
a button does nothing. This protects your work from a press by accident. Receiving uses short presses as keyboard
keys (see [The group keyboard](#the-group-keyboard)). To give a command, hold the button for about 0.8 s.

| Hold this button | In `Free Input` | In `Receiving` | In `Sending` |
| --- | --- | --- | --- |
| `menu/back` | Leaves Free Input. The main menu shows with the cursor on `Free Input`. The text is lost. | Leaves the session. The main menu shows with the cursor on `Receiving`. | Leaves the session. The main menu shows with the cursor on `Sending`. |
| `prev` | Clears the text. | Undoes one step of the answer. | Does nothing. |
| `next` | Draws a line under the text. | Skips the item (see [Skip an item](#skip-an-item)). | Skips the item (see [Skip an item](#skip-an-item)). |
| `enter` | No hold action. `enter` keys like the tip contact. | Plays the item again from its start, while the item shows. After the third wrong attempt or a skip, plays the answer again. | No hold action. `enter` keys like the tip contact. |

How to hold a button:

1. Push and hold the button.
2. Wait until the screen changes. This takes about 0.8 s. The action comes while you hold the button.
3. Release the button.

Notes:

- The screen shows no hint about these holds. The device gives no beep and no progress mark. The change of the
  screen is the only signal.
- One hold gives one action. A longer hold does nothing more.
- Only Receiving has a hold of `enter`. In Free Input and in a Sending session, `enter` keys like the tip contact.
- If you hold `prev` and `next` together in Free Input, the device clears the text and then draws a line.
- A `Callsigns` or `Vary Speed` session of [Free Training](#free-training) uses the holds of `Receiving` or
  `Sending`. There, a hold of `menu/back` opens the `Free Training` list, with the cursor on the program.

### Receiving and Sending

A session that you leave with a hold of `menu/back` is lost. Your level does not change.

The table above is for a session. The start screen and the session end screen are different. There, each button
acts at the push, and a hold gives no command:

- A press of `menu/back` opens the main menu.
- On the start screen, `prev` and `next` change the level. A hold repeats the step. `enter` starts a session (see
  [Choose a level](#choose-a-level)).
- On the session end screen, `enter` opens the start screen. `prev` and `next` do nothing (see
  [Session end screen](#session-end-screen)).

## Free Input

In Free Input you key Morse code. The device plays the sidetone and shows each decoded character on the screen.
Use it to practise your sending.

### Before you start

1. Set the keyer in `Settings > CW`. Free Input reads these settings each time it opens:
   - `Key Type`: `Straight`, `Iambic A` or `Iambic B` (see [Key types](#key-types)).
   - `Paddle`: which lever gives the dits (see [Paddle setting](#paddle-setting)).
   - `TX Speed` and `TX Eff. Speed`: the speeds that the keyer and the decoder use (see
     [Speeds and pauses](#speeds-and-pauses)).
   - `Tone`: the pitch of the sidetone.

   Free Input also reads `Settings > Prosigns` each time it opens. It sets how the screen shows AR, BT, KN and AS
   (see [Prosigns setting](#prosigns-setting)).
2. Press `menu/back` until the main menu shows. When you leave `Settings`, the device saves the changed settings.
3. Insert the plug of the key or paddle into the key/paddle socket.

> **Insert the plug before you open Free Input.** At the start of Free Input, the keyer ignores each closed contact
> until it opens. A plug that you insert while Free Input is open can close a contact for a long time. Then the
> tone does not stop (see [Problems in Free Input](#problems-in-free-input)). The device has no time limit for a
> closed contact.

### Start, key and leave

1. In the main menu, select `Free Input` and press `enter`. The screen shows the title `Free Input` and an empty
   text area.
2. Key your text. You hear each element at once. After each character, the character shows on the screen.
3. To leave, hold `menu/back` for about 0.8 s. The main menu shows with the cursor on `Free Input`.

Notes:

- The `enter` press that opens Free Input gives no dit and no tone. This is also true for a dit lever that you use
  as `enter`. If the contact stays closed, Free Input ignores it until it opens. After that, it keys as normal.
- **When you leave Free Input, the text is lost.** The device does not store it. A power loss also deletes the text.
- If you hold a lever closed while you leave, no menu item opens. After you release the lever, `enter` works again.
- If a tone sounds when you leave, it stops at once.
- Free Input has no timeout. It stays open until you hold `menu/back`.
- The settings cannot change while Free Input is open. To change a setting, leave Free Input, change the setting,
  and open Free Input again.
- `RX Speed`, `RX Eff. Speed` and the settings in `Settings > Training` have no effect on Free Input.

### What the screen shows

The top row shows the title `Free Input`. Below it, the text area has 7 lines of 25 characters.

- Letters show as capitals.
- The screen does not show a cursor, and it does not show the dits and dahs of the character in progress. You hear
  them.
- When a line is full, the next character starts a new line. A word can break across two lines. A prosign text,
  for example `<AR/+>`, can also break across two lines.
- When all 7 lines are full, the text moves up by one line. The top line of text goes away. The title stays.
- A line never starts with a space.

The decoder knows these characters:

- The letters `A` to `Z` and the digits `0` to `9`.
- The signs `.` `,` `?` `/` `=` `+` `-` `(` `)` `&` `_` `"` `@` `'` `;` `!` `:`.
- The prosigns AR, BT, KN, AS and SK.

The signs `+`, `=`, `(` and `&` have the same code as the prosigns AR, BT, KN and AS. The
[Prosigns setting](#prosigns-setting) sets how these four codes show:

| Prosign | Code | `Punctuation` | `Prosign` | `Both` (default) |
| --- | --- | --- | --- | --- |
| AR | `.-.-.` | `+` | `<AR>` | `<AR/+>` |
| BT | `-...-` | `=` | `<BT>` | `<BT/=>` |
| KN | `-.--.` | `(` | `<KN>` | `<KN/(>` |
| AS | `.-...` | `&` | `<AS>` | `<AS/&>` |
| SK | `...-.-` | `<SK>` | `<SK>` | `<SK>` |

SK has no punctuation mark. It always shows as `<SK>`.

How to read a prosign text:

- `<` opens a prosign text and `>` closes it. In Free Input, `<` and `>` appear only in prosign texts. All
  characters between them are one prosign.
- With `Both`, the `/` inside the brackets separates the name and the mark. A keyed `/` (`-..-.`) shows outside the
  brackets. For example, AR and then a keyed `/` with no pause give `<AR/+>/`.
- A prosign text has up to 6 characters. Each character of the text goes to the next free place, as all other
  text does. So at the end of a line, the text can split: for example `<AR` at the end of one line and `/+>` at the
  start of the next line. The `>` shows where the text ends.

**`*` means "unknown".** The screen shows `*` for these cases:

- A pattern that is not in the list above.
- A pattern with more than 6 elements, for example the 8-dit error sign.
- Lost keyer events. The cause is a display that falls far behind the keyer (about 0.3 s at 50 WPM). This is
  rare. The text continues after the `*`.

`*` has no Morse code, so it never stands for a correct character.

### Clear the text and draw a line

- **Clear:** hold `prev` for about 0.8 s. The text area goes blank. The title stays. The elements of the character
  in progress are dropped, so the next character starts with its first element. The device does not ask before it
  clears, and you cannot undo a clear. A tone that sounds continues until the contact opens.
- **Line:** hold `next` for about 0.8 s. The device draws one horizontal line on a new row. The next character
  starts on the row below the line. Use it to separate practice blocks. A character in progress shows after the
  line. Two holds give two lines.

### Key types

Set the key type with `Settings > CW > Key Type`.

| `Key Type` | Use it with | What the keyer does |
| --- | --- | --- |
| `Straight` | A straight key, a bug, or one paddle lever as a key. | Both contacts key. The tone sounds while a contact is closed. A mark shorter than 2 dits is a dit. A mark of 2 dits or longer is a dah. `Paddle` has no effect. |
| `Iambic A` | A paddle with two levers. | The dit lever gives dits and the dah lever gives dahs, for as long as you hold the lever. A dah is 3 dits long, and the space between two elements is 1 dit. If you squeeze both levers, the keyer gives dits and dahs in turn. A squeeze from rest starts with a dit. When you release both levers during a squeeze, the keyer completes the current element and stops. |
| `Iambic B` | A paddle with two levers. | The same as `Iambic A`, with one difference: when you release both levers during a squeeze, the keyer adds one more element of the other kind. |

More rules for `Iambic A` and `Iambic B`:

- A short tap on the other lever during an element or during the space after it adds that element.
- A short tap on the same lever during the space after an element repeats the element.
- In `Iambic A`, the keyer can see a tap as a squeeze: you close the other lever while the first lever is still
  closed. You then release both levers before the space ends. In this case, `Iambic A` adds no element, and
  `Iambic B` adds it. Some other keyers act differently in this case.

The default key type is `Iambic B`.

### Paddle setting

`Settings > CW > Paddle` sets which contact gives the dits:

| `Paddle` | Tip contact (and the `enter` button) | Ring contact |
| --- | --- | --- |
| `Normal` (default) | dit | dah |
| `Reversed` | dah | dit |

With `Key Type` = `Straight`, both contacts key, so `Paddle` has no effect.

### Prosigns setting

`Settings > Prosigns` sets how Free Input shows the prosigns AR, BT, KN and AS. It is the third item of
`Settings`, after `Training`.

| `Prosigns` | AR shows as | What shows |
| --- | --- | --- |
| `Punctuation` | `+` | The punctuation mark only. |
| `Prosign` | `<AR>` | The name of the prosign in angle brackets. |
| `Both` (default) | `<AR/+>` | The name and the mark in angle brackets, with `/` between them. |

- SK always shows as `<SK>`.
- The table in [What the screen shows](#what-the-screen-shows) gives the texts of all five prosigns.
- A change applies the next time you open Free Input. The menu shows no preview of the text, and the device makes
  no sound.
- `Receiving` and `Sending` also use this setting for BT, SK and AR (see
  [Settings for training](#settings-for-training)).

### The enter button in Free Input

In Free Input, the `enter` button is connected to the same contact as the tip of the paddle socket. So `enter`
keys like the tip contact: dits with `Paddle` = `Normal`, dahs with `Paddle` = `Reversed`. With
`Key Type` = `Straight`, `enter` works as a straight key. You can use it to try Free Input without a key.

### Mono plug and straight key

A mono plug connects the ring contact to the sleeve, so the ring contact is always closed. At the start of Free
Input, the keyer ignores each closed contact until it opens. So a straight key with a mono plug works on the tip
contact. Insert the plug before you open Free Input, and set `Key Type` to `Straight`.

### Speeds and pauses

The keyer and the decoder use `TX Speed` and `TX Eff. Speed`. The decoder does not adapt to your speed. Key at the
speed of the settings.

- **Dit length:** `TX Speed` sets it. One dit is 1200 / WPM milliseconds. Example: 60 ms at 20 WPM.
- **Character end:** after a pause of 2 dits, the character shows on the screen. The pause starts at the end of the
  last element.
- **Word space:** a pause of 5 units of the `TX Eff. Speed` spacing gives a word space. With `TX Eff. Speed` equal
  to `TX Speed`, this is 5 dits. A lower `TX Eff. Speed` needs a longer pause.
- **Straight key:** a mark shorter than 2 dits is a dit. A mark of 2 dits or longer is a dah.

Examples (values are rounded):

| `TX Speed` | `TX Eff. Speed` | Dit | Character end and straight-key dah limit | Word space |
| ---: | ---: | ---: | ---: | ---: |
| 5 WPM | 5 WPM | 240 ms | 480 ms | 1200 ms |
| 20 WPM | 20 WPM | 60 ms | 120 ms | 300 ms |
| 20 WPM | 10 WPM | 60 ms | 120 ms | 1090 ms |
| 20 WPM | 5 WPM | 60 ms | 120 ms | 2669 ms |
| 32 WPM | 32 WPM | 38 ms | 75 ms | 188 ms |
| 50 WPM | 50 WPM | 24 ms | 48 ms | 120 ms |

### Sidetone

- The pitch is the `Tone` setting. The volume knob sets the loudness. With headphones plugged in, the headphones
  play instead of the speaker. A headphone plug change takes effect at the next silence.
- With `Straight`, the tone follows the contact.
- With `Iambic A` and `Iambic B`, the tone starts with the element and ends with it.
- The tone rises and falls in the `Ramp` time, to prevent clicks (see [Ramp setting](#ramp-setting)).
- The keyer runs in a timer interrupt, so the display never delays the tone.
- In the menu, the paddle gives no tone.

### Problems in Free Input

| Problem | Possible cause | What to do |
| --- | --- | --- |
| You cannot leave Free Input. | A short press does nothing in Free Input. | Hold `menu/back` for about 0.8 s, until the main menu shows. |
| The tone does not stop, or the keyer sends dahs or dits without end, and no new character shows. | You inserted the plug while Free Input was open. A mono plug closes the ring contact. | Hold `menu/back` to leave. Then open Free Input again. Insert the plug before you open Free Input. |
| A short tone sounds, and an extra character (`E`, `T` or `*`) can show. | You inserted or removed a plug while Free Input was open. | To remove the extra character, hold `prev` to clear the text. |
| Dits and dahs are on the wrong levers. | `Paddle` does not match your paddle. | Change `Settings > CW > Paddle`. |
| Many characters are wrong or show as `*`. | Your speed is different from `TX Speed`. The decoder does not adapt. | Set `TX Speed` near your keying speed. |
| Word spaces come too often or too rarely. | The pause for a word space comes from `TX Eff. Speed`. | Change `TX Eff. Speed`. A lower value needs a longer pause. |
| The text is gone. | You left Free Input, or the power went off. | The device does not store the text. |
| The screen shows `Free Input` and no text, and no tone sounds. | No key is connected. | Connect the key. The `enter` button keys the tip contact. |

## Koch training

`Receiving` and `Sending` are the two training modes. They use the Koch method: you start with two characters at
the character speed that you set, and each passed session adds a new character.

- In `Receiving`, the device plays a character or a word in Morse code. You pick the characters with the buttons.
- In `Sending`, the device shows a character or a word. You key it with a paddle or a straight key.

Each mode has its own level. The level sets the characters and the length of the session.

When you open `Receiving` or `Sending`, no session starts. The [start screen](#choose-a-level) shows first. On it,
you choose the level and start the session.

### Levels and sessions

A session is a set of items. An item is one character or one word. The device teaches 43 characters in this order:

```text
K M R S U A P T L O W I . N J E F 0 Y , V G 5 / Q 9 Z H 3 8 B ? 4 2 7 C 1 D 6 X BT SK AR
```

BT, SK and AR are prosigns. The sessions come in a fixed order. Two character sessions add two new characters.
Then a word session uses all characters that you learned:

| Level | Session | Characters | Items |
| --- | --- | --- | --- |
| L1 | Characters | K and M | 50 characters |
| L2 | Characters | K, M and the new R | 50 characters |
| L3 | Words | K, M, R | 10 words |
| L4 | Characters | Adds S | 50 characters |
| L5 | Characters | Adds U | 50 characters |
| L6 | Words | K, M, R, S, U | 10 words |
| ... | The same pattern: two character sessions, then one word session | ... | ... |
| L61 | Characters | Adds SK | 50 characters |
| L62 | Characters | Adds AR, the last character | 50 characters |
| L63 | Words | All characters | 10 words |
| L64 and higher | Final word sessions | All characters | 10 words at L64. Each level adds one word, up to 100 words from L154. |

The final word sessions have no end. After L154, each level has 100 words.

Rules for the items:

- In a character session, about half of the items are the new character. The earlier characters share the other
  half equally. At L1, K and M come equally often.
- A word is a random group of the characters that you learned. A word never contains BT, SK or AR. These three
  prosigns come only in character sessions.
- The first two word sessions have words of 2 characters. The next two have words of 3 characters. The length grows
  by one character every two word sessions.
- `Settings > Training > Max Word Length` sets the longest word: 4 to 8 characters, default 5. The final word
  sessions always use words of `Max Word Length` characters.

Rules for a pass:

- The score counts only the items that you answer correctly on the first attempt. A retry or a skip never adds to
  the score. This is also true with unlimited attempts (see [Results and attempts](#results-and-attempts)).
- To pass a character session, you need 90 % of the items: 45 of 50 characters.
- To pass a word session, you need 80 % of the words, rounded up: 8 of 10 words, 80 of 100 words. This rule
  applies to every word session, also to the final word sessions.
- A pass at your [earned level](#choose-a-level) moves you to the next level. A fail does not change your level.
- You can choose each level from L1 up to your earned level (see [Choose a level](#choose-a-level)).
- `Reset Statistics` sets all levels back to L1 (see [Reset Statistics](#reset-statistics)).

### Choose a level

Your **earned level** is the level that the device stores for the mode at the current speed (see
[Progress](#progress)). It is the highest level that you can choose. To get a higher level, pass a session at your
earned level.

#### The start screen

When you open `Receiving` or `Sending` from the main menu, the start screen shows. When you press `enter` on the
[session end screen](#session-end-screen), the start screen also shows. No session runs, and the device makes no
sound. From the main menu, the start screen shows your earned level first. From the session end screen, it shows
the level of the next session first (see [The level after a session](#the-level-after-a-session)).

Example: Sending, earned level L20, `TX Speed` 20 WPM and `TX Eff. Speed` 20 WPM. The new character of L20 is J:

```text
TX 20/20 L20         1/50
     <  L20 of 20
        New char
            J
            J
           .---

          Start
```

| Row | Example | Meaning |
| --- | --- | --- |
| Header | `TX 20/20 L20         1/50` | The header of the session that you can start. The level is the level that you chose. The item field shows `1/` and the number of items of that level. |
| Selector | `<  L20 of 20` | The level that you chose, and your earned level. `<` and `>` show which steps are possible. |
| Label | `New char` | The kind of the level: `New chars` at L1, `New char` at a character level. At a word level, this row is blank. |
| Description | `J`, in large characters | What the level that you chose teaches. It shows in the middle of the screen, in the large characters of the items. |
| Code | `.---` | Sending only: the dots and dashes of the new character. In Receiving, this row is blank. |
| `Start` | `Start` | The highlight is always on `Start`. `enter` starts the session. |

The selector line:

- `L5 of 20` means: you chose L5, and your earned level is L20.
- `<` shows that `prev` can go one level down. At L1, `<` does not show.
- `>` shows that `next` can go one level up. At your earned level, `>` does not show.
- With an earned level of L1, the line is `L1 of 1`, with no `<` and no `>`.

The label, the description and the code:

| Level that you chose | Label | Description, in large characters | Code, Sending only |
| --- | --- | --- | --- |
| L1 | `New chars` | `K M`: the first two characters, K and M. | The dots and dashes of K, then of M. |
| A character level from L2 | `New char` | The new character of this level, for example `J`. | The dots and dashes of the new character. |
| A word level, also the final word levels from L64 | Blank | `Words of` and a number, for example `Words of 4`. Each word of the session has this number of characters. | Blank. |

L1 in Sending looks like this:

```text
TX 20/20 L1          1/50
         L1 of 1
        New chars
          K M
          K M
        -.-   --

          Start
```

A word level in Receiving looks like this. Your earned level is L20, and you chose L18:

```text
RX 20/15 L18         1/10
     <  L18 of 20  >

    Words of 4
    Words of 4


          Start
```

- The new character shows in the style of the [Prosigns setting](#prosigns-setting). For example, BT shows as
  `<BT/=>` with `Both`, `<BT>` with `Prosign` and `=` with `Punctuation`.
- In Sending, the code shows for each value of `Show CW Code`, also with `Off`. So you can see the code of the new
  character before you key it. In a session, `Show CW Code` still sets the [code row](#code-row).
- The code is the same for each `Prosigns` style.
- The word length comes from the level and from `Max Word Length` (see [Levels and sessions](#levels-and-sessions)).

#### Buttons on the start screen

| Button | Action |
| --- | --- |
| `prev` | One level down. At L1, it does nothing. |
| `next` | One level up. At your earned level, it does nothing. |
| `enter` | Starts the session at the level that you chose. A closure of the tip contact does the same. |
| `menu/back` | Opens the main menu, with the cursor on the mode. |

- Each button acts at the push.
- Hold `prev` or `next` to step quickly. The first repeat comes after 0.4 s. Then a step comes every 0.08 s (12.5
  levels per second). From L1, a hold of `next` reaches L20 in about 1.8 s. From L1 to L150 takes about 12 s.
- The level stops at L1 and at your earned level. It does not wrap.
- A step gives no sound. The new number and the new description on the screen are the only signals.
- A hold of `menu/back` or `enter` does nothing more than the push.
- The ring contact does nothing.
- The start screen has no timeout.

The level that you choose is not stored. When you leave the mode and open it again, the start screen shows your
earned level again.

> **Insert the plug before you open a training mode.** On the start and end screens, the tip is `enter`. A
> closure of the tip contact acts at once. A plug insertion can close the tip contact for a short time. Then a
> session can start without a press on the start screen. On the session end screen, the start screen can show
> without a press. If a session starts, hold `menu/back` for about 0.8 s to leave the session. A session that you
> leave does not change your level.

#### Replay a lower level

A session below your earned level is a replay. A replay never changes your earned level and never saves anything.
The rules:

- A pass below your earned level keeps the stored level.
- A pass at your earned level moves your earned level up by one and saves it.
- A fail does not change your level.

Example: your earned level is L20. You choose L5 and pass. The session end screen shows `Passed`. Press `enter`.
The start screen shows `<  L6 of 20  >`. Press `enter` again, and the next session is L6. Your earned level stays
L20, and the selector still goes up to L20.

#### The level after a session

After a session, the [session end screen](#session-end-screen) shows your result. Press `enter` there. The start
screen shows, with the level of the next session first:

- After a pass, the next level: the level of the session + 1.
- After a fail, the same level again.

After a pass at your earned level, the next level is your new earned level, for example `L14 of 14`. Before you
press `enter` again, you can choose another level with `prev` and `next`.

### Level in the main menu

In the main menu, `Receiving` and `Sending` show your earned level at the right side of the row:

```text
CW Trainer
Receiving           L12
Sending              L1
Free Training           >
Free Input
Settings                >
About
```

- `Receiving` shows the level at the current `RX Speed`. `Sending` shows the level at the current `TX Speed`. The
  effective speeds have no effect.
- The level changes after a pass at your earned level and after `Reset Statistics`. It can also change after a
  change of `RX Speed` or `TX Speed`. A replay and a [Free Training](#free-training) session do not change it.
- Each speed has its own level. So after a change of `RX Speed`, `Receiving` can show `L1`, although you trained at
  another speed. Set the speed back, and your level shows again.

### Settings for training

When you open a mode, the device reads its settings once. The start screen and each session use these settings. The
next session that you start after the session end screen keeps the same settings. To change a setting, leave the
mode: press `menu/back` on the start screen or the session end screen, or hold it during a session. Change the
setting, and leave `Settings` to save it. Then open the mode again.

| Setting | In `Receiving` | In `Sending` |
| --- | --- | --- |
| `Tone` | The pitch of the playback. | The pitch of the sidetone. |
| `Ramp` | The rise time and the fall time of the playback tone. | The rise time and the fall time of the sidetone. |
| `RX Speed` | The character speed of the playback. It also selects the stored level (see [Progress](#progress)). | No effect. |
| `RX Eff. Speed` | The effective speed of the playback. | No effect. |
| `TX Speed` | No effect. | The speed of the keyer and the decoder. It also selects the stored level. |
| `TX Eff. Speed` | No effect. | Shows in the header. It sets the pause limit between the characters of a word (see [Pause between characters of a word](#pause-between-characters-of-a-word)). |
| `Key Type`, `Paddle` | No effect. | The keyer, as in Free Input (see [Key types](#key-types) and [Paddle setting](#paddle-setting)). |
| `RX Attempts` | The attempts for each item: `3` or `Unlimited` (see [Results and attempts](#results-and-attempts)). | No effect. |
| `TX Attempts` | No effect. | The attempts for each item: `3` or `Unlimited` (see [Results and attempts](#results-and-attempts)). |
| `Show CW Code` | No effect. | Shows the dots and dashes that you key (see [Code row](#code-row)). It has no effect on the start screen: the start screen always shows the code of the new character. |
| `TX Char Marker` | No effect. | Shows the bar under the next character of a word, or with `Off` only under the first character until the first correct character (see [TX Char Marker setting](#tx-char-marker-setting)). |
| `Prosigns` | How BT, SK and AR show in the items, in the keyboard labels and in the level description of the start screen. | How BT, SK and AR show in the items, in the `Wrong:` text and in the level description of the start screen. |
| `Max Word Length` | The longest word. | The longest word. |

The `Prosigns` setting gives these texts. For example, BT shows as `=`, `<BT>` or `<BT/=>`. SK always shows as
`<SK>`. The table in [What the screen shows](#what-the-screen-shows) gives all texts.

### The training screen

Both modes use the same screen layout. The top row is the header. It shows the mode, the speeds, the level and the
item number:

```text
RX 20/15 L12         7/50
```

| Field | Example | Meaning |
| --- | --- | --- |
| Mode | `RX` | `RX` in Receiving, `TX` in Sending. |
| Speeds | `20/15` | The character speed and the effective speed, in WPM. Receiving shows `RX Speed` and `RX Eff. Speed`. Sending shows `TX Speed` and `TX Eff. Speed`. |
| Level | `L12` | The level of this session. On the start screen, the level that you chose. |
| Item | `7/50` | The number of the current item and the number of items in the session. |

Below the header:

- The second row is the status line. It shows the result of a check, for example `Correct` or `Try 2 of 3`.
- The middle of the screen shows the item, or the slots of your answer, in large characters.
- In Receiving, the bottom row shows the four keyboard labels. A short bar above each label marks its button. In
  Sending, the bottom row shows the dots and dashes that you key.

Each session starts with a pause of 1 s. Then the first item comes. Before each next item, the item area goes blank
for a short moment. So you can see the start of each new item, also for the same character again. During a
pause, the header already shows the number of the next item.

The screen shows no hint about how to leave. To leave a session at any time, hold `menu/back` for about 0.8 s. The
main menu shows with the cursor on the mode. The session is lost, and your level does not change.

### Receiving

In Receiving, you listen to an item and pick its characters with the four buttons.

#### Start, answer and leave

1. If you use a key or paddle, insert its plug now (see
   [Key or paddle in Receiving](#key-or-paddle-in-receiving)).
2. In the main menu, select `Receiving` and press `enter`. The start screen shows. No session starts yet.
3. Choose the level with `prev` and `next` (see [Choose a level](#choose-a-level)).
4. Press `enter`, or close the tip contact. The session starts. This press picks nothing and replays nothing. A
   hold of this press also picks nothing and replays nothing.
5. Wait 1 s. The device plays the first item at `RX Speed` and `RX Eff. Speed`.
6. Look at the slots in the middle of the screen. Each character of the item has one slot. A block marks the slot
   that your next pick fills. A short bar marks each other empty slot.
7. Pick the characters with the keyboard (see [The group keyboard](#the-group-keyboard)). You can pick while the
   item plays. Each pick shows at once.
8. Fill the last slot. The device checks the whole answer at once. If the item still plays, the playback stops.
9. Read the result in the status line (see [Results and attempts](#results-and-attempts)). After a correct
   answer, the next item comes after the result. After a wrong answer, the next attempt comes. With
   `RX Attempts` = `3`, the third wrong attempt ends the item, and the answer stays on the screen. Tap `enter` to go
   on (see [After the third wrong attempt](#after-the-third-wrong-attempt)).
10. To skip an item, hold `next` for about 0.8 s. The answer shows (see [Skip an item](#skip-an-item)).
11. After the last item, the [session end screen](#session-end-screen) shows your result. Press `enter` to see the
    start screen with the level of the next session. Press `enter` again to start it.
12. To leave a session, hold `menu/back` for about 0.8 s.

In a Receiving session, a short press is a tap. You must release the button before about 0.8 s. When you release the
button, the tap acts. The push alone does nothing. A tap of `enter` selects the right group of the keyboard. It
does not replay the item.

To hear the item again, hold `enter` for about 0.8 s while the item shows:

- The item plays again from its start. This also works while the item plays.
- The replay starts while you still hold the button. The screen does not change. When you hear the playback start
  again, release the button.
- Your picks and the labels stay. A replay is free: it uses no attempt and does not change the score.
- A hold of `enter` does nothing during the start pause, a result or the blank moment. After the third wrong
  attempt or a skip, a hold of `enter` plays the answer again (see
  [After the third wrong attempt](#after-the-third-wrong-attempt)).

#### After the third wrong attempt

With `RX Attempts` = `3`, the third wrong attempt ends the item. Then the device shows the answer and waits for you.
Example: item 7 of 50, the answer is K:

```text
RX 20/15 L12         7/50
  Wrong. The answer is:

            K
            K

_____ _____ ____ ________
                     Next
```

- The status line shows `Wrong. The answer is:`. The answer shows in the middle of the screen.
- The answer plays one time.
- The answer stays on the screen until you tap `enter`. There is no time limit.
- The bottom row shows only one label, above `enter`. It shows `Next`, or `Finish` on the last item of the
  session. The other three labels are blank.

To go on, tap `enter`. The `Next` label is the label of the `enter` button. It is not the name of the `next`
button. A tap of the `next` button does nothing here.

| Action | Result |
| --- | --- |
| Tap `enter` | If the answer still plays, the playback stops. Then the blank moment and the next item come. On the last item, the session end screen shows. You can tap while the answer plays. |
| Hold `enter` for about 0.8 s | The answer plays again from its start. The screen does not change. You can do this many times. |
| Hold `menu/back` for about 0.8 s | Leaves the session. The main menu shows. |
| Tap `menu/back`, `prev` or `next`, or hold `prev` or `next` | Does nothing. |

The item counts as wrong. So the time on this screen does not change the score.

After a skip, the same screen shows, with the status `Skipped. The answer is:`. It works in the same way (see
[Skip an item](#skip-an-item)). With `RX Attempts` = `Unlimited`, the answer shows only after a skip.

#### Key or paddle in Receiving

The tip contact of the key/paddle socket is connected to `enter`. So in Receiving, the dit lever (with
`Paddle` = `Normal`) or a straight key acts as `enter`:

- On the start screen, a closure starts a session at once, like a press of `enter`.
- On the session end screen, a closure opens the start screen, like a press of `enter`.
- In a session, a short closure is a tap of `enter`. It selects the right group.
- In a session, a closure of about 0.8 s is a hold of `enter`. It plays the item again.
- After the third wrong attempt or a skip, a short closure goes on, like a tap of `enter`. A closure of about 0.8 s
  plays the answer again.

The ring contact does nothing. The paddle gives no sidetone in Receiving.

> **Insert the plug before you open Receiving.** A plug insertion can close the tip contact for a short time.
> During Receiving, this acts as a tap of `enter`. So it can select the right group. If that group has two or more
> characters, the labels change. Hold `prev` to go back. If that group has one character, the device picks it.
> Hold `prev` to undo the pick. But if the pick fills the last slot, the device checks the answer at once. This
> uses an attempt, and you cannot undo it. After the third wrong attempt or a skip, a plug insertion can go on to
> the next item, or to the session end screen. Then the answer goes away before you read it. This costs no point,
> because the item already counts as wrong. On the start screen, a plug insertion can start a session. On the
> session end screen, it can open the start screen.

#### The group keyboard

The bottom row shows four labels, one above each button. From left to right, the buttons are `menu/back`, `prev`,
`next` and `enter`. Each label shows a group of characters. A short bar above each label marks its button. Also
for a blank label, the bar shows.

The keyboard holds only the characters that you learned. It shows them in this order: `A` to `Z`, `0` to `9`, `.`
`,` `?` `/`, then BT, SK and AR. In a word session, the keyboard has no BT, SK and AR.

The keyboard splits its characters into four groups, one for each button. The groups keep the keyboard order. Their
sizes differ by one character at most, and the larger groups are on the left. For example, 43 characters give
groups of 11, 11, 11 and 10 characters.

Example: all 43 characters learned, `Prosigns` = `Both`, before the first pick. `#` is the block in the slot:

```text
RX 20/15 L62        12/50


            #
            #

_____ _____ ____ ________
A-K    L-V  W-6    7-<AR>
```

The labels `A-K`, `L-V`, `W-6` and `7-<AR>` belong to `menu/back`, `prev`, `next` and `enter`.

| Label | Example | A tap of the button below it |
| --- | --- | --- |
| One character | `K`, `<BT>` | Picks the character. It goes into the slot with the block. |
| A list of characters | `KM`, `ABC` | Splits these characters into four smaller groups. The labels change. |
| A range | `A-K`, `7-<AR>` | Splits the learned characters from the first to the last into four smaller groups. The labels change. |
| Blank | | Does nothing. |

How to read a label:

- A list shows the characters with no space between them, for example `KM` or `<SK><AR>`.
- A range shows the first character, `-` and the last character. A `-` in a label always means a range. The
  keyboard has no `-` character.
- A range holds only the characters that you learned. For example, with 30 characters learned, `A-K` holds A, E,
  F, G, H, I, J and K. You did not learn B, C and D yet.
- The `enter` label has more room than the other labels. So it can show a list while the other labels show ranges.
- A prosign shows as `<BT>`, `<SK>` or `<AR>`. With `Prosigns` = `Punctuation`, BT shows as `=` and AR as `+`. SK
  always shows as `<SK>`.
- The slots show the full text of the `Prosigns` setting. So with `Both`, the label `<AR>` picks AR, and the slot
  shows `<AR/+>`.
- After each pick, the labels show all learned characters again.

Example: pick AR from the screen above.

1. The labels show `A-K`, `L-V`, `W-6` and `7-<AR>`. Tap `enter`.
2. The labels show `789`, `.,?`, `/<BT>` and `<SK><AR>`. Tap `enter`.
3. The labels show `<SK>` and `<AR>`. The `next` and `enter` labels are blank. Tap `prev`. AR goes into the slot,
   and the slot shows `<AR/+>`.

One pick needs 3 taps at most:

| Characters on the keyboard | Taps for one pick |
| --- | --- |
| 2 to 4 | 1 |
| 5 to 16 | 1 or 2 |
| 17 to 43 | 2 or 3. With 43 characters, and with the 40 characters of a word session, each pick needs 3 taps. |

With 2 characters, the `next` and `enter` labels are blank. With 3 characters, the `enter` label is blank. A tap of a
button with a blank label does nothing.

If you hold a button for about 0.8 s, the device sees a hold, not a tap. A hold picks nothing. A held button gives no
repeat. The holds give commands (see [Hold a button in a mode screen](#hold-a-button-in-a-mode-screen)).

#### Undo

To undo one step, hold `prev` for about 0.8 s:

- If the labels show a smaller group, they go back one group level.
- If the labels show all characters, the last pick goes away. The block moves to that slot.
- If no slot holds a pick, nothing happens.

One hold undoes one step. To undo two steps, hold `prev` two times. The undo does not change the playback. A hold
of `next` does nothing.

A pick that fills the last slot starts the check at once. You cannot undo a check.

### Sending

In Sending, you read an item and key it. The device decodes each character and checks it at once.

#### Before you start

1. Set the keyer in `Settings > CW`: `Key Type`, `Paddle`, `TX Speed`, `TX Eff. Speed` and `Tone`. Sending uses
   the same keyer as Free Input (see [Key types](#key-types) and [Speeds and pauses](#speeds-and-pauses)).
2. Set `Show CW Code`, `TX Attempts` and `TX Char Marker` in `Settings > Training`. With `Show CW Code` = `On`, the
   screen shows the dots and dashes that you key. `TX Attempts` sets the attempts for each item (see
   [Results and attempts](#results-and-attempts)). With `TX Char Marker` = `Off`, the bar shows only under the
   first character of a word, until the first correct character (see
   [TX Char Marker setting](#tx-char-marker-setting)).
3. Press `menu/back` until the main menu shows. The device saves the changed settings.
4. Insert the plug of the key or paddle into the key/paddle socket.

> **Insert the plug before you open Sending.** A plug that you insert during a session can close a contact. Then
> the keyer can send a tone, extra elements and a wrong character. A wrong character uses an attempt. On the start
> screen, a plug insertion can start a session. On the session end screen, it can open the start screen.

#### Start, key and leave

1. In the main menu, select `Sending` and press `enter`. The start screen shows. No session starts yet, and the
   keyer does not run. On this screen, the tip contact and the `enter` button act as `enter`.
2. Choose the level with `prev` and `next` (see [Choose a level](#choose-a-level)). The start screen shows the new
   character of the level and its dots and dashes.
3. Press `enter`, or close the tip contact. The session starts, and the keyer starts. This press gives no element
   and no tone. If a contact stays closed, the keyer ignores it until it opens.
4. Wait 1 s. The first item shows in large characters.
5. Key the item. You hear the sidetone. After a pause of 2 dits, the device decodes the character and checks it.
6. In a word, a short bar shows under the character that you key next. After each correct character, the bar moves
   to the next character. The status line shows nothing. With `TX Char Marker` = `Off`, the bar shows under the
   first character. The first correct character turns it off.
7. After the last correct character, the status line shows `Correct`. Then the next item comes.
8. To skip an item, hold `next` for about 0.8 s (see [Skip an item](#skip-an-item)).
9. After the last item, the [session end screen](#session-end-screen) shows your result. Press `enter` to see the
   start screen with the level of the next session. Press `enter` again to start it.
10. To leave a session, hold `menu/back` for about 0.8 s.

Notes:

- One wrong character ends the attempt. The status line shows `Wrong:` and the character that you keyed, for
  example `Wrong: N`. `*` means a pattern that the decoder does not know. It is always wrong.
- In a word, a long pause between two characters also ends the attempt (see
  [Pause between characters of a word](#pause-between-characters-of-a-word)).
- In the next attempt, key the whole item again from its first character (see
  [Wrong attempts and the retry](#wrong-attempts-and-the-retry)).
- After the last character of a word, a pause does nothing. You do not have to key a word space at the end of a
  word.
- In a session, short presses do nothing. `enter` keys like the tip contact, as in Free Input. A hold of `prev`
  does nothing. A hold of `next` skips the item.

#### Code row

With `Show CW Code` = `On`, the bottom row shows one mark for each element that you key. A short mark is a dot, and
a long mark is a dash. The marks show what the keyer decoded. They stay until you start the next character, or
until the retry starts. So after a wrong character, you can see what you keyed. The row shows at most 12 marks for
one character. With `Off`, the bottom row stays blank.

The start screen shows the code of the new character for each value of `Show CW Code` (see
[The start screen](#the-start-screen)).

#### TX Char Marker setting

`Settings > Training > TX Char Marker` sets the bar under the next character of a word. With `Off`, you key a word
with no help from the screen after its first character, as on the air.

- `On` (default): in a word, a short bar shows under the character that you key next. After each correct
  character, the bar moves to the next character.
- `Off`: at the start of each item and of each retry, the bar shows under the first character of the word, as with
  `On`. It stays there while you key the first character. The first correct character turns the bar off. Then it
  stays off for the rest of the attempt, and a correct character does not change the item line. You hear the
  sidetone. With `Show CW Code` = `On`, the code row shows the dots and dashes that you key.

After an error, the bar always shows under the failed character, also with `Off`. The bar shows at the same time as
the status text, and it stays until the result ends. The failed character is the same for both values:

| Result | The bar is under |
| --- | --- |
| `Wrong:` and the keyed character | The character of the item that you did not key correctly. |
| `Wrong: pause too long` | The next character, where the pause came. |
| The third wrong attempt, with `TX Attempts` = `3` | The character of the error in this attempt, as in the two rows above. |
| `Skipped` | The character that you did not key correctly: the next character to key, or the character of the wrong attempt. |

- At the start of the retry, the bar goes back to the first character, with each value. This tells you that you
  can start the retry.
- A `Correct` result shows no bar, with each value.
- An item of one character shows no bar, with each value.
- `TX Char Marker` and `Show CW Code` are independent. With both set to `Off`, the screen shows only the header,
  the status line and the item.
- Only Sending uses this setting. Receiving, Free Input and the start screen do not change.
- A change applies the next time you open Sending.

#### Pause between characters of a word

In a word session, key the word as one word. Start the next character before the pause reaches 5 units of the
`TX Eff. Speed` spacing. With `TX Eff. Speed` equal to `TX Speed`, one unit is one dit. Free Input inserts a word
space at the same point (see [Speeds and pauses](#speeds-and-pauses)). The pause starts at the end of the last
element of a character. It ends at the start of the first element of the next character.

A longer pause is a wrong attempt, the same as a wrong character:

- The status line shows `Wrong: pause too long`.
- The bar stays under the next character. It shows where the pause came. With `TX Char Marker` = `Off`, the bar
  shows there too.
- The pause uses an attempt. In the next attempt, key the whole word again from its first character.
- If the pause ends the item, the code of the character under the bar shows below the item. This occurs after the
  third wrong attempt with `TX Attempts` = `3`.

A pause does nothing in these cases:

- Before the first character of an attempt.
- After the last character of the word.
- In a character session.
- After a character that the device lost (see [Keying during a pause](#keying-during-a-pause)).
- During the start pause, a result or the blank moment.

Examples (values are rounded):

| `TX Speed` | `TX Eff. Speed` | Normal pause between characters (3 units) | Pause limit (5 units) |
| ---: | ---: | ---: | ---: |
| 32 WPM | 32 WPM | 113 ms | 188 ms |
| 20 WPM | 20 WPM | 180 ms | 300 ms |
| 13 WPM | 13 WPM | 277 ms | 461 ms |
| 5 WPM | 5 WPM | 720 ms | 1200 ms |
| 20 WPM | 10 WPM | 654 ms | 1090 ms |
| 20 WPM | 5 WPM | 1601 ms | 2669 ms |

The normal pause between characters is 3 units. So you have 2 units of margin before the limit. If you need more
time, set a lower `TX Eff. Speed`. A lower value gives a longer pause limit.

#### Wrong attempts and the retry

After a wrong attempt that does not end the item, a retry comes. With `TX Attempts` = `3`, this is a wrong attempt 1
or 2. With `TX Attempts` = `Unlimited`, this is every wrong attempt.

1. The status line shows the result for 1.2 s: `Wrong:` and the keyed character, or `Wrong: pause too long`.
   During this time, the bottom row keeps the code that you keyed, so you can read it. After a pause error, the
   bottom row shows the code of the last correct character.
2. Then the retry starts. The status line shows `Try 2 of 3` or `Try 3 of 3`. With `TX Attempts` = `Unlimited`, it
   shows `Try` and the number of the attempt, for example `Try 4`. The rows below the item are blank, with
   `Show CW Code` = `On` and with `Off`. In a word, the bar goes back to the first character, also with
   `TX Char Marker` = `Off`. The bar move tells you that you can start the retry.
3. Key the whole item again from its first character.

Only the status line tells you that this is a retry. The rest of the screen looks like a new item.

#### Keying during a pause

The keyer and the sidetone also work during the start pause, a result and the blank moment. You hear what you key,
but the device ignores it.

- If you start a character during a pause, the device ignores the whole character. This is also true for the part
  that you key after the pause. Key the character again.
- If the display falls far behind the keyer, the device ignores the character in progress. It uses no attempt and
  shows no message. Key the character again.

### Results and attempts

`RX Attempts` sets the attempts in Receiving. `TX Attempts` sets the attempts in Sending. Both are in
`Settings > Training` (see [Training settings](#training-settings)):

- `3` (default): you have 3 attempts for each item. The third wrong attempt ends the item, and the answer shows.
- `Unlimited`: each wrong attempt gives a retry. The item comes again until your answer is correct, or until you skip
  the item (see [Skip an item](#skip-an-item)).

The status line shows the result of each check. The device makes no sound for a result.

| Result | Status line | Time on the screen | Then |
| --- | --- | --- | --- |
| Correct | `Correct` | 0.6 s | The blank moment, then the next item. |
| Wrong, a retry comes: attempt 1 or 2 with `3`, every attempt with `Unlimited` | Receiving: `Wrong`. Your picks stay on the screen. Sending: `Wrong:` and the keyed character, or `Wrong: pause too long`. The code that you keyed stays in the bottom row. | 1.2 s | The next attempt. The status line shows `Try 2 of 3` or `Try 3 of 3`. With `Unlimited`, it shows `Try 2`, `Try 3` and so on, up to `Try 99`. From attempt 100, it shows `Try 99+`. In Receiving, the slots are empty and the item plays again at once. In Sending, the bottom row is blank, and in a word the bar goes back to the first character, also with `TX Char Marker` = `Off`. |
| Wrong, attempt 3 with `3` | Receiving: `Wrong. The answer is:`. The answer shows in the middle of the screen and plays once more. The bottom row shows `Next` above `enter`, or `Finish` on the last item. Sending: `Wrong:` and the keyed character, or `Wrong: pause too long`. The dots and dashes of the expected character show below the item. After a pause error, this is the character under the bar. | Receiving: until you tap `enter`, with no time limit (see [After the third wrong attempt](#after-the-third-wrong-attempt)). Sending: 2.5 s. | The blank moment, then the next item. |
| Skipped, with each setting | Receiving: `Skipped. The answer is:`. The rest is the same as after attempt 3. Sending: `Skipped`. The dots and dashes of the expected character show below the item. | Receiving: until you tap `enter`. Sending: 2.5 s. | The blank moment, then the next item (see [Skip an item](#skip-an-item)). |

- In Sending, the dots and dashes of the expected character show after the third wrong attempt, also with
  `Show CW Code` = `Off`.
- An item that you answer correctly on attempt 2 or later does not add to the score. A skipped item does not add to
  the score. So with `Unlimited`, the score and the pass rules do not change: a level still needs answers that are
  correct on the first attempt.
- The blank moment takes 0.5 s in Receiving and 0.3 s in Sending.
- After the last item, the session end screen shows at once. In Receiving, after the third wrong attempt or a skip
  on the last item, tap `enter`. Then the session end screen shows.

### Skip an item

To skip the current item, hold `next` for about 0.8 s. The skip works in both modes, with each value of
`RX Attempts` and `TX Attempts`. The skip comes while you hold the button.

A hold of `next` skips in these states:

- While the item shows. This is also true before your first answer, and while the item plays in Receiving.
- During a `Wrong` result, before the retry starts. Then no retry comes.

A hold of `next` does nothing in these states:

- The start pause, a `Correct` result and the blank moment.
- The answer after the third wrong attempt or after a skip.

On the start screen, a hold of `next` steps the level up (see [Choose a level](#choose-a-level)).

The rules of a skip:

- The skipped item gives no point. This is also true for a skip before your first answer.
- A skip uses no attempt.
- With `3` attempts, a skip in attempt 1 or 2 ends the item before attempt 3.
- The item number in the header changes only at the blank moment, as after the third wrong attempt.

At about 0.8 s of the hold, the skip acts on the item that shows. If you start the hold during a `Correct`
result or a blank moment, the skip can act on the next item. Hold `next` only while the item that you want to skip
shows.

#### Skip in Receiving

A tap of `next` is still keyboard key 3. Only a hold of `next` skips. After a skip, the answer screen of
[After the third wrong attempt](#after-the-third-wrong-attempt) shows, with the status `Skipped. The answer is:`.
Example: item 7 of 50, the answer is K:

```text
RX 20/15 L12         7/50
 Skipped. The answer is:

            K
            K

_____ _____ ____ ________
                     Next
```

- If the item still plays, the playback stops. Then the answer plays one time from its start.
- Your picks go away. The middle of the screen shows the answer. An open group of the keyboard closes.
- The bottom row shows only `Next` above `enter`, or `Finish` on the last item.
- To go on, tap `enter`. There is no time limit. A hold of `enter` plays the answer again.
- A hold of `menu/back` leaves the session. The other buttons do nothing.

#### Skip in Sending

In a Sending session, a short press of `next` does nothing. Only a hold of `next` skips. The keyer and the sidetone
continue to work during the hold.

After a skip:

- The status line shows `Skipped` for 2.5 s. Then the blank moment and the next item come. After the last item,
  the session end screen shows at once.
- The dots and dashes of the expected character show below the item. They show also with `Show CW Code` = `Off`.
  In a word, this is the character that you did not key correctly: the next character to key, or the expected
  character at the position of the wrong character.
- In a word, the bar does not move. It stays under the expected character. With `TX Char Marker` = `Off`, the bar
  shows under the expected character too.
- The code row at the bottom does not change. With `Show CW Code` = `On`, it keeps the marks that you keyed.
- If you key a character at the moment of the skip, the device ignores that character. This is also true for the
  part that you key after the skip.

### Session end screen

After the last item, the session end screen shows. The header of the session stays. The screen shows only your
result and `OK`. A pass at your earned level looks like this:

```text
RX 20/15 L13        50/50

       Score 46/50
    Passed, new level



           OK
```

A fail looks like this:

```text
RX 20/15 L13        50/50

       Score 43/50
   Not passed, need 45



           OK
```

A pass below your earned level (a replay) looks like this. Your earned level is L20:

```text
RX 20/15 L5         50/50

       Score 47/50
         Passed



           OK
```

| Row | Text | Meaning |
| --- | --- | --- |
| 1 | `Not saved` | After a pass at your earned level: the device did not store the new level (see [Progress](#progress)). Else the row is blank. |
| 2 | `Score 46/50` | Items correct on the first attempt, and the number of items. |
| 3 | `Passed, new level` | You passed at your earned level. Your earned level went up by one. |
| 3 | `Passed` | You passed below your earned level, or at the top level L65535. Your earned level does not change. |
| 3 | `Not passed, need 45` | You did not pass. The number is the score that you need. Your level does not change. |
| 7 | `OK` | The highlight is always on `OK`. `enter` opens the start screen. |

- The header shows the session that ended.
- Row 3 tells a pass at your earned level from a replay. Only `Passed, new level` changes your earned level.
- The screen has no level selector. To see the level of the next session, press `enter`.

Controls:

| Button | Action |
| --- | --- |
| `enter` | Opens the [start screen](#the-start-screen) with the level of the next session (see [The level after a session](#the-level-after-a-session)). A closure of the tip contact does the same. No session starts. |
| `menu/back` | Opens the main menu, with the cursor on the mode. The level of the next session is lost. When you open the mode again, the start screen shows your earned level. |
| `prev`, `next` | Do nothing. |

To start the next session, use two presses:

1. Press `enter` on the session end screen. The start screen shows the level of the next session.
2. Read the level. You can choose another level with `prev` and `next`.
3. Press `enter` again. The session starts. It uses the settings from the mode start.

Notes:

- Each button acts at the push, in both modes. A hold of `menu/back` or `enter` does nothing more than the push.
- One push of `enter` does only one step. If you hold `enter` on the session end screen, only the start screen
  shows. Release `enter` and press it again to start the session.
- The end screen ignores a button or a contact that you hold from the session. Release it, and then press it
  again. So a press from the last item does not open the start screen.
- In Sending, the keyer stops at the session end screen. The ring contact does nothing on this screen.
- A plug insertion can open the start screen.
- The screen has no timeout.

### Progress

The device stores one level for each mode and each character speed from 5 to 50 WPM:

- Receiving uses the level of the current `RX Speed`. Sending uses the level of the current `TX Speed`.
- The effective speeds do not select a level.
- A speed that you never trained starts at L1.

Example: you are at L12 in Receiving at `RX Speed` 20 WPM. You set `RX Speed` to 25 WPM. The main menu and the
start screen now show the level that you have at 25 WPM, for example L1. When you set `RX Speed` back to 20 WPM,
they show L12 again.

When the device saves the level:

- The device saves only after a pass at your earned level. It saves before the session end screen shows.
- A [Free Training](#free-training) session never changes a level and never saves.
- A pass below your earned level (a replay) does not change the stored level. The device does not save.
- A failed session, a session that you leave, and a power loss during a session do not change the stored level.
- If the stored levels are damaged, every level is L1. This is also true at the first start. The device shows no
  message.

If the save fails, the session end screen shows `Not saved`. A low battery voltage is one possible cause:

1. Start the next session. The new level stays in use until you switch off the device.
2. Pass a session. The device then tries the save again.
3. If you switch off before a save works, the next start can use the earlier levels, or L1 for all speeds in both
   modes.

> **Caution:** Wait until the session end screen shows before you switch off. To save, the device first erases all
> stored levels and then writes them again. This takes a few milliseconds. If the power stops at that moment, the
> next start can use L1 for all speeds in both modes. The device shows no message.

The levels and the settings are in the same memory. A firmware download can keep or delete them.

### Problems in training

| Problem | Possible cause | What to do |
| --- | --- | --- |
| You cannot leave a session. | In Receiving, a short press of `menu/back` is a keyboard key. In Sending, it does nothing. | Hold `menu/back` for about 0.8 s, until the main menu shows. |
| A press picks nothing in Receiving. | The device saw a hold. Or a start pause, a result or the blank moment shows. Or the label above the button is blank. | Press and release the button quickly while the item shows. |
| In Receiving, the answer stays on the screen, and the next item does not come. | After the third wrong attempt or a skip, the device waits for you. `Next` or `Finish` shows above `enter`. A tap of `next` does nothing here. | Tap `enter`. |
| You hear no playback in Receiving. | The volume knob is at its minimum. | Turn up the volume. Hold `enter` for about 0.8 s to play the item again. |
| The item plays again without a press. | You inserted or removed a plug. A tip closure of about 0.8 s acts as a hold of `enter`. | Nothing. A replay is free. |
| In Receiving, a character was picked without a press, an attempt was used, or the answer went away after you inserted the plug. | You inserted the plug while Receiving was open. A short tip closure acts as a tap of `enter`. | Insert the plug before you open Receiving. To undo a pick that the device did not check yet, hold `prev`. |
| In Sending, a tone sounds or a wrong character shows without a keyed element. | You inserted or removed a plug during the session. A mono plug closes the ring contact. | Hold `menu/back` to leave. Insert the plug, then open `Sending` again. |
| In Sending, a character that you keyed does not count. | You started it during a pause. | Key the character again. |
| In Sending, many characters are wrong or show as `*`. | Your speed is different from `TX Speed`. The decoder does not adapt. | Set `TX Speed` near your keying speed. |
| The item comes again after each wrong answer, and the answer never shows. | `RX Attempts` or `TX Attempts` is `Unlimited`. | Hold `next` for about 0.8 s to skip the item. To get 3 attempts, set the setting to `3` in `Settings > Training`. |
| An item shows `Skipped`, but you did not want to skip it. | You held `next` from the end of the item before. At about 0.8 s of the hold, the skip acts on the item that shows. | Release `next` after a skip. Hold it only while the item that you want to skip shows. |
| In Sending, `Wrong: pause too long` shows while you key at a normal rhythm. | Your pause between two characters of a word is too long. The limit is 5 units, only 2 units more than the normal pause. | Set a lower `TX Eff. Speed`. A lower value gives a longer pause limit (see [Pause between characters of a word](#pause-between-characters-of-a-word)). |
| The level is L1, but you trained before. | You changed `RX Speed` or `TX Speed`. Each speed has its own level. | Set the speed back. |
| A session starts without a press on the start screen. Or the start screen shows without a press on the session end screen. | You inserted the plug while the screen showed. On these screens, a closure of the tip contact acts at once as a press of `enter`. | If a session started, hold `menu/back` for about 0.8 s to leave the session. Your level does not change. Insert the plug before you open the mode. |
| `next` does not go above a level. | The selector stops at your earned level. | Pass a session at your earned level. Then the next level is available. |
| You passed, but your level in the main menu did not change. | You passed below your earned level. A replay does not change the stored level. The end screen showed `Passed`, not `Passed, new level`. | Nothing. To move up, choose your earned level and pass. |
| All levels are L1. | A reset, a failed save, or a power loss during a save. | Train the levels again. |

## Free Training

Free Training holds training programs that never change your training levels. Each program has a configuration
screen. On it, you set the program before the session starts. This version has two programs: `Callsigns` and
`Vary Speed`.

1. In the main menu, select `Free Training` and press `enter`. The `Free Training` list shows. The cursor is on
   `Callsigns`:

   ```text
   Free Training
   Callsigns
   Vary Speed
   ```

2. To select `Vary Speed`, press `next`.
3. Press `enter`, or close the tip contact. The configuration screen of the selected program shows.

Buttons in the `Free Training` list:

- `prev` and `next` move the cursor to the other item. If you hold the button, the cursor stops at `Callsigns` or
  `Vary Speed`.
- `menu/back` opens the main menu with the cursor on `Free Training`.
- When you leave a program, the list shows with the cursor on that program.

### Callsigns

In `Callsigns`, you practice amateur radio callsigns, in Receiving or in Sending. A session has 20 callsigns. The
callsigns look like real callsigns, but the device makes each one at random. So a callsign can be one that no
station uses.

#### The configuration screen

At the first opening after a power-on, the screen looks like this. In this example, your Receiving level at the
current `RX Speed` is L12:

```text
Callsigns
Mode                 RX
Chars       Learned L12
Portable            Off



          Start
```

| Row | Values | Meaning |
| --- | --- | --- |
| `Mode` | `RX` (default), `TX` | `RX`: a Receiving session. The device plays each callsign, and you pick its characters with the [group keyboard](#the-group-keyboard). `TX`: a Sending session. The device shows each callsign, and you key it. |
| `Chars` | `Learned L<n>` (default), `Full` | The characters that the callsigns can use. `Learned L<n>`: the characters that you learned in the mode of `Mode`. `L<n>` is your earned level of that mode at its speed: `RX Speed` for `RX`, `TX Speed` for `TX`. It is the level that the main menu shows next to `Receiving` or `Sending`. `Full`: all letters and all digits, and `/` for the portable forms. |
| `Portable` | `Off` (default), `On` | `Off`: each callsign is a home callsign, as in [The callsigns](#the-callsigns). `On`: about 1 in 4 callsigns get a portable form, for example `DL/UT2UBM` or `UT2UBM/P` (see [Portable callsigns](#portable-callsigns)). |
| `Start` | - | Starts a session with the values of `Mode`, `Chars` and `Portable`. |

- With `Learned`, a change of `Mode` also changes the level in the `Chars` row.
- The learned characters come from the Koch order of [Levels and sessions](#levels-and-sessions). A callsign never
  contains a prosign.
- In `RX`, the keyboard holds all characters of `Chars`. With `Full`, it also holds `.`, `,`, `/` and `?`. With
  `Learned`, it holds those of the four that you learned. A callsign never contains `.`, `,` or `?`. It contains
  `/` only in a portable form.
- The screen makes no sound.

At each opening, the highlight is on `Start`. To change a value:

1. Press `prev` or `next` to move the highlight to `Mode`, `Chars` or `Portable`. `next` moves down: `Mode`,
   `Chars`, `Portable`, `Start`, then `Mode` again. `prev` moves up. If you hold the button, the highlight stops at
   `Mode` or `Start`.
2. Press `enter` to start editing. The highlight covers only the value, and the markers `<` and `>` show which
   steps are possible, as in [Change a setting](#change-a-setting):

   ```text
   Chars       Learned L12 >
   ```

3. Press `prev` or `next` to change the value. Each row has two values, and the value does not wrap.
4. Press `enter` or `menu/back` to end editing. The value stays. In editing, `menu/back` does not leave the screen.

Buttons on the configuration screen:

| Button | Action |
| --- | --- |
| `prev`, `next` | Move the highlight. While you edit a value, they change the value. |
| `enter` | On `Mode`, `Chars` or `Portable`: starts or ends editing. On `Start`: starts a session. A closure of the tip contact does the same. |
| `menu/back` | Opens the `Free Training` list, with the cursor on `Callsigns`. While you edit a value, it ends editing. |

Each button acts at the push. A hold of `menu/back` also opens the `Free Training` list. The screen has no timeout.

#### No digit learned yet

This message comes only with `Portable` = `Off`. For `On`, see [No slash learned yet](#no-slash-learned-yet).

A callsign needs a digit. In the Koch order, the first digit is `0`. It comes at L25. With `Learned` below L25,
`Start` does not start a session. Then the screen shows a message in rows 4 and 5. Example: `Mode` = `TX`, and your
Sending level is L1:

```text
Callsigns
Mode                 TX
Chars        Learned L1
Portable            Off
  No digit learned yet
  Use Full or reach L25

          Start
```

To start a session, do one of these steps:

- Set `Chars` to `Full`. With `Full`, a session always starts.
- Pass the Koch sessions of that mode up to L25 at that speed (see [Koch training](#koch-training)).
- If your level in the other mode is L25 or higher, set `Mode` to that mode.

The message stays until you change the value of `Mode`, `Chars` or `Portable`, or until you leave the screen. A
move of the highlight does not remove it. The device makes no sound.

#### No slash learned yet

This message comes only with `Portable` = `On`. A portable callsign needs `/`. In the Koch order, `/` comes at L34.
With `Learned` below L34, `Start` does not start a session. Then the screen shows a message in rows 4 and 5. This
message also shows below L25, where you learned no digit and no `/`. Example: `Mode` = `RX`, and your Receiving
level is L25:

```text
Callsigns
Mode                 RX
Chars       Learned L25
Portable             On
  No slash learned yet
  Use Full or reach L34

          Start
```

To start a session, do one of these steps:

- Set `Chars` to `Full`. With `Full`, a session always starts.
- Pass the Koch sessions of that mode up to L34 at that speed (see [Koch training](#koch-training)).
- If your level in the other mode is L34 or higher, set `Mode` to that mode.
- Set `Portable` to `Off`. Then the sessions have home callsigns only. Below L25, the screen then shows
  [No digit learned yet](#no-digit-learned-yet) at the next press of `Start`.

The message stays until you change the value of `Mode`, `Chars` or `Portable`, or until you leave the screen. A
move of the highlight does not remove it. The device makes no sound.

#### The callsigns

With `Portable` = `Off`, each callsign is a **home callsign**. A home callsign has three parts:

1. A **prefix** from a fixed list of 100 common real prefixes.
2. An **area digit**.
3. A **suffix** of 1 to 3 letters. About 20 % of the suffixes have 1 letter, 40 % have 2 letters, and 40 % have 3
   letters.

Examples: `DL5ABC`, `K3TA`, `9A2RW`. A prefix with 3 characters holds its own area digit, for example `KH6`. It
gets no extra digit, for example `KH6XY`. A home callsign has 3 to 6 characters. It contains only letters and
digits, with no `/`.

The prefix list:

```text
UR  US  UT  UU  UV  UW  UX  UY  UZ  EM
EN  EO  K   W   N   AA  KB  KH6 KL7 KP4
KH2 VE  VA  XE  CO  P4  HK  PY  PU  LU
CE  CX  DL  DK  DJ  DO  SP  SQ  OK  OM
HA  YO  LZ  YU  9A  S5  E7  Z3  SV  5B
TA  ER  OE  HB  HB0 I   IK  IZ  IS0 9H
F   ON  PA  LX  G   M   GM  GW  EI  EA
EC  EA6 EA8 CT  CT3 OZ  SM  LA  OH  OH0
TF  ES  YL  LY  4X  A6  UN  VU  BY  HL
JA  JH  JR  DU  YB  VK  ZL  ZS  CN  D4
```

The rules with `Chars`:

- With `Full`, each prefix of the list comes with the same chance. The area digit is `0` to `9`, and the suffix
  letters are `A` to `Z`.
- With `Learned`, each prefix that comes has only characters that you learned. The area digit is one of the digits
  that you learned, and the suffix letters are letters that you learned. Example: at L25, the only digit is `0`. A
  callsign can be `UT0KM` or `IS0AT`.
- A country with more prefixes in the list comes more often. For example, the list has 12 Ukrainian prefixes and 5
  prefixes of the United States.

#### Portable callsigns

With `Portable` = `On`, about 1 in 4 callsigns get a **portable form**. The other callsigns are home callsigns. A
**portable callsign** is a home callsign with one of three forms:

| Form | Example | Share of the portable callsigns |
| --- | --- | --- |
| Portable prefix only | `DL/UT2UBM` | 1 in 4 |
| Portable suffix only | `UT2UBM/P` | 2 in 4 |
| Portable prefix and portable suffix | `DL/UT2UBM/P` | 1 in 4 |

- The **portable prefix** comes from the same [prefix list](#the-callsigns), with a `/` after it. It gets no area
  digit. A prefix with its own area digit keeps it, for example `KH6/UT2UBM`.
- The portable prefix is never the prefix of the home callsign. Example: the home callsign `DL5ABC` never gets the
  portable prefix `DL`. The other prefixes that can come have the same chance.
- Two prefixes of the list can look the same in a callsign. The prefix `HB` with the area digit `0` gives
  `HB0ABC`, and `HB0` is a prefix of its own. So `HB0/HB0ABC` can come.
- The **portable suffix** is `/P`, `/M`, `/MM`, `/AM` or `/QRP`. Each of the five comes with the same chance.
- A portable callsign has 5 to 14 characters. An example of the longest form is `KH6/KL7ABC/QRP`.

The rules with `Chars`:

- With `Full`, all prefixes and all five suffixes can come.
- With `Learned`, the portable prefix and the portable suffix also contain only characters that you learned. `/`
  comes at L34, so the portable forms need L34 or higher (see [No slash learned yet](#no-slash-learned-yet)).
- `Q` comes at L35. So with `Learned`, `/QRP` comes only from L35. At L34, the other four suffixes come, each with
  the same chance.

The item line:

- Items of 1 to 8 characters show as in all other sessions.
- Items of 9 to 14 characters use a narrower spacing between the characters, so the item fits the width of the
  screen. The longer the item, the narrower the spacing. In `RX`, the block and the short bars stay under the
  characters. In `TX`, the bar stays under the next character and under the failed character.

In a session:

- In `RX`, the keyboard holds `/` from L34, and with `Full`. You pick `/` as any other character. An item of 14
  characters needs 14 picks.
- In `TX`, a portable callsign is one word. The pause limit between the characters of a word also applies next to
  `/` (see [Pause between characters of a word](#pause-between-characters-of-a-word)).
- The header, the status row, the keyboard, the code row and the end screen are the same as with home callsigns.
  In `Vary Speed`, the speed band is the same too.

With `Portable` = `Off`, the sessions have home callsigns only, and they are the same as without the `Portable`
row.

#### The session

Press `enter` on `Start`. The session starts with a pause of 1 s. Then the first callsign comes. The session works
as a word session of [Receiving](#receiving) or [Sending](#sending). Only the header and the end screen are
different.

The header shows `Callsigns` in place of the level:

```text
RX 32/32 Callsigns   1/20
```

| Field | Example | Meaning |
| --- | --- | --- |
| Mode | `RX` | The value of `Mode`. |
| Speeds | `32/32` | `RX Speed` and `RX Eff. Speed` in `RX`. `TX Speed` and `TX Eff. Speed` in `TX`. |
| Program | `Callsigns` | The program name. |
| Item | `1/20` | The number of the current callsign, and the 20 callsigns of the session. |

The rules of Receiving and Sending apply:

- `RX Attempts` sets the attempts in `RX`, and `TX Attempts` in `TX` (see
  [Results and attempts](#results-and-attempts)).
- Hold `next` for about 0.8 s to skip a callsign (see [Skip an item](#skip-an-item)).
- In `RX`, after the third wrong attempt or a skip, the answer stays until you tap `enter` (see
  [After the third wrong attempt](#after-the-third-wrong-attempt)). Hold `enter` to hear the item again, and hold
  `prev` to undo one step.
- In `TX`, each callsign is one word. The pause limit between the characters of a word applies (see
  [Pause between characters of a word](#pause-between-characters-of-a-word)). `Show CW Code` sets the
  [code row](#code-row).
- `Tone`, `Ramp`, the speeds, `Key Type`, `Paddle` and `Prosigns` apply as in Receiving and Sending. The device
  reads the settings at the start of each session.
- `Max Word Length` has no effect.
- The score counts only the callsigns that you answer correctly on the first attempt.

To leave a session, hold `menu/back` for about 0.8 s. The session is lost. The `Free Training` list shows, with
the cursor on `Callsigns`.

#### The end screen

After callsign 20, the end screen shows your score:

```text
RX 32/32 Callsigns  20/20

       Score 17/20




           OK
```

- `Score 17/20` shows the callsigns that you answered correctly on the first attempt, and the 20 callsigns of the
  session.
- The screen shows no pass and no fail. Free Training has no levels.
- The highlight is always on `OK`.

| Button | Action |
| --- | --- |
| `enter` | Opens the configuration screen with the same `Mode`, `Chars` and `Portable`. The highlight is on `Start`. No session starts. A closure of the tip contact does the same. |
| `menu/back` | Opens the `Free Training` list, with the cursor on `Callsigns`. |
| `prev`, `next` | Do nothing. |

To start the next session, press `enter` on the end screen, and then press `enter` again on `Start`.

- Each button acts at the push. A hold does nothing more than the push.
- The end screen ignores a button or a contact that you hold from the session. Release it, and then press it again.
- The screen has no timeout.

#### What Free Training keeps and changes

- **`Mode`, `Chars` and `Portable` stay until power-off.** You can leave `Callsigns` and open it again: the three
  values stay. A session does not change them. The device does not save them. After a power-on, they are `RX`,
  `Learned` and `Off`. `Reset Statistics` does not change them. They are separate from the values of
  [Vary Speed](#vary-speed).
- **Your levels do not change.** Free Training never changes your training levels and never saves. The main menu
  and the start screens of `Receiving` and `Sending` show the same levels as before. The end screen never shows
  `Not saved`.
- **To change a setting,** leave `Callsigns`, go to the main menu, and change the setting in `Settings`. Then open
  `Free Training > Callsigns` again.

#### Problems in Callsigns

| Problem | Possible cause | What to do |
| --- | --- | --- |
| `Start` starts no session, and the screen shows `No digit learned yet`. | `Chars` is `Learned`, `Portable` is `Off`, and your level in the mode of `Mode` is below L25. | Set `Chars` to `Full`, or reach L25 (see [No digit learned yet](#no-digit-learned-yet)). |
| `Start` starts no session, and the screen shows `No slash learned yet`. | `Chars` is `Learned`, `Portable` is `On`, and your level in the mode of `Mode` is below L34. | Set `Chars` to `Full` or `Portable` to `Off`, or reach L34 (see [No slash learned yet](#no-slash-learned-yet)). |
| Some callsigns contain `/`. | `Portable` is `On`. | Set `Portable` to `Off` for home callsigns only. |
| `/QRP` never comes. | `Chars` is `Learned`, and your level is L34. `/QRP` needs `Q`, which comes at L35. | Set `Chars` to `Full`, or reach L35. |
| `Chars` shows `Learned L1`, but you trained before. | You changed `RX Speed` or `TX Speed`. Each speed has its own level. | Set the speed back. |
| A session starts without a press on the configuration screen. | You inserted the plug while the screen showed. On this screen, a closure of the tip contact acts as a press of `enter`. | Hold `menu/back` for about 0.8 s to leave the session. Insert the plug before you open `Callsigns`. |

### Vary Speed

In `Vary Speed`, you practice items at different speeds, in Receiving or in Sending. Each item gets its own speed,
the **item speed**. A session has 20 items. The items are random words or callsigns.

#### The Vary Speed configuration screen

At the first opening after a power-on, the screen looks like this. In this example, your Receiving level at the
current `RX Speed` is L1:

```text
Vary Speed
Mode                 RX
Chars        Learned L1
Content Type     Random
Length                3
Vary Length          On
Portable              -
          Start
```

| Row | Values | Meaning |
| --- | --- | --- |
| `Mode` | `RX` (default), `TX` | `RX`: a Receiving session. The device plays each item, and you pick its characters with the [group keyboard](#the-group-keyboard). `TX`: a Sending session. The device shows each item, and you key it. |
| `Chars` | `Learned L<n>` (default), `Full` | The characters that the items can use. `Learned L<n>`: the characters that you learned in the mode of `Mode`. `L<n>` is your earned level of that mode at its speed setting: `RX Speed` for `RX`, `TX Speed` for `TX`. The item speed never changes this level. `Full`: all 40 characters of the Koch order without the prosigns BT, SK and AR. |
| `Content Type` | `Random` (default), `Callsigns` | `Random`: random words of the characters of `Chars`. `Callsigns`: callsigns, as in the program [Callsigns](#the-callsigns). |
| `Length` | `3` to `8` | The length of the random words. The default comes from your level (see [Length and Vary Length](#length-and-vary-length)). |
| `Vary Length` | `On` (default), `Off` | `Off`: each word has exactly `Length` characters. `On`: each word has 3 to `Length` characters. |
| `Portable` | `Off` (default), `On` | Only with `Content Type` = `Callsigns`. `On`: about 1 in 4 callsigns get a portable form, as in [Portable callsigns](#portable-callsigns). With `Random`, the row shows `-`. |
| `Start` | - | Starts a session with the values of the rows. |

- With `Learned`, a change of `Mode` also changes the level in the `Chars` row.
- The screen makes no sound.

The screen has the controls of the [Callsigns configuration screen](#the-configuration-screen):

1. Press `prev` or `next` to move the highlight. With `Content Type` = `Random`, `next` moves down: `Mode`,
   `Chars`, `Content Type`, `Length`, `Vary Length`, `Start`, then `Mode` again. `prev` moves up. If you hold the
   button, the highlight stops at `Mode` or `Start`. With `Callsigns`, see
   [Content Type Callsigns](#content-type-callsigns).
2. Press `enter` to start editing. The markers `<` and `>` show which steps are possible.
3. Press `prev` or `next` to change the value. `Length` changes by 1. The value does not wrap.
4. Press `enter` or `menu/back` to end editing. The value stays.

At each opening, the highlight is on `Start`. On `Start`, press `enter`, or close the tip contact, to start a
session. `menu/back` opens the `Free Training` list, with the cursor on `Vary Speed`. While you edit a value,
`menu/back` ends editing and does not leave the screen.

#### Length and Vary Length

The default `Length` comes from your earned level in the mode of `Mode`, at the speed setting of that mode:

- If your level is a word level, the default is the word length of that level. If that length is below 3, the
  default is 3.
- If your level is a character level, the default is the word length of the last word level below your level. If
  that length is below 3, the default is 3. Example: your `TX` level is L31, a character level, and
  `Max Word Length` is 8. The last word level below it is L30, with words of 6 characters. So the default is 6.
- At L1 and L2, there is no word level below your level. The default is 3.
- `Max Word Length` limits the word length of the levels. So it also limits the default. Example: at L64 and higher,
  the words of a level have `Max Word Length` characters. Then the default is `Max Word Length`.

The device sets `Length` to the default at two times only:

- At the first opening of `Vary Speed` after a power-on.
- At each change of `Mode`. A `Length` value that you set is lost then.

`Length` does not follow a later change of your level. Example: you pass a Koch session, and your level goes up. In
`Vary Speed`, `Length` keeps its value. To get the new default, change `Mode` to the other value and back.

`Max Word Length` has no other effect in `Vary Speed`. If `Length` is longer than `Max Word Length`, a word can be
longer than `Max Word Length`.

With `Vary Length` = `On`, each word length from 3 to `Length` comes with the same chance. With `Length` = 3, `On`
and `Off` give the same words. Each character of `Chars` comes with the same chance.

#### Content Type Callsigns

With `Content Type` = `Callsigns`, the items are callsigns. They follow the rules of
[The callsigns](#the-callsigns) and [Portable callsigns](#portable-callsigns). `Length` and `Vary Length` have no
effect. Their rows show `-`, and the highlight skips them. The `Portable` row shows its value:

```text
Vary Speed
Mode                 TX
Chars              Full
Content Type  Callsigns
Length                -
Vary Length           -
Portable            Off
          Start
```

- `next` moves down: `Mode`, `Chars`, `Content Type`, `Portable`, `Start`, then `Mode` again. `prev` moves up.
- The device keeps the values of `Length` and `Vary Length`. When you set `Content Type` back to `Random`, the rows
  show the values again.
- With `Random`, the `Portable` row shows `-`, and the highlight skips it. The device keeps its value. A `Random`
  session never has callsigns, also with `Portable` = `On`. When you set `Content Type` back to `Callsigns`, the row
  shows the value again.
- A change of `Mode` also sets `Length` to the new default while the row shows `-`.

A callsign needs a digit. With `Chars` = `Learned`, `Portable` = `Off` and a level below L25, you learned no digit
yet. Then `Start` does not start a session with `Content Type` = `Callsigns`. The message shows in rows 4 and 5, in
place of `Length` and `Vary Length`:

```text
Vary Speed
Mode                 TX
Chars        Learned L1
Content Type  Callsigns
  No digit learned yet
  Use Full or reach L25
Portable            Off
          Start
```

With `Portable` = `On`, a portable callsign also needs `/`. With `Learned` below L34, the screen shows the message
of [No slash learned yet](#no-slash-learned-yet), also below L25:

```text
Vary Speed
Mode                 RX
Chars       Learned L25
Content Type  Callsigns
  No slash learned yet
  Use Full or reach L34
Portable             On
          Start
```

The messages come only with `Content Type` = `Callsigns`. With `Random`, a session always starts. To start a
session, do one of these steps:

- Set `Content Type` to `Random`.
- Set `Chars` to `Full`.
- Pass the Koch sessions of that mode up to L25 at that speed, or up to L34 with `Portable` = `On` (see
  [Koch training](#koch-training)).
- If your level in the other mode is high enough, set `Mode` to that mode.
- With `No slash learned yet`, set `Portable` to `Off`.

The message stays until you change the value of `Mode`, `Chars`, `Content Type` or `Portable`, or until you leave
the screen. A move of the highlight does not remove it. The device makes no sound.

#### The item speed

Each item gets an item speed from 5 WPM up to the speed setting of the mode: `RX Speed` in `RX`, `TX Speed` in
`TX`. Each whole WPM value in this range comes with the same chance. Two items in a row can have the same speed. If
the speed setting is 5 WPM, all items have 5 WPM.

An item keeps its speed. A replay with a hold of `enter`, the replay of the answer, a retry and a skip use the speed
of their item. A new speed comes only with a new item.

The effective speed of an item is the lower of two values: the effective speed setting (`RX Eff. Speed` or
`TX Eff. Speed`) and the item speed. Example: `RX Speed` is 50 WPM and `RX Eff. Speed` is 10 WPM. An item at 23 WPM
plays its characters at 23 WPM, with the pauses of 10 WPM between them. An item at 8 WPM plays at 8 WPM, with the
pauses of 8 WPM.

- In `RX`, the device plays each item at its item speed and its effective speed.
- In `TX`, the keyer runs at the item speed. The keyer changes its speed in the pause before each item, before you
  can key the item. Key each item at its item speed. A retry does not change the keyer speed.
- In `TX`, the pause limit between the characters of a word uses the effective speed of the item (see
  [Pause between characters of a word](#pause-between-characters-of-a-word)).
- In `TX`, the keyer ignores keying from the pause before the item (see
  [Keying during a pause](#keying-during-a-pause)). If you hold a lever closed when the keyer changes its speed,
  the keyer ignores that lever until you release it.

#### The Vary Speed session

Press `enter` on `Start`. The session starts with a pause of 1 s. Then the first item comes. The session works as a
word session of [Receiving](#receiving) or [Sending](#sending). Only the speed, the header, the speed band and the
end screen are different.

The header shows `Vary Speed` in place of the level:

```text
RX 50/10 Vary Speed 12/20
```

| Field | Example | Meaning |
| --- | --- | --- |
| Mode | `RX` | The value of `Mode`. |
| Speeds | `50/10` | The item speed and the effective speed of the item, in WPM. |
| Program | `Vary Speed` | The program name. |
| Item | `12/20` | The number of the current item, and the 20 items of the session. |

The speeds change at the start of the pause before each item, together with the item number. So during the pause,
the header shows the speed of the next item. The start pause shows the speed of item 1. The speeds do not change
during the item, a result, a retry, a replay, the answer after the third wrong attempt or a skip.

The rules of a [Callsigns session](#the-session) apply:

- `RX Attempts` sets the attempts in `RX`, and `TX Attempts` in `TX`.
- Hold `next` for about 0.8 s to skip an item.
- In `RX`, the keyboard holds the characters of `Chars`. With `Vary Length` = `On`, the number of slots can change
  from item to item.
- In `TX`, each item is one word. `Show CW Code` sets the [code row](#code-row).
- The device reads the settings at the start of each session.
- The score counts only the items that you answer correctly on the first attempt.

To leave a session, hold `menu/back` for about 0.8 s. The session is lost. The `Free Training` list shows, with the
cursor on `Vary Speed`.

#### The speed band

In a `Vary Speed` session, a black band under the item shows the speeds a second time. The band shows the same two
numbers as the header, with the unit `WPM`:

```text
50/10 WPM
```

- The first number is the item speed. The second number is the effective speed of the item. Both numbers always
  show. Equal numbers show two times, for example `23/23 WPM`.
- The band is centered under the item. Its width follows the text.

Place of the band:

- In `RX`, the band is just under the item, above the short bars of the keyboard labels.
- In `TX`, the band is one row lower, just above the bottom row with the keyed code. After the last wrong attempt
  or a skip, the code of the expected character shows in its usual place, between the item and the band. The band
  does not move.

Receiving example. The third wrong attempt at item 12 ended the item. The item speed is 50 WPM, and
`RX Eff. Speed` is 10 WPM:

```text
RX 50/10 Vary Speed 12/20
  Wrong. The answer is:

          KMRS
          KMRS
        50/10 WPM
_____ _____ ____ ________
                     Next
```

The band changes at the start of the pause before each item, together with the header. So you see the speed of the
next item before the item plays or before you key it. The band does not change during the item, a result, a retry,
a replay, the answer after the third wrong attempt or a skip.

- The band only shows information. No button acts on it. It does not mark a selected item.
- No setting changes the band.
- The end screen has no band.
- Koch sessions and `Callsigns` program sessions have no band.

#### The Vary Speed end screen

After item 20, the end screen of [Callsigns](#the-end-screen) shows, with the header of the session:

```text
RX 17/17 Vary Speed 20/20

       Score 17/20




           OK
```

- The header keeps the speeds of item 20.
- `Score 17/20` shows the items that you answered correctly on the first attempt.
- The screen shows no pass and no fail. Free Training has no levels.

| Button | Action |
| --- | --- |
| `enter` | Opens the configuration screen with the same values. The highlight is on `Start`. No session starts. A closure of the tip contact does the same. |
| `menu/back` | Opens the `Free Training` list, with the cursor on `Vary Speed`. |
| `prev`, `next` | Do nothing. |

#### What Vary Speed keeps and changes

- **The values stay until power-off.** You can leave `Vary Speed` and open it again: all values stay. The device
  does not save them. After a power-on, they are `RX`, `Learned`, `Random`, the default `Length` of `RX`, `On` for
  `Vary Length` and `Off` for `Portable`. `Reset Statistics` does not change them.
- **The values are separate from those of `Callsigns`.** A change in one program does not change the other.
- **Your levels do not change.** A `Vary Speed` session never changes your training levels and never saves.

#### Problems in Vary Speed

| Problem | Possible cause | What to do |
| --- | --- | --- |
| `Start` starts no session, and the screen shows `No digit learned yet`. | `Content Type` is `Callsigns`, `Chars` is `Learned`, `Portable` is `Off`, and your level in the mode of `Mode` is below L25. | Set `Content Type` to `Random` or `Chars` to `Full`, or reach L25. |
| `Start` starts no session, and the screen shows `No slash learned yet`. | `Content Type` is `Callsigns`, `Chars` is `Learned`, `Portable` is `On`, and your level in the mode of `Mode` is below L34. | Set `Content Type` to `Random`, `Chars` to `Full` or `Portable` to `Off`, or reach L34. |
| `Length` changed, but you did not change it. | You changed `Mode`. Each change of `Mode` sets `Length` to the default of the new mode. | Set `Length` again. |
| `Length` did not change after your level went up. | `Length` changes only at a change of `Mode` and at the first opening after a power-on. | Set `Length`, or change `Mode` to the other value and back. |
| The words are longer than `Max Word Length`. | `Max Word Length` sets only the default `Length`. | Set a lower `Length`. |
| A session starts without a press on the configuration screen. | You inserted the plug while the screen showed. On this screen, a closure of the tip contact acts as a press of `enter`. | Hold `menu/back` for about 0.8 s to leave the session. Insert the plug before you open `Vary Speed`. |

## Change a setting

1. Select the setting with `prev` and `next`.
2. Press `enter` to start editing. The highlight becomes smaller and covers only the value. The markers `<` and
   `>` show next to the value.
3. Press `prev` or `next`. Each press changes the value by one step. The new value applies at once. Hold the
   button to change the value quickly.
4. Press `enter` or `menu/back` to end editing. The value stays. The cursor stays on the same row.

The markers show which directions are possible:

- `<` shows that `prev` can decrease the value.
- `>` shows that `next` can increase the value.
- At the minimum, `<` is not shown. At the maximum, `>` is not shown. More presses change nothing.

Values do not wrap. For example, at 50 WPM a press of `next` does not go to 5 WPM.

## Settings

| Menu | Setting | Values | Step | Unit | Default |
| --- | --- | --- | --- | --- | --- |
| Settings > CW | `Tone` | 400 to 1000 | 10 | Hz | 600 Hz |
| Settings > CW | `Ramp` | 4 to 12 | 1 | ms | 6 ms |
| Settings > CW | `RX Speed` | 5 to 50 | 1 | WPM | 32 WPM |
| Settings > CW | `RX Eff. Speed` | 5 to the current `RX Speed` | 1 | WPM | Same as `RX Speed` (32 WPM) |
| Settings > CW | `TX Speed` | 5 to 50 | 1 | WPM | 20 WPM |
| Settings > CW | `TX Eff. Speed` | 5 to the current `TX Speed` | 1 | WPM | Same as `TX Speed` (20 WPM) |
| Settings > CW | `Key Type` | `Straight`, `Iambic A`, `Iambic B` | - | - | `Iambic B` |
| Settings > CW | `Paddle` | `Normal`, `Reversed` | - | - | `Normal` |
| Settings > Training | `RX Attempts` | `3`, `Unlimited` | - | - | `3` |
| Settings > Training | `TX Attempts` | `3`, `Unlimited` | - | - | `3` |
| Settings > Training | `Max Word Length` | 4 to 8 | 1 | - | 5 |
| Settings > Training | `Show CW Code` | `Off`, `On` | - | - | `On` |
| Settings > Training | `TX Char Marker` | `On`, `Off` | - | - | `On` |
| Settings | `Prosigns` | `Punctuation`, `Prosign`, `Both` | - | - | `Both` |
| Settings > Display | `Backlight` | `Off`, 1 to 10 | 1 | - | 8 |
| Settings > Display | `Contrast` | 0 to 63 | 1 | - | 32 |

`RX Speed` and `TX Speed` are the character speeds. `RX Eff. Speed` and `TX Eff. Speed` are the effective
(Farnsworth) speeds.

`Backlight` and `Contrast` change the display at each step while you edit them. `Tone` and `Ramp` play a preview
while you edit them (see [Tone and Ramp preview](#tone-and-ramp-preview)). The other settings take effect the next
time you open Free Input, `Receiving` or `Sending`, or start a `Callsigns` or `Vary Speed` session.
[Settings for training](#settings-for-training) tells which setting affects which training mode.

### Training settings

`Settings > Training` holds the settings of the training sessions. With the default values, the list looks like
this:

```text
Settings > Training
RX Attempts           3
TX Attempts           3
Max Word Length       5
Show CW Code         On
TX Char Marker       On
```

| Setting | What it sets |
| --- | --- |
| `RX Attempts` | The attempts for each item in `Receiving`: `3` or `Unlimited` (see [Results and attempts](#results-and-attempts)). |
| `TX Attempts` | The attempts for each item in `Sending`: `3` or `Unlimited`. |
| `Max Word Length` | The longest word in both training modes (see [Levels and sessions](#levels-and-sessions)). |
| `Show CW Code` | The code row in `Sending` (see [Code row](#code-row)). |
| `TX Char Marker` | The bar under the next character of a word in `Sending`: `On` or `Off` (see [TX Char Marker setting](#tx-char-marker-setting)). |

- In the edit of `RX Attempts` or `TX Attempts`, `next` goes from `3` to `Unlimited`, and `prev` goes back. The value
  does not wrap.
- The `3` is the same number as in the status `Try 2 of 3`.
- In the edit of `TX Char Marker`, `next` goes from `On` to `Off`, and `prev` goes back. The value does not wrap.
- A change applies the next time you open the mode. The edit plays no sound.
- Free Input does not use these settings.

### Ramp setting

`Settings > CW > Ramp` sets the rise time and the fall time of the tone. The rise time is the time from silence to
full level. The fall time is the time from full level to silence. One value sets both. It applies to every sound:
the sidetone in Free Input and Sending, the playback in Receiving, and the previews.

- The values are 4 ms to 12 ms, in steps of 1 ms. The default is 6 ms.
- A short ramp gives hard edges. A long ramp gives soft edges. If the ramp is too short, you can hear a click at
  the start and at the end of each tone.
- Earlier firmware versions had no `Ramp` setting. They used a fixed ramp of 8 ms. The default of 6 ms gives a
  little shorter edges. To get the sound of the earlier versions, set `Ramp` to 8 ms.
- At 50 WPM with `Ramp` = 12 ms, a dit is too short for a full rise and a full fall. The dit rises to one step
  below full level (0.2 % less) and then falls. The length of the dit and of the gaps does not change.

> **Note:** A short ramp at a low tone can click more. The device changes the level of the tone only once in each
> period of the tone. One period is 2.5 ms at 400 Hz and 1 ms at 1000 Hz. So at 400 Hz, a 4 ms ramp has only one or
> two level steps. If you hear a click, set a longer `Ramp` or a higher `Tone`.

### Tone and Ramp preview

When you edit `Tone` or `Ramp` in `Settings > CW`, the device plays a preview:

- When you press `enter` to start the edit, the tone plays for about 0.3 s.
- Each change of the value plays the tone again for about 0.3 s. In the `Tone` edit, you hear the new pitch. In the
  `Ramp` edit, you hear the pitch of the `Tone` setting with the new rise and fall.
- At a limit, a press plays nothing new.
- When you leave the edit, the tone stops at once.

To compare two `Ramp` values by ear, press `prev` or `next` one time, wait about 0.5 s, and press again. Each single
press then gives one full beep with the new rise and fall. If you press again while the tone still plays, the tone
does not start again. Only its fall uses the new value.

If you hold `prev` or `next` in the `Ramp` edit, the tone stays on while the value changes. You hear only the first
rise and the last fall. The tone stops about 0.3 s after the last change.

### Effective-speed rule

An effective speed can never be higher than its base speed:

- `RX Eff. Speed` is at most `RX Speed`. `TX Eff. Speed` is at most `TX Speed`.
- When the effective speed is equal to its base speed, the `>` marker is not shown, and `next` changes nothing.
- When you decrease a base speed below its effective speed, the effective speed decreases with it in the same
  step.
- When you increase a base speed, the effective speed does not change.

Example: `RX Speed` is 32 WPM and `RX Eff. Speed` is 25 WPM. You decrease `RX Speed` to 24 WPM. Now
`RX Eff. Speed` is also 24 WPM. Then you increase `RX Speed` to 30 WPM. `RX Eff. Speed` stays at 24 WPM.

## When the device saves the settings

To save the settings, leave `Settings` with `menu/back` and go back to the main menu. The device saves only
with these two conditions:

- During this visit to `Settings`, you changed at least one value by at least one step.
- At least one value is different from the saved values.

If you change a value and then change it back to the saved value, the device does not save. Nothing on the
screen shows a save. The main menu shows with the cursor on `Settings`.

These actions do not save: end editing, or go back from `CW`, `Training` or `Display` to `Settings`.

> **Caution:** Leave `Settings` before you switch off the device. If the power stops while you are in
> `Settings`, the device loses the changes of this visit. At the next start, it uses the values from before the
> visit.

### Not saved

If the save fails, a screen with the title `Settings` shows the message `Not saved` and `OK`. A low battery
voltage is one possible cause.

1. Press `enter` or `menu/back`. The main menu shows with the cursor on `Settings`.
2. The changed values stay in use until you switch off the device.
3. Open `Settings` and leave it again to try the save again. Before you try again, make sure that the battery is
   not low.

After a failed save, the next start can use the values from before the save. It can also use the default values.

### Default values

The device uses the default values in these cases. It shows no message.

- No settings are saved yet, for example at the first start.
- The saved settings are damaged, for example after a power failure during a save.

A firmware download can keep or delete the saved settings. If the device keeps the settings of an earlier firmware
version, the settings stay as they were. A setting that the earlier version did not have gets its default value:
`Prosigns` is `Both`, `Paddle` is `Normal`, `Ramp` is 6 ms, `RX Attempts` and `TX Attempts` are `3`, and
`TX Char Marker` is `On`. The device shows no message. `Max Word Length` and `Show CW Code` keep their saved values
in their new place in `Settings > Training`.

This version saves the settings in a new format. It writes the new format at the first save, after you change a
setting. An earlier firmware version cannot read the new format. If you download an earlier firmware version after
this version saved the settings, the earlier version uses all default values. It shows no message. Set the values
again.

## Reset Statistics

`Reset Statistics` sets all training levels back to L1: both modes, all speeds. It does not change the settings. It
does not change the values of the Free Training programs [Callsigns](#callsigns) and [Vary Speed](#vary-speed).

1. In `Settings`, select `Reset Statistics` and press `enter`.
2. The dialog `Reset statistics?` shows. The focus is on `No` each time the dialog opens.
3. Press `next` to select `Yes`, or `prev` to select `No`.
4. Press `enter`:
   - With `No`, the dialog closes and `Settings` shows.
   - With `Yes`, the device resets the levels and shows `Statistics reset` and `OK`. Press `enter` or
     `menu/back` to go back to `Settings`.

`menu/back` in the dialog is the same as `No`.

If the device cannot store the reset, it shows `Not saved` and `OK` in place of `Statistics reset`. Press `enter` or
`menu/back` to go back to `Settings`. Then do the reset again. After a failed reset, the next start can use the
earlier levels, or L1 for all speeds.

## About

`About` is the last item of the main menu, after `Settings`. It has no `>` marker, because it opens a screen, not
a list. The screen shows:

```text
About
Putikeeg CW Trainer
mod by UT2UBM
Version <version>

https://github.com/Quard/
putikeeg_cw_trainer__
ut2ubm
```

- The third row shows `Version` and the [firmware version](#firmware-version).
- The last three rows are one link. The screen is too narrow for the full link, so it shows the link in three
  parts. The full link is <https://github.com/Quard/putikeeg_cw_trainer__ut2ubm>. Type the three parts with no
  space between them. `putikeeg_cw_trainer__` ends with two `_` characters.

To close the screen, press `enter` or `menu/back`. The main menu shows with the cursor on `About`. `prev` and `next`
do nothing on this screen. A hold of a button does nothing more. The screen makes no sound.

## Firmware version

The firmware version has the format `MAJOR.MINOR.PATCH`: three numbers with dots between them. Read it on one of
these screens:

- The [startup screen](#startup-screen): the bottom row, at the right side, after `v`.
- The [`About`](#about) screen: the third row, after `Version`.

The [release notes](release_notes.md) list the changes of each version.

## Display recovery start

The recovery start helps you to read the screen again. Use it after you saved a bad contrast, or after you set
the backlight to `Off` in a dark room.

While you edit `Contrast` or `Backlight`, you can undo a bad value at once: press the opposite button.

To start with the default contrast and backlight:

1. Switch off the device.
2. Push and hold `menu/back`.
3. Switch on the device. Hold `menu/back` until the screen shows. About 0.1 s is enough. The
   [startup screen](#startup-screen) shows with the default contrast and backlight.
4. Release `menu/back`. The held button does not skip the startup screen.
5. After 5 s, or when you press a button, the screen `Display Defaults` shows the text
   `Default contrast and backlight are in use.` and `OK`. The press that skips the startup screen does not close
   this screen.
6. Press `enter` or `menu/back`. The main menu shows with the cursor on `Receiving`.

The device now uses `Contrast` 32 and `Backlight` 8. `Settings > Display` shows these values. All other settings
come from the saved settings.

The recovery start does not change the saved settings. If you do nothing more, the next normal start uses the saved
contrast and backlight again.

To keep the default contrast and backlight:

1. Open `Settings`.
2. Change any setting by at least one step. You can change it back after that. For example, in
   `Settings > Display`, increase `Contrast` by one step and then decrease it again.
3. Press `menu/back` until the main menu shows.

The device saves all current values, also the default contrast and backlight.
