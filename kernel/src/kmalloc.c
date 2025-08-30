#include "kmalloc.h"
#include "kernel.h"
#include "page_alloc.h"

#define SLAB_SIZE 4096
#define MIN_SLAB_OBJ 16
#define MAX_SLAB_OBJ 1024

struct slab {
    void *free_list;
    size_t obj_size;
    size_t obj_count;
    struct slab *next;
};

static struct slab *slab_caches[10]; // Caches for 16, 32, 64, ..., 1024 bytes

void kmalloc_init(void) {
    for (int i = 0; i < 10; i++) {
        slab_caches[i] = NULL;
    }
}

void *kmalloc(size_t size) {
    if (size == 0 || size > MAX_SLAB_OBJ) {
        return NULL;
    }
    // Find appropriate slab cache
    size_t slab_size = MIN_SLAB_OBJ;
    int cache_idx = 0;
    while (slab_size < size && cache_idx < 10) {
        slab_size <<= 1;
        cache_idx++;
    }
    if (slab_size > MAX_SLAB_OBJ) {
        return NULL;
    }
    struct slab *slab = slab_caches[cache_idx];
    if (!slab || !slab->free_list) {
        slab = page_alloc(1);
        if (!slab) {
            return NULL;
        }
        slab->obj_size = slab_size;
        slab->obj_count = SLAB_SIZE / slab_size;
        slab->free_list = (void *)((uintptr_t)slab + sizeof(struct slab));
        // Initialize free list
        for (size_t i = 0; i < slab->obj_count - 1; i++) {
            *(void **)((uintptr_t)slab->free_list + i * slab_size) = 
                (void *)((uintptr_t)slab->free_list + (i + 1) * slab_size);
        }
        *(void **)((uintptr_t)slab->free_list + (slab->obj_count - 1) * slab_size) = NULL;
        slab->next = slab_caches[cache_idx];
        slab_caches[cache_idx] = slab;
    }
    void *obj = slab->free_list;
    slab->free_list = *(void **)obj;
    return obj;
}

void kfree(void *ptr) {
    if (!ptr) {
        return;
    }
    // Find slab containing ptr
    for (int i = 0; i < 10; i++) {
        struct slab *slab = slab_caches[i];
        while (slab) {
            if ((uintptr_t)ptr >= (uintptr_t)slab + sizeof(struct slab) &&
                (uintptr_t)ptr < (uintptr_t)slab + SLAB_SIZE) {
                *(void **)ptr = slab->free_list;
                slab->free_list = ptr;
                return;
            }
            slab = slab->next;
        }
    }
}
