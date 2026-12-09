#include <datatypes/stack.h>
#include <stdint.h>

int stack_push(struct stack* stack, uint64_t v) {
    if (!stack || !stack->stack || stack->pointer >= stack->s) return -1;

    uint64_t* bp = (void*)stack->stack;
    bp[stack->pointer++] = v;
    return 0;
}

int stack_pop(struct stack* stack, uint64_t* vout) {
    if (!stack || !stack->stack || stack->pointer == 0) return -1;

    uint64_t* bp = (void*)stack->stack;
    *vout = bp[--stack->pointer];
    return 0;
}
