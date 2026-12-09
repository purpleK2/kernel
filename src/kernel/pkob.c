#include "kprintf.h"
#include <pkob.h>

#include <stdint.h>
#include <stddef.h>

#include <mm/kheap.h>
#include <datatypes/stack.h>

#define PKOBID_STACKSZ 0x1000

/*
 * To avoid just incrementing the counter for every new object,
 * save "older" IDs in a stack.
 */
static uint64_t pkobid_counter = PKOBID_START;  /* Fallback when stack is empty */
static struct stack* pkobid_stack;              /* Stores "random" IDs */

static struct pkob_header** objs = NULL;

int pkob_init() {
    pkobid_stack = kmalloc(sizeof(struct stack));
    uint64_t* bp = kmalloc(PKOBID_STACKSZ);
    if (!pkobid_stack || !bp) {
        return -1;
    }

    pkobid_stack->stack = (uintptr_t)bp;
    pkobid_stack->s = PKOBID_STACKSZ;
    pkobid_stack->pointer = 0;

    return 0;
}

uint64_t pkob_register(struct pkob_header* obj) {
    if (pkobid_stack->pointer == 0) {
        obj->id = pkobid_counter;
        objs = krealloc(objs, sizeof(struct pkob_header*) * pkobid_counter++);
    } else if (stack_pop(pkobid_stack, &obj->id) != 0) {
        return PKOB_NULL;
    }

    if (!objs) return PKOB_NULL;

    kprintf_trace("Registered object ID %llu type %llu\n", obj->id, obj->type);
    objs[obj->id - 1] = obj;
    return obj->id;
}

void pkob_destroy(uint64_t obid) {
    if (!objs || !objs[obid]) return;
    struct pkob_header* obj = objs[obid];
    if (obj->refcount > 0) return;

    if (obid == pkobid_counter - 1) {
        pkobid_counter--;
    } else if (stack_push(pkobid_stack, obj->id) != 0) {
        return;
    }

    objs[obid] = NULL;
}
