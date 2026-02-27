#include <stdio.h>
#include <pthread.h>

#include "spin_lock.h"
#include "atomic_counter.h"

#define NUM_THREADS 8
#define ITERATIONS 8192

typedef struct
{
    lock_t *mutex;
    int val;
} locked_val_t;

void *race_increment(void *args)
{
    // safe to cast
    int *n = (int *) args;

    for (int i = 0; i < ITERATIONS; i++)
    {
        *n = *n + 1; // race condition!
    }

    return NULL;
}

void *locked_increment(void *args)
{
    // safe to cast
    locked_val_t *val = (locked_val_t *)args;

    for (int i = 0; i < ITERATIONS; i++)
    {
        lock(val->mutex);
        val->val = val->val + 1; // increment in critical section
        unlock(val->mutex);
    }

    return NULL;
}

void *atomic_increment(void *args)
{
    // safe to cast
    atomic_t *counter = (atomic_t *)args;

    for (int i = 0; i < ITERATIONS; i++)
    {
        atomic_counter(counter);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    /**
     * ========== DATA RACE COUNTER ==========
     */
    int n = 0;

    // create 8 threads to race on the data
    pthread_t thread[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&thread[i], NULL, race_increment, &n);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(thread[i], NULL);
    }

    printf("Data Race Result = %d\n", n);

    /**
     * ========== LOCKED COUNTER ==========
     */

    // create a mutex with flag equal to 0
    lock_t mutex = {0};
    locked_val_t val = {&mutex, 0};

    // recreate 8 threads with a lock in mind
    for (int i = 0; i < NUM_THREADS; i++)
    {
        // pass in the mutex as an argument
        pthread_create(&thread[i], NULL, locked_increment, &val);
    }

    // wait for all 8 threads to complete
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(thread[i], NULL);
    }

    printf("Locked Counter Result = %d\n", val.val);

    /**
     * ========== ATOMIC COUNTER ==========
     */

    // recreate the 8 threads but this time for atomic counter
    atomic_t counter = {0};
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&thread[i], NULL, atomic_increment, &counter);
    }

    // wait for all 8 threads to complete
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(thread[i], NULL);
    }

    printf("Atomic Counter Result = %d\n", counter.val);
}
