#include <stdio.h>
#include <stdlib.h>

#include "input.h"

int main() {
    student *studs;
    visits *vis;
    int nstuds=0, nvis=0;

    int n=0;
    scanf("%d", &n);
    if(n<=0) die("number of student's can't be negative or zero.");

    studs=malloc(sizeof(student)*(n));
    vis=malloc(sizeof(visits)*(n));
    if (!studs || !vis) die("malloc failed");

    read_input(studs, vis, n, nstuds, nvis);




    free(studs);
    free(vis);
    return 0;
}