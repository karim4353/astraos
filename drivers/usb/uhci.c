#include <pci.h>
#include <kmalloc.h>
#include <kernel.h>

#define UHCI_BASE 0xC000
#define UHCI_FRAME_LIST 0x04

struct uhci_controller {
    struct pci_device *pci;
    uint16_t io_base;
    void *frame_list;
};

static void uhci_reset(struct uhci_controller *uhci) {
    outw(uhci->io_base + 0x00, 0x0040); // Global reset
    for (volatile int i = 0; i < 100000; i++); // Delay
}

static int uhci_init(struct pci_device *pci) {
    if (pci->vendor_id != 0x8086) return -1; // Intel vendor
    struct uhci_controller *uhci = kmalloc(sizeof(struct uhci_controller));
    if (!uhci) return -1;

    uhci->pci = pci;
    uhci->io_base = pci->bar[4] & 0xFFFC; // I/O BAR
    uhci->frame_list = page_alloc(1);
    if (!uhci->frame_list) {
        kfree(uhci);
        return -1;
    }

    uhci_reset(uhci);
    outl(uhci->io_base + UHCI_FRAME_LIST, (uint64_t)uhci->frame_list);
    outw(uhci->io_base + 0x00, 0x0001); // Start controller
    return 0;
}

void uhci_probe(void) {
    for (int i = 0; i < num_pci_devs; i++) {
        if (pci_devs[i]->vendor_id == 0x8086 && pci_devs[i]->device_id == 0x7020) {
            uhci_init(pci_devs[i]);
        }
    }
}
