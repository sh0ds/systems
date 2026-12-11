#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    int                in_word = 0, fd = 0;
    unsigned long long bytes = 0, words = 0, lines = 0;
    char               buf[131072];
    ssize_t            rsize;

    if (argc == 1) {
        fd = 0;
    } else {
        if ((fd = open(argv[1], O_RDONLY)) == -1) {
            fprintf(stderr, "mywc: %s: %s\n", argv[1], strerror(errno));
            return 1;
        }
    }

    while ((rsize = read(fd, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < rsize; i++) {
            if (buf[i] == '\n') {
                lines++;
            }
            if (isspace((unsigned char)buf[i])) {
                in_word = 0;
            } else if (isprint((unsigned char)buf[i])) {
                if (in_word == 0) {
                    words++;
                    in_word = 1;
                }
            }
        }
        bytes += rsize;
    }
    close(fd);

    char              *counted;
    int                width = 1;
    unsigned long long bd = bytes;
    if (argc == 1) {
        counted = "stdin";
        width = 7;
    } else {
        counted = argv[1];
        while (bd >= 10) {
            bd /= 10;
            width++;
        }
    }
    printf("%*llu %*llu %*llu %s\n", width, lines, width, words, width, bytes, counted);
    return 0;
}
