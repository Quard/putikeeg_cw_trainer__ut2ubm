# Quick guide

This guide tells you how to use the Putikeeg CW Trainer with the UT2UBM firmware. For all details, read the
[user manual](user_manual.md).

## The device

The trainer teaches you Morse code (CW). It has a screen, a speaker, a headphone socket, a volume knob and a socket
for a paddle or a straight key. It has these modes:

- `Receiving`: the trainer plays Morse code, and you pick the characters with the buttons.
- `Sending`: the trainer shows characters and words, and you key them.
- `Free Training > Callsigns`: the trainer plays or shows 20 callsigns, for example `DL5ABC`. Your level does not
  change.
- `Free Training > Vary Speed`: the trainer plays or shows 20 items, and each item has its own speed. Your level
  does not change.
- `Free Input`: you key freely, and the screen shows what you sent.

`Receiving` and `Sending` use the Koch method. You start with two characters at full character speed. Each level
adds a new character, until you know all 43 characters. The trainer remembers your level for each mode and each
speed, also after you switch it off.

## Buttons

From left to right, the four buttons are `menu/back`, `prev`, `next` and `enter`. A long press means: hold the button
for about 0.8 s, until the screen changes.

The tip contact of the paddle socket works as `enter`. So in the menu, the dit lever of a paddle or a straight key
can open an item. In `Free Input` and in a `Sending` session, the `enter` button keys like the dit lever. With
`Paddle` = `Reversed`, it keys a dah.

Insert the plug of the paddle before you open a mode. A plug insertion can give an `enter` press.

## Menu

When you switch on the trainer, the startup screen shows the firmware version for 5 s. To skip it, press any
button. Then the main menu shows:

```text
CW Trainer
Receiving           L12
Sending              L1
Free Training           >
Free Input
Settings                >
About
```

`L12` is your level in this mode. `>` shows an item that opens a submenu.

The screen has room for 7 items. `Settings > CW` has 8 items, so it scrolls. Its title bar shows the cursor
position at the right end, for example `1/8` for item 1 of 8. When the cursor moves past the first or the last row,
the list moves by one row.

| Screen | Button | Short press | Long press |
| --- | --- | --- | --- |
| Menu list | `menu/back` | Goes back one level. | Same as short press. |
| Menu list | `prev` | Moves the cursor up. | Moves the cursor up fast. |
| Menu list | `next` | Moves the cursor down. | Moves the cursor down fast. |
| Menu list | `enter` | Opens the selected item. | Same as short press. |
| Edit a value | `menu/back` | Ends editing and keeps the value. | Same as short press. |
| Edit a value | `prev` | Decreases the value. | Decreases the value fast. |
| Edit a value | `next` | Increases the value. | Increases the value fast. |
| Edit a value | `enter` | Ends editing and keeps the value. | Same as short press. |
| `About` | `menu/back`, `enter` | Closes the screen. | Same as short press. |

## Receiving

The trainer plays a character or a word. You pick each character with a four-button keyboard. Use it to learn to
copy Morse code by ear.

1. Open `Receiving`. The start screen shows your level at the top. Below it, large characters show what the level
   teaches: the new character, `K M` at L1, or the word length, for example `Words of 4`.
2. Select a level with `prev` and `next`, and press `enter`.
3. Listen to the item. Each character has a slot in the middle of the screen.
4. Pick the characters. The bottom row shows four labels, one above each button. A label shows a character or a
   group of characters, for example `A-K`. Press a button to pick its character, or to split its group into four
   smaller groups. One pick takes three presses at most.
5. When you fill the last slot, the trainer checks the answer. `RX Attempts` sets the attempts for each item: `3`
   (default) or `Unlimited`.
6. To skip an item, hold `next`. The status line shows `Skipped. The answer is:`.
7. After the third wrong attempt or a skip, the answer stays on the screen and plays one time. `Next` shows above
   `enter`, or `Finish` on the last item. Tap `enter` to go on. The `next` button does nothing here. Hold `enter`
   to hear the answer again.
