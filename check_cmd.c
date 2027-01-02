#include "main.h"
char *external_commands[200];
int check_command_type(char *command)
{
    //check the command is or internal/ builtin or not
    //list of builtin commands
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};
    for(int i=0;builtins[i];i++)
    {
        if(strcmp(builtins[i],command)==0)
        {
            return BUILTIN;
        }
    }

    //check the command is or external/ builtin or not
    for(int i=0;external_commands[i];i++)
    {
        if(strcmp(external_commands[i],command)==0)
        {
            return EXTERNAL;
        }
    }

    char *special_cmd[]={"jobs","fg","bg",NULL};
    for(int i=0;special_cmd[i];i++)
    {
        if(strcmp(command,special_cmd[i])==0)
        {
            return SPECIAL;
        }
    }

    return NO_COMMAND;
    
    
}
void extract_external_commands(char **external_commands)
{
    //step1 open the file in read mood
    //step2 read one by one char till '\n
    //step3 allocate DMA and store the command into extrenal_command 2d array
    //step4 chech for EOF if not reached repear step2
    //step5 if EOF reached store the null then return
 
    int fd = open("external.txt", O_RDONLY);

    if(fd == -1)
    {
        perror("open");
        return;
    }

    char buffer[100];
    char ch;
    int i = 0;
    int j = 0;
    int bytes;

    while((bytes = read(fd, &ch, 1)) > 0)
    {
        if(ch != '\n')
        {
            if(i < (int)sizeof(buffer) - 1)
            {
                buffer[i++] = ch;
            }
        }
        else
        {
            if(i > 0 && buffer[i-1] == '\r')
            {
                i--;
            }    
            buffer[i] = '\0';

            if(i > 0 && j < 199)
            {
                external_commands[j] = malloc(i + 1);
                if(external_commands[j] != NULL)
                {
                    strcpy(external_commands[j], buffer);
                    j++;
                }
            }
            i = 0;
        }
    }

    // Handle last command if file doesn't end with newline
    if(i > 0 && j < 199) 
    {
        if(buffer[i-1] == '\r')
        {
            i--;
        }
        buffer[i] = '\0';

        if(i > 0)
        {
            external_commands[j] = malloc(i + 1);
            if(external_commands[j] != NULL)
            {
                strcpy(external_commands[j], buffer);
                j++;
            }
        }
    }

    external_commands[j] = NULL;

    close(fd);

}