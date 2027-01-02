/*
 * purplek2's pkeX module manager.
 */
#ifndef PKEXMGR_H
#define PKEXMGR_H

#include <stdint.h>
#include <datatypes/stack.h>

enum pkex_status {
    PKX_EOK = 0,        // ok
    PKX_ENULL = -1,     // generic error
    PKX_EDEP = -2,      // eg. Missing dependencies
    PKX_EREV = -3,      // revision-related error
    PKX_EELF = -4,      // revision-related error
};


struct pkxdrv {
    char* name;

    uint64_t depcount;
    uint64_t* deps; // array of driver IDs
};

/*
 * NOTE: drivers are referenced by an ID given by the module manager,
 * which is [index in the modules array + 1], 0 is a NULL id
 */
struct pkxmgr {
    uint64_t drivercount;
    struct pkxdrv** drivers;
};

/*
 * Load and start a pkeX driver.
 * @param buf memory region containing the whole pkeX+ELF file.
 * @param id_out pointer to save the new driver ID on success.
 * @returns 0 (PKX_EOK) on success, non-zero otherwise. See pkex_status for more.
 */
enum pkex_status pkex_load(void* buf, uint64_t* id_out);

#endif
