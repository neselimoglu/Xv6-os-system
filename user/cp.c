#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

int
main(int argc, char *argv[])
{
    int fd_src;
    int fd_dst;
    int n;

    if (argc != 3) {
        fprintf(2, "Usage: cp source destination\n");
        exit(1);
    }

    if ((fd_src = open(argv[1], O_RDONLY)) < 0) {
        fprintf(2, "cp: cannot open %s\n", argv[1]);
        exit(1);
    }

    if ((fd_dst = open(argv[2], O_CREATE | O_WRONLY | O_TRUNC)) < 0) {
        fprintf(2, "cp: cannot create %s\n", argv[2]);
        close(fd_src);
        exit(1);
    }

    while ((n = read(fd_src, buf, sizeof(buf))) > 0) {
        int written = 0;
        while (written < n) {
            int w = write(fd_dst, buf + written, n - written);

            if (w < 0) {
                fprintf(2, "cp: write error\n");
                close(fd_src);
                close(fd_dst);
                exit(1);
            }

            written += w;
        }
    }

    if (n < 0) {
        fprintf(2, "cp: read error\n");
        close(fd_src);
        close(fd_dst);
        exit(1);
    }

    close(fd_src);
    close(fd_dst);
    exit(0);
}
