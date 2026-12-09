#include <linux/limits.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

static void print_usage(const char *prog) {
    fprintf(stderr, "Usage: %s <path-to-file>\n", prog);
}

int main(int argc, char *argv[]) {

    char buf[4096];

    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }

    int file = open(argv[1], O_RDONLY);
    ssize_t rsize;
    while ((rsize = read(file, buf, sizeof(buf))) > 0) {
        write(1, buf, rsize);
    }
    close(file);

    return 0;
}
