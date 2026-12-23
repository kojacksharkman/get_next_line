#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf 'first\n\nlast' > "$tmp/input"
touch "$tmp/empty"
for size in 1 7 1024; do
  for suffix in '' _bonus; do
    cc -Wall -Wextra -Werror -I. -DBUFFER_SIZE=$size \
      ${suffix:+-DBONUS} tests/read.c get_next_line"$suffix".c get_next_line_utils"$suffix".c -o "$tmp/read"
    for file in tests/*.txt "$tmp/input" "$tmp/empty"; do
      "$tmp/read" "$file" > "$tmp/result"
      cmp "$file" "$tmp/result"
    done
  done
done
