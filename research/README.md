# Theory notes

Theory notes collected while developing the project (in Italian, written with the help of Claude).

| File | Contents |
|---|---|
| [`needleman-wunsch.md`](needleman-wunsch.md) | sequence alignment, Needleman-Wunsch, the GATTO/GATO worked example, variants, complexity, history |
| [`automi-e-tokenizer.md`](automi-e-tokenizer.md) | what a token is, how to write a tokenizer, pen-and-paper exercises, finite automata theory |
| [`gotoh.md`](gotoh.md) | affine gaps: why fixed gaps split insertions, the three-state automaton and its three tables, a worked example, choosing `GAP_OPEN`, what affine gaps do not fix |
| [`due-livelli.md`](due-livelli.md) | two-level alignment: lines first (longest common subsequence, line hashing), then Gotoh on tokens only inside the changed hunks; memory estimate and what is lost |
| [`funzione-di-score.md`](funzione-di-score.md) | what the GAP is, the `2 × GAP` threshold, how to choose the scores, the token scoring table, exercises, limitations |
