# Mini Project 3

Mini-project 3 from CS3.301 Operating Systems and Networks, Monsoon 2026

## concurrency

### airport-troubles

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