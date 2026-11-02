#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "hall.h"
#include "airport.h"
#include "clock.h"

static pthread_t *stu_tid;
static int nst;

static void *student_main(void *arg) {
    student *s=arg;
    pthread_mutex_lock(&air.lk);
    wait_until(s->arr_t);

    while (air.officer_in || air.turn!=s->rank) block(&air.hall);
    air.turn++;
    wake(&air.hall); // next one in line may go now
    air.in_hall++;
    air.unscanned++;
    printf("%d Student %d enters\n", air.now, s->id);

    wait_until(air.now+1); // entering takes 1 unit
    while (air.free_scan==0) block(&air.scanner);
    air.free_scan--;
    printf("%d Student %d scans passport\n", air.now, s->id);

    wait_until(air.now+2); // scanning takes 2 units time
    air.free_scan++;
    wake(&air.scanner);
    air.unscanned--;
    wake(&air.officer);
    s->scanned=1;

    while (!s->approved) block(&air.approval);
    wait_until(air.now+1); // approving takes the officer 1 unit
    printf("%d Student %d receives stamp\n", air.now, s->id);

    wait_until(air.now+1); // stamping takes 1 unit, the bag is ready to load only after that
    s->stamped=1;
    wake(&air.handler);
    while (air.officer_in) block(&air.hall); // nobody leaves while she is inside
    printf("%d Student %d leaves hall\n", air.now, s->id);
    wait_until(air.now+1); // leaving takes 1 unit
    air.in_hall--;

    while (!s->on_belt) block(&air.baggage);
    printf("%d Student %d collects bag\n", air.now, s->id);

    wait_until(air.now+1); // slot is only free once collecting is over
    air.free_slot++;
    wake(&air.belt);

    finish();
    pthread_mutex_unlock(&air.lk);
    return NULL;
}

void hall_start(student *studs, int nstuds) {
    nst=nstuds;
    stu_tid=malloc(sizeof(pthread_t)*(nstuds+1)); // every student as thread (+1 so malloc never gets 0)
    if (!stu_tid) die("malloc failed");
    
    pthread_mutex_lock(&air.lk);
    air.live+=nstuds;
    air.busy+=nstuds;
    pthread_mutex_unlock(&air.lk);

    // create threads for every student
    for (int i=0; i<nstuds; i++) {
        if (pthread_create(&stu_tid[i], NULL, student_main, &studs[i])) die("pthread_create failed");
    }
}

void hall_join() {
    for (int i=0; i<nst; i++) pthread_join(stu_tid[i], NULL);
    free(stu_tid);
}
