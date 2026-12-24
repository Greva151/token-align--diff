#!/bin/sh
# Test di regressione: esegue aligndiff su ogni caso e confronta l'output con
# quello atteso in test/expected/<nome>.out.
#
#   ./test/run_tests.sh            controlla tutti i casi
#   ./test/run_tests.sh --update   riscrive gli output attesi (solo dopo aver
#                                  verificato a mano che il nuovo output è giusto)
#
# I codici colore ANSI vengono tolti, così i test controllano il contenuto e
# non la colorazione. stderr viene confrontato insieme a stdout.

cd "$(dirname "$0")/.." || exit 1

# eseguibile da provare (si può cambiare: BIN=./altro ./test/run_tests.sh)
BIN=${BIN:-./aligndiff}
EXPECTED=test/expected
UPDATE=0
[ "$1" = "--update" ] && UPDATE=1

ESC=$(printf '\033')
passed=0
failed=0

# ogni riga: nome del caso | argomenti di aligndiff
while IFS='|' read -r name args; do
  [ -z "$name" ] && continue
  # shellcheck disable=SC2086
  actual=$($BIN $args 2>&1 | sed "s/${ESC}\[[0-9;]*m//g")

  if [ $UPDATE -eq 1 ]; then
    printf '%s\n' "$actual" > "$EXPECTED/$name.out"
    echo "aggiornato  $name"
  elif printf '%s\n' "$actual" | diff -u "$EXPECTED/$name.out" - > /dev/null; then
    echo "ok          $name"
    passed=$((passed + 1))
  else
    echo "FALLITO     $name"
    printf '%s\n' "$actual" | diff -u "$EXPECTED/$name.out" - | head -20
    failed=$((failed + 1))
  fi
done <<CASES
commenti|test/commenti_con.cpp test/commenti_senza.cpp
commenti_f|-f test/commenti_con.cpp test/commenti_senza.cpp
commento_non_chiuso|test/commento_non_chiuso.cpp test/commento_non_chiuso.cpp
commento_non_chiuso_stella|test/commento_non_chiuso_stella.cpp test/commento_non_chiuso_stella.cpp
test1|test/test1.cpp test/test2.cpp
test1_f|-f test/test1.cpp test/test2.cpp
registro|test/registro_v1.cpp test/registro_v2.cpp
registro_f|-f test/registro_v1.cpp test/registro_v2.cpp
sovrapposizione_f|-f test/sovrapposizione_lungo.cpp test/sovrapposizione_corto.cpp
sovrapposizione_inversa_f|-f test/sovrapposizione_corto.cpp test/sovrapposizione_lungo.cpp
identici_f|-f test/test1.cpp test/test1.cpp
vuoto_primo|test/vuoto.cpp test/test1.cpp
vuoto_secondo|test/test1.cpp test/vuoto.cpp
vuoti|test/vuoto.cpp test/vuoto.cpp
CASES

[ $UPDATE -eq 1 ] && exit 0
echo
echo "$passed passati, $failed falliti"
[ $failed -eq 0 ]
