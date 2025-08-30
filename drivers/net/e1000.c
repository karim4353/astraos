#include <net.h>
#include <pci.h>
#include <kmalloc.h>
#include <kernel.h>

#define E1000_REG_CTRL 0x0000
#define E1000_REG_RDBAL 0x2800
#define E1000_REG_TDBAL 0x3800

struct e1000_device {
    struct net_device base;
    struct pci_device *pci;
    void *mmio;
};

static int e1000_send(struct net_device *dev, void *data, size_t len) {
    struct e1000_device *e1000 = (struct e1000_device *)dev;
    // Simplified: write to transmit descriptor
    uint32_t *tdbal = e1000->mmio + E1000_REG_TDBAL;
    *(uint64_t *)tdbal = (uint64_t)data;
    *(uint32_t *)(tdbal + 8) = len;
    outl(e1000->pci->bar[0] + E1000_REG_CTRL, 0x1); // Trigger TX
    return len;
}

static struct net_ops e1000_ops = {
    .send = e1000_send,
};

void e1000_init(struct pci_device *pci) {
    if (pci->vendor_id != 0x8086) return; // Intel vendor ID
    struct e1000_device *e1000 = kmalloc(sizeof(struct e1000_device));
    e1000->base.ops = &e1000_ops;
    e1000->pci = pci;
    e1000->mmio = (void *)pci->bar[0];
    outl(pci->bar[0] + E1000_REG_CTRL, 0x0); // Reset device
    net_register_device(&e1000->base);
}
