#include <stdio.h>
#include <stdlib.h>

#include "input.h"

int main() {
    student *studs;
    visits *vis;
    int nstuds=0, nvis=0;

    int n=0;
    char line[128];
    if (!fgets(line, sizeof(line), stdin) || sscanf(line, "%d", &n)!=1) die("bad line count");
    if(n<0) die("number of student's can't be negative or zero.");

    studs=malloc(sizeof(student)*(n+1));
    vis=malloc(sizeof(visits)*(n+1));
    if (!studs || !vis) die("malloc failed");

    read_input(studs, vis, n, &nstuds, &nvis);




    free(studs);
    free(vis);
    return 0;
}