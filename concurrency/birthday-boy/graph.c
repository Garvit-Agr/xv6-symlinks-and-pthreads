#include <stdio.h>
#include <stdlib.h>

#include "graph.h"

void die(char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

void read_graph(graph *g) {
    if (scanf("%d %d %d %d", &g->V, &g->E, &g->src, &g->T)!=4) die("bad header line");
    if (g->V<=0 || g->E<0 || g->T<=0 || g->src<0 || g->src>=g->V) die("bad header values");

    g->ed=malloc(sizeof(edge)*((2*(g->E))+1)); // +1 so malloc never gets 0
    if (!g->ed) die("malloc failed");

    for (int i=0; i<g->E; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b)!=2) die("input ended early");
        if (a<0 || a>=g->V || b<0 || b>=g->V) die("edge vertex out of range");
        g->ed[2*i]=(edge){a, b};
        g->ed[(2*i)+1]=(edge){b, a};
    }
}
