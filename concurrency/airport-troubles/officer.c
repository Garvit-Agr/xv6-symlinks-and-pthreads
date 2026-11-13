#include <stdio.h>
#include <pthread.h>

#include "officer.h"
#include "airport.h"
#include "clock.h"

static pthread_t off_tid;
static student *stu;
static visits *vis;
static int nst, nv;

// one thread does every visit in time order (vis is sorted in input.c)
static void *officer_main(void *arg) {
    (void)arg;
    pthread_mutex_lock(&air.lk);
    for (int i=0; i<nv; i++) {
        wait_until(vis[i].arr_t);
        while (air.turn!=vis[i].rank) block(&air.hall); // lines listed before hers at this time go in first
        air.officer_in=1;
        air.turn++;
        wake(&air.hall);
        printf("%d Immigration officer 1 enters\n", air.now);

        wait_until(air.now+1);
        while (air.unscanned>0) block(&air.officer);

        printf("%d Immigration officer 1 approves\n", air.now);
        for (int j=0; j<nst; j++)
            if (stu[j].scanned) stu[j].approved=1; // already approved ones just stay 1
        wake(&air.approval);

        wait_until(air.now+1);
        printf("%d Immigration officer 1 leaves\n", air.now);
        wait_until(air.now+1); // hall stays shut till the leave action is over
        air.officer_in=0;
        wake(&air.hall);
    }
    finish();
    pthread_mutex_unlock(&air.lk);
    return NULL;
}

void officer_start(student *studs, int nstuds, visits *v, int nvis) {
    stu=studs;
    nst=nstuds;
    vis=v;
    nv=nvis;

    pthread_mutex_lock(&air.lk);
    air.live++;
    air.busy++;
    pthread_mutex_unlock(&air.lk);

    if (pthread_create(&off_tid, NULL, officer_main, NULL)) die("pthread_create failed");
}

void officer_join() {
    pthread_join(off_tid, NULL);
}
