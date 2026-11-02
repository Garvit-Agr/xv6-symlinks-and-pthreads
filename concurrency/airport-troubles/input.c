#include <stdio.h>
#include <stdlib.h>

#include "input.h"

void die(char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

typedef struct {
    int t;
    int idx;
    int *rank;
} key;

static int cmp_vis(const void *a, const void *b) {
    const visits *x=a, *y=b;
    if (x->arr_t!=y->arr_t) return x->arr_t<y->arr_t ? -1 : 1;
    return x->idx-y->idx;
}

static int cmp_key(const void *a, const void *b) {
    const key *x=a, *y=b;
    if (x->t!=y->t) return ((x->t)<(y->t) ? -1 : 1);
    return (x->idx)-(y->idx);
}

// input isn't sorted by time, so give every line its place in (time, input order), that is the order they enter in
static void rank_lines(student *studs, visits *vis, int nstuds, int nvis) {
    qsort(vis, nvis, sizeof(visits), cmp_vis); // officer walks through her visits in time order
    key *ks=malloc(sizeof(key)*(nstuds+nvis+1));
    if (!ks) die("malloc failed");

    int m=0;
    for (int i=0; i<nstuds; i++) ks[m++]=(key){studs[i].arr_t, studs[i].idx, &studs[i].rank};
    for (int i=0; i<nvis; i++) ks[m++]=(key){vis[i].arr_t, vis[i].idx, &vis[i].rank};
    qsort(ks, m, sizeof(key), cmp_key);
    for (int i=0; i<m; i++) *ks[i].rank=i;
    free(ks);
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
    rank_lines(studs, vis, *nstuds, *nvis);
}