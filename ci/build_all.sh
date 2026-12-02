#!/usr/bin/env bash
# Compile every lab program against the stub headers. Run from the repo root.
set -euo pipefail
CXX=${CXX:-g++}
out=$(mktemp -d)
fail=0
for f in lab*/src/*.cpp; do
  if "$CXX" -std=c++14 -Wall -Wno-misleading-indentation -Wno-unused-parameter \
       -I ci/stubs -c "$f" -o "$out/$(basename "$f" .cpp).o" 2> "$out/err.txt"; then
    echo "ok    $f"
  else
    echo "FAIL  $f"; cat "$out/err.txt"; fail=1
  fi
  [ -s "$out/err.txt" ] && sed 's/^/      /' "$out/err.txt" || true
done
rm -rf "$out"
exit $fail
