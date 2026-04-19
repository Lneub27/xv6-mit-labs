#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  int ppid;
  int cpid;
  int p1[2];
  int p2[2];
  char buf;
  int n;

  pipe(p1);
  pipe(p2);
  ppid = getpid();
  if (fork() == 0) {
    cpid = getpid();
    n = read(p1[0], &buf, 1);
    if (n == 1) {
      printf("%d: recieved ping\n", cpid);
      write(p2[1], &buf, 1);
      close(p2[1]);
      exit(0);
    }
    exit(1);
  } else {
    write(p1[1], &buf, 1);
    close(p1[1]);
    n = read(p2[0], &buf, 1);
    if (n == 1) {
      printf("%d: recieved pong\n", ppid);
      wait(0);
      exit(0);
    }
  }
}

