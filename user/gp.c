#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("my pid is %d\n", getpid());
  exit(0);
}
