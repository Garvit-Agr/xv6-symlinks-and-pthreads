#include <stdlib.h>

#include "graph.h"

int main() {
    graph g;
    read_graph(&g);

    
    free(g.ed);
    return 0;
}
