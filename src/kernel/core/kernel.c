#include "kernel/console.h"
#include "kernel/heap.h"
#include "kernel/panic.h"
#include "kernel/pmm.h"
#include <limine.h>
#include <stdint.h>

__attribute__((used, section(".limine_requests")))
static volatile u64 limine_base_revision[] = LIMINE_BASE_REVISION(2);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0,
};

static void print_banner(void) {
    console_puts("\n");
    console_puts("  ============================================\n");
    console_puts("   THEMA OS [DRP-capable kernel] v0.0.2\n");
    console_puts("   Phase 2A: physical memory + bootstrap heap\n");
    console_puts("  ============================================\n\n");
}

static void report_memory(void) {
    if (memmap_request.response == NULL) {
        PANIC("Limine memory map unavailable");
    }
    struct limine_memmap_response *mm = memmap_request.response;
    u64 usable = 0;
    for (u64 i = 0; i < mm->entry_count; ++i) {
        struct limine_memmap_entry *entry = mm->entries[i];
        if (entry == NULL) PANIC("null memory map entry");
        if (entry->type == LIMINE_MEMMAP_USABLE) {
            if (UINT64_MAX - usable < entry->length) PANIC("memory map size overflow");
            usable += entry->length;
        }
    }
    console_puts("[memmap] usable memory: ");
    console_putdec(usable / 1024 / 1024);
    console_puts(" MiB\n");
}

static void test_memory_subsystems(void) {
    if (!pmm_init_from_limine((void *)memmap_request.response))
        PANIC("physical memory allocator initialization failed");

    pmm_stats_t before;
    pmm_get_stats(&before);
    u64 page = pmm_alloc_page();
    if (page == 0 || (page & (PAGE_SIZE - 1ULL)) != 0)
        PANIC("physical page allocation failed");
    if (!pmm_free_page(page)) PANIC("physical page free failed");
    if (pmm_free_page(page)) PANIC("physical allocator accepted a double free");

    pmm_stats_t after;
    pmm_get_stats(&after);
    if (after.free_frames != before.free_frames ||
        after.allocated_frames != before.allocated_frames)
        PANIC("physical allocator accounting mismatch");

    console_puts("[pmm] initialized; allocate/free/double-free checks PASS\n");
    console_puts("[pmm] free frames: ");
    console_putdec(after.free_frames);
    console_putchar('\n');

    if (!heap_init()) PANIC("kernel heap initialization failed");
    void *a = kmalloc(37);
    void *b = kmalloc(129);
    if (a == NULL || b == NULL || a == b)
        PANIC("kernel heap allocation failed");
    if (((u64)(uintptr_t)a & 15ULL) != 0 ||
        ((u64)(uintptr_t)b & 15ULL) != 0)
        PANIC("kernel heap alignment failure");
    if (!kfree(a) || !kfree(b)) PANIC("kernel heap free failed");
    if (kfree(b)) PANIC("kernel heap accepted a double free");
    if (heap_bytes_free() != 256ULL * 1024ULL - 32ULL)
        PANIC("kernel heap coalescing/accounting failure");
    console_puts("[heap] 16-byte alignment, allocation, free, double-free and coalescing checks PASS\n");
}

void kernel_main(void) {
    console_init();
    print_banner();

    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision))
        PANIC("boot protocol mismatch");

    report_memory();
    test_memory_subsystems();

    console_puts("\n[kernel] Phase 2A memory foundations complete. Halting safely.\n");
    __asm__ volatile ("cli; hlt");
    __builtin_unreachable();
}
