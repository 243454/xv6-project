#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct procinfo i;
  int pid = argc > 1 ? atoi(argv[1]) : 0;
  if(getprocinfo(pid, &i) < 0){
    printf("pinfo: no such pid %d\n", pid);
    exit(1);
  }
  printf("pid=%d ppid=%d state=%d prio=%d size=%d name=%s\n",
         i.pid, i.ppid, i.state, i.priority, (int)i.sz, i.name);
  exit(0);
}
