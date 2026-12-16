#include "ring_buffer.h"
#include "std/memory.h"

void cring_init(CRingBuffer* rb, void* storage, uint64_t capacity, uint64_t elem_size) {
    rb->buffer = storage;
    rb->capacity = capacity;
    rb->element_size = elem_size;
    rb->head = rb->tail = 0;
    rb->full = 0;
}

uint64_t cring_capacity(const CRingBuffer* rb) {
    return rb->capacity;
}

int32_t cring_push(CRingBuffer* rb, const void* item) {
    if (!item) return 0;
    void* slot = cring_push_slot(rb);
    if (!slot) return 0;
    memcpy(slot, item, rb->element_size);
    return 1;
}

int32_t cring_pop(CRingBuffer* rb, void* out) {
    if (!out) return 0;
    void* src = cring_front(rb);
    if (!src) return 0;
    memcpy(out, src, rb->element_size);
    return cring_drop(rb);
}

uint64_t cring_push_buf(CRingBuffer* rb, const void* src, uint64_t count) {
    if (!rb || !rb->buffer || !rb->element_size || !src || !count) return 0;
    uint64_t avail = rb->capacity - cring_size(rb);
    if (count > avail) count = avail; 
    if (!count) return 0;

    uint64_t width = rb->element_size;
    uint64_t first = rb->capacity - rb->head;
    if (first > count) first = count;
    uint8_t* buf = (uint8_t*)rb->buffer;
    memcpy(buf + rb->head * width, src, first * width);
    if (count > first) memcpy(buf, (const uint8_t*)src + first*width, (count - first) * width);

    rb->head = count + rb->head;
    if (rb->head >= rb->capacity) rb->head -= rb->capacity;
    rb->full = rb->head == rb->tail;
    return count;
}

uint64_t cring_copyout(const CRingBuffer* rb, uint64_t index, void* dst, uint64_t count) {
    uint64_t size = cring_size(rb);
    if (index >= size || !dst || !count || !rb->element_size) return 0;
    if (count > size - index) count = size - index;
    uint64_t pos = rb->tail + index;
    if (pos >= rb->capacity) pos -= rb->capacity;

    uint64_t width = rb->element_size;
    uint64_t first = rb->capacity - pos;
    if (first > count) first = count;

    const uint8_t* buf = (const uint8_t*)rb->buffer;
    memcpy(dst, buf + pos * width, first * width);
    if (count > first) memcpy((uint8_t*)dst + first * width, buf, (count - first) * width);
    return count;
}

int32_t cring_is_empty(const CRingBuffer* rb) {
    return (!rb || (!rb->full && rb->head == rb->tail));
}

int32_t cring_is_full(const CRingBuffer* rb) {
    return rb && rb->full;
}

void cring_clear(CRingBuffer* rb) {
    if (!rb) return;
    rb->head = rb->tail = 0;
    rb->full = 0;
}

int32_t cring_remove(CRingBuffer* rb, uint64_t index, void* out) {
    uint64_t size = cring_size(rb);
    if (index >= size) return 0;
    uint64_t pos = rb->tail + index;
    if (pos >= rb->capacity) pos -= rb->capacity;
    uint8_t* buf = (uint8_t*)rb->buffer;
    uint64_t width = rb->element_size;
    if (out) memcpy(out, buf + pos * width, width); 
    uint64_t remaining = size - index - 1;
    if (index <= remaining) {
        uint64_t first = pos < index ? pos : index;
        if (first) memmove(buf + (pos - first + 1) * width, buf + (pos - first) * width, first * width);
        index = index - first;
        if (index) {
            memcpy(buf, buf + (rb->capacity - 1) * width, width);
            index--;    
            if (index) memmove(buf + (rb->capacity - index) * width, buf + (rb->capacity - index-1) * width, index * width);
        }
        return cring_drop(rb);
    }

    uint64_t first = rb->capacity - pos - 1;
    if (first > remaining) first = remaining;
    if (first) memmove(buf + pos * width, buf + (pos + 1) * width, first * width);
    remaining -= first;
    if (remaining) { 
        memcpy(buf + (rb->capacity-1) * width, buf, width);
        remaining--;
        if (remaining) memmove(buf, buf + width, remaining * width);
    }
    if (rb->head) rb->head = rb->head-1;
    else rb->head = rb->capacity - 1;
    rb->full = 0;
    return 1;
}
