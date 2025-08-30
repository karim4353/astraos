#include <virtio.h>
#include <kmalloc.h>

void virtio_queue_init(struct virtq *queue) {
    for (int i = 0; i < queue->size; i++) {
        queue->desc[i].flags = 0;
        queue->desc[i].next = 0;
    }
    queue->avail->idx = 0;
    queue->used->idx = 0;
}

struct virtq_desc *virtio_alloc_desc(struct virtq *queue) {
    for (int i = 0; i < queue->size; i++) {
        if (!(queue->desc[i].flags & VIRTQ_DESC_F_USED)) {
            queue->desc[i].flags |= VIRTQ_DESC_F_USED;
            return &queue->desc[i];
        }
    }
    return NULL;
}

void virtio_queue_add(struct virtq *queue, struct virtq_desc *desc) {
    uint16_t idx = queue->avail->idx;
    queue->avail->ring[idx % queue->size] = desc - queue->desc;
    queue->avail->idx++;
}
