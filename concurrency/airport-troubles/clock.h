#ifndef CLOCK_H
#define CLOCK_H

#include "airport.h"

// all of these except run_clock expect the caller to hold air.lk
void block(room *r);
void wake(room *r);
void wait_until(int t);
void finish();

// called by main once every thread is started
void run_clock();

#endif
