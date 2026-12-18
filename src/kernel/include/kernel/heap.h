#pragma once
#include "kernel/types.h"

/* Fixed bootstrap heap; allocations are 16-byte aligned. */
bool heap_init(void);
void *kmalloc(size_t size);
bool kfree(void *ptr);
u64 heap_bytes_free(void);
