#include "main.h"
char promt[50]="minishell$";
int status;
volatile sig_atomic_t pid = 0;
Node *head = NULL;

int main()
{
    system("clear");
    char input_string[256];
    scan_input(promt,input_string);
    return 0;
}
void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT,handler);
    signal(SIGTSTP,handler);
    extract_external_commands(external_commands);
    while(1)
    {
        printf(ANSI_COLOR_GREEN "%s" ANSI_COLOR_RESET, prompt);
        fflush(stdout);
        if(fgets(input_string, 256, stdin) == NULL)
        {
            if(feof(stdin))
            {
                printf("\n");
                break;
            }
            clearerr(stdin);
            continue;
        }
        input_string[strcspn(input_string, "\n")] = '\0';
        //skip leading spaces
        char *start = input_string;
        while(*start == ' ' || *start == '\t')
        {
            start++;
        }
        if(*start == '\0')
        {
            continue;
        }
        if(start != input_string)
        {
            memmove(input_string, start, strlen(start) + 1);
        }
        //check wether input_str is PS1 or not
        if(strncmp("PS1=",input_string,4)==0)
        {
            int flag = 0;
            //check whitespace
            for(int i=4;input_string[i];i++)
            {
                if(input_string[i]==' ' || input_string[i]=='\t')
                {
                    printf(ANSI_COLOR_RED "command not found\n" ANSI_COLOR_RESET);
                    flag=1;
                    break;
                }
            }
            if(flag==0 && input_string[4] != '\0')
            {
                strncpy(prompt, input_string + 4, 49);
                prompt[49] = '\0';
            }
        } 
        else
        {
            char *command=get_command(input_string);
            if(command == NULL)
            {
                continue;
            }
            int ret= check_command_type(command);
            
            if(ret==BUILTIN)
            {
                execute_internal_commands(input_string);
            }
            else if(ret==SPECIAL)
            {
                special_fun(command);
            }
            else if(ret==EXTERNAL)
            {
                //pad '|' with spaces so both "ls|wc" and "ls | wc" work
                char parsed[512];
                size_t j = 0;
                for(size_t i = 0; input_string[i] != '\0' && j < sizeof(parsed) - 4; i++)
                {
                    if(input_string[i] == '|')
                    {
                        parsed[j++] = ' ';
                        parsed[j++] = '|';
                        parsed[j++] = ' ';
                    }
                    else
                    {
                        parsed[j++] = input_string[i];
                    }
                }
                parsed[j] = '\0';

                //step1 conver input str into 2d array
                char *argv[30];
                char *token=strtok(parsed," \t");
                int cmd=0;
                while(token!=NULL && cmd < 29)
                {   
                    argv[cmd++]=token;
                    token=strtok(NULL," \t");
                }
                argv[cmd]=NULL;

                 //step 2 check pipe is present or not
                int flag=0;
                for(int i = 0; i < cmd; i++)
                {
                    if(strcmp(argv[i], "|") == 0)
                    {
                        flag=1;
                        break;
                    }
                }
               
                pid=fork();
                if(pid < 0)
                {
                    perror("fork");
                    pid = 0;
                }
                else if(pid==0)
                {
                    signal(SIGINT,SIG_DFL);
                    signal(SIGTSTP,SIG_DFL);
                    //if pipe present
                    if(flag)
                    {
                        execute_n_pipe(argv);
                        _exit(0);

                    }
                    else
                    {
                        //use execvp to execute the cmd 
                        execvp(argv[0],argv);
                        perror("execvp ");
                        _exit(1);
                    }  
                }
                else
                {
                    waitpid(pid,&status,WUNTRACED);
                    if(WIFSTOPPED(status))
                    {
                        insert_first(&head, pid, argv[0]);
                    }
                    pid = 0;
                }
            }
            else if(ret==NO_COMMAND)
            {
                printf(ANSI_COLOR_RED "%s:  command not found\n" ANSI_COLOR_RESET, input_string);
            }
            free(command);

        }
    }
}
char *get_command(char *input_string)
{
    //cd batch =>cmd=cd
    //ls -l =>cmd=ls
    //get the first word of the string
  
    int len = strlen(input_string);
    char *buffer = malloc(len + 1);

    if (buffer == NULL)
        return NULL;

    int i = 0;
    int j = 0;

    while (input_string[i] != ' ' &&
           input_string[i] != '\t' &&
           input_string[i] != '|' &&
           input_string[i] != '\n' &&
           input_string[i] != '\0')
    {
        buffer[j++] = input_string[i++];
    }

    buffer[j] = '\0';

    return buffer;
}