/*
 * purplek2's pkeX implementation
 */
#include <pkexmgr.h>
#include <pkex.h>
#include <pkob.h>

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <kprintf.h>
#include <memory.h>
#include <mm/kheap.h>

#include <elf/loader.h>
#include <elf/elf.h>

static struct pkxmgr pkxmgr = {0};

int pkex_read(void* buf) {
    if (!buf) return PKX_ENULL;
    struct pkex_header* pkex = buf;
    if (strncmp((char*)&pkex->magic, PKEX_MAGIC, strlen(PKEX_MAGIC)) != 0) {
        kprintf_warn("Invalid pkeX header!\n");
        return PKX_ENULL;
    }

    return PKX_EOK;
}

/*
 * Find a module by it's name.
 * @param name module name string
 * @returns ID of the module if found, PKX_NULL (0) on any error
 */
uint64_t pkex_findmod(char* name) {
    for (uint64_t i = 0; i < pkxmgr.drivercount; i++) {
        struct pkxdrv* pkx = pkxmgr.drivers[i];
        if (strcmp(pkx->name, name) == 0) return i + 1;
    }
    return PKX_NULL;
}

enum pkex_status pkex_load(void* buf, uint64_t* id_out) {
    if (!buf) return PKX_ENULL;
    if (pkex_read(buf) != PKX_EOK) return PKX_ENULL;

    struct pkex_header* pkex = buf;
    // 0.4 introduces enter/exit_module functions
    if (pkex->version < 0x04) {
        kprintf_warn("pre-0.4 pkeXs aren't supported!\n");
        return PKX_EREV;
    }

    if (PKX_VMAJ(pkex->version) != PKX_VMAJ(PKEX_VER)) {
        kprintf_warn("Unsupported major revision %hhu! Expected %hhu\n", PKX_VMAJ(pkex->version), PKX_VMAJ(PKEX_VER));
        return PKX_EREV;
    } else if (PKX_VMAJ(pkex->version) == 0 && (PKX_VMIN(pkex->version) != PKX_VMIN(PKEX_VER))) {
        kprintf_warn("v0.x releases are unstable, expected %hhu got %hhu\n", PKX_VMIN(PKEX_VER), PKX_VMIN(pkex->version));
        return PKX_EREV;
    }

    if (!pkex->stroffs) {
        kprintf_warn("No string table found!\n");
        return PKX_ENULL;
    }
    char* strtab = buf + pkex->stroffs;
    kprintf_trace("Module %s, version %hhu.%hhu\n", &strtab[pkex->name_offs], PKX_VMAJ(pkex->version), PKX_VMIN(pkex->version));

    struct pkxdrv* drv = kmalloc(sizeof(struct pkxdrv));

    if (pkex->doffs) {
        uint64_t* depslist = NULL;
        uint64_t depcount = 0;

        uint8_t* dtab = buf + pkex->doffs;
        for (uint8_t d = 0; dtab[d] != PKX_NULL; d++) {
            uint8_t dnoffs = dtab[d];   // Dependency Name OFFSet
            char* depname = &strtab[dnoffs];

            uint64_t depid = pkex_findmod(depname);
            if (depid == PKX_NULL) {
                kprintf_warn("Couldn't find module %s required by %s\n", depname, &strtab[pkex->name_offs]);
                kfree(drv);
                kfree(depslist);
                return PKX_EDEP;
            }

            depslist = krecalloc(depslist, ++depcount, sizeof(uint64_t));
            if (!depslist) {
                kfree(drv);
                return PKX_EDEP;
            }
            depslist[depcount - 1] = depid;
        }

        drv->deps = depslist;
        drv->depcount = depcount;
    }

    drv->name = strdup(&strtab[pkex->name_offs]);

    void* elf = buf + pkex->e_offs;
    void* e_modload = NULL;
    if (elf_load(elf, &e_modload) != 0) {
        kprintf_warn("Something went wrong while parsing the ELF file!\n");
        kfree(drv->name);
        kfree(drv->deps);
        kfree(drv);
        return PKX_EELF;
    }

    uintptr_t entry_offs = elf_resolve_sym(elf, PKX_ENTER);
    if (!entry_offs) {
        kfree(drv->name);
        kfree(drv->deps);
        kfree(drv);
        return PKX_EELF;
    }
    void (*enter_module)() = e_modload + entry_offs;
    // TODO: pass to scheduler
    enter_module();

    pkxmgr.drivers = krecalloc(pkxmgr.drivers, ++pkxmgr.drivercount, sizeof(struct pkxdrv*));
    if (!pkxmgr.drivers) {
        kfree(drv->name);
        kfree(drv->deps);
        kfree(drv);
        return PKX_ENULL;
    }
    pkxmgr.drivers[pkxmgr.drivercount - 1] = drv;

    if (id_out) *id_out = pkxmgr.drivercount;

    return PKX_EOK;
}


// TODO...
void pkex_unload(uint64_t id);