8. After the last item, the end screen shows your score and the result. Press `enter` to see the start screen with
   the level of the next session. Press `enter` again to start it.

| Screen | Button | Short press | Long press |
| --- | --- | --- | --- |
| Start screen | `menu/back` | Goes to the main menu. | Same as short press. |
| Start screen | `prev` | Selects a lower level. | Selects lower levels fast. |
| Start screen | `next` | Selects a higher level. | Selects higher levels fast. |
| Start screen | `enter` | Starts the session. | Same as short press. |
| End screen | `menu/back` | Goes to the main menu. | Same as short press. |
| End screen | `prev`, `next` | Do nothing. | Do nothing. |
| End screen | `enter` | Opens the start screen with the level of the next session. | Same as short press. |
| Session | `menu/back` | Keyboard key 1. | Leaves the session. The session is lost. |
| Session | `prev` | Keyboard key 2. | Undoes one step: the last group or the last pick. |
| Session | `next` | Keyboard key 3. | Skips the item. The answer shows. |
| Session | `enter` | Keyboard key 4. | Plays the item again. This is free. |
| Answer after the third wrong attempt or a skip | `enter` | Goes to the next item, or to the end screen. | Plays the answer again. |
| Answer after the third wrong attempt or a skip | `prev`, `next` | Do nothing. | Do nothing. |
| Answer after the third wrong attempt or a skip | `menu/back` | Does nothing. | Leaves the session. The session is lost. |

## Sending

The trainer shows a character or a word. You key it with a paddle or a straight key, and the trainer decodes and
checks each character at once. Use it to learn to send clean Morse code.

1. Insert the plug of the paddle or the key.
2. Open `Sending`. The start screen shows your level at the top. Below it, large characters show what the level
   teaches: the new character, `K M` at L1, or the word length, for example `Words of 4`. Below the new character,
   its dots and dashes show, also with `Show CW Code` = `Off`.
3. Select a level with `prev` and `next`, and press `enter`.
4. Key the item at the `TX Speed` setting. In a word, a bar shows the next character to key. With
   `TX Char Marker` = `Off`, the bar shows under the first character at the start of each item and of each retry.
   The first correct character turns it off. After an error, the bar shows under the failed character.
5. A wrong character ends the attempt. Then key the whole item again. `TX Attempts` sets the attempts for each item:
   `3` (default) or `Unlimited`.
6. To skip an item, hold `next`. The status line shows `Skipped` for 2.5 s. Below the item, the dots and dashes of
   the expected character show.
7. After the last item, the end screen shows your score and the result. Press `enter` to see the start screen with
   the level of the next session. Press `enter` again to start it.

In a word, do not pause too long between two characters. A long pause is an error. If you need more time, set a
lower `TX Eff. Speed`.

## Attempts and skip

- With `3` attempts, the third wrong attempt ends the item, and the answer shows.
- With `Unlimited` attempts, the item comes again after each wrong answer, until your answer is correct or you skip
  it. The status line shows `Try 2`, `Try 3` and so on. From attempt 100, it shows `Try 99+`.
- A hold of `next` skips the item while the item shows, and during a `Wrong` result. In other states, it does
  nothing.
- Only an answer that is correct on the first attempt gives a point. A retry or a skip never gives a point.

| Screen | Button | Short press | Long press |
| --- | --- | --- | --- |
| Start screen | `menu/back` | Goes to the main menu. | Same as short press. |
| Start screen | `prev` | Selects a lower level. | Selects lower levels fast. |
| Start screen | `next` | Selects a higher level. | Selects higher levels fast. |
| Start screen | `enter` | Starts the session. | Same as short press. |
| End screen | `menu/back` | Goes to the main menu. | Same as short press. |
| End screen | `prev`, `next` | Do nothing. | Do nothing. |
| End screen | `enter` | Opens the start screen with the level of the next session. | Same as short press. |
| Session | `menu/back` | Does nothing. | Leaves the session. The session is lost. |
| Session | `prev` | Does nothing. | Does nothing. |
| Session | `next` | Does nothing. | Skips the item. |
| Session | `enter` | Keys like the dit lever. | Keys like the dit lever. |

