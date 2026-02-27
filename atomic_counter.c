#include "atomic_counter.h"

void atomic_counter(atomic_t *counter)
{
    int curr, next;

    do
    {
        curr = counter->val;
        next = curr + 1;
    } while (compare_and_swap(&counter->val, curr, next) != curr); // failed to update, try again
}
