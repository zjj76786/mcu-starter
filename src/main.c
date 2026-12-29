#include <stdio.h>
#include <string.h>

#include "ring_buffer.h"

int main(void)
{
    uint8_t storage[16];
    ring_buffer_t rb;
    uint8_t out[16];
    const char *msg = "github flow ok";
    size_t n;

    rb_init(&rb, storage, sizeof(storage));
    n = rb_write(&rb, (const uint8_t *)msg, strlen(msg));
    printf("written=%zu count=%zu free=%zu\n", n, rb_count(&rb), rb_free(&rb));

    memset(out, 0, sizeof(out));
    n = rb_read(&rb, out, sizeof(out) - 1u);
    printf("read=%zu text=\"%s\"\n", n, (char *)out);

    return 0;
}
