#include "ring_buffer.h"

void rb_init(ring_buffer_t *rb, uint8_t *storage, size_t capacity)
{
    if (rb == NULL) {
        return;
    }
    rb->buf = storage;
    rb->capacity = (storage != NULL) ? capacity : 0u;
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
}

void rb_reset(ring_buffer_t *rb)
{
    if (rb == NULL) {
        return;
    }
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
}

size_t rb_count(const ring_buffer_t *rb)
{
    return (rb != NULL) ? rb->count : 0u;
}

size_t rb_free(const ring_buffer_t *rb)
{
    if (rb == NULL) {
        return 0u;
    }
    return rb->capacity - rb->count;
}

size_t rb_write(ring_buffer_t *rb, const uint8_t *data, size_t len)
{
    size_t written = 0u;

    if (rb == NULL || data == NULL || rb->capacity == 0u) {
        return 0u;
    }

    while (written < len && rb->count < rb->capacity) {
        rb->buf[rb->head] = data[written];
        rb->head = (rb->head + 1u) % rb->capacity;
        rb->count++;
        written++;
    }
    return written;
}

size_t rb_read(ring_buffer_t *rb, uint8_t *data, size_t len)
{
    size_t read = 0u;

    if (rb == NULL || data == NULL) {
        return 0u;
    }

    while (read < len && rb->count > 0u) {
        data[read] = rb->buf[rb->tail];
        rb->tail = (rb->tail + 1u) % rb->capacity;
        rb->count--;
        read++;
    }
    return read;
}
