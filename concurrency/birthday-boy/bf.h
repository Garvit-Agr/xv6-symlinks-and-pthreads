#ifndef BF_H
#define BF_H

#include "graph.h"

int *init_dist(graph *g);
void bf_seq(graph *g, int *dist);
void bf_par(graph *g, int *dist);

#endif
