#include "ring_buffer.h"

void rb_init(ring_buffer_t *rb, uint8_t *storage, size_t capacity) {
    rb->buffer = storage;
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

bool rb_push(ring_buffer_t *rb, uint8_t byte) {
    if (rb->count >= rb->capacity) {
        return false;
    }
    rb->buffer[rb->head] = byte;
    rb->head = (rb->head + 1U) % rb->capacity;
    rb->count++;
    return true;
}

bool rb_pop(ring_buffer_t *rb, uint8_t *byte) {
    if (rb->count == 0U) {
        return false;
    }
    *byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1U) % rb->capacity;
    rb->count--;
    return true;
}

size_t rb_available(const ring_buffer_t *rb) {
    return rb->count;
}

void rb_reset(ring_buffer_t *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}
