# GoTeam — C Go (Baduk) Engine

A lightweight Go (Baduk) game engine written in C implementing the **Go Text Protocol (GTP)**. It manages the 19×19 board state, validates moves, enforces suicide-move rules, handles stone captures via recursive flood-fill, and generates legal computer moves via standard I/O.

---

## Supported GTP Commands

| Command | Description |
| :--- | :--- |
| `play <color> <coordinate>` | Places a stone of the specified color (`black` / `white`) at the given coordinate (e.g., `D4`). Returns `=` on success or `?` on failure. |
| `genmove <color>` | Generates and plays a legal move for the specified color, returning the chosen coordinate. |
| `showboard` | Renders the current 19×19 board state in the terminal (`X` for Black, `O` for White). |
| `clear_board` | Resets the board to an empty state. |
| `quit` | Exits the engine cleanly. |

---

## Build & Compilation

Compile directly with GCC (strict warning flags and `-O3` optimization):

```bash
gcc -static -Wall -Wextra -Werror -pedantic -O3 -o goteam src/goteam.c src/board.c
```

Or build using `Make`:

```bash
make
```

---

## Usage & Input Format

The engine reads standard GTP commands from `stdin` in the format:

```text
<command_name> [arguments]
```

Start the engine in interactive mode:

```bash
./goteam
```

**Example Session:**

```text
play black Q16
genmove white
showboard
quit
```

---

## Design Choice: Recursive Flood-Fill

After evaluating board-rule requirements, **Recursive Flood-Fill** was chosen as the core algorithm for liberty counting and stone captures:

* **Accuracy:** Under Go rules, a connected group of stones is captured when it has zero liberties (adjacent empty intersections). Flood-fill naturally traverses connected components to check for remaining liberties.
* **Simplicity:** Compared to iterative approaches requiring manual stack management, a recursive `has_liberties` function is concise, readable, and easy to verify.
* **Suicide-Move Safety:** The same traversal logic validates moves before committing them, preventing illegal self-capture (suicide) moves.

---

## Implementation Details

### 1. Coordinate Parsing
The GTP standard uses columns `A` through `T` (excluding `I` to avoid confusion with `1` or `J`). `parse_coord` maps string coordinates directly to 0-indexed matrix positions. For example, `"D4"` translates to:
* **Column:** `'D' - 'A'` → Index `3`
* **Row:** `4 - 1` → Index `3`
* **Result:** `board[3][3]`

### 2. Capture & Liberty Recursion
The condition for a stone group having at least one liberty is implemented in `src/board.c` via `has_liberties`:

```text
has_liberties(r, c) = is_empty(r, c) OR (is_same_color(r, c) AND has_liberties(neighbors))
```

A `visited` array tracks already-inspected intersections during each recursive search to prevent infinite loops.

### 3. Legal Move Generation
`gen_move` uses a randomized search with full rule validation:
1. Pick a random coordinate `(r, c)`.
2. Validate via `play_move(r, c)` (ensuring the intersection is empty and not an illegal suicide move).
3. Return the coordinate if valid; otherwise retry.

---

## Visual Examples

| Suicide-Move Safety | Capture Logic (1) | Capture Logic (2) |
| :---: | :---: | :---: |
| <img height="360" alt="Suicide safety example" src="https://github.com/user-attachments/assets/9e2d07cb-fb57-4897-96f6-d0ae1908f760" /> | <img height="360" alt="Capture logic visualization 1" src="https://github.com/user-attachments/assets/d6c45d06-a5cd-4a65-8d24-db13dad1c787" /> | <img height="360" alt="Capture logic visualization 2" src="https://github.com/user-attachments/assets/ae38ad28-b024-4c0c-ace3-c7368f3f710e" /> |

## References

1. [GTP – Go Text Protocol Specification (Draft 2)](https://www.lysator.liu.se/~gunnar/gtp/gtp2-spec-draft2/gtp2-spec.html)
2. [Wikipedia – Flood Fill Algorithm](https://en.wikipedia.org/wiki/Flood_fill)
3. [Wikipedia – Rules of Go](https://en.wikipedia.org/wiki/Rules_of_Go)
4. [Sensei's Library – Liberties](https://senseis.xmp.net/?Liberties)
5. [GeeksforGeeks – Flood Fill Algorithm](https://www.geeksforgeeks.org/flood-fill-algorithm-implement-fill-paint/)
