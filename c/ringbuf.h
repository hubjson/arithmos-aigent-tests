#ifndef RINGBUF_H
#define RINGBUF_H

#include <stddef.h>
#include <stdint.h>

#define CAPACITY 8

typedef struct {
    uint32_t data[CAPACITY];
    size_t head;   /* next index to write */
    size_t tail;   /* next index to read  */
    size_t count;  /* number of stored items */
} ringbuf;

int rb_push(ringbuf *rb, uint32_t value);
int rb_pop(ringbuf *rb, uint32_t *out);

#endif
