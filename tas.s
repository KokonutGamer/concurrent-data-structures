.global test_and_set

test_and_set:
    # set new value (second argument) in return register
    movl %esi, %eax

    # atomically swap the value in %eax with the memory address pointed to by %rdi
    xchg %eax, (%rdi)

    # return to C (the old value is now safely in %eax)
    ret
