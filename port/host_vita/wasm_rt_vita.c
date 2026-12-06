/* PS Vita (arm-vita-eabi) wasm2c runtime shim for Phantasy Star Zero.
 *
 * Allocates PSZ's exact 128 MiB DS linear memory via Vita's sceKernelAllocMemBlock
 * (avoiding 4 GiB mmap failures on 32-bit ARMv7 and keeping eboot.bin .bss tiny).
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/io/fcntl.h>

#include "wasm-rt.h"

/* Reserve 80 MiB newlib heap (in High-Memory Mode ATTRIBUTE2=12, Vita exposes ~330+ MiB
 * User RW RAM, leaving 250+ MiB for the 128 MiB DS linear memory block + GXM buffers) so
 * large SDATs (16 MiB) and on-device asset extraction never run out of heap. */
unsigned int _newlib_heap_size_user = 80u * 1024u * 1024u;

WASM_RT_THREAD_LOCAL uint32_t wasm_rt_call_stack_depth = 0;

static bool g_rt_inited = false;
static SceUID g_ds_memblock = -1;

void psz_vita_log(const char *msg);

void wasm_rt_init(void) { g_rt_inited = true; }
bool wasm_rt_is_initialized(void) { return g_rt_inited; }
void wasm_rt_free(void) { g_rt_inited = false; }

WASM_RT_NO_RETURN void wasm_rt_trap(wasm_rt_trap_t code) {
    char buf[128];
    snprintf(buf, sizeof(buf), "[TRAP] wasm_rt_trap code=%u\n", (unsigned)code);
    psz_vita_log(buf);
    sceKernelDelayThread(3000000);
    sceKernelExitProcess((int)code + 1);
    for (;;) {}
}

void wasm_rt_allocate_memory(wasm_rt_memory_t *mem, uint64_t initial_pages,
                             uint64_t max_pages, bool is64, uint32_t page_size) {
    uint64_t bytes = initial_pages * (uint64_t)page_size;
    /* Vita USER_RW blocks must be 4 KiB aligned; 128 MiB is already 4 KiB aligned. */
    uint32_t alloc_sz = (uint32_t)((bytes + 0xfffu) & ~0xfffu);
    void *base = NULL;

    g_ds_memblock = sceKernelAllocMemBlock("psz_ds_ram",
                                           SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,
                                           alloc_sz, NULL);
    if (g_ds_memblock >= 0) {
        if (sceKernelGetMemBlockBase(g_ds_memblock, &base) < 0) {
            base = NULL;
        }
    }
    if (!base) {
        psz_vita_log("[ERROR] Failed to allocate 128 MiB DS RAM via sceKernelAllocMemBlock\n");
        wasm_rt_trap(WASM_RT_TRAP_OOB);
    }
    memset(base, 0, (size_t)bytes);
    mem->data = (uint8_t *)base;
    mem->data_end = (uint8_t *)base + bytes;
    mem->page_size = page_size;
    mem->pages = initial_pages;
    mem->max_pages = max_pages;
    mem->size = bytes;
    mem->is64 = is64;
}

uint64_t wasm_rt_grow_memory(wasm_rt_memory_t *mem, uint64_t pages) {
    (void)mem;
    (void)pages;
    return (uint64_t)-1;
}

void wasm_rt_free_memory(wasm_rt_memory_t *mem) {
    if (g_ds_memblock >= 0) {
        sceKernelFreeMemBlock(g_ds_memblock);
        g_ds_memblock = -1;
    }
    if (mem) memset(mem, 0, sizeof(*mem));
}

void wasm_rt_allocate_funcref_table(wasm_rt_funcref_table_t *table,
                                    uint32_t elements, uint32_t max_elements) {
    wasm_rt_funcref_t *arr = (wasm_rt_funcref_t *)calloc(elements ? elements : 1u,
                                                         sizeof(wasm_rt_funcref_t));
    if (!arr) wasm_rt_trap(WASM_RT_TRAP_OOB);
    table->data = arr;
    table->size = elements;
    table->max_size = max_elements;
}

void wasm_rt_free_funcref_table(wasm_rt_funcref_table_t *table) {
    if (table) {
        free(table->data);
        memset(table, 0, sizeof(*table));
    }
}

uint32_t wasm_rt_grow_funcref_table(wasm_rt_funcref_table_t *table,
                                    uint32_t delta, wasm_rt_funcref_t init) {
    (void)table;
    (void)delta;
    (void)init;
    return 0xffffffffu;
}
