#ifndef AIRPORT_H
#define AIRPORT_H

#include <pthread.h>

typedef struct {
    int now; // cur time
    int in_hall; // no. of students
    int unscanned; // of those, how many haven't finished scanning
    int free_scan; // free passport scanners, starts at 3
    int free_slot; // free belt slots, starts at 2
    int officer_in; // 1 from when she enters till her leave action is over

    pthread_mutex_t lk; // guards all of the above

    // waiting rooms, more get added as threads start needing them
    pthread_cond_t cond_clock; // time moved forward
    pthread_cond_t cond_scanner; // a scanner got free
    pthread_cond_t cond_hall; // officer is gone, hall is open again
} airport;

extern airport air;

#endif
