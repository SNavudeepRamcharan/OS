#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
gcc -std=c11 -Wall -Wextra -O2 count.c -o count
gcc -std=c11 -Wall -Wextra -O2 bench.c -o bench
python3 - <<'PY'
from pathlib import Path
for n in (69,4096,1048576):
    Path(f'input{n}.log').write_bytes((b'train event\n'*((n+11)//12))[:n])
PY
printf '\nRead call counts (including EOF)\n'
for n in 69 4096 1048576; do
  for b in 8 64 4096; do ./count "input$n.log" "$b"; done
done
printf '\nAttempted strace -c on 69-byte file, buffer 64\n'
strace -c ./count input69.log 64 2>&1 || true
printf '\nTiming tests (POSIX time plus high-resolution getrusage)\n'
for mode in getpid ordinary fork; do
  for repeat in 1 2 3; do
    echo "$mode, trial $repeat"
    time -p ./bench "$mode"
  done
done
