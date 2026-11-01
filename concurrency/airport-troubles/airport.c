#include "airport.h"

airport air={
    .free_scan=3,
    .free_slot=2,
    .lk=PTHREAD_MUTEX_INITIALIZER,
    .cond_clock=PTHREAD_COND_INITIALIZER,
    .cond_scanner=PTHREAD_COND_INITIALIZER,
    .cond_hall=PTHREAD_COND_INITIALIZER
};
