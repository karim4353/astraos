#include <kmalloc.h>
#include <page_alloc.h>
#include <kernel.h>

void *krealloc(void *ptr, size_t new_size) {
    if (!ptr) {
        return kmalloc(new_size);
    }
    if (new_size == 0) {
        kfree(ptr);
        return NULL;
    }

    // Find slab containing ptr
    for (int i = 0; i < 10; i++) {
        struct slab *slab = slab_caches[i];
        while (slab) {
            if ((uintptr_t)ptr >= (uintptr_t)slab + sizeof(struct slab) &&
                (uintptr_t)ptr < (uintptr_t)slab + SLAB_SIZE) {
                void *new_ptr = kmalloc(new_size);
                if (!new_ptr) {
                    return NULL;
                }
                // Copy data (simplified, assumes new_size >= old size)
                memcpy(new_ptr, ptr, slab->obj_size);
                kfree(ptr);
                return new_ptr;
            }
            slab = slab->next;
        }
    }
    return NULL;
}

void *memset(void *s, int c, size_t n) {
    char *p = s;
    for (size_t i = 0; i < n; i++) {
        p[i] = (char)c;
    }
    return s;
}

void *memcpy(void *dest, const void *src, size_t n) {
    char *d = dest;
    const char *s = src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dest;
}
