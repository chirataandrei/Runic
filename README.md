# Runic

Chirata Andrei

A command interpreter that generates graphics from L-systems ("turtle
graphics"), renders text using bitmap fonts, and performs a bit-level
integrity check on PPM images — with undo/redo support for every
command that changes program state.

## Project layout

```
.
├── include/    header files (public API of each module)
├── src/        implementation files, one .c per module
├── Makefile
└── README.md
```

| Module | Header | Source | Responsibility |
|---|---|---|---|
| Entry point | — | `main.c` | Reads commands, dispatches to the right module |
| Utils | `utils.h` | `utils.c` | File reading, command-line reading, global cleanup |
| L-systems | `lsystem.h` | `lsystem.c` | Parsing and deriving L-system grammars |
| Images | `image_ppm.h` | `image_ppm.c` | PPM I/O and turtle-graphics rendering |
| Fonts | `font.h` | `font.c` | Bitmap (BDF-like) font parsing and glyph rendering |
| Bit check | `bitcheck.h` | `bitcheck.c` | Bit-pattern scan over the loaded image |
| History | `history.h` | `history.c` | Command log and undo/redo logic |

## Build & run

```
make build      # builds the `runic` executable
./runic          # reads commands from stdin, one per line
make pack        # zips src/, include/, Makefile and README.md for submission
make clean       # removes object files and the executable
```

The program reads commands from `stdin` until `EXIT` or `EOF`.
Unknown commands print `Invalid command`.

## Command reference

| Command | Syntax | Effect |
|---|---|---|
| `LSYSTEM` | `LSYSTEM <file>` | Loads an L-system and makes it current |
| `DERIVE` | `DERIVE <n>` | Prints the n-th derivation of the current L-system |
| `LOAD` | `LOAD <file.ppm>` | Loads a binary (P6) PPM image and makes it current |
| `SAVE` | `SAVE <file.ppm>` | Saves the current image to disk |
| `TURTLE` | `TURTLE x y step start_angle turn_angle n r g b` | Derives the current L-system `n` times and draws the turtle path onto the current image, starting at `(x, y)` |
| `FONT` | `FONT <file>` | Loads a bitmap font and makes it current |
| `TYPE` | `TYPE "text" x y r g b` | Draws `text` onto the current image with the current font, anchored at `(x, y)` |
| `BITCHECK` | `BITCHECK` | Scans the current image at the bit level and reports suspicious patterns |
| `UNDO` | `UNDO` | Reverts the last state-changing command |
| `REDO` | `REDO` | Reapplies the last command reverted by `UNDO` |
| `EXIT` | `EXIT` | Terminates the program, freeing all allocated memory |

`n` in `TURTLE` is internally capped at 10 derivations.

## File formats

### L-system file

```
<axiom>
<rule_count>
<symbol>=<replacement>
<symbol>=<replacement>
...
```

Each rule replaces an uppercase symbol with the right-hand side on
every derivation step; symbols without a rule are left unchanged.
When drawing, the derived string is interpreted as turtle
instructions:

| Symbol | Instruction |
|---|---|
| `F` | draw a line of length `step` in the current direction |
| `+` | turn by `turn_angle` |
| `-` | turn by `-turn_angle` |
| `[` | push the current state (position + angle) |
| `]` | pop the last saved state |

### Image file (PPM)

Standard binary PPM (`P6`): header `P6\n<width> <height>\n255\n`
followed by `width * height` RGB pixels, 3 bytes each, row by row.
The origin `(0, 0)` used by `TURTLE`/`TYPE` is the bottom-left corner
of the image.

### Font file (BDF-like)

```
FONT <name>
...
ENCODING <ascii_code>
DWIDTH <dx> <dy>
BBX <width> <height> <x_offset> <y_offset>
BITMAP
<hex_row>
<hex_row>
...
```

Each glyph has its own `ENCODING` block. `BITMAP` holds `height` rows
of hex digits; each hex digit encodes 4 pixels (bit `1` = colored
pixel). `DWIDTH` gives the offset applied to the origin before the
next character in a `TYPE` command.

## Implementation notes

**L-systems** — `process_lsystem` reads the whole file and extracts
the axiom and rule count from the first two lines. `derive` rebuilds
the string symbol by symbol, applying the rule looked up via
`assign_rule`; the output buffer grows dynamically (doubling) whenever
it runs out of space.

**Images / turtle** — `load`/`save_img` do direct binary I/O on the
`pixel` grid. `draw` interprets the L-system's derived string as
turtle instructions, keeping state (position, angle) on a
stack-like array for `[`/`]`. Lines are rasterized with Bresenham's
algorithm (`draw_line`).

**Fonts** — `write` extracts the quoted text from a `TYPE` command
and, for each character, asks `extract_data` for the matching
`ENCODING` block in the current font. `write_glyph` decodes each hex
digit of the bitmap and colors the active pixels; the start position
advances by `DWIDTH` after every character.

**Bit check** — walks the image's RGB byte stream (three consecutive
bytes at a time) and looks, over every window of 4 consecutive bits,
for the patterns `0010` or `1101`, treated as suspicious. Each match
is reported with the pixel's coordinates and how the color would read
if that bit were flipped.

**Undo/Redo** — `add_command` records only commands that actually
changed state (L-system/image/font/turtle/type), discarding any
commands still marked `TO_REDO` as soon as a new one is added (the
redo history is lost on a new command, same as in a typical editor).
Since there's no way to remove a command from the middle of the
history directly, `UNDO` rebuilds state from scratch: it finds the
most recent relevant `LOAD`/`LSYSTEM`/`FONT` command, reloads it, then
silently reapplies every later command still marked `TO_UNDO`. `REDO`
re-executes (with normal output) the next command marked `TO_REDO`.

**main** — the main loop reads commands until `EXIT`/`EOF` and
dispatches on a `command_type` enum determined by `find`.
