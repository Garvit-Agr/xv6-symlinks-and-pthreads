#ifndef INPUT_H
#define INPUT_H

typedef struct {
    int id; // student id
    int idx; // line number in input
    int arr_t; // arrival time
    int rank; // place among all lines sorted by time (ties in input order), lines enter the hall in this order

    // progress, all start at 0 (due to calloc initialisation) and get set to 1 as the student moves along
    int scanned;
    int approved;
    int stamped;
    int claimed; // a handler has picked this bag, it may still be waiting for a belt slot
    int on_belt;
} student;

typedef struct {
    int idx; // line number in input
    int arr_t; // arrival time
    int rank; // same as for students
} visits;

void read_input(student *studs, visits *vis, int n, int *nstuds, int *nvis);
void die(char *msg);

#endif
