#include <kmalloc.h>
#include <kernel.h>

int test_kmalloc(void) {
    void *ptr1 = kmalloc(32);
    if (!ptr1) {
        kprintf("test_kmalloc: Failed to allocate 32 bytes\n");
        return 1;
    }

    void *ptr2 = kmalloc(64);
    if (!ptr2) {
        kprintf("test_kmalloc: Failed to allocate 64 bytes\n");
        kfree(ptr1);
        return 1;
    }

    kfree(ptr1);
    kfree(ptr2);

    // Test reallocation
    ptr1 = kmalloc(32);
    if (!ptr1) {
        kprintf("test_kmalloc: Failed to reallocate 32 bytes\n");
        return 1;
    }
    kfree(ptr1);

    kprintf("test_kmalloc: All tests passed\n");
    return 0;
}
