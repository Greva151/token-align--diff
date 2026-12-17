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
~ 11    11     - ---> *
+       11     2;
+       12     sum(
+       12     , 2)
```

Each line is an action: `~` change, `+` insertion, `-` deletion (`=` for unchanged parts, with the `-f` option). Then come the line numbers in the old and in the new file, followed by the text involved. Consecutive tokens on the same line with the same action are grouped together.

## How it works

### 1. Tokenizer: a deterministic finite automaton

The source is read one character at a time, never going back, by a DFA with 12 states: `Start`, `Identifier`, `Number`, `NumberExponent`, `Slash`, `LineComment`, `BlockComment`, `BlockCommentStar`, `String`, `StringEscape`, `Char`, `CharEscape`.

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
| different types, or a brace against anything else | −8 | **forbidden** |
| gap | −2 | insertion or deletion |

How the thresholds are chosen: a substitution with score *s* is better than a deletion plus an insertion only if *s* > 2 × GAP = −4. All the "tolerated mismatches" sit above the threshold and all the forbidden pairs sit below it: an identifier will never be aligned with a number, it will be deleted and inserted instead.

### 3. Needleman-Wunsch and backtracking

The table `score[i][j]` holds the best score for aligning the first `i` tokens of the old file with the first `j` tokens of the new one. Each cell is computed from its three neighbors (diagonal, top, left); ties go to the diagonal. Backtracking from the bottom-right cell rebuilds the list of actions.

| | Time | Memory |
|---|---|---|
| Tokenizer | O(n) | O(n) |
| Alignment | O(n · m) | O(n · m) |

where *n* and *m* are the number of tokens of the two files.

## Building and running

Requires `make` and a C++17 compiler (`g++` by default).

```bash
make                              # builds ./aligndiff
./aligndiff old.cpp new.cpp       # changes only
./aligndiff -f old.cpp new.cpp    # unchanged parts too
make clean                        # removes the build outputs
```

The build is incremental: only modified files are recompiled, including the files affected by a changed header.

## Project structure

| Path | Contents |
|---|---|
| `main.cpp` | command-line parsing and file reading |
| `src/tokenizer` | the finite-state automaton that turns source text into tokens |
| `src/token_vector` | dynamic array of tokens |
| `src/token` | token definition, keyword and operator recognition, token comparison |
| `src/char_utils` | character classification helpers |
| `src/needleman_wunsch` | alignment table, scoring function, backtracking |
| `src/action`, `src/print` | alignment actions and their grouped output |
| `src/move.h`, `src/state.h`, `src/token_type.h` | enums |

Test cases in [`test/`](test):

| Files | Size | What they check |
|---|---|---|
| `test1.cpp` / `test2.cpp` | ~15 lines | renames, type, value and operator changes, a line added inside a block |
| `registro_v1.cpp` / `registro_v2.cpp` | ~250 lines | realistic refactoring: moved functions, rewritten logic |
| `grande_v1.cpp` / `grande_v2.cpp` | ~5000 lines | performance |

## Limitations and future work

- **Quadratic memory**: on the 5000-line files the table takes about 3 GB. This can be reduced by first stripping the common prefix and suffix, or with Hirschberg's algorithm (linear memory).
- **Linear gaps**: a block of 10 added tokens costs as much as 10 scattered tokens. With affine gaps (Gotoh, 1982) a contiguous addition would count as a single change.
- **Moved code**: a function moved elsewhere in the file shows up as a deletion plus an insertion, a limitation of any global alignment.
- **Finer scoring**: distinguish type keywords (`int` → `double`) from control keywords (`while` → `return`), and operators of the same family from unrelated ones.

## Theory

The [`research/`](research) folder contains the notes written during development (in Italian):

- [`needleman-wunsch.md`](research/needleman-wunsch.md): sequence alignment, the algorithm, its history and variants, lower bounds below O(n·m)
- [`automi-e-tokenizer.md`](research/automi-e-tokenizer.md): tokenizers and finite automata theory (DFA, NFA, regular expressions)
- [`funzione-di-score.md`](research/funzione-di-score.md): how the scoring function and the 2 × GAP threshold are chosen

## License

Released under the MIT License, see [LICENSE](LICENSE).
