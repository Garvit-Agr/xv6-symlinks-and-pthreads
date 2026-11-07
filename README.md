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

Every input edge goes both ways, so I store 2E directed edges in one flat array and give each of the T threads an equal slice of it. A thread relaxes its slice once per round, for V-1 rounds. Between rounds everyone waits at a barrier, which keeps round r+1 from starting while some thread is still inside round r. The built-in `pthread_barrier_t` is banned (Q11, Q17), so `barrier.c` makes one from a mutex and a condition variable. Two threads can hit the same vertex in the same round, which is why a distance gets lowered by a compare-and-swap loop that retries until its value lands or someone has already written a smaller one.

#### Performance

Everything here comes from `bench.py`, run on a MacBook Air M4. It has 10 cores, 4 fast and 6 efficient. The script builds random connected graphs, does one warm-up run, then averages 5 graphs per point. Timing covers the whole process, so start-up and reading the input are in the numbers. To rerun it, build first and then run `python3 bench.py` from `concurrency/birthday-boy` (it needs matplotlib). I moved the watermark a little left of the corner so it stays off the curves.

##### Runtime vs Vertices

![runtime vs V](concurrency/birthday-boy/runtime_vs_v.png)

macOS can't pin a process to some number of cores, so T=4 stands in for the fixed core count, with E=10V. The fit gives k = 3.39e-09 in runtime = k·V·E, and the measured line hugs it. E grows with V here, which makes the whole thing a V² curve: going from V=4000 to V=8000 takes the run from about 0.6 s to 2.15 s.

##### Runtime vs Number of Threads

![runtime vs T](concurrency/birthday-boy/runtime_vs_t.png)

At V=4000 and E=40000 one thread takes 1.45 s and two take 0.78 s, which is close to a clean halving. Three threads reach about 0.54 s and four reach 0.43 s in this plot, then the curve stays flat near 0.52 s out to T=10. I reran the script on another day and got the same shape with slower absolute numbers, about 0.6 s for every T from 3 to 10 and no dip at T=4. The dip is run-to-run noise, so the parts to rely on are the big drop from 1 to 3 threads and the flat stretch after it.

The flat stretch has two likely causes. Every round is short and ends with all the threads waiting at the barrier, so the barrier cost and the compare-and-swap contention grow with T while each thread's slice shrinks. The Mac also has only 4 fast cores, so the extra threads run on the slower ones, and a round only finishes when the slowest thread does. I haven't measured either of these. They are my reading of the curve.

#### Assumptions

none

#### Known bugs

none known
