#ifndef RINGBUF_H
#define RINGBUF_H

#include <stddef.h>

typedef struct {
    int    *data;      /* caller-provided storage */
    size_t  capacity;  /* number of slots */
    size_t  head;      /* index of the next pop */
    size_t  count;     /* items currently stored */
} rb_t;

void   rb_init(rb_t *rb, int *storage, size_t capacity);
int    rb_push(rb_t *rb, int value);  /* 0 ok, -1 if full */
int    rb_pop(rb_t *rb, int *out);    /* 0 ok, -1 if empty */
size_t rb_count(const rb_t *rb);

#endif