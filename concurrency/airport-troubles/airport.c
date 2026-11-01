#include <limits.h>

#include "airport.h"

airport air={
    .next=INT_MAX,
    .free_scan=3,
    .free_slot=2,
    .lk=PTHREAD_MUTEX_INITIALIZER,
    .cond_driver=PTHREAD_COND_INITIALIZER,
    .clock={.cv=PTHREAD_COND_INITIALIZER},
    .scanner={.cv=PTHREAD_COND_INITIALIZER},
    .hall={.cv=PTHREAD_COND_INITIALIZER},
    .officer={.cv=PTHREAD_COND_INITIALIZER},
    .approval={.cv=PTHREAD_COND_INITIALIZER},
    .handler={.cv=PTHREAD_COND_INITIALIZER},
    .baggage={.cv=PTHREAD_COND_INITIALIZER},
    .belt={.cv=PTHREAD_COND_INITIALIZER}
};
