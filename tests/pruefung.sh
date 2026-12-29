#!/bin/bash
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
sed '/^static void irTaste/,$d' ../build/QD003/IR.h > "$tmp/kal.h"
for t in test testvideo testfarbe testspur testalltag testki testkal testfern testapp testempfang; do
 clang++ -Imock -I"$tmp" -I../build -I../build/QD003 -std=c++17 -Wall -Wextra -fsanitize=address,undefined "$t.cpp" -lz -o "$tmp/$t"
 "$tmp/$t" </dev/null
 echo "$t OK"
done
clang++ -Imock -I"$tmp" -I../build -I../build/QD003 -std=c++17 -Wall -Wextra -fsanitize=address,undefined wiederholung.cpp -o "$tmp/replay"
"$tmp/replay" <messungen.txt
