#include "main.h"
char promt[50]="minishell$";
int status;
int pid;
Node *head = NULL;

int main()
{
    system("clear");
    char input_string[50];
    scan_input(promt,input_string);
}
void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT,handler);
    signal(SIGTSTP,handler);
    extract_external_commands(external_commands);
    int flag=0;
    while(1)
    {
        printf("%s",promt);
        scanf(" %[^\n]",input_string);
        //check wether input_str is PS1 or not
        if(strncmp("PS1=",input_string,4)==0)
        {
            //check whitespace
            for(int i=0;input_string[i];i++)
            {
                if(input_string[i]==' ')
                {
                    printf("commend not found\n");
                    flag=1;
                }
            }
            if(flag==0)
                strcpy(promt,input_string+4);
        } 
        else
        {
            char *command=get_command(input_string);            
            int ret= check_command_type(command);
            
            if(ret==BUILTIN)
            {
                execute_internal_commands(input_string);
            }
            else if(ret==EXTERNAL)
            {
                //step1 conver input str into 2d array
                char *argv[30];
                char *temp=input_string;
                char *token=strtok(temp," ");
                int cmd=0;
                while(token!=NULL)
                {   
                    argv[cmd++]=token;
                    token=strtok(NULL," ");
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
                if(pid==0)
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
                        _exit(0);
                    }  
                }
                else
                {
                    waitpid(pid,&status,WUNTRACED);
                    if(WIFSTOPPED(status))
                    {
                        insert_first(&head, pid, argv[0]);
                    }
                }
            }
            else if(ret==NO_COMMAND)
            {
                printf("%s:  command not found\n",input_string);
            }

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
           input_string[i] != '\n' &&
           input_string[i] != '\0')
    {
        buffer[j++] = input_string[i++];
    }

    buffer[j] = '\0';

    return buffer;
}