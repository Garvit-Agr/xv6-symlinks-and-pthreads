# Mini Project 3

## Airport-Troubles

#### Build

```bash
cd concurrency/airport-troubles
make
make clean
```

#### Run

```bash
./airport-troubles
```

#### Design

Every student, the officer and both handlers are pthreads sharing one struct, `air`, behind a single mutex. A thread that has to wait sleeps in a room (a condition variable plus a generation counter) until someone wakes it. `main.c` starts the threads, `input.c` parses, `hall.c`, `officer.c` and `handler.c` hold the three kinds of thread, and `clock.c` has the waiting logic.

Time is a logical clock with no real sleeping. When every thread is asleep, `run_clock()` jumps `now` to the earliest time anyone asked for. Lines with the same timestamp get a rank from their input order, and `air.turn` lets them enter one by one in that order.

#### Assumptions

- A student who arrives after the last officer visit can never get a stamp, which the statement rules out. I treat that as invalid input: the program prints `deadlock: ...` on stderr and exits with code 1.

#### Known bugs

none known


## xv6

### Build

```bash
cd xv6
make qemu     # boots xv6, Ctrl-A X to quit
make clean
```

### Run

```bash
# in the xv6 shell
symlinktest
usertests -q
ln -s file1 file2
readlink file2
```

### Design

A symlink is an inode of a new type, `T_SYMLINK`, and its data blocks hold the target path. `symlink()` creates that inode and writes the path with `writei`, so a dangling target is fine. `open` is the only call that follows links. It reads the target, opens it, and repeats up to 10 times before giving up, which also stops loops. The new `O_NOFOLLOW` flag opens the link itself, and `readlink` uses it to read the path back. `ln -s` calls `symlink()`, and plain `ln` still makes hard links.

### Assumptions

none

### Known bugs

none known

## Birthday-Boy

#### Build

```bash
cd concurrency/birthday-boy
make
make clean
```

#### Run

```bash
./birthday-boy
```

The first line is `V E N T`, followed by E lines of `S D`. The program prints the distance from N to every vertex on one line, and a vertex it can't reach prints 2147483647.

#### Design

Every input edge goes both ways, so I store 2E directed edges in one flat array and give each of the T threads an equal slice of it. A thread relaxes its slice once per round, for V-1 rounds. Between rounds everyone waits at a barrier, which keeps round r+1 from starting while some thread is still inside round r. The built-in `pthread_barrier_t` is banned (Q11, Q17), so `barrier.c` makes one from a mutex and a condition variable. Atomics are banned too (doubt doc q22), so each round reads the old distances and writes the new ones into a second array, with one mutex around every write. Before that end-of-round barrier there is a second one: once every thread has finished relaxing, each copies its share of the new values back into the first array.

#### Performance

Everything here comes from `bench.py`, run on a MacBook Air M4. It has 10 cores, 4 fast and 6 efficient. The script builds random connected graphs, does one warm-up run, then averages 5 graphs per point. Timing covers the whole process, so start-up and reading the input are in the numbers. To rerun it, build first and then run `python3 bench.py` from `concurrency/birthday-boy` (it needs matplotlib). I moved the watermark a little left of the corner so it stays off the curves.

##### Runtime vs Vertices

![runtime vs V](concurrency/birthday-boy/runtime_vs_v.png)

macOS can't pin a process to some number of cores, so T=4 stands in for the fixed core count, with E=10V. The fit gives k = 1.35e-09 in runtime = k·V·E, and the measured line hugs it. E grows with V here, which makes the whole thing a V² curve: going from V=4000 to V=8000 takes the run from about 0.25 s to about 0.85 s.

##### Runtime vs Number of Threads

![runtime vs T](concurrency/birthday-boy/runtime_vs_t.png)

At V=4000 and E=40000 one thread takes about 0.6 s and two take about 0.35 s. By four threads it is down to about 0.2 s, the lowest point. After that it jumps back to about 0.3 s, stays near 0.3 s until T=12, and then climbs steadily to about 0.5 s at T=24.

The climb has a few likely causes. Every round ends with two barriers, so the time spent waiting grows with T while each thread's slice shrinks. The Mac has only 4 fast cores out of 10 (6 are efficiency cores), so threads past four run on slower ones, and past 10 threads they have to share cores, so the OS keeps pausing some of them while every round waits for the slowest. All the threads also queue on one lock when they write. They are my reading of the curve.

#### Assumptions

none

#### Known bugs

none known
