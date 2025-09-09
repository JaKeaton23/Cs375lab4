#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        printf("[child %d] Executing ls command...\n", getpid());
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("execlp"); return 1;
    } else {
        int status = 0; waitpid(pid, &status, 0);
        printf("[parent %d] Child finished.\n", getpid());
    }
    return 0;
}
