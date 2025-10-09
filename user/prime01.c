#include "kernel/types.h"
#include "user/user.h"

#define rd 0
#define wr 1
// int isprime(int a)
// {
//     if (a == 2 || a == 1)
//         return 1;
//     for (int i = 2; i < a; ++i)
//     {
//         if (a / i == 0)
//             return -1;
//     }
//     return 1;
// }

void isprimeandfork(int *p)
{
    int num;
    int flag=1;
    int first;
    int pi[2];
    pipe(pi);
    if(fork()==0)
    {
        close(pi[wr]);
        isprimeandfork(pi);
        close(pi[rd]);
    }
    else
    {
        close(pi[rd]);
        while(read(p[rd],&num,sizeof(num))>0)
        {
            if(flag)
            {
            first=num;
            printf("%d:%d\n",getpid(),num);
            flag=0;
            }
        
            if(num%first!=0)
            {
                write(pi[wr],&num,sizeof(num));
            }
        }
        close(pi[wr]);
        wait(0);
    }
}

int main()
{
    int p[2];
    pipe(p);

    
    if(fork()==0)
    {
        close(p[wr]);
        isprimeandfork(p);
        close(p[rd]);
        exit(0);
    }
    else
    {
        close(p[rd]);
        for(int i=2;i<=35;++i)
        {
            write(p[wr],&i,sizeof(i));
        }
        close(p[wr]);
        wait(0);
    }
    exit(0);
}