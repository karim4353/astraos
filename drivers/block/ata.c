#include <block.h>
#include <kmalloc.h>
#include <kernel.h>

#define ATA_BASE 0x1F0
#define ATA_SECTOR_SIZE 512

struct ata_device {
    struct block_device base;
    uint16_t io_base;
};

static int ata_read(struct block_device *dev, uint64_t sector, void *buf, size_t count) {
    struct ata_device *ata = (struct ata_device *)dev;
    outb(ata->io_base + 6, 0xE0 | ((sector >> 24) & 0x0F));
    outb(ata->io_base + 2, count);
    outb(ata->io_base + 3, sector & 0xFF);
    outb(ata->io_base + 4, (sector >> 8) & 0xFF);
    outb(ata->io_base + 5, (sector >> 16) & 0xFF);
    outb(ata->io_base + 7, 0x20); // Read sectors

    while (!(inb(ata->io_base + 7) & 0x08)) {} // Wait for data
    insw(ata->io_base, buf, count * ATA_SECTOR_SIZE / 2);
    return count * ATA_SECTOR_SIZE;
}

static int ata_write(struct block_device *dev, uint64_t sector, const void *buf, size_t count) {
    struct ata_device *ata = (struct ata_device *)dev;
    outb(ata->io_base + 6, 0xE0 | ((sector >> 24) & 0x0F));
    outb(ata->io_base + 2, count);
    outb(ata->io_base + 3, sector & 0xFF);
    outb(ata->io_base + 4, (sector >> 8) & 0xFF);
    outb(ata->io_base + 5, (sector >> 16) & 0xFF);
    outb(ata->io_base + 7, 0x30); // Write sectors

    while (!(inb(ata->io_base + 7) & 0x08)) {} // Wait for data
    outsw(ata->io_base, buf, count * ATA_SECTOR_SIZE / 2);
    return count * ATA_SECTOR_SIZE;
}

static struct block_ops ata_ops = {
    .read = ata_read,
    .write = ata_write,
};

void ata_init(void) {
    struct ata_device *ata = kmalloc(sizeof(struct ata_device));
    ata->base.ops = &ata_ops;
    ata->base.sector_size = ATA_SECTOR_SIZE;
    ata->base.num_sectors = 0; // Detect dynamically
    ata->io_base = ATA_BASE;
    block_register(&ata->base);
}
