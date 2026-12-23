#!/bin/sh
# Smoke tests for the course projects. Run with `make test` after `make`.
set -u
BIN="$(cd "$(dirname "$0")/.." && pwd)/bin"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
fails=0

check() { # name, command...
  name="$1"; shift
  if "$@"; then echo "ok   - $name"; else echo "FAIL - $name"; fails=$((fails + 1)); fi
}

# Project 1: reverse
printf 'first\nsecond\nthird\n' > "$TMP/in.txt"
"$BIN/reverse" "$TMP/in.txt" "$TMP/out.txt" 2>/dev/null
check "reverse writes lines in reverse order" \
  test "$(cat "$TMP/out.txt")" = "$(printf 'third\nsecond\nfirst')"
"$BIN/reverse" "$TMP/in.txt" "$TMP/in.txt" 2>/dev/null
check "reverse refuses the same input and output file" test $? -ne 0
"$BIN/reverse" "$TMP/missing.txt" "$TMP/x.txt" 2>/dev/null
check "reverse reports a missing input file" test $? -ne 0

# Project 2: my-cat, my-grep, my-zip, my-unzip
printf 'alpha\nbeta\n' > "$TMP/a.txt"
printf 'gamma\n' > "$TMP/b.txt"
check "my-cat prints files in order" \
  test "$("$BIN/my-cat" "$TMP/a.txt" "$TMP/b.txt")" = "$(printf 'alpha\nbeta\ngamma')"
check "my-grep prints matching lines" \
  test "$("$BIN/my-grep" et "$TMP/a.txt")" = "beta"
check "my-grep reads standard input" \
  test "$(printf 'one\ntwo\n' | "$BIN/my-grep" tw)" = "two"
printf 'aaaabbbcccd\nxxxxxxxxxx\n' > "$TMP/z.txt"
"$BIN/my-zip" "$TMP/z.txt" > "$TMP/z.bin"
check "my-zip output is smaller for repeated characters" \
  test "$(wc -c < "$TMP/z.bin")" -lt 60
"$BIN/my-unzip" "$TMP/z.bin" > "$TMP/z.out"
check "my-unzip restores the original text" cmp -s "$TMP/z.txt" "$TMP/z.out"

# Project 3: wish (batch mode)
cd "$TMP"
printf 'echo hello\necho saved > redirect.txt\nexit\n' > script.txt
out="$("$BIN/wish" script.txt 2>/dev/null)"
check "wish runs commands from a batch file" test "$out" = "hello"
check "wish redirects output with >" test "$(cat redirect.txt 2>/dev/null)" = "saved"
printf 'nosuchcommand\nexit\n' > bad.txt
err="$("$BIN/wish" bad.txt 2>&1 >/dev/null)"
check "wish prints an error for an unknown command" test -n "$err"

echo
if [ "$fails" -eq 0 ]; then echo "all tests passed"; else echo "$fails test(s) failed"; exit 1; fi
