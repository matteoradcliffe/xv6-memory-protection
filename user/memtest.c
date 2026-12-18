
#include "kernel/types.h"
#include "user/user.h"

int main(void)
{
    int stack_var = 10;
    int *heap_var = malloc(sizeof(int));

    if (heap_var == 0) {
        printf("malloc failed\n");
        exit(1);
    }

    *heap_var = 20;

    printf("Stack address: %p\n", &stack_var);
    printf("Heap address: %p\n", heap_var);

    volatile int *nullptr = (volatile int *)0;

    printf("Reading null pointer...\n");
    printf("Value: %d\n", *nullptr);

    printf("Writing null pointer...\n");
    *nullptr = 5;

    exit(0);
}
