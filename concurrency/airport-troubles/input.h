#ifndef INPUT_H
#define INPUT_H

typedef struct {
    int id; // student id
    int idx; // line number in input
    int arr_t; // arrival time
} student;

typedef struct {
    int idx; // line number in input
    int arr_t; // arrival time
} visits;

void read_input(student *studs, visits *vis, int n, int *nstuds, int *nvis);
void die(char *msg);

#endif
