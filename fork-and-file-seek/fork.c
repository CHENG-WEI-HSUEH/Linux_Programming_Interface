#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>
#include <sys/types.h>
#include <sys/wait.h>

const int CHILD_STOP = 50;
const int PAREN_STOP = 10;

int Replicate() {
  static atomic_int proc_num = 0;
  ++proc_num;
  return proc_num;
}
int ChildProc(const int child_intervel) {
  if(Replicate() < 2) {
    fork();
  }
  
  atomic_int count = 0;
  while(count < CHILD_STOP) {
    printf("Child counts %d \n", ++count);
    sleep(child_intervel);
  }
  return 0;
}

int ParentProc(const int parent_interval) {
atomic_int count = 0;
  while(count < PAREN_STOP) {
    printf("Parent count %d \n", ++count);
    sleep(parent_interval);
  }
  
  printf("Parent finished counting. Waiting for child...\n");
  wait(NULL); 
          
  printf("Child finished. Parent exiting now.\n");
  return 0;
}

int ExecProc(const pid_t pid, const int child_intervel, const int parent_interval) {
  switch(pid) {
    case -1:
      printf("ExecProc forks failed!! \n");
      return -1;
    // Child
    case 0:
      return ChildProc(child_intervel);
    // Parent
    default:
      return ParentProc(parent_interval);
  }
}
int main(int argc, char* argv[]) {
  return ExecProc(fork(), atoi(argv[1]), atoi(argv[2]));
}
