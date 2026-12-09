#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdint.h>

struct stack {
    uintptr_t stack;
    size_t s;
    size_t pointer; /* Stack pointer thing */
};

/*
 * Push a value to the stack. Increments the stack pointer.
 * @param stack the stack context structure
 * @param v the value to push
 * @returns 0 on success, non-zero otherwise.
 */
int stack_push(struct stack* stack, uint64_t v);

/*
 * Pop a value from the stack. Decrements the stack pointer.
 * @param stack the stack context structure
 * @param vout pointer to store the popped value.
 * @returns 0 on success, non-zero otherwise.
 */
int stack_pop(struct stack* stack, uint64_t* vout);

#endif
