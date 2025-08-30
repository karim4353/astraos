#include "page_alloc.h"
#include "kernel.h"

#define MAX_PAGES (1 << 20) // 4GB / 4KB
static uint8_t page_bitmap[MAX_PAGES / 8];
static uintptr_t mem_start;
static size_t mem_size;

void page_alloc_init(uintptr_t start, size_t size) {
    mem_start = start;
    mem_size = size;
    for (size_t i = 0; i < MAX_PAGES / 8; i++) {
        page_bitmap[i] = 0;
    }
    // Mark kernel and initial memory as used
    size_t kernel_pages = (mem_start + 0x100000) / PAGE_SIZE;
    for (size_t i = 0; i < kernel_pages; i++) {
        page_bitmap[i / 8] |= (1 << (i % 8));
    }
}

void *page_alloc(size_t pages) {
    if (pages == 0 || pages > MAX_PAGES) {
        return NULL;
    }
    size_t start_idx = 0;
    size_t found = 0;
    for (size_t i = 0; i < MAX_PAGES; i++) {
        if (!(page_bitmap[i / 8] & (1 << (i % 8)))) {
            if (found == 0) {
                start_idx = i;
            }
            found++;
            if (found == pages) {
                for (size_t j = start_idx; j < start_idx + pages; j++) {
                    page_bitmap[j / 8] |= (1 << (j % 8));
                }
                return (void *)(mem_start + start_idx * PAGE_SIZE);
            }
        } else {
            found = 0;
        }
    }
    return NULL;
}

void page_free(void *ptr, size_t pages) {
    if (!ptr) {
        return;
    }
    size_t idx = ((uintptr_t)ptr - mem_start) / PAGE_SIZE;
    for (size_t i = idx; i < idx + pages; i++) {
        page_bitmap[i / 8] &= ~(1 << (i % 8));
    }
}