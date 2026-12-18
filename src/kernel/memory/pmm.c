#include "kernel/pmm.h"
#include <limine.h>

/* 32 GiB cap: one 1 MiB bitmap for allocation state and one for eligibility. */
#define MAX_PHYS_BYTES (32ULL * 1024ULL * 1024ULL * 1024ULL)
#define MAX_FRAMES (MAX_PHYS_BYTES / PAGE_SIZE)
#define BITMAP_BYTES (MAX_FRAMES / 8ULL)

static u8 frame_bitmap[BITMAP_BYTES] __attribute__((aligned(4096)));
static u8 usable_bitmap[BITMAP_BYTES] __attribute__((aligned(4096)));
static pmm_stats_t stats;
static bool initialized;

static void set_bit(u8 *map, u64 frame) {
    map[frame >> 3] |= (u8)(1U << (frame & 7U));
}
static void clear_bit(u8 *map, u64 frame) {
    map[frame >> 3] &= (u8)~(1U << (frame & 7U));
}
static bool test_bit(const u8 *map, u64 frame) {
    return (map[frame >> 3] & (u8)(1U << (frame & 7U))) != 0;
}

bool pmm_init_from_limine(void *raw_response) {
    struct limine_memmap_response *response =
        (struct limine_memmap_response *)raw_response;
    if (response == NULL || response->entries == NULL ||
        response->entry_count == 0) return false;

    for (u64 i = 0; i < BITMAP_BYTES; ++i) {
        frame_bitmap[i] = 0xFF;
        usable_bitmap[i] = 0;
    }
    stats.total_frames = MAX_FRAMES;
    stats.usable_frames = 0;
    stats.free_frames = 0;
    stats.allocated_frames = 0;

    for (u64 i = 0; i < response->entry_count; ++i) {
        struct limine_memmap_entry *entry = response->entries[i];
        if (entry == NULL || entry->type != LIMINE_MEMMAP_USABLE ||
            entry->length == 0 || entry->base >= MAX_PHYS_BYTES) continue;

        u64 end = entry->base + entry->length;
        if (end < entry->base || end > MAX_PHYS_BYTES) end = MAX_PHYS_BYTES;
        u64 first = (entry->base + PAGE_SIZE - 1ULL) / PAGE_SIZE;
        u64 last = end / PAGE_SIZE;
        if (first >= MAX_FRAMES) continue;
        if (last > MAX_FRAMES) last = MAX_FRAMES;

        for (u64 frame = first; frame < last; ++frame) {
            if (!test_bit(usable_bitmap, frame)) {
                set_bit(usable_bitmap, frame);
                clear_bit(frame_bitmap, frame);
                ++stats.usable_frames;
                ++stats.free_frames;
            }
        }
    }

    /* Never expose the legacy low-memory region, even for a bad map. */
    for (u64 frame = 0; frame < 256ULL; ++frame) {
        if (test_bit(usable_bitmap, frame)) {
            clear_bit(usable_bitmap, frame);
            --stats.usable_frames;
            --stats.free_frames;
        }
        set_bit(frame_bitmap, frame);
    }
    initialized = stats.free_frames != 0;
    return initialized;
}

u64 pmm_alloc_page(void) {
    if (!initialized || stats.free_frames == 0) return 0;
    for (u64 frame = 256ULL; frame < MAX_FRAMES; ++frame) {
        if (!test_bit(frame_bitmap, frame) && test_bit(usable_bitmap, frame)) {
            set_bit(frame_bitmap, frame);
            --stats.free_frames;
            ++stats.allocated_frames;
            return frame * PAGE_SIZE;
        }
    }
    return 0;
}

bool pmm_free_page(u64 physical_address) {
    if (!initialized || physical_address == 0 ||
        (physical_address & (PAGE_SIZE - 1ULL)) != 0) return false;
    u64 frame = physical_address / PAGE_SIZE;
    if (frame < 256ULL || frame >= MAX_FRAMES ||
        !test_bit(usable_bitmap, frame) || !test_bit(frame_bitmap, frame))
        return false;
    clear_bit(frame_bitmap, frame);
    ++stats.free_frames;
    --stats.allocated_frames;
    return true;
}

void pmm_get_stats(pmm_stats_t *out) {
    if (out != NULL) *out = stats;
}
