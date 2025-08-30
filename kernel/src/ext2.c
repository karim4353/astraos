#include <vfs.h>
#include <block.h>
#include <kmalloc.h>
#include <kernel.h>

#define EXT2_SUPERBLOCK_OFFSET 1024
#define EXT2_MAGIC 0xEF53

struct ext2_superblock {
    uint32_t inodes_count;
    uint32_t blocks_count;
    uint32_t block_size;
    uint16_t magic;
    // Other fields omitted for brevity
};

struct ext2_inode {
    uint16_t mode;
    uint32_t size;
    uint32_t blocks;
    uint32_t block[15];
};

static int ext2_read(struct inode *inode, size_t offset, void *buf, size_t count) {
    struct ext2_inode *ei = inode->priv_data;
    if (offset >= ei->size) return 0;

    struct block_device *dev = inode->priv_data; // Simplified
    size_t block_size = 1024; // From superblock
    size_t block_idx = offset / block_size;
    size_t block_offset = offset % block_size;
    size_t to_read = ei->size - offset < count ? ei->size - offset : count;

    char *tmp = kmalloc(block_size);
    if (!tmp) return -1;

    block_read(dev, ei->block[block_idx], tmp, 1);
    memcpy(buf, tmp + block_offset, to_read);
    kfree(tmp);
    return to_read;
}

static struct file_ops ext2_ops = {
    .read = ext2_read,
    .write = NULL, // Read-only for simplicity
};

struct inode *ext2_mount(const char *path) {
    struct block_device *dev = block_devs[0]; // First block device
    if (!dev) return NULL;

    struct ext2_superblock sb;
    block_read(dev, EXT2_SUPERBLOCK_OFFSET / dev->sector_size, &sb, sizeof(sb) / dev->sector_size);
    if (sb.magic != EXT2_MAGIC) return NULL;

    struct inode *inode = kmalloc(sizeof(struct inode));
    if (!inode) return NULL;

    inode->ops = &ext2_ops;
    inode->priv_data = kmalloc(sizeof(struct ext2_inode));
    // Simplified: assume inode 2 (root)
    block_read(dev, sb.inodes_count / dev->sector_size, inode->priv_data, sizeof(struct ext2_inode) / dev->sector_size);
    return inode;
}

static struct file_system ext2 = {
    .name = "ext2",
    .mount = ext2_mount,
    .ops = &ext2_ops,
};

void ext2_init(void) {
    vfs_register_fs(&ext2);
}
