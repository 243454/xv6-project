#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

static char *states[] = {"unused", "used", "sleep", "runble", "run", "zombie"};

int
main(void)
{
  struct procinfo i;
  printf("PID  PPID STATE  PRIO CTIME RTIME SCHED NAME\n");
  for(int pid = 1; pid < 1000; pid++){
    if(getprocinfo(pid, &i) < 0)
      continue;
    printf("%d    %d    %s  %d    %d     %d     %d     %s\n",
           i.pid, i.ppid, states[i.state], i.priority,
           i.ctime, i.rtime, i.nsched, i.name);
  }
  exit(0);
}
