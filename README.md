# token-align-diff

**Structural C++ diff with Needleman-Wunsch.**

A program that compares two versions of a C++ file and describes what changed. Unlike `diff`, which works line by line, the comparison is done **token by token** with the **Needleman-Wunsch** global alignment algorithm (originally from bioinformatics, for DNA and protein sequences). The scoring function is designed for source code:

- it gives priority to the **block structure** `{ }`, so nested bodies are aligned correctly;
- it tolerates "natural" edits, such as renaming a variable or changing a value or a type;
- it never mixes up different categories: an identifier is never mistaken for a number;
- it ignores spaces, tabs, newlines and comments.

## About this project

This project started as an assignment for the [Algorithms and Data Structures Laboratory](https://github.com/Greva151/Algorithms-and-Data-Structures-Laboratory) course at the University of Parma, and now lives on as a personal project.

In this repository **I don't use the STL**: no `std::vector`, `std::string`, `std::map` or `std::sort`, only the standard I/O streams to read files and print the output. I want to implement every data structure and algorithm myself, because writing them is the best way to understand them.

The goal is simple: to have fun studying theoretical computer science (automata, dynamic programming, sequence alignment) and to put new algorithms into practice to make this program better, one step at a time.

## Example

```cpp
// old                              // new
int sum(int a, int b) {             int sum(int a, int b) {
  int count = 0;                      int total = 0;
  count = a + b;                      total = a + b;
  return count;                       return total;
}                                   }

int main() {                        int main() {
  int x = 5;                          double x = 10;
  if (x > 3) {                        if (x > 3) {
    x = x - 1;                          x = x * 2;
  }                                     sum(1, 2);
  return 0;                           }
}                                     return 0;
                                    }
```

```
$ ./aligndiff test/test1.cpp test/test2.cpp
~ 3     3      count ---> total
~ 4     4      count ---> total
~ 5     5      count ---> total
~ 9     9      int ---> double
~ 9     9      5 ---> 10
~ 11    11     - 1 ---> * 2
+       11     ;
+       12     sum(1, 2)
```

Each line is an action: `~` change, `+` insertion, `-` deletion (`=` for unchanged parts, with the `-f` option). Then come the line numbers in the old and in the new file, followed by the text involved. Consecutive tokens on the same line with the same action are grouped together.

## How it works

### 1. Tokenizer: a deterministic finite automaton

The source is read one character at a time, never going back, by a DFA with 12 reading states: `Start`, `Identifier`, `Number`, `NumberExponent`, `Slash`, `LineComment`, `BlockComment`, `BlockCommentStar`, `String`, `StringEscape`, `Char`, `CharEscape`, plus a final `End` state. Each state is a function, and the whole automaton state lives in a single `Lexer` struct.

- It follows the **maximal munch** rule: `<=` is a single operator, `count1` a single identifier.
- Numbers follow the C++ standard *pp-number* rule: `1e-5`, `0x1F`, `1'000` and `.5` are single tokens.
- Keywords are read as identifiers and classified when the token is closed.
- Comments and whitespace produce no tokens, but lines are counted inside comments too.
- Tokens do not copy the text: they only store start position, length, type and line.

Token categories: `Keyword`, `Identifier`, `Number`, `String`, `Char`, `Operator`, `Punctuation`.

### 2. Scoring function

| Token pair | Score | Meaning |
|---|---|---|
| same brace (`{`/`{`, `}`/`}`) | **+8** | structural anchor: blocks are aligned first |
| identical tokens | +4 | match |
| different identifiers | 0 | rename |
| different numbers / strings / chars | −1 | value changed |
| different keywords | −2 | e.g. `int` → `double` |
| different operators / punctuation | −3 | e.g. `-` → `*` |
| different types, or a brace against anything else | −17 | **forbidden** (2 × GAP_OPEN − 1) |
| opening a gap | −8 | `GAP_OPEN`: first token of an insertion or deletion block |
| extending a gap | −1 | `GAP_EXTEND`: every further token of the same block |

Gaps are **affine**: a block of *k* inserted (or deleted) tokens costs `GAP_OPEN + (k − 1) × GAP_EXTEND`, so one long block is much cheaper than many scattered tokens.

How the thresholds are chosen: separating two tokens (one deletion plus one insertion) costs between 2 × GAP_EXTEND = −2, when both extend blocks that are already open, and 2 × GAP_OPEN = −16, when both open new ones. Matches are the only positive scores; tolerated mismatches sit between 0 and −16; forbidden pairs sit below −16, so they always lose: an identifier will never be aligned with a number, it will be deleted and inserted instead.

### 3. Alignment: Needleman-Wunsch with affine gaps (Gotoh)

Before building the table, the tokens shared at the **start and end** of both files are matched directly, and the table only covers the part in between. When the edits are grouped in one area, this shrinks the table dramatically: on a 5000-line file with a single changed line, memory goes from about 3 GB to under 7 MB.

With fixed gaps, a single table `score[i][j]` would hold the best score for aligning the first `i` tokens of the old file with the first `j` tokens of the new one. Affine gaps need more: the cost of a deletion depends on whether the previous column was already a deletion (extend) or not (open). So the alignment is seen as an automaton with three states, and each cell keeps one score per state:

- **M**: the last column is a match or a substitution (from the diagonal);
- **D**: the last column is a deletion (from above);
- **I**: the last column is an insertion (from the left).

Each cell also remembers, for each state, which state it came from. Backtracking starts from the best state of the bottom-right cell and follows these links back to the start.

| | Time | Memory |
|---|---|---|
| Tokenizer | O(n) | O(n) |
| Alignment | O(n · m) | O(n · m), 16 bytes per cell |

where *n* and *m* are the number of tokens of the two files (after removing the common prefix and suffix).

## Building and running

Requires `make` and a C++17 compiler (`g++` by default).

```bash
make                              # builds ./aligndiff
./aligndiff old.cpp new.cpp       # changes only
./aligndiff -f old.cpp new.cpp    # unchanged parts too
make test                         # regression tests
make debug                        # builds ./aligndiff_debug with AddressSanitizer and UBSan (clang++)
make test-debug                   # regression tests on the sanitized build
make clean                        # removes the build outputs
```

The build is incremental: only modified files are recompiled, including the files affected by a changed header. Colors are printed only when the output is a terminal, so `./aligndiff a b > diff.txt` gives plain text.

## Project structure

| Path | Contents |
|---|---|
| `main.cpp` | command-line parsing |
| `src/file_reader` | reads a file into a `SourceFile` (name, text, length) |
| `src/tokenizer` | the finite-state automaton that turns source text into tokens |
| `src/token_vector` | dynamic array of tokens |
| `src/token` | token definition, keyword and operator recognition, token comparison |
| `src/char_utils` | character classification helpers |
| `src/needleman_wunsch` | common prefix/suffix, the three alignment tables (Gotoh), backtracking |
| `src/score` | the scoring function and the gap costs, kept apart to experiment with different scores |
| `src/action`, `src/print` | alignment actions and their grouped output |
| `src/move.h`, `src/state.h`, `src/token_type.h` | enums |

Test cases in [`test/`](test):

| Files | Size | What they check |
|---|---|---|
| `test1.cpp` / `test2.cpp` | ~15 lines | renames, type, value and operator changes, a line added inside a block |
| `registro_v1.cpp` / `registro_v2.cpp` | ~250 lines | realistic refactoring: moved functions, rewritten logic |
| `grande_v1.cpp` / `grande_v2.cpp` | ~5000 lines | performance |
| `commenti_con.cpp` / `commenti_senza.cpp` | small | `/` and `*` inside block comments |
| `commento_non_chiuso*.cpp` | small | error message for an unclosed comment |
| `sovrapposizione_*.cpp`, `vuoto.cpp` | tiny | common prefix and suffix must not overlap; empty files |

`test/run_tests.sh` (run by `make test`) compares the output of each case with the expected one in `test/expected/`.

## Limitations and future work

- **Quadratic memory in the worst case**: stripping the common prefix and suffix helps only when the edits are grouped. With edits scattered over the whole file (`grande_v1` → `grande_v2`) the three tables take about 9.3 GB. Next options: Hirschberg's algorithm (linear memory; Myers and Miller adapted it to affine gaps) or a two-level alignment (lines first, then tokens).
- **Deleted functions "morph" into their neighbor**: a removed function is shown as a series of renames into the next one, if the two share enough structure. Neither a costlier rename score nor affine gaps fix it (see [`TODO.md`](TODO.md)): every shared `for`, `(` or `return` is a match that pays for the morph. Ideas: a line-level pass, anchors on unique lines (like *patience diff*), or aligning `{ }` blocks first.
- **Moved code**: a function moved elsewhere in the file shows up as a deletion plus an insertion, a limitation of any global alignment.
- **Finer scoring**: distinguish type keywords (`int` → `double`) from control keywords (`while` → `return`), and operators of the same family from unrelated ones.

## Theory

The [`research/`](research) folder contains the notes written during development (in Italian):

- [`needleman-wunsch.md`](research/needleman-wunsch.md): sequence alignment, the algorithm, its history and variants, lower bounds below O(n·m)
- [`automi-e-tokenizer.md`](research/automi-e-tokenizer.md): tokenizers and finite automata theory (DFA, NFA, regular expressions)
- [`funzione-di-score.md`](research/funzione-di-score.md): how the scoring function and the 2 × GAP threshold are chosen
- [`gotoh.md`](research/gotoh.md): affine gaps, the three-state automaton behind them, a worked example and how to choose the gap costs
- [`due-livelli.md`](research/due-livelli.md): two-level alignment (lines first, then tokens inside the changed hunks), the next step against the memory limit

## Research log

This project is also a way for me to learn, so here is the path so far: what I tried, what I measured and what I learned. Open tasks are in [`TODO.md`](TODO.md), finished ones in [`DONE.md`](DONE.md).

1. **The assignment.** The first version was a single file: a tokenizer, the Needleman-Wunsch table and a grouped, colored output. Writing it taught me the basics of dynamic programming and backtracking, and a few hard lessons about memory ownership in C++ (a double free when two structures owned the same tokens).
2. **Refactoring the tokenizer.** The big `switch` became one function per state of the automaton, with all the state in a `Lexer` struct. Doing it, I swapped the bodies of two states by mistake: the existing tests did not notice, because the bug only shows up with a `/` inside a block comment. That is why the project now has **regression tests** and a **sanitized build**, and why every refactoring is checked by comparing the output byte by byte with the previous version.
3. **Cleaning up the structure.** File reading, scoring and printing moved into their own modules; the algorithm returns the alignment instead of printing it; colors only on a terminal.
4. **Common prefix and suffix.** The first optimization measured on real files: identical output, and on a large file with a single change, from 3.1 GB and 4 seconds to 6.6 MB and an instant. On scattered edits it barely helps, which showed me where the real limit is.
5. **A negative result: cheaper renames are not the problem.** A deleted function was shown as a rename of its neighbor, and I thought the rename score was too generous. The experiment (rename score from 0 to −5) proved me wrong: the output does not change until renames break everywhere. The cause is the fixed gap cost, which cannot tell "one token changed among many equal ones" from "many tokens changed in a row". No single-pair score can fix that.
6. **Affine gaps (Gotoh).** The idea is to make the cost of a gap depend on context: opening a gap is expensive, extending it is cheap. Before writing code I studied the theory and wrote it down in [`research/gotoh.md`](research/gotoh.md), finding along the way that the gap costs must be chosen carefully (with `GAP_OPEN = −6` the example above is a tie and nothing improves; it takes `−7` or less).
7. **Implementing it one step at a time.** I kept the old table next to the three new ones and used it as an oracle: with `GAP_OPEN = GAP_EXTEND = −2` every cell had to give the same best score as before, and every test the same output. Only then I switched to the real costs and removed the old code. Results: added lines are no longer split (the example above), and `registro` went from 98 to 93 lines of output. Two lessons:
   - **the forbidden pairs stopped being forbidden.** With fixed gaps, separating two tokens always cost −4; with affine gaps it can cost up to −16, so a "forbidden" score of −8 started winning (`passed ---> false`). The forbidden score is now derived from `GAP_OPEN`.
   - **affine gaps do not fix the morphing functions**, as the theory had warned. The problem needs context at the level of lines or blocks, not tokens.

   The cost: about 3 times the memory (9.3 GB instead of 2.9 GB on the worst case) and 5.2 s instead of 3.6 s.

## License

Released under the MIT License, see [LICENSE](LICENSE).
