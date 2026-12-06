#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
    printf("Starting readcount: %d\n", getreadcount());

    int fd = open("README", O_RDONLY);
    char buf[100];
    int n = read(fd, buf, sizeof(buf));
    close(fd);

    printf("%d bytes read. New readcount: %d\n", n, getreadcount());

    exit(0);
}
