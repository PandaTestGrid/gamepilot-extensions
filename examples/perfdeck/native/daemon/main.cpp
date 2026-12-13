#include "daemon.h"

#include <unistd.h>
#include <stdlib.h>

void be_daemon()
{
    int pid;
    if ((pid = fork()))
        exit(0);        //是父进程，结束父进程
    else if (pid < 0)
        exit(1);        //fork失败，退出
    //是第一子进程，后台继续执行
    setsid();           //第一子进程成为新的会话组长和进程组长
    //并与控制终端分离
    if ((pid = fork()))
        exit(0);        //是第一子进程，结束第一子进程
    else if (pid < 0)
        exit(1);        //fork失败，退出
}

int main(int argc, char *argv[]) {
    be_daemon();
    return run();
}
