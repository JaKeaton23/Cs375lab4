#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#define MAX_LINE 256
#define MAX_ARGS 32
static void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n-1] == '\n') s[n-1] = '\0';
}
int main(void) {
    char line[MAX_LINE];
    while (1) {
        printf("myshell> ");
        if (!fgets(line, sizeof(line), stdin)) { printf("\n"); break; }
        trim_newline(line);
        if (line[0] == '\0') continue;
        if (strcmp(line, "exit") == 0) break;
        if (strncmp(line, "cd ", 3) == 0) { const char *p = line + 3; if (chdir(p)!=0) perror("cd"); continue; }
        char *argv[MAX_ARGS]; size_t argc=0;
        char *tok = strtok(line, " \t");
        while (tok && argc+1 < MAX_ARGS) { argv[argc++]=tok; tok=strtok(NULL," \t"); }
        argv[argc]=NULL; if (argc==0) continue;
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); continue; }
        if (pid == 0) { execvp(argv[0], argv); perror("execvp"); exit(1); }
        else { int st=0; waitpid(pid,&st,0); }
    }
    return 0;
}
