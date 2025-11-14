#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage: %s <arg1> <arg2> ... <argN>\n", *argv);
        return 1;
    }
    int i = (argc >> 1) + 1;
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        return 1;
    }
    else if (!pid) printf("Child process (PID: %d) processing arguments %d to %d:\n", getpid(), i, argc - 1);
    else
    {
        printf("Parent process (PID: %d) processing arguments 1 to %d:\n", getpid(), i - 1);
        argc = i;
        i = 1;
    }
    char *ptr;
    for (; i < argc; ++i)
    {
        strtod(argv[i], &ptr);
        if (*ptr || ptr == argv[i]) printf("Non-number: %s\n", argv[i]);
        else printf("Value: %s, Double: %.2f\n", argv[i], atof(argv[i]) * 2);
    }
    if (pid) wait(NULL);
    return 0;
}