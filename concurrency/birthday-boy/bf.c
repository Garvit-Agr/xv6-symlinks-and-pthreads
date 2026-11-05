#include <stdlib.h>
#include <limits.h>
#include <pthread.h>

#include "bf.h"
#include "barrier.h"

static barrier bar;

// what every worker thread gets, dist is shared by all of them
typedef struct {
    graph *g;
    int *dist;
    int id; // 0 to T-1
} targ;


// INT_MAX means not reached yet
int *init_dist(graph *g) {
    int *dist=malloc(sizeof(int)*g->V);
    if (!dist) die("malloc failed");
    for (int i=0; i<g->V; i++) dist[i]=INT_MAX;
    dist[g->src]=0;
    return dist;
}

// longest shortest path has V-1 edges, so V-1 rounds over every edge are enough
void bf_seq(graph *g, int *dist) {
    for (int r=0; r<g->V-1; r++) {
        for (int i=0; i<2*g->E; i++) {
            int u=g->ed[i].u, v=g->ed[i].v;
            if (dist[u]!=INT_MAX && dist[u]+1<dist[v]) dist[v]=dist[u]+1; // INT_MAX check so +1 can't overflow
        }
    }
}


// each thread works out its own slice of the edge list, no help from main needed
static void *worker(void *arg) {
    targ *a=arg;
    graph *g=a->g;
    int *dist=a->dist;

    // 2E edges split as evenly as possible, so no edge is missed and chunk sizes differ by 1 at most
    int B=((2*(g->E))/(g->T)), R=((2*(g->E))%(g->T)); // first R threads take one extra edge
    int size=B+(a->id<R); // (a->id<R) is 1 or 0
    int start=((a->id)*B)+(a->id<R ? a->id : R); // R*(B+1)+(id-R)*B for the later ones
    int end=start+size; // exclusive, T>2E just gives empty slices

    // same V-1 rounds as bf_seq, but only over this thread's slice
    for (int r=0; r<g->V-1; r++) {
        for (int i=start; i<end; i++) {
            int u=g->ed[i].u, v=g->ed[i].v;
            if (dist[u]==INT_MAX) continue; // not reached yet
            int new_dist=dist[u]+1;

            // retry till our value is written or someone already wrote a better one
            while (1) {
                // __atomic_load_n returns the current value of dist[v], read in one indivisible step
                // RELAXED = no extra ordering asked for, the barrier already orders rounds
                int old_dist=__atomic_load_n(&dist[v], __ATOMIC_RELAXED);
                if (new_dist>=old_dist) break;
                // __sync_bool_compare_and_swap returns 1 if it wrote new_dist, 0 if it didn't
                // args: address, expected value, new value; it writes only if dist[v] is still old_dist
                // 0 means someone changed dist[v] meanwhile, so loop and re-read
                if (__sync_bool_compare_and_swap(&dist[v], old_dist, new_dist)) break;
            }
        }
        barrier_wait(&bar); // round r fully done before r+1
    }
    return NULL;
}

// one thread per T, args[] must outlive the threads so it is freed after the joins
void bf_par(graph *g, int *dist) {
    pthread_t *tid=malloc(sizeof(pthread_t)*g->T);
    targ *args=malloc(sizeof(targ)*g->T);
    if (!tid || !args) die("malloc failed");
    barrier_init(&bar, g->T);

    for (int i=0; i<g->T; i++) {
        args[i]=(targ){g, dist, i}; // own slot per thread, so they don't share one arg
        if (pthread_create(&tid[i], NULL, worker, &args[i])) die("pthread_create failed");
    }
    for (int i=0; i<g->T; i++) pthread_join(tid[i], NULL); // dist is final only after every thread is done
    barrier_destroy(&bar);
    free(tid);
    free(args);
}
