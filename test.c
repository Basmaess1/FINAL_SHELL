#include<unistd.h>
#include <stdio.h>

int main(int ac, char **av, char **env)
{
    char *str[]={"ls", "-l", NULL};
    char *str2[]={"grep", ".c", NULL};
    int fd[2];



    str= strjoin("/bin/ls", av[1]);
    pipe(fd);
    if (fork() == 0)
    {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execve(str, str, env);
        exit(1);
    }
    if(fork() == 0)
    {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        execve("/bin/grep", str2, env);
    }
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
}