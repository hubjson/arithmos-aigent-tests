// File: c/ringbuf.c
#include "ringbuf.h"

/* Returns 0 on success, -1 when the buffer is full. */
int rb_push(ringbuf *rb, uint32_t value) {
    if (rb->count >= CAPACITY) {
        return -1;
    }
    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % CAPACITY;
    rb->count++;
    return 0;
}

/* Returns 0 on success, -1 when the buffer is empty. */
int rb_pop(ringbuf *rb, uint32_t *out) {
    if (rb->count == 0) {
        return -1;
    }
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % CAPACITY;
    rb->count--;
    return 0;
}
