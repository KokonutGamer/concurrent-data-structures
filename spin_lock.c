#include "spin_lock.h"

void lock(lock_t *lock)
{
    while (test_and_set(&lock->flag, 1) == 1);
    // spin until the flag is acquired
}

void unlock(lock_t *lock)
{
    // assuming our lock adheres to mutual exclusion,
    // we can safely set this here ourselves
    lock->flag = 0;
}
