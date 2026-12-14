#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>

#define STACK_SIZE (64 * 1024)

static ucontext_t main_ctx, task_ctx[2];
static char *stacks[2];

static void task(int id) {
    for (int step = 1; step <= 3; step++) {
        printf("task %d, step %d\n", id, step);
        swapcontext(&task_ctx[id], &main_ctx);   /* yield: save me, go back to main */
    }
}

int main(void) {
    for (int i = 0; i < 2; i++) {
        stacks[i] = malloc(STACK_SIZE);
        getcontext(&task_ctx[i]);
        task_ctx[i].uc_stack.ss_sp = stacks[i];
        task_ctx[i].uc_stack.ss_size = STACK_SIZE;
        task_ctx[i].uc_link = &main_ctx;          /* where to go when task() returns */
        makecontext(&task_ctx[i], (void (*)(void))task, 1, i);
    }
    for (int round = 0; round < 4; round++)
        for (int i = 0; i < 2; i++)
            swapcontext(&main_ctx, &task_ctx[i]); /* run task i until it yields */
    printf("all done\n");
    for (int i = 0; i < 2; i++) free(stacks[i]);
    return 0;
}