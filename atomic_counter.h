#ifndef ATOMIC_COUNTER_H
#define ATOMIC_COUNTER_H

// %rdi = first argument
// %rsi = second argument
// %rdx = third argument
extern int compare_and_swap(int *flag, int expected, int value);

typedef struct
{
    int val;
} atomic_t;

void atomic_counter(atomic_t *counter);

#endif
