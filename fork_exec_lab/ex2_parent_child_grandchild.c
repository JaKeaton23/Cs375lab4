#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(void) {
    pid_t pid1 = fork();
    if (pid1 < 0) { perror("fork"); return 1; }
    if (pid1 > 0) {
        printf("I am the parent,     PID: %d\n", getpid());
        int status = 0; waitpid(pid1, &status, 0);
    } else {
        printf("I am the child,      PID: %d (parent PID: %d)\n", getpid(), getppid());
        pid_t pid2 = fork();
        if (pid2 < 0) { perror("fork"); return 1; }
        if (pid2 == 0) {
            printf("I am the grandchild, PID: %d (parent PID: %d)\n", getpid(), getppid());
        } else {
            int status2 = 0; waitpid(pid2, &status2, 0);
        }
    }
    return 0;
}
