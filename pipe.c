
#include "main.h"

void execute_n_pipe(char *argv[])
{
    int arr[20];
    int cmd = 0;
    int start = 0;
    int argc = 0;

    while(argv[argc])
    {
        argc++;
    }

    if(argc == 0)
    {
        printf("Error: No command\n");
        return;
    }

    for(int i = 0; i < argc; i++)
    {
        if(strcmp(argv[i], "|") == 0)
        {
            if(i == start)
            {
                printf("Error: Empty command\n");
                return;
            }

            if(cmd >= 20)
            {
                printf("Error: Too many commands\n");
                return;
            }

            argv[i] = NULL;
            arr[cmd++] = start;
            start = i + 1;
        }
    }

    if(start == argc)
    {
        printf("Error: Empty command\n");
        return;
    }

    if(cmd >= 20)
    {
        printf("Error: Too many commands\n");
        return;
    }

    arr[cmd++] = start;

    for(int i = 0; i < cmd; i++)
    {
        int pfd[2];

        if(i < cmd - 1)
        {
            if(pipe(pfd) == -1)
            {
                perror("pipe");
                return;
            }
        }

        int pid = fork();

        if(pid < 0)
        {
            perror("fork");
            return;
        }

        if(pid == 0)
        {
            if(i < cmd - 1)
            {
                close(pfd[0]);

                if(dup2(pfd[1], STDOUT_FILENO) == -1)
                {
                    perror("dup2");
                    _exit(1);
                }

                close(pfd[1]);
            }

            execvp(argv[arr[i]], &argv[arr[i]]);

            perror("execvp");
            _exit(127);
        }
        else
        {
            if(i < cmd - 1)
            {
                close(pfd[1]);

                if(dup2(pfd[0], STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    close(pfd[0]);
                    return;
                }

                close(pfd[0]);
            }
        }
    }

    for(int i = 0; i < cmd; i++)
    {
        wait(NULL);
    }
}
