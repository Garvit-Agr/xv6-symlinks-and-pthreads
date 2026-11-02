#ifndef AIRPORT_H
#define AIRPORT_H

#include <pthread.h>

// a place where threads sleep, gen goes up on every wake so a sleeper can tell a real wakeup from a spurious one
typedef struct {
    pthread_cond_t cv;
    int waiting; // threads asleep here right now
    int gen;
} room;

typedef struct {
    int now; // cur time
    
    int next; // earliest time any thread asked to be woken at
    int live; // count of threads that haven't finished
    int busy; // count of those, how many are awake, time only moves when this is 0

    int in_hall; // no. of students
    int unscanned; // of those, how many haven't finished scanning
    int free_scan; // free passport scanners, starts at 3
    int free_slot; // free belt slots, starts at 2
    int officer_in; // 1 from when she enters till her leave action is over
    int turn; // rank of the input line that may enter next, so same time lines enter in input order

    pthread_mutex_t lk; // guards all of the above
    pthread_cond_t cond_driver; // run_clock sleeps here while busy>0

    // waiting rooms, more get added as threads start needing them
    room clock; // time moved forward
    room scanner; // a scanner got free
    room hall; // officer is gone, hall is open again
    room officer; // last scan in the hall is done
    room approval; // officer approved the hall
    room handler; // a stamped bag is ready to be picked
    room baggage; // a handler put a bag on the belt
    room belt; // a belt slot got free
} airport;

extern airport air;

#endif
