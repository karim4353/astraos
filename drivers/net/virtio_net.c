#include <virtio.h>
#include <net.h>
#include <kmalloc.h>
#include <kernel.h>

struct virtio_net {
    struct virtio_device *dev;
    struct virtq *rx_queue;
    struct virtq *tx_queue;
};

static int virtio_net_init(struct virtio_device *dev) {
    struct virtio_net *net = kmalloc(sizeof(struct virtio_net));
    if (!net) return -1;

    net->dev = dev;
    net->rx_queue = virtio_setup_queue(dev, 0);
    net->tx_queue = virtio_setup_queue(dev, 1);
    if (!net->rx_queue || !net->tx_queue) {
        kfree(net);
        return -1;
    }

    // Negotiate features
    uint32_t features = virtio_read_features(dev);
    features &= ~(1 << VIRTIO_NET_F_CSUM); // Disable checksum offload
    virtio_write_features(dev, features);

    // Initialize queues
    virtio_queue_init(net->rx_queue);
    virtio_queue_init(net->tx_queue);

    // Register network device
    net_register_device(net);
    return 0;
}

static int virtio_net_send(struct virtio_net *net, void *data, size_t len) {
    struct virtq_desc *desc = virtio_alloc_desc(net->tx_queue);
    if (!desc) return -1;

    desc->addr = (uint64_t)data;
    desc->len = len;
    desc->flags = VIRTQ_DESC_F_WRITE;
    virtio_queue_add(net->tx_queue, desc);
    virtio_notify(net->dev, net->tx_queue);
    return len;
}

static struct net_ops virtio_net_ops = {
    .send = virtio_net_send,
};

struct virtio_driver virtio_net_driver = {
    .device_type = VIRTIO_ID_NET,
    .init = virtio_net_init,
};
