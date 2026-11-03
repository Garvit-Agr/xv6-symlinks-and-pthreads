#include <stdio.h>
#include <stdlib.h>

#include "graph.h"
#include "bf.h"

int main() {
    graph g;
    read_graph(&g);
    
    int *dist=init_dist(&g);
    bf_seq(&g, dist);
    for (int i=0; i<g.V; i++) printf("%d%c", dist[i], i==g.V-1 ? '\n' : ' '); // no trailing space

    free(dist);
    free(g.ed);
    return 0;
}
