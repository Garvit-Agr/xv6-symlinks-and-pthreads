#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "hall.h"
#include "officer.h"
#include "handler.h"
#include "clock.h"

int main() {
    student *studs;
    visits *vis;
    int nstuds=0, nvis=0;

    int n=0;
    char line[128];
    if (!fgets(line, sizeof(line), stdin) || sscanf(line, "%d", &n)!=1) die("bad line count");
    if(n<0) die("number of student's can't be negative or zero.");

    studs=calloc(n+1, sizeof(student));
    vis=malloc(sizeof(visits)*(n+1));
    if (!studs || !vis) die("malloc failed");

    read_input(studs, vis, n, &nstuds, &nvis);

    hall_start(studs, nstuds);
    officer_start(studs, nstuds, vis, nvis);
    handler_start(studs, nstuds);
    run_clock();
    hall_join();
    officer_join();
    handler_join();

    free(studs);
    free(vis);
    return 0;
}