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
            printf("%s\n", buffer);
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
            printf("%s\n", temp);
        }
        else if (strcmp(input_string, "echo $?") == 0)
        {
            if (WIFEXITED(status))
            {
                printf("%d\n", WEXITSTATUS(status));
            }
            else
            {
                printf("%d\n", status);
            }
        }
        else if (strcmp(input_string, "echo $$") == 0)
        {
            printf("%d\n", getpid());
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