## Levels

- Each level is a session of 50 characters or of 10 or more words. Each character level adds one new character.
  After two character levels, a word level uses all the characters that you learned.
- To pass a character level, answer 90 % of the items right on the first attempt. For a word level, you need 80 %.
  A retry or a skip gives no point, also with `Unlimited` attempts.
- A pass at your level opens the next level. You can repeat any level up to your level. A repeat does not change
  your level.
- Each speed has its own level. If you change `RX Speed` or `TX Speed`, the level can change. Set the speed back to
  see your level again.

## Free Training: Callsigns

Practice amateur radio callsigns. A callsign is a real prefix, an area digit and 1 to 3 letters, for example
`DL5ABC` or `KH6XY`. Free Training never changes your level.

1. Open `Free Training`, then `Callsigns`. The configuration screen shows `Mode`, `Chars`, `Portable` and `Start`.
2. To change a value, move the highlight with `prev` and `next`, and press `enter`. Then press `prev` or `next`,
   and press `enter` again.
   - `Mode`: `RX` to copy callsigns, as in `Receiving`. `TX` to key them, as in `Sending`.
   - `Chars`: `Learned L<n>` uses the characters of your level `L<n>` in that mode. `Full` uses all letters and
     digits.
   - `Portable`: `Off` (default) gives home callsigns only, for example `DL5ABC`. `On` gives a portable form to
     about 1 in 4 callsigns, for example `DL/UT2UBM`, `UT2UBM/P` or `DL/UT2UBM/P`.
3. Select `Start` and press `enter`. A session has 20 callsigns. Attempts, the skip and `Show CW Code` work as in
   `Receiving` and `Sending`.
4. At the end, the screen shows your score, for example `Score 17/20`. There is no pass and no fail. Press `enter`
   to go back to the configuration screen, and press `enter` again to start the next session.

A callsign needs a digit. With `Portable` = `Off` and `Learned` below L25, you know no digit yet. Then a press of
`Start` starts no session, and the screen shows `No digit learned yet` and `Use Full or reach L25`. Set `Chars` to
`Full`, or train up to L25.

Portable callsigns with `Portable` = `On`:

- The forms prefix only, suffix only, and prefix and suffix come at 1:2:1. So half of the portable callsigns have
  a suffix only.
- The portable prefix comes from the prefix list. It is never the prefix of the home callsign.
- The suffixes `/P`, `/M`, `/MM`, `/AM` and `/QRP` come equally often. With `Learned`, `/QRP` comes only from L35,
  because `Q` comes at L35.
- A portable callsign needs `/`, which comes at L34. With `Learned` below L34, a press of `Start` starts no session,
  and the screen shows `No slash learned yet` and `Use Full or reach L34`. Set `Chars` to `Full`, train up to L34,
  or set `Portable` to `Off`.
- Items of 9 to 14 characters use a narrower spacing between the characters, so they fit the screen.
- With `Off`, the sessions are as without the row: home callsigns only.

`Mode`, `Chars` and `Portable` keep their values until you switch off the trainer. After a power-on, `Portable` is
`Off`.

| Screen | Button | Short press | Long press |
| --- | --- | --- | --- |
| Configuration screen | `menu/back` | Goes to the `Free Training` list. While you edit a value, ends editing. | Goes to the `Free Training` list. |
| Configuration screen | `prev`, `next` | Moves the highlight. While you edit a value, changes the value. | Moves the highlight fast. |
| Configuration screen | `enter` | Starts or ends editing. On `Start`, starts the session. | Same as short press. |
| Session | All buttons | As in a `Receiving` or a `Sending` session. | As in a session. A long press of `menu/back` goes to the `Free Training` list. |
| End screen | `menu/back` | Goes to the `Free Training` list. | Same as short press. |
| End screen | `prev`, `next` | Do nothing. | Do nothing. |
| End screen | `enter` | Opens the configuration screen. | Same as short press. |

## Free Training: Vary Speed

Practice items at different speeds. Each item gets its own item speed, from 5 WPM up to `RX Speed` in `RX` or
`TX Speed` in `TX`. Free Training never changes your level.

1. Open `Free Training`, then `Vary Speed`. The configuration screen shows these rows, then `Start`:

   | Row | Values | Default |
   | --- | --- | --- |
   | `Mode` | `RX` to copy, as in `Receiving`. `TX` to key, as in `Sending`. | `RX` |
   | `Chars` | `Learned L<n>`: the characters of your level `L<n>` in that mode, at `RX Speed` or `TX Speed`. `Full`: all 40 characters without the prosigns. | `Learned L<n>` |
   | `Content Type` | `Random`: random words. `Callsigns`: callsigns, as in `Callsigns`. | `Random` |
   | `Length` | `3` to `8`: the length of the words. | The word length of your level. At a character level, the word length of the last word level below it. At least 3, at most `Max Word Length`. |
   | `Vary Length` | `On`: each word has 3 to `Length` characters. `Off`: each word has `Length` characters. | `On` |
   | `Portable` | Only with `Content Type` = `Callsigns`: `On` gives portable callsigns, as in `Callsigns`. With `Random`, the row shows `-`. | `Off` |

2. Change a value as in `Callsigns`. With `Content Type` = `Callsigns`, `Length` and `Vary Length` show `-`, and
   the highlight skips them. With `Random`, `Portable` shows `-`, and the highlight skips it.
3. Select `Start` and press `enter`. A session has 20 items. Attempts, the skip and `Show CW Code` work as in
   `Receiving` and `Sending`.
4. At the end, the screen shows your score, for example `Score 17/20`. There is no pass and no fail. Press `enter`
   to go back to the configuration screen.

Each change of `Mode` sets `Length` to the default of the new mode. A later change of your level does not change
`Length`. `Max Word Length` sets only the default `Length`.

An item keeps its speed. A replay, the replay of the answer, a retry and a skip use the speed of the item. In `TX`,
the keyer changes to the new speed in the pause before each item. The effective speed of an item is the lower of
two values: the item speed and the effective speed setting (`RX Eff. Speed` or `TX Eff. Speed`).

The header shows `Vary Speed` and the speeds of the item, for example `RX 50/10 Vary Speed 12/20`. A black band
under the item shows the same speeds, for example `50/10 WPM`:

- In `RX`, the band is just under the item, above the bars of the keyboard labels.
- In `TX`, the band is one row lower, just above the keyed code. After the last wrong attempt or a skip, the code
  of the expected character shows between the item and the band.
- The header and the band change at the start of the pause before each item. So you see the new speed before the
  item plays or before you key it. They do not change during the item, a result, a retry, a replay or a skip.
- The band only shows information. No button acts on it. The end screen, Koch sessions and `Callsigns` sessions
  have no band.

With `Content Type` = `Callsigns`, a start can be blocked. With `Portable` = `Off`, `Learned` and a level below
L25, `Start` shows `No digit learned yet`. With `Portable` = `On` and a level below L34, it shows
`No slash learned yet`. With `Random`, a session always starts.

The values stay until you switch off the trainer. They are separate from the values of `Callsigns`.
The buttons work as in `Callsigns`. A long press of `menu/back` goes to the `Free Training` list.

## Free Input

You key Morse code with a paddle or a straight key. You hear the sidetone, and the screen shows each character that
the trainer decodes. Use it to practice sending without a task. The trainer does not store the text.

Key at the `TX Speed` setting, because the decoder does not adapt to your speed. `*` shows a character that the
decoder does not know.

| Button | Short press | Long press |
| --- | --- | --- |
| `menu/back` | Does nothing. | Leaves Free Input. The text is lost. |
| `prev` | Does nothing. | Clears the text. |
| `next` | Does nothing. | Draws a line under the text. |
| `enter` | Keys like the dit lever. | Keys like the dit lever. |

## Settings

To change a setting, select it and press `enter`. Then press `prev` or `next`, and press `enter` again. When you
leave `Settings` and go back to the main menu, the trainer saves the settings. Before you switch off, leave
`Settings`. `Backlight` and `Contrast` change at once. The other settings apply the next time that you open a mode.

| Menu | Setting | What it does | Values | Default |
| --- | --- | --- | --- | --- |
| `Settings > CW` | `Tone` | The pitch of the sound. | 400 to 1000 Hz | 600 Hz |
| `Settings > CW` | `Ramp` | The rise time and the fall time of each tone. A short ramp gives hard edges. A long ramp gives soft edges. | 4 to 12 ms | 6 ms |
| `Settings > CW` | `RX Speed` | The character speed in `Receiving`. | 5 to 50 WPM | 32 WPM |
| `Settings > CW` | `RX Eff. Speed` | The overall speed in `Receiving` (Farnsworth). A lower value adds longer pauses between characters and words. | 5 WPM to `RX Speed` | 32 WPM |
| `Settings > CW` | `TX Speed` | The keyer speed in `Sending` and `Free Input`. | 5 to 50 WPM | 20 WPM |
| `Settings > CW` | `TX Eff. Speed` | The pause between characters and words in `Sending` and `Free Input`. A lower value gives you more time. | 5 WPM to `TX Speed` | 20 WPM |
| `Settings > CW` | `Key Type` | The type of your key. | `Straight`, `Iambic A`, `Iambic B` | `Iambic B` |
| `Settings > CW` | `Paddle` | Which lever gives the dits. `Reversed` swaps the levers. | `Normal`, `Reversed` | `Normal` |
| `Settings > Training` | `RX Attempts` | The attempts for each item in `Receiving`. | `3`, `Unlimited` | `3` |
| `Settings > Training` | `TX Attempts` | The attempts for each item in `Sending`. | `3`, `Unlimited` | `3` |
| `Settings > Training` | `Max Word Length` | The longest word in the training modes. | 4 to 8 characters | 5 |
| `Settings > Training` | `Show CW Code` | Shows the dots and dashes that you key in `Sending`. | `Off`, `On` | `On` |
| `Settings > Training` | `TX Char Marker` | Shows the bar under the next character of a word in `Sending`. With `Off`, the bar shows only under the first character until the first correct character, and after an error. | `On`, `Off` | `On` |
| `Settings` | `Prosigns` | How AR, BT, KN and AS show, for example `+`, `<AR>` or `<AR/+>`. | `Punctuation`, `Prosign`, `Both` | `Both` |
| `Settings > Display` | `Backlight` | The brightness of the screen light. | `Off`, 1 to 10 | 8 |
| `Settings > Display` | `Contrast` | The contrast of the screen. | 0 to 63 | 32 |
| `Settings` | `Reset Statistics` | Sets all levels back to L1. Select `Yes` and press `enter` to reset. | - | - |

`RX` means receive and `TX` means send.

When you edit `Tone` or `Ramp`, the trainer plays the tone for about 0.3 s at the start of the edit and after each
change. To compare `Ramp` values, press `prev` or `next` one time, wait about 0.5 s, and press again. If you hold
the button in the `Ramp` edit, the tone stays on, and you hear only the first rise and the last fall.

A short `Ramp` at a low `Tone` can click, for example 4 ms at 400 Hz. If you hear a click, set a longer `Ramp` or a
higher `Tone`. Earlier firmware versions had no `Ramp` setting and used a fixed ramp of 8 ms. To get that sound, set
`Ramp` to 8 ms.

## If you cannot read the screen

If you set a bad contrast or switched off the backlight, hold `menu/back` while you switch on the trainer. The
trainer starts with the default contrast and backlight. Press `enter` on the `Display Defaults` message. To keep
these values, change any setting and change it back, then leave `Settings`.
