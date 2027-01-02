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
        printf(ANSI_COLOR_RED "Error: No command\n" ANSI_COLOR_RESET);
        return;
    }

    for(int i = 0; i < argc; i++)
    {
        if(strcmp(argv[i], "|") == 0)
        {
            if(i == start)
            {
                printf(ANSI_COLOR_RED "Error: Empty command\n" ANSI_COLOR_RESET);
                return;
            }

            if(cmd >= 20)
            {
                printf(ANSI_COLOR_RED "Error: Too many commands\n" ANSI_COLOR_RESET);
                return;
            }

            argv[i] = NULL;
            arr[cmd++] = start;
            start = i + 1;
        }
    }

    if(start == argc)
    {
        printf(ANSI_COLOR_RED "Error: Empty command\n" ANSI_COLOR_RESET);
        return;
    }

    if(cmd >= 20)
    {
        printf(ANSI_COLOR_RED "Error: Too many commands\n" ANSI_COLOR_RESET);
        return;
    }

    arr[cmd++] = start;

    int started = 0;

    for(int i = 0; i < cmd; i++)
    {
        int pfd[2];

        if(i < cmd - 1)
        {
            if(pipe(pfd) == -1)
            {
                perror("pipe");
                break;
            }
        }

        int pid = fork();

        if(pid < 0)
        {
            perror("fork");
            if(i < cmd - 1)
            {
                close(pfd[0]);
                close(pfd[1]);
            }
            break;
        }

        if(pid == 0)
        {
            if(i < cmd - 1)
            {
                close(pfd[0]);

                if(dup2(pfd[1], STDOUT_FILENO) == -1)
                {
                    perror("dup2");
                    close(pfd[1]);
                    _exit(1);
                }

                close(pfd[1]);
            }

            execvp(argv[arr[i]], &argv[arr[i]]);

            perror("execvp");
            _exit(1);
        }
        else
        {
            started++;
            if(i < cmd - 1)
            {
                close(pfd[1]);

                if(dup2(pfd[0], STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    close(pfd[0]);
                    break;
                }

                close(pfd[0]);
            }
        }
    }

    for(int i = 0; i < started; i++)
    {
        wait(NULL);
    }
}
