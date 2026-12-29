#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ring_buffer.h"

static void test_basic(void)
{
    uint8_t storage[8];
    ring_buffer_t rb;
    uint8_t out[8];

    rb_init(&rb, storage, sizeof(storage));
    assert(rb_count(&rb) == 0u);
    assert(rb_free(&rb) == 8u);

    assert(rb_write(&rb, (const uint8_t *)"abc", 3u) == 3u);
    assert(rb_count(&rb) == 3u);

    memset(out, 0, sizeof(out));
    assert(rb_read(&rb, out, sizeof(out)) == 3u);
    assert(memcmp(out, "abc", 3u) == 0);
    assert(rb_count(&rb) == 0u);
}

static void test_overflow(void)
{
    uint8_t storage[4];
    ring_buffer_t rb;
    uint8_t out[8];

    rb_init(&rb, storage, sizeof(storage));
    /* 写满后多余数据被丢弃，函数返回实际写入量 */
    assert(rb_write(&rb, (const uint8_t *)"0123456", 7u) == 4u);
    assert(rb_free(&rb) == 0u);
    assert(rb_write(&rb, (const uint8_t *)"x", 1u) == 0u);

    memset(out, 0, sizeof(out));
    assert(rb_read(&rb, out, sizeof(out)) == 4u);
    assert(memcmp(out, "0123", 4u) == 0);
}

static void test_wrap(void)
{
    uint8_t storage[4];
    ring_buffer_t rb;
    uint8_t out[4];

    rb_init(&rb, storage, sizeof(storage));
    assert(rb_write(&rb, (const uint8_t *)"ab", 2u) == 2u);
    assert(rb_read(&rb, out, 2u) == 2u);
    assert(rb_write(&rb, (const uint8_t *)"cdef", 4u) == 4u);
    memset(out, 0, sizeof(out));
    assert(rb_read(&rb, out, 4u) == 4u);
    assert(memcmp(out, "cdef", 4u) == 0);
}

static void test_reset(void)
{
    uint8_t storage[4];
    ring_buffer_t rb;

    rb_init(&rb, storage, sizeof(storage));
    (void)rb_write(&rb, (const uint8_t *)"ab", 2u);
    rb_reset(&rb);
    assert(rb_count(&rb) == 0u);
    assert(rb_free(&rb) == 4u);
}

int main(void)
{
    test_basic();
    test_overflow();
    test_wrap();
    test_reset();
    printf("all ring_buffer tests passed\n");
    return 0;
}
