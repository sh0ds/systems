#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT

# 1. build: one gcc line per tool, same flags as always
gcc -Wall -Wextra -std=c11 -fsanitize=address,undefined -o mycat mycat.c
gcc -Wall -Wextra -std=c11 -fsanitize=address,undefined -o myls myls.c
gcc -Wall -Wextra -std=c11 -fsanitize=address,undefined -o mywc mywc.c

# 2. test files into "$dir"
printf '' > "$dir/empty"
printf 'no newline at the end' > "$dir/nonl"
printf 'one\ntwo\n\nfour after an empty line\n' > "$dir/lines"
printf '  lots   of\t\ttabs  and   spaces \n\n  \n' > "$dir/spaces"
head -c 1M /dev/urandom > "$dir/big"
printf 'name with spaces\n' > "$dir/with spaces"
ln -s lines "$dir/link"
touch -d 2024-03-05 "$dir/old"
mkdir "$dir/sub"
chmod 600 "$dir/lines"

# 3. a helper: name, then the two commands as strings
fails=0
check() {
    if ! diff -u <(eval "$2") <(eval "$3"); then
        echo "FAIL: $1"
        fails=$((fails + 1))
    fi
}

for f in "$dir"/*; do
    [ -f "$f" ] || continue          # skips sub/, cat on a dir is its own case
    q=$(printf '%q' "$f")            # quotes "with spaces" safely for eval
    check "cat $f" "./mycat $q" "cat $q"
    check "wc $f"  "./mywc $q"  "wc $q"
done

check "ls -l" "./myls $dir" "LC_ALL=C command ls -l $dir"

# 4. summary + exit code
[ "$fails" -eq 0 ] && echo "all same"
exit "$fails"
