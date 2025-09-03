#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"
// #include <stddef.h>

void xargs(char* argv[], int n)
{
    char* command = argv[0];

    // char buf[512];
    
    char* new_argv[MAXARG];
    // new_argv[0] = command;

    int cur = 0;
    for (int i = 0; i <= n; i++) {
        if (i >= MAXARG) {
            fprintf(2, "xargs: too many arguments up front\n");
            exit(1);
        }
        new_argv[cur++] = argv[i];
    }
    new_argv[n + 1] = 0;
    new_argv[n] = malloc(512);//putting the new line into the new_argv[n]
    while (gets(new_argv[n], 512)) {//read line by line
        if (new_argv[n][0] == 0) break;
        if (new_argv[n][strlen(new_argv[n]) - 1] == '\n')//when the last character is \n, changing it to the \0.
            new_argv[n][strlen(new_argv[n]) - 1] = 0;
        int pid = fork();

        if (pid == 0) {
            exec(command, new_argv);
        } else if (pid > 0) {
            wait(0);
        } else {
            fprintf(2, "xargs: fork failed\n");
            exit(1);
        }
    }
    exit(0);
    

}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(2, "Usage: xargs <command>\n");
        exit(1);
    }

    xargs(&argv[1], argc - 1);
    exit(0);
}