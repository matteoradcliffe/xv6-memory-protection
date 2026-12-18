
#include "kernel/types.h"
#include "user/user.h"

void
recurse(int depth)
{
    volatile char data[1024];

    data[0] = depth;
    data[1023] = depth;

    if (depth > 0)
        recurse(depth - 1);

    // Access it again so recursion isn't optimized away.
    if (data[0] != depth)
        printf("Stack error\n");
}

int
main(int argc, char *argv[])
{
    int depth = 6;

    if (argc > 1)
        depth = atoi(argv[1]);

    printf("Testing recursion depth %d\n", depth);

    recurse(depth);

    printf("Stack test finished!\n");
    exit(0);
}
