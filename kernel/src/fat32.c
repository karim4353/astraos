#include <vfs.h>
#include <block.h>
#include <kmalloc.h>
#include <kernel.h>

#define FAT32_BOOT_SECTOR 0
#define FAT32_SIGNATURE 0xAA55

struct fat32_boot {
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t fat_count;
    uint32_t total_sectors;
    uint32_t fat_size;
    uint16_t signature;
};

struct fat32_inode {
    uint32_t first_cluster;
    uint32_t size;
};

static int fat32_read(struct inode *inode, size_t offset, void *buf, size_t count) {
    struct fat32_inode *fi = inode->priv_data;
    if (offset >= fi->size) return 0;

    struct block_device *dev = inode->priv_data; // Simplified
    size_t sector_size = 512; // From boot sector
    size_t cluster = fi->first_cluster;
    size_t cluster_size = sector_size; // Simplified
    size_t cluster_idx = offset / cluster_size;
    size_t to_read = fi->size - offset < count ? fi->size - offset : count;

    char *tmp = kmalloc(cluster_size);
    if (!tmp) return -1;

    block_read(dev, cluster + cluster_idx, tmp, 1);
    memcpy(buf, tmp, to_read);
    kfree(tmp);
    return to_read;
}

static struct file_ops fat32_ops = {
    .read = fat32_read,
    .write = NULL, // Read-only for simplicity
};

struct inode *fat32_mount(const char *path) {
    struct block_device *dev = block_devs[0]; // First block device
    if (!dev) return NULL;

    struct fat32_boot boot;
    block_read(dev, FAT32_BOOT_SECTOR, &boot, sizeof(boot) / dev->sector_size);
    if (boot.signature != FAT32_SIGNATURE) return NULL;

    struct inode *inode = kmalloc(sizeof(struct inode));
    if (!inode) return NULL;

    inode->ops = &fat32_ops;
    inode->priv_data = kmalloc(sizeof(struct fat32_inode));
    // Simplified: assume root directory
    ((struct fat32_inode *)inode->priv_data)->first_cluster = boot.reserved_sectors;
    ((struct fat32_inode *)inode->priv_data)->size = 0; // Dynamic
    return inode;
}

static struct file_system fat32 = {
    .name = "fat32",
    .mount = fat32_mount,
    .ops = &fat32_ops,
};

void fat32_init(void) {
    vfs_register_fs(&fat32);
}
