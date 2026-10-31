#include <stdio.h>
#include <stdlib.h>

#include "input.h"

void die(char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

void read_input(student *studs, visits *vis, int n, int *nstuds, int *nvis) {
    char line[128];

    for (int i=0; i<n; i++) {
        if (!fgets(line, sizeof(line), stdin)) die("input ended early");

        int t, id;
        if (sscanf(line, "%d Student %d", &t, &id)==2) {
            studs[*nstuds].id=id;
            studs[*nstuds].idx=i;
            studs[*nstuds].arr_t=t;
            (*nstuds)++;
        }
        else if (sscanf(line, "%d Immigration officer %d", &t, &id)==2) {
            vis[*nvis].idx=i;
            vis[*nvis].arr_t=t;
            (*nvis)++;
        }
        else die("airport: bad input line");
    }
}