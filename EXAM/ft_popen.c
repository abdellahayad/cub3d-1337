#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int ft_popen(const char *file, char *const argv[], char type)
{
    int fd[2];
    int status;
    pid_t pid;

    if (file == NULL || argv == NULL || (type != 'r' && type != 'w'))
        return -1;
    if (pipe(fd) == -1)
    {
        perror("pipe failed");
        return -1;
    }
    pid_t pid = fork();
    if (pid == 0)
    {
        if (type == 'r') 
        {
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
        }
        else if (type == 'w')
        {
            close(fd[1]);
            dup2(fd[0], STDIN_FILENO);
        }
           close(fd[1]);
    close(fd[0]);
        execvp(file, argv);
        perror("execvp failed");
        exit(EXIT_FAILURE);
    }
    else if (pid < 0)
    {
        perror("fork failed");
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    
   
    if (type == 'r')
    {close(fd[1]);
        return fd[0];
    }
    else if (type == 'w')
    { close(fd[0]);
        return fd[1];
    }
    return (-1);
}