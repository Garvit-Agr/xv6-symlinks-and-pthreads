#include <stdlib.h>
#include <pthread.h>

#include "hall.h"
#include "airport.h"

static pthread_t *stu_tid;
static int nst;

static void *student_main(void *arg) {
    (void)arg;
    pthread_mutex_lock(&air.lk);

    while (air.officer_in) pthread_cond_wait(&air.cond_hall, &air.lk);
    air.in_hall++;
    air.unscanned++;

    pthread_mutex_unlock(&air.lk);
    return NULL;
}

void hall_start(student *studs, int nstuds) {
    nst=nstuds;
    stu_tid=malloc(sizeof(pthread_t)*(nstuds+1)); // every student as thread (+1 so malloc never gets 0)
    if (!stu_tid) die("malloc failed");

    // create threads for every student
    for (int i=0; i<nstuds; i++) {
        if (pthread_create(&stu_tid[i], NULL, student_main, &studs[i])) die("pthread_create failed");
    }
}

void hall_join() {
    for (int i=0; i<nst; i++) pthread_join(stu_tid[i], NULL);
    free(stu_tid);
}
