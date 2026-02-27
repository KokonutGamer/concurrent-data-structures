#ifndef SPIN_LOCK_H
#define SPIN_LOCK_H

extern int test_and_set(int *flag, int value);

typedef struct
{
    int flag;
} lock_t;

void lock(lock_t *lock);
void unlock(lock_t *lock);

#endif
