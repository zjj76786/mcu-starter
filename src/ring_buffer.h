#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stddef.h>
#include <stdint.h>

/* 固定容量环形缓冲区，调用方提供存储区，无动态内存分配。 */
typedef struct {
    uint8_t *buf;
    size_t capacity;
    size_t head;  /* 下一个写入位置 */
    size_t tail;  /* 下一个读取位置 */
    size_t count; /* 当前已存字节数 */
} ring_buffer_t;

void rb_init(ring_buffer_t *rb, uint8_t *storage, size_t capacity);
void rb_reset(ring_buffer_t *rb);
size_t rb_count(const ring_buffer_t *rb);
size_t rb_free(const ring_buffer_t *rb);
size_t rb_write(ring_buffer_t *rb, const uint8_t *data, size_t len);
size_t rb_read(ring_buffer_t *rb, uint8_t *data, size_t len);

#endif /* RING_BUFFER_H */
