 --- file: drivers/pci/pci.c ---
#include <pci.h>
#include <kmalloc.h>
#include <kernel.h>

struct pci_device {
    uint16_t vendor_id;
    uint16_t device_id;
    uint8_t bus;
    uint8_t slot;
    uint8_t func;
    uint32_t bar[6];
};

static struct pci_device *pci_devs[32];
static int num_pci_devs = 0;

static uint32_t pci_read_config(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    uint32_t addr = (1 << 31) | (bus << 16) | (slot << 11) | (func << 8) | (offset & 0xFC);
    outl(0xCF8, addr);
    return inl(0xCFC);
}

void pci_init(void) {
    for (uint8_t bus = 0; bus < 256; bus++) {
        for (uint8_t slot = 0; slot < 32; slot++) {
            for (uint8_t func = 0; func < 8; func++) {
                uint32_t vendor_dev = pci_read_config(bus, slot, func, 0);
                if ((vendor_dev & 0xFFFF) == 0xFFFF) continue;

                struct pci_device *dev = kmalloc(sizeof(struct pci_device));
                dev->vendor_id = vendor_dev & 0xFFFF;
                dev->device_id = vendor_dev >> 16;
                dev->bus = bus;
                dev->slot = slot;
                dev->func = func;
                for (int i = 0; i < 6; i++) {
                    dev->bar[i] = pci_read_config(bus, slot, func, 0x10 + i * 4);
                }
                if (num_pci_devs < 32) {
                    pci_devs[num_pci_devs++] = dev;
                }
            }
        }
    }
}
