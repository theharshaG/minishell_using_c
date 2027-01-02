#include "main.h"

extern int status;

void execute_internal_commands(char *input_string)
{
    if (strcmp(input_string, "exit") == 0)
    {
        exit(0);
    }

    else if (strcmp(input_string, "pwd") == 0)
    {
        char buffer[1024];
        if (getcwd(buffer, sizeof(buffer)) != NULL)
        {
            printf(ANSI_COLOR_BLUE "%s\n" ANSI_COLOR_RESET, buffer);
        }
        else
        {
            perror("pwd");
        }
    }

    else if (strncmp(input_string, "cd", 2) == 0 && (input_string[2] == ' ' || input_string[2] == '\0'))
    {
        char *path = input_string + 2;

        // Skip leading spaces after "cd"
        while (*path == ' ')
        {
            path++;
        }

        // If just "cd" or "cd ~", go to HOME
        if (*path == '\0' || strcmp(path, "~") == 0)
        {
            path = getenv("HOME");
        }

        if (path == NULL || chdir(path) != 0)
        {
            perror("cd");
        }
    }

    // 4. echo
    else if (strncmp(input_string, "echo", 4) == 0 && (input_string[4] == ' ' || input_string[4] == '\0'))
    {
        if (strcmp(input_string, "echo $SHELL") == 0)
        {
            char *temp = getenv("SHELL");
            printf(ANSI_COLOR_CYAN "%s\n" ANSI_COLOR_RESET, temp ? temp : "");
        }
        else if (strcmp(input_string, "echo $?") == 0)
        {
            if (WIFEXITED(status))
            {
                printf("%s%d\n" ANSI_COLOR_RESET,
                       WEXITSTATUS(status) == 0 ? ANSI_COLOR_GREEN : ANSI_COLOR_RED,
                       WEXITSTATUS(status));
            }
            else
            {
                printf(ANSI_COLOR_RED "%d\n" ANSI_COLOR_RESET, status);
            }
        }
        else if (strcmp(input_string, "echo $$") == 0)
        {
            printf(ANSI_COLOR_MAGENTA "%d\n" ANSI_COLOR_RESET, getpid());
        }
        else if (input_string[4] == ' ')
        {
            printf("%s\n", input_string + 5);
        }
        else
        {
            printf("\n");
        }
    }
}
