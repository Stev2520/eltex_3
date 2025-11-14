#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_INPUT 1024
#define MAX_ARGS 64

int main()
{
    char input[MAX_INPUT], *args[MAX_ARGS], *token;
    while (1)
    {
        write(stdout, "hellshell> ", 11);
        if (!fgets(input, MAX_INPUT, stdin)) break;
        *strchr(input, '\n') = 0;
        if (!*input) continue;
        if (strcmp(input, "exit") == 0) break;
        int i = 0;
        token = strtok(input, " ");
        while (token && i < MAX_ARGS - 1)
        {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;
        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            continue;
        }
        else if (pid) wait(NULL);
        else
        {
            execvp(args[0], args);
            perror(args[0]);
            exit(1);
        }
    }
    return 0;
}