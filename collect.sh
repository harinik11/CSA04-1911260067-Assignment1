#!/usr/bin/env bash
# Run from the top folder of the repository: bash collect.sh
set -e
CC=${CC:-gcc-14}
F="-std=c11 -Wall -Wextra"
root=$PWD

cd "$root/Task05"
$CC $F task05.c -o task05
$CC $F task05_stdio.c -o task05_stdio
for b in 8 4096; do $CC $F task05_buf$b.c -o task05_buf$b; done
./task05 > output.txt
strace -c -o strace_count.txt ./task05 >/dev/null
strace -e trace=read,write,openat -o strace_trace.txt ./task05 >/dev/null
for p in buf8 buf4096 stdio; do strace -c -o strace_$p.txt ./task05_$p >/dev/null; done

cd "$root/Task06"
for p in task06 task06_zombie task06_spawn task06_forkexec; do $CC $F $p.c -o $p; done
./task06 > output.txt
./task06_zombie & sleep 2
ps -o pid,ppid,stat,cmd -p $! --ppid $! > zombies.txt
wait
{ echo "fork+exec"; TIMEFORMAT='real %R user %U sys %S'; time ./task06_forkexec
  echo "posix_spawn"; time ./task06_spawn; } > timing.txt 2>&1

cd "$root/Task09"
$CC $F task09.c -o task09 && ./task09 > output.txt
$CC $F hit_ratio.c -o hit_ratio && ./hit_ratio > hit_ratio.txt

cd "$root/Task10"
for p in bench_read bench_getpid bench_func bench_fork; do $CC $F $p.c -o $p; done
: > read_counts.txt
for n in 1024 65536; do
  head -c $n /dev/zero > data.bin
  for b in 8 64 4096; do
    echo "== file $n, buffer $b" >> read_counts.txt
    ./bench_read data.bin $b >> read_counts.txt
    strace -c -o tmp.txt ./bench_read data.bin $b >/dev/null
    grep -E 'calls| read$' tmp.txt >> read_counts.txt
  done
done
rm -f data.bin tmp.txt
: > times.txt
TIMEFORMAT='real %R user %U sys %S'
for p in bench_getpid bench_func bench_fork; do
  echo "== $p" >> times.txt
  { time ./$p >/dev/null; } 2>> times.txt
done
echo "Done."
