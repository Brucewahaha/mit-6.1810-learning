#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int main(int argc, char *argv[]) 
{
    int ptc[2], ctp[2];
    pipe(ptc); pipe(ctp);
    char buf = 'a';
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "pingpong: fork failed\n");
        exit(1);
    }

    if (pid == 0) {

        close(ptc[1]);
        close(ctp[0]);
        read(ptc[0], &buf, sizeof(buf));

        printf("%d: received ping\n", getpid());

        write(ctp[1], &buf, 1);
        close(ptc[0]);
        close(ctp[1]);


    } else {
        close(ptc[0]);
        close(ctp[1]);

        write(ptc[1], &buf, 1);

        read(ctp[0], &buf, sizeof(buf));
        printf("%d: received pong\n", getpid());

        close(ctp[0]);
        close(ptc[1]);

    }
    exit(0);
}