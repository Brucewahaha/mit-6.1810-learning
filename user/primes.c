#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void is_prime(int p[2]) 
{
    close(p[1]);

    int first = 0;
    int tag = read(p[0], &first, 4);
    if (!tag) {
        close(p[0]);
        exit(0);
    }
    printf("prime %d\n", first);

    int pip[2];
    pipe(pip);

    int pid = fork();
    if (pid > 0) {
        int num = 0;
        while (read(p[0], &num, 4)) {
            if (num % first) write(pip[1], &num, 4);
        }
        close(pip[1]);
        // close(pip[0]);
        wait(0);
        // printf("the %d process is done\n", first);
    } else {
        is_prime(pip); 
    }    
    // exit(0);
    return;
}


int main(int argc, char* argv[]) 
{
    int pip[2];
    pipe(pip);


    int i = 2;
    for (i = 2; i <= 35; i++) {
        write(pip[1], &i, 4);
    }//write函数从&i地址开始，读取4byte的值(内容)。
    is_prime(pip);
    
    
    close(pip[0]);
    close(pip[1]);
    exit(0);
}