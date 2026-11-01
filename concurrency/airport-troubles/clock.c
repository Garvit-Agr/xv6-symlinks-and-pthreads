#include <limits.h>
#include <pthread.h>

#include "clock.h"
#include "input.h"

// sleep in r till someone wakes it, busy drops meanwhile so the clock can tell everyone is stuck
void block(room *r) {
    int g=r->gen;
    r->waiting++;
    air.busy--;
    if (air.busy==0) pthread_cond_signal(&air.cond_driver);
    while (r->gen==g) pthread_cond_wait(&r->cv, &air.lk);
}

// the waker counts the sleepers as busy straight away, if they did it themselves
// the clock could see busy==0 before they got the lock and jump ahead
void wake(room *r) {
    air.busy+=r->waiting;
    r->waiting=0;
    r->gen++;
    pthread_cond_broadcast(&r->cv);
}

// no real sleeping, just wait for the clock to reach t
void wait_until(int t) {
    while (air.now<t) {
        if (t<air.next) air.next=t;
        block(&air.clock);
    }
}

void finish() {
    air.live--;
    air.busy--;
    if (air.busy==0) pthread_cond_signal(&air.cond_driver);
}

// main sits here, whenever every thread is asleep it jumps to the earliest time anyone asked for
void run_clock() {
    pthread_mutex_lock(&air.lk);
    while (1) {
        while (air.busy>0) pthread_cond_wait(&air.cond_driver, &air.lk);
        if (air.live==0) break;
        if (air.next==INT_MAX) die("deadlock: every thread is waiting for something that never happens");

        air.now=air.next;
        air.next=INT_MAX;
        wake(&air.clock);
    }
    pthread_mutex_unlock(&air.lk);
}
