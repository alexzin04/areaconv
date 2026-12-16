#!/bin/sh
set -eu

program=./src/areaconv
output=$(LC_ALL=C "$program" 1 acre ha)
test "$output" = "1 acre = 0.4046856422 ha"
"$program" --help | grep -q 'Usage:'
"$program" --version | grep -q '^areaconv 1.0$'
if "$program" 1 bogus m2 >/dev/null 2>&1; then
  echo "unknown unit unexpectedly accepted" >&2
  exit 1
fi
