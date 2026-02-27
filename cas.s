.global compare_and_swap

compare_and_swap:
    # put the expected value into %eax for cmpxchgl
    movl %esi, %eax

    # atomically compare memory at (%rdi) with %eax
    lock cmpxchgl %edx, (%rdi)

    # return to cmpxchgl
    # %eax either holds the successfully matched expected value
    # or the actual memory value that caused the failure
    ret
