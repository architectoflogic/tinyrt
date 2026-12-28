# tinyrt: a tiny cooperative runtime in C

Two tasks take turns on their own stacks by yielding (uses `ucontext`, Linux only).

Build: `gcc -Wall -Wextra -g two_tasks.c -o two_tasks`

Run: `./two_tasks`

Expected output: seven lines, `task 0, step 1`, `task 1, step 1`, and so on up to `task 1, step 3`, then `all done`.

Ring buffer test: `gcc -Wall -Wextra -g ringbuf.c test_ringbuf.c -o test_ringbuf && ./test_ringbuf`
