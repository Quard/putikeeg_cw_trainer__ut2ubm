# Putikeeg CW Trainer

A Morse code (CW) trainer. The user learns characters in Koch order and practices receiving and sending them.

## Learning

**Learning progress**:
The training level of each mode at each character speed. Only Receiving and Sending sessions change it.
_Avoid_: Statistics, score

**Learned characters**:
The characters that the level of a mode at its speed gives, counted from the start of the Koch order.
_Avoid_: Known characters, dictionary

**Mode**:
The direction of practice: Receiving (RX), where the user copies what the trainer plays, or Sending (TX), where the
user keys with the paddle.
_Avoid_: Direction, type

## Free Training

**Free Training**:
The menu section of training programs that never change the learning progress.
_Avoid_: Practice mode, extra training

**Program**:
One kind of practice in Free Training, with its own configuration screen before the session starts. Examples:
Callsigns, Vary Speed.
_Avoid_: Exercise, drill, game

**Item**:
One unit of a session that the user copies or keys: a character, a word or a callsign.
_Avoid_: Sequence, group, question

**Content type**:
The choice of a program that says what its items are: Random (random characters of the character set) or
Callsigns.
_Avoid_: Generator, source

**Vary Speed**:
The program in which each item has its own item speed.
_Avoid_: Random speed, speed drill

**Item speed**:
The character speed of one item in Vary Speed, drawn from 5 WPM up to the character speed setting of the mode.
_Avoid_: Current speed, random speed

**Character set**:
The program choice of the characters that it can use: Learned (the learned characters of the selected mode) or Full (the 40
word characters, with no prosigns). The screen label is `Chars`.
_Avoid_: Dictionary, alphabet

## Callsigns

**Callsign**:
A semi-real amateur radio station identifier: prefix, area digit, then a suffix. A callsign with a portable form
is a portable callsign. A callsign without one is a home callsign.
_Avoid_: Call, station name

**Home callsign**:
A callsign with no portable form: prefix, area digit and suffix only.
_Avoid_: Base call, plain callsign

**Portable prefix**:
A prefix from the prefix list before a home callsign, with a `/` after it, as `DL/` in `DL/UT2UBM`. It is never the
prefix of that home callsign.
_Avoid_: Country prefix, portable designator

**Portable suffix**:
One of `P`, `M`, `MM`, `AM` and `QRP` after a home callsign, with a `/` before it, as `/P` in `UT2UBM/P`.
_Avoid_: Suffix (that is the letters of the callsign), modifier

**Portable callsign**:
A home callsign with a portable prefix, a portable suffix, or both, as `DL/UT2UBM/P`.
_Avoid_: Slash call, mobile callsign

**Portable form**:
The shape of a portable callsign: prefix only, suffix only, or both.
_Avoid_: Portable type, portable mode

**Prefix**:
The first part of a callsign that names the country, taken from the prefix list. Some prefixes hold a digit
(`9A`, `S5`), and some hold their own area digit (`KH6`, `3D2`).
_Avoid_: Country code

**Area digit**:
The digit after the prefix. A prefix that holds its own area digit gets no extra digit.
_Avoid_: District number, region

**Suffix**:
The last part of a callsign: one to three letters, with no digits.
_Avoid_: Tail, personal part

**Prefix list**:
The fixed list of common real prefixes from which every home callsign and every portable prefix comes.
_Avoid_: Dictionary, prefix dictionary
