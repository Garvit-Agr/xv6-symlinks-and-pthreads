#include <stdlib.h>
#include <limits.h>

#include "bf.h"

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
