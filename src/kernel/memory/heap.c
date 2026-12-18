#include "kernel/heap.h"
#include <stdint.h>

#define HEAP_SIZE (256ULL * 1024ULL)
#define HEAP_ALIGN 16ULL
#define ALIGN_UP(v, a) (((v) + ((a) - 1ULL)) & ~((a) - 1ULL))
#define BLOCK_MAGIC 0x54484D48U

typedef struct heap_block {
    u64 size;
    struct heap_block *next;
    u32 magic;
    bool free;
} heap_block_t;

static u8 heap_area[HEAP_SIZE] __attribute__((aligned(4096)));
static heap_block_t *first_block;
static bool initialized;

static u64 header_size(void) {
    return ALIGN_UP(sizeof(heap_block_t), HEAP_ALIGN);
}

bool heap_init(void) {
    first_block = (heap_block_t *)heap_area;
    first_block->size = HEAP_SIZE - header_size();
    first_block->next = NULL;
    first_block->magic = BLOCK_MAGIC;
    first_block->free = true;
    initialized = true;
    return true;
}

void *kmalloc(size_t requested) {
    if (!initialized || requested == 0 ||
        (u64)requested > HEAP_SIZE - header_size()) return NULL;
    u64 size = ALIGN_UP((u64)requested, HEAP_ALIGN);
    for (heap_block_t *block = first_block; block != NULL; block = block->next) {
        if (block->magic != BLOCK_MAGIC) return NULL;
        if (!block->free || block->size < size) continue;
        u64 remaining = block->size - size;
        if (remaining > header_size() + HEAP_ALIGN) {
            heap_block_t *split = (heap_block_t *)
                ((u8 *)block + header_size() + size);
            split->size = remaining - header_size();
            split->next = block->next;
            split->magic = BLOCK_MAGIC;
            split->free = true;
            block->next = split;
            block->size = size;
        }
        block->free = false;
        return (u8 *)block + header_size();
    }
    return NULL;
}

bool kfree(void *ptr) {
    if (!initialized || ptr == NULL) return false;
    u64 address = (u64)(uintptr_t)ptr;
    u64 start = (u64)(uintptr_t)heap_area;
    if (address < start + header_size() || address >= start + HEAP_SIZE)
        return false;
    heap_block_t *block = first_block;
    while (block != NULL) {
        if (block->magic != BLOCK_MAGIC) return false;
        if ((u64)(uintptr_t)((u8 *)block + header_size()) == address) break;
        block = block->next;
    }
    if (block == NULL || block->free) return false;
    block->free = true;
    for (heap_block_t *cur = first_block; cur != NULL && cur->next != NULL;) {
        if (cur->magic != BLOCK_MAGIC || cur->next->magic != BLOCK_MAGIC)
            return false;
        if (cur->free && cur->next->free) {
            heap_block_t *next = cur->next;
            cur->size += header_size() + next->size;
            cur->next = next->next;
        } else {
            cur = cur->next;
        }
    }
    return true;
}

u64 heap_bytes_free(void) {
    if (!initialized) return 0;
    u64 total = 0;
    for (heap_block_t *block = first_block; block != NULL; block = block->next) {
        if (block->magic != BLOCK_MAGIC) return 0;
        if (block->free) total += block->size;
    }
    return total;
}
