#include <block.h>
#include <kmalloc.h>
#include <kernel.h>

struct block_device {
    struct block_ops *ops;
    void *priv_data;
    uint32_t sector_size;
    uint64_t num_sectors;
};

static struct block_device *block_devs[16];
static int num_block_devs = 0;

int block_register(struct block_device *dev) {
    if (num_block_devs >= 16) return -1;
    block_devs[num_block_devs++] = dev;
    return 0;
}

int block_read(struct block_device *dev, uint64_t sector, void *buf, size_t count) {
    if (!dev || !dev->ops || !dev->ops->read) return -1;
    return dev->ops->read(dev, sector, buf, count);
}

int block_write(struct block_device *dev, uint64_t sector, const void *buf, size_t count) {
    if (!dev || !dev->ops || !dev->ops->write) return -1;
    return dev->ops->write(dev, sector, buf, count);
}
