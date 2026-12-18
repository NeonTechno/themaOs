#pragma once
#include "kernel/types.h"

#define PAGE_SIZE 4096ULL

typedef struct {
    u64 total_frames;
    u64 usable_frames;
    u64 free_frames;
    u64 allocated_frames;
} pmm_stats_t;

/* Initialize from the Limine memory map. Returns false on invalid input. */
bool pmm_init_from_limine(void *response);
u64 pmm_alloc_page(void);
bool pmm_free_page(u64 physical_address);
void pmm_get_stats(pmm_stats_t *out);
