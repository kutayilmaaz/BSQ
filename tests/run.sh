#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
fixtures=$(mktemp -d "${TMPDIR:-/tmp}/bsq-tests.XXXXXXXX")
trap 'rm -rf "$fixtures"' EXIT

assert_output() {
    label=$1
    expected=$2
    shift 2
    "$@" > "$fixtures/actual"
    if ! diff -u "$expected" "$fixtures/actual"; then
        printf 'FAIL: %s\n' "$label" >&2
        exit 1
    fi
    printf 'PASS: %s\n' "$label"
}

cat > "$fixtures/map" <<'MAP'
4.ox
.....
....o
.....
o....
MAP
cat > "$fixtures/solved" <<'MAP'
xxx..
xxx.o
xxx..
o....
MAP
cat > "$fixtures/tie" <<'MAP'
5.ox
..o..
..o..
ooooo
.....
.....
MAP
cat > "$fixtures/tie-solved" <<'MAP'
xxo..
xxo..
ooooo
.....
.....
MAP
printf '2.ox\noo\noo\n' > "$fixtures/obstacles"
printf 'oo\noo\n' > "$fixtures/obstacles-solved"
printf '2.ox\n..\n.\n' > "$fixtures/ragged"
printf '1.ox\n.?\n' > "$fixtures/invalid-character"
printf 'map error\n' > "$fixtures/error"

assert_output 'map file' "$fixtures/solved" ./bsq "$fixtures/map"
assert_output 'standard input' "$fixtures/solved" ./bsq < "$fixtures/map"
assert_output 'topmost, then leftmost tie-break' "$fixtures/tie-solved" ./bsq "$fixtures/tie"
assert_output 'map with no empty cells' "$fixtures/obstacles-solved" ./bsq "$fixtures/obstacles"
assert_output 'ragged map' "$fixtures/error" ./bsq "$fixtures/ragged"
assert_output 'invalid map character' "$fixtures/error" ./bsq "$fixtures/invalid-character"
assert_output 'missing file' "$fixtures/error" ./bsq "$fixtures/missing"

{
    cat "$fixtures/solved"
    printf '\n'
    cat "$fixtures/error"
    printf '\n'
    cat "$fixtures/tie-solved"
} > "$fixtures/multiple"
assert_output 'multiple files with an invalid map in between' "$fixtures/multiple" \
    ./bsq "$fixtures/map" "$fixtures/ragged" "$fixtures/tie"
