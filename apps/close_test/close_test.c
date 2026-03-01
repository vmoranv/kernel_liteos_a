#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    int fd = open("lengqinjie.txt", O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        printf("open failed\n");
        return -1;
    }

    printf("fd is %d\n", fd);
    write(fd, "hello world", strlen("hello world"));
    lengqinjie_close(fd);
    return 0;
}
