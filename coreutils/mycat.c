#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

static void copy(int fd) {
    char buf[131072];
    ssize_t rsize;
    while ((rsize = read(fd, buf, sizeof(buf))) > 0) {
        write(1, buf, rsize);
    }
}

int main(int argc, char *argv[]) {
    int file, err = 0;

    if (argc == 1) {
        copy(0);
    } else {
        for (int i = 1; i < argc; i++) {
            if ((file = open(argv[i], O_RDONLY)) == -1) {
                fprintf(stderr, "mycat: %s: %s\n", argv[i], strerror(errno));
                err = 1;
                continue;
            }
            copy(file);
            close(file);
        }
    }
    return err;
}
