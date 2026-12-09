//#include <stdio.h>
#include <unistd.h>


int main() {
    //printf("Hello\n");

    char *msg = "Hello\n";

    write(1,msg,7);
    return 0;
}
