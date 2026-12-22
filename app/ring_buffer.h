#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ring_buffer_t;

void rb_init(ring_buffer_t *rb, uint8_t *storage, size_t capacity);
bool rb_push(ring_buffer_t *rb, uint8_t byte);
bool rb_pop(ring_buffer_t *rb, uint8_t *byte);
size_t rb_available(const ring_buffer_t *rb);
void rb_reset(ring_buffer_t *rb);

#endif
