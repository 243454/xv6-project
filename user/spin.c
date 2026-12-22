#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  for(volatile int i = 0; i < 2000000000; i++)
    ;
  exit(0);
}
