#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid > 0) {
        printf("I am the parent, PID: %d (child PID: %d)\n", getpid(), pid);
        int status = 0; waitpid(pid, &status, 0);
    } else {
        printf("I am the child,  PID: %d (parent PID: %d)\n", getpid(), getppid());
    }
    return 0;
}
