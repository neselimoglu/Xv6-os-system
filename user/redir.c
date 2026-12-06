#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if (argc < 2 || argc > 3) {
        fprintf(2, "Correct Usage: redir output_file [input]\n");
        exit(1);
    }

    int pid = fork();

    if (pid < 0) {
        fprintf(2, "redir: fork failed\n");
        exit(1);
    }

    if (pid == 0) {
        close(1);

        if (open(argv[1], O_CREATE | O_WRONLY | O_TRUNC) < 0) {
            fprintf(2, "redir: cannot open %s\n", argv[1]);
            exit(1);
        }

        char *cat_argv[3];
        cat_argv[0] = "cat";

        if (argc == 3) {
            cat_argv[1] = argv[2];
            cat_argv[2] = 0;
        }
        else {
            cat_argv[1] = 0;
        }

        exec("cat", cat_argv);

        fprintf(2, "redir: exec cat failed\n");
        exit(1);
    }
    else {
        wait(0);
    }

    exit(0);
}
