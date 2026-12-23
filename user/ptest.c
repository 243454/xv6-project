#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
busywork(int iters)
{
  volatile int x = 0;
  for (int i = 0; i < iters; i++) {
    for (int j = 0; j < 1000000; j++) {
      x += j;
    }
  }
}

void
print_msg(const char *prefix, int a, const char *mid, int b, const char *suffix)
{
  char buf[128];
  int i = 0;

  while (*prefix && i < 120)
    buf[i++] = *prefix++;

  // convert int a
  char tmp[16];
  int t = 0;
  if (a == 0) {
    tmp[t++] = '0';
  } else {
    if (a < 0) {
      buf[i++] = '-';
      a = -a;
    }
    while (a > 0) {
      tmp[t++] = '0' + (a % 10);
      a /= 10;
    }
    while (t > 0)
      buf[i++] = tmp[--t];
  }

  while (*mid && i < 120)
    buf[i++] = *mid++;

  // convert int b (pass -999 to skip second int)
  if (b != -999) {
    t = 0;
    if (b == 0) {
      tmp[t++] = '0';
    } else {
      if (b < 0) {
        buf[i++] = '-';
        b = -b;
      }
      while (b > 0) {
        tmp[t++] = '0' + (b % 10);
        b /= 10;
      }
      while (t > 0)
        buf[i++] = tmp[--t];
    }
  }

  while (*suffix && i < 126)
    buf[i++] = *suffix++;
  buf[i++] = '\n';

  write(1, buf, i);
}

int
main(int argc, char *argv[])
{
  int priorities[] = {18, 12, 6, 1}; // lower number = higher priority
  int n = 4;

  printf("Starting priority test (lower number = higher priority)...\n");

  for (int i = 0; i < n; i++) {
    int pid = fork();
    if (pid == 0) {
      setpriority(getpid(), priorities[i]);
      print_msg("Child pid=", getpid(), " started with priority=", priorities[i], "");
      busywork(25);
      print_msg("Child pid=", getpid(), " (prio ", priorities[i], ") FINISHED");
      exit(0);
    }
  }

  print_msg("Invalid prio check (expect -1): ", setpriority(getpid(), 99), "", -999, "");
  print_msg("Invalid pid check (expect -1): ", setpriority(99999, 5), "", -999, "");

  for (int i = 0; i < n; i++) {
    wait(0);
  }
  printf("Priority test complete.\n");
  exit(0);
}