# token-align-diff

**Structural C++ diff with Needleman-Wunsch.**

A program that compares two versions of a C++ file and describes what changed. Unlike `diff`, which stops at whole lines, it finds the changed lines first and then compares them **token by token** with the **Needleman-Wunsch** global alignment algorithm (originally from bioinformatics, for DNA and protein sequences). The scoring function is designed for source code:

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

### 3. Two levels: lines first, then tokens

Aligning every token of one file with every token of the other needs a table of *n* × *m* cells, which on two 5000-line files (about 25 000 tokens each) means 9.3 GB. But most lines are usually unchanged, so the alignment works in two levels:

1. **Lines.** A line is the sequence of tokens with the same line number, so blank lines, comments and spacing do not count. Each line gets a hash (FNV-1a over the text of its tokens), so two lines are compared with a single integer comparison most of the time. The lines are aligned with a **longest common subsequence**: equal lines are matched, different lines are never paired at this level. Equal lines at the start and end of the files are matched directly, before building the table.
2. **Hunks.** Between two equal lines there are groups of deleted and inserted lines, the *hunks*. Since their lines are consecutive, each hunk is a contiguous range of tokens in each file.
3. **Tokens.** Equal lines become token matches. Each hunk is aligned token by token with the algorithm below, so the expensive table only covers the small changed parts.

On `grande_v1` → `grande_v2` (5000 lines, edits scattered over the whole file) this takes 0.08 s and 159 MB, instead of 6.3 s and 9.3 GB. The price is that the result is no longer the optimal token alignment of the whole file: equal lines are fixed points. Most of the time that is what a person expects, since the diff follows the lines.

### 4. Inside a hunk: Needleman-Wunsch with affine gaps (Gotoh)

Before building the table, the tokens shared at the **start and end** of the two ranges are matched directly, and the table only covers the part in between.

With fixed gaps, a single table `score[i][j]` would hold the best score for aligning the first `i` tokens of the old file with the first `j` tokens of the new one. Affine gaps need more: the cost of a deletion depends on whether the previous column was already a deletion (extend) or not (open). So the alignment is seen as an automaton with three states, and each cell keeps one score per state:

- **M**: the last column is a match or a substitution (from the diagonal);
- **D**: the last column is a deletion (from above);
- **I**: the last column is an insertion (from the left).

Each cell also remembers, for each state, which state it came from. Backtracking starts from the best state of the bottom-right cell and follows these links back to the start.

| | Time | Memory |
|---|---|---|
| Tokenizer | O(n) | O(n) |
| Lines | O(L₁ · L₂) | O(L₁ · L₂), 8 bytes per cell |
| Tokens, per hunk | O(h₁ · h₂) | O(h₁ · h₂), 16 bytes per cell |

where *L₁* and *L₂* are the numbers of lines and *h₁*, *h₂* the numbers of tokens of a hunk in the two files (always after removing the common prefix and suffix). In the worst case, when almost every line changes, there is a single hunk as large as the files and the token table is O(n · m) again.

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
| `src/line` | lines as ranges of tokens, line hashing and comparison |
| `src/line_alignment` | longest common subsequence on the lines |
| `src/hunk` | finds the hunks and builds the final alignment, line matches plus Gotoh inside each hunk |
| `src/needleman_wunsch` | `alignTokens`: common prefix/suffix, the three alignment tables (Gotoh), backtracking, on any range of tokens |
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

- **Quadratic memory in the worst case**: the two levels make the common case cheap, but if almost every line changes there is a single huge hunk and the token tables take about 9.3 GB again on 25 000 tokens per file. Next options: banded alignment, or Hirschberg's algorithm (linear memory; Myers and Miller adapted it to affine gaps).
- **Deleted functions "morph" into their neighbor**: a removed function is shown as a series of renames into another one, if the two share enough structure and end up in the same hunk. The two levels fixed part of it, but inside a hunk the problem is the same (see [`TODO.md`](TODO.md)): every shared `for`, `(` or `return` is a match that pays for the morph. Ideas: a similarity threshold on the changed lines, or aligning `{ }` blocks first.
- **Moved code**: a function moved elsewhere in the file shows up as a deletion plus an insertion, a limitation of any global alignment.
- **Finer scoring**: distinguish type keywords (`int` → `double`) from control keywords (`while` → `return`), and operators of the same family from unrelated ones.

## Theory

The [`research/`](research) folder contains the notes written during development (in Italian):

- [`needleman-wunsch.md`](research/needleman-wunsch.md): sequence alignment, the algorithm, its history and variants, lower bounds below O(n·m)
- [`automi-e-tokenizer.md`](research/automi-e-tokenizer.md): tokenizers and finite automata theory (DFA, NFA, regular expressions)
- [`funzione-di-score.md`](research/funzione-di-score.md): how the scoring function and the 2 × GAP threshold are chosen
- [`gotoh.md`](research/gotoh.md): affine gaps, the three-state automaton behind them, a worked example and how to choose the gap costs
- [`due-livelli.md`](research/due-livelli.md): two-level alignment (lines first, then tokens inside the changed hunks), with a worked example and what happened in practice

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
8. **A plan, and two levels.** Before going on I wrote down a finite plan in [`TODO.md`](TODO.md): the project ends when those items are done. The first item attacks the memory problem with a two-level alignment, the same idea as `git diff --word-diff`: align the lines first (a longest common subsequence, with one hash per line), then run Gotoh only inside the groups of changed lines. I built it as small separate pieces (lines, line alignment, hunks), each checked on its own with a test program and the sanitizers before connecting it to the rest. Results on the worst case: from 6.3 s and 9.3 GB to 0.08 s and 159 MB. Two surprises:
   - **it partly fixed the morphing functions**, which I had predicted it would not: in `registro` a new function is now shown as a whole block of `+`. But inside a hunk nothing changed, and another function still morphs into its neighbor.
   - **ties matter**: the line alignment matched the *last* of two equal lines instead of the first, which broke two tests. Matching the equal lines at the start and end of the files first, as already done for tokens, brought them back.

## License

Released under the MIT License, see [LICENSE](LICENSE).
