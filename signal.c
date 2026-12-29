#include "main.h"

extern char promt[50];
extern int pid;
extern Node *head;

void handler(int signum)
{
    if(pid == 0)
    {
        printf("\n");
        printf("%s", promt);
        fflush(stdout);
    }
    else
    {
        if(signum == SIGINT)
        {
            kill(pid, SIGINT);
        }
        else if(signum == SIGTSTP)
        {
            kill(pid, SIGTSTP);
        }
    }
}
void insert_first(Node **head, int pid, char *process)
{
    Node *new = malloc(sizeof(Node));

    if(new == NULL)
        return;

    new->pid = pid;

    strcpy(new->process, process);

    new->link = *head;

    *head = new;
}
void delete_node(int pid)
{
    Node *temp = head;
    Node *prev = NULL;

    while(temp != NULL)
    {
        if(temp->pid == pid)
        {
            if(prev == NULL)
                head = temp->link;
            else
                prev->link = temp->link;

            free(temp);
            return;
        }

        prev = temp;
        temp = temp->link;
    }
}
void special_fun(char *command)
{
    Node *temp = head;
    int status;

    if(strcmp(command, "jobs") == 0)
    {
        while(temp != NULL)
        {
            printf("[%d] %s Stopped\n",
                   temp->pid, temp->process);

            temp = temp->link;
        }
    }

    else if(strcmp(command, "fg") == 0)
    {
        if(head == NULL)
        {
            printf("No stopped processes\n");
            return;
        }

        int child_pid = head->pid;

        kill(child_pid, SIGCONT);

        pid = child_pid;

        waitpid(child_pid, &status, WUNTRACED);

        if(WIFSTOPPED(status))
        {
            printf("\nProcess stopped again\n");
        }
        else
        {
            delete_node(child_pid);
        }

        pid = 0;
    }

    else if(strcmp(command, "bg") == 0)
    {
        if(head == NULL)
        {
            printf("No stopped processes\n");
            return;
        }

        int child_pid = head->pid;

        kill(child_pid, SIGCONT);

        printf("[%d] %s &\n",
               child_pid, head->process);

        delete_node(child_pid);
    }
}