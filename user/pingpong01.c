#include "kernel/types.h"
#include "user/user.h"

int main()
{
    int p[2];
    pipe(p);
    int pid=fork();
    if(pid==0)
    {
        close(p[0]);
        write(p[1],"abc",sizeof("abc"));
        printf("%d:ping",getpid());
    }
    else 
    {
        char buf[64];
        close(p[1]);
        read(p[0],buf,sizeof(buf));
        printf("%d:pong %s",getpid(),buf);
    }
    exit(0);
}