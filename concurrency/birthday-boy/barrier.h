#ifndef BARRIER_H
#define BARRIER_H

#include <pthread.h>

// own barrier
typedef struct {
    pthread_mutex_t lk;
    pthread_cond_t cv;
    int count; // arrived this round
    int total_threads; // threads to wait for
    int generation; // round number
} barrier;

void barrier_init(barrier *b, int n);
void barrier_wait(barrier *b);
void barrier_destroy(barrier *b);

#endif
