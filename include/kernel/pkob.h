/*
 * purplek2 object manager structures and declarations.
 */

#ifndef PKOB_H
#define PKOB_H

#include <stdint.h>
#include <stddef.h>

#define PKOB_NULL       0   /* A NULL handle. */
#define PKOBID_START    1   /* IDs start from here */

enum pkob_type : uint64_t {
    OBT_NULL,
    OBT_DEV,
    OBT_FILE,
    OBT_DRV,
    OBT_PROC,
    OBT_SYM,    /* This object is a SYMbolic link to another one */

    OBT_UND = 0xFFFFFFFF    /* Useless? */
};

struct pkob_header {
    uint64_t id;
    size_t refcount;
    enum pkob_type type;
};

/*
 * Register an object.
 * @param body the memory area where the body is stored.
 * @returns >= 1 for a handle to that object. PKOB_NULL if an error occured; the object is likely not stored.
 */
uint64_t pkob_register(struct pkob_header* obj);

/*
 * Destroy an object.
 * @param obid the object ID.
 */
void pkob_destroy(uint64_t obid);

/*
 * Initialize the object manager.
 * @returns 0 on success, non-zero otherwise.
 */
int pkob_init();

#endif
