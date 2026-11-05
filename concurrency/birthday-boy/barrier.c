#include "barrier.h"

void barrier_init(barrier *b, int n) {
    b->count=0;
    b->generation=0;
    b->total_threads=n;
    pthread_mutex_init(&b->lk, NULL); // guards count and generation
    pthread_cond_init(&b->cv, NULL); // early threads sleep on this
}

// sleep till the last thread arrives, then all go on together
void barrier_wait(barrier *b) {
    pthread_mutex_lock(&b->lk);
    int gen=b->generation; // my round
    b->count++;
    if (b->count==b->total_threads) { // last one in
        b->count=0; // reusable next round
        b->generation++;
        pthread_cond_broadcast(&b->cv); // wake everyone
    }
    else {
        // cond_wait releases the lock while asleep; loop on generation to ignore spurious wake-ups
        while (gen==b->generation) pthread_cond_wait(&b->cv, &b->lk);
    }
    pthread_mutex_unlock(&b->lk);
}

void barrier_destroy(barrier *b) {
    pthread_mutex_destroy(&b->lk);
    pthread_cond_destroy(&b->cv);
}
