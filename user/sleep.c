#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"



int main(int argc, char *argv[])
{
    int i;
    if (argc < 2) {
        fprintf(2, "Usage: sleep <number>\n");
        exit(1);
    } else {
        for (i = 1; i < argc; i++) {
            sleep(atoi(argv[i]));
        }
    }
    exit(0);
    
}