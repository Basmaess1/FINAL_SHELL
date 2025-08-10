#include "execution.h"

int pipe_time(t_command *liste, t_env_struct *env_struct)
{
    t_command *current = liste;
    int prev_fd = -1;
    int fd[2];
    pid_t pid;
    int status = 0;

    while (current)
    {
        if (current->next)
        {
            if (pipe(fd) == -1)
            {
                perror("pipe");
                return (1);
            }
        }
        pid = fork();
        if (pid == -1)
        {
            perror("fork");
            return (1);
        }
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        if (pid == 0)
        {
            if (prev_fd != -1)
            {
                dup2(prev_fd, STDIN_FILENO);
                close(prev_fd);
            }
            if (current->next)
            {
                close(fd[0]);
                dup2(fd[1], STDOUT_FILENO);
                close(fd[1]);
            }
            if (current->in_redir)
            {
                if (handle_input_redirection(current) == -1)
                    return (1);
            }
            if (current->out_redir)
            {
                if (handle_output_redirection(current) == -1)
                    return (1);
            }
            if (is_builtin(current->argv[0]))
            {
                execute_builtin(current, env_struct);
                return (0);
            }
            else
                ft_execute_command(current, env_struct);
        }
        else
        {
            if (prev_fd != -1)
                close(prev_fd);
            if (current->next)
            {
                close(fd[1]);
                prev_fd = fd[0];
            }
        }
        current = current->next;
    }
    if (prev_fd != -1)
        close(prev_fd);
    signal(SIGINT, SIG_IGN);
    while (wait(&status) > 0);
    signal(SIGINT, sig_handler);
    if (WIFSIGNALED(status))
    {
        if (WTERMSIG(status) == SIGINT)
        {
            write(2, "\n", 1);
        }
        else if (WTERMSIG(status) == SIGQUIT)
        {
            write(2, "Quit\n", 5);
        }
    }
    return(0);
}
