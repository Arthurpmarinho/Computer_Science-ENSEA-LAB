// Ana Carolina Uehara and Arthur Pinheiro

#include "question1.h"
#include <time.h>


long get_start_time() {
    struct timespec start;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    long milliseconds = (start.tv_sec * 1000) + (start.tv_nsec / 1000000); // seconds to milliseconds and nanoseconds to milliseconds

    return milliseconds;

}

long get_end_time() {
    return get_start_time();
}



