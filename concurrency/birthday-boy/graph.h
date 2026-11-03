#ifndef GRAPH_H
#define GRAPH_H

typedef struct {
    int u;
    int v;
} edge;

typedef struct {
    int V; // vertices
    int E; // edges in the input
    int src; // source vertex (N in the input)
    int T; // threads
    edge *ed; // 2*E directed edges, each input edge is stored both ways
} graph;

void read_graph(graph *g);
void die(char *msg);

#endif
