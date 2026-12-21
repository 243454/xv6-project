struct procinfo {
  int pid, ppid, state, priority;
  uint ctime, rtime, nsched;
  uint64 sz;
  char name[16];
};
