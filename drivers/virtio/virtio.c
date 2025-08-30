#include <virtio.h>
#include <pci.h>
#include <kmalloc.h>
#include <kernel.h>

struct virtio_driver *virtio_drivers[16];
static int num_virtio_drivers = 0;

void virtio_register_driver(struct virtio_driver *driver) {
    if (num_virtio_drivers < 16) {
        virtio_drivers[num_virtio_drivers++] = driver;
    }
}

struct virtio_device *virtio_probe(struct pci_device *pci) {
    if (pci->vendor_id != 0x1AF4) return NULL;

    struct virtio_device *dev = kmalloc(sizeof(struct virtio_device));
    dev->pci = pci;
    dev->features = inl(pci->bar[0] + VIRTIO_REG_DEVICE_FEATURES);
    dev->status = 0;
    outb(pci->bar[0] + VIRTIO_REG_DEVICE_STATUS, VIRTIO_STATUS_ACKNOWLEDGE);

    for (int i = 0; i < num_virtio_drivers; i++) {
        if (virtio_drivers[i]->device_type == pci->device_id) {
            if (virtio_drivers[i]->init(dev) == 0) {
                return dev;
            }
        }
    }
    kfree(dev);
    return NULL;
}

struct virtq *virtio_setup_queue(struct virtio_device *dev, uint32_t queue_idx) {
    struct virtq *queue = kmalloc(sizeof(struct virtq));
    queue->desc = page_alloc(1);
    queue->avail = page_alloc(1);
    queue->used = page_alloc(1);
    queue->size = VIRTQ_SIZE;
    outw(dev->pci->bar[0] + VIRTIO_REG_QUEUE_SEL, queue_idx);
    outw(dev->pci->bar[0] + VIRTIO_REG_QUEUE_NUM, VIRTQ_SIZE);
    outl(dev->pci->bar[0] + VIRTIO_REG_QUEUE_DESC, (uint64_t)queue->desc);
    outl(dev->pci->bar[0] + VIRTIO_REG_QUEUE_AVAIL, (uint64_t)queue->avail);
    outl(dev->pci->bar[0] + VIRTIO_REG_QUEUE_USED, (uint64_t)queue->used);
    return queue;
}
