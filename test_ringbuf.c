#include <stdio.h>
#include "ringbuf.h"

/* Always evaluated (unlike assert), prints which check failed. */
#define CHECK(cond) do { if (!(cond)) { \
    printf("FAIL line %d: %s\n", __LINE__, #cond); return 1; } } while (0)

int main(void) {
    int storage[4];
    rb_t rb;
    int out;
    rb_init(&rb, storage, 4);

    /* TEST 1: empty buffer (YOU write this one) */
    /* Expect: rb_pop returns -1, and rb_count is 0. */
    CHECK (rb_pop(&rb, &out) == -1);
    CHECK (rb_count(&rb) == 0);
    /* TEST 2: fill to capacity, then overflow */
    for (int v = 1; v <= 4; v++) CHECK(rb_push(&rb, v) == 0);
    CHECK(rb_push(&rb, 5) == -1);
    CHECK(rb_count(&rb) == 4);

    /* TEST 3: wrap-around, order preserved */
    CHECK(rb_pop(&rb, &out) == 0 && out == 1);
    CHECK(rb_pop(&rb, &out) == 0 && out == 2);
    CHECK(rb_push(&rb, 6) == 0);
    CHECK(rb_push(&rb, 7) == 0);
    int expected[] = {3, 4, 6, 7};
    for (int i = 0; i < 4; i++) {
        CHECK(rb_pop(&rb, &out) == 0);
        CHECK(out == expected[i]);
    }

    /* TEST 4: empty again after draining */
    CHECK(rb_pop(&rb, &out) == -1);
    CHECK(rb_count(&rb) == 0);

    printf("all ring buffer tests passed\n");
    return 0;
}