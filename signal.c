#include "main.h"

extern char promt[50];
extern volatile sig_atomic_t pid;
extern Node *head;

void handler(int signum)
{
    pid_t fg_pid = pid;
    if(fg_pid == 0)
    {
        write(STDOUT_FILENO, "\n" ANSI_COLOR_GREEN, strlen("\n" ANSI_COLOR_GREEN));
        write(STDOUT_FILENO, promt, strlen(promt));
        write(STDOUT_FILENO, ANSI_COLOR_RESET, strlen(ANSI_COLOR_RESET));
    }
    else
    {
        if(signum == SIGINT)
        {
            kill(fg_pid, SIGINT);
        }
        else if(signum == SIGTSTP)
        {
            kill(fg_pid, SIGTSTP);
        }
    }
}
void insert_first(Node **head, int pid, char *process)
{
    Node *new = malloc(sizeof(Node));

    if(new == NULL)
        return;

    new->pid = pid;

    strncpy(new->process, process, sizeof(new->process) - 1);
    new->process[sizeof(new->process) - 1] = '\0';

    new->stopped = 1;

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
            Node *next = temp->link;
            int ret = waitpid(temp->pid, &status, WNOHANG);
            if(ret > 0 || ret == -1)
            {
                delete_node(temp->pid);
            }
            else if(temp->stopped)
            {
                printf(ANSI_COLOR_YELLOW "[%d] %s Stopped\n" ANSI_COLOR_RESET,
                       temp->pid, temp->process);
            }
            else
            {
                printf(ANSI_COLOR_CYAN "[%d] %s Running\n" ANSI_COLOR_RESET,
                       temp->pid, temp->process);
            }

            temp = next;
        }
    }

    else if(strcmp(command, "fg") == 0)
    {
        if(head == NULL)
        {
            printf(ANSI_COLOR_RED "No stopped processes\n" ANSI_COLOR_RESET);
            return;
        }

        int child_pid = head->pid;

        if(kill(child_pid, SIGCONT) == -1)
        {
            perror("fg");
            delete_node(child_pid);
            return;
        }

        head->stopped = 0;
        pid = child_pid;

        if(waitpid(child_pid, &status, WUNTRACED) == -1)
        {
            perror("waitpid");
            delete_node(child_pid);
        }
        else if(WIFSTOPPED(status))
        {
            head->stopped = 1;
            printf(ANSI_COLOR_YELLOW "\nProcess stopped again\n" ANSI_COLOR_RESET);
        }
        else
        {
            delete_node(child_pid);
        }

        pid = 0;
    }

    else if(strcmp(command, "bg") == 0)
    {
        while(temp != NULL && !temp->stopped)
        {
            temp = temp->link;
        }

        if(temp == NULL)
        {
            printf(ANSI_COLOR_RED "No stopped processes\n" ANSI_COLOR_RESET);
            return;
        }

        int child_pid = temp->pid;

        if(kill(child_pid, SIGCONT) == -1)
        {
            perror("bg");
            delete_node(child_pid);
            return;
        }

        temp->stopped = 0;
        printf(ANSI_COLOR_CYAN "[%d] %s &\n" ANSI_COLOR_RESET,
               child_pid, temp->process);
    }
}