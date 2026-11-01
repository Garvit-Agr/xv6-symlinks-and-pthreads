#include <stdio.h>
#include <pthread.h>

#include "handler.h"
#include "airport.h"
#include "clock.h"

#define NHAN 2

static pthread_t han_tid[NHAN];
static int han_id[NHAN]={1, 2}; // thread args, one slot each so nobody reads a loop variable
static student *stu;
static int nst;
static int claimed; // bags picked so far, handlers quit once it reaches nst

static void *handler_main(void *arg) {
    int id=*(int *)arg;
    pthread_mutex_lock(&air.lk);
    while (1) {
        // pick a stamped bag nobody has taken, sleep if there isn't one
        student *s=NULL;
        while (!s && claimed<nst) {
            for (int i=0; i<nst; i++)
                if (stu[i].stamped && !stu[i].claimed) {
                    s=&stu[i];
                    break;
                }
            if (!s) block(&air.handler);
        }
        if (!s) break;
        s->claimed=1;
        if (++claimed==nst) wake(&air.handler); // the other handler would sleep forever otherwise

        while (air.free_slot==0) block(&air.belt);
        air.free_slot--;
        printf("%d Baggage handler %d loads bag for Student %d\n", air.now, id, s->id);

        wait_until(air.now+1); // loading takes 1 unit, the bag is on the belt only after that
        s->on_belt=1;
        wake(&air.baggage);
    }
    finish();
    pthread_mutex_unlock(&air.lk);
    return NULL;
}

void handler_start(student *studs, int nstuds) {
    stu=studs;
    nst=nstuds;

    pthread_mutex_lock(&air.lk);
    air.live+=NHAN;
    air.busy+=NHAN;
    pthread_mutex_unlock(&air.lk);

    for (int i=0; i<NHAN; i++)
        if (pthread_create(&han_tid[i], NULL, handler_main, &han_id[i])) die("pthread_create failed");
}

void handler_join() {
    for (int i=0; i<NHAN; i++) pthread_join(han_tid[i], NULL);
}
