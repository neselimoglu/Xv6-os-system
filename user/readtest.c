#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if(argc > 1){   
        printf("After exec readcount: %d\n", (int)getreadcount());
        exit(0);
    }

    printf("Starting readcount: %d\n", (int)getreadcount());

    int fd = open("README", O_RDONLY);
    char buf[100];
    int n = read(fd, buf, sizeof(buf));
    close(fd);

    printf("%d bytes read. New readcount: %d\n", n, (int)getreadcount());

    if(fork() == 0){
        printf("Child readcount: %d\n", (int)getreadcount());  
        exit(0);
    }
    wait(0);

    char *args[] = { "readtest", "x", 0 };
    exec("readtest", args);   
    exit(1);
}