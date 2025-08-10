#include "execution.h"

t_redir *create_redirection(t_token_type type, char *file)
{
    t_redir *redir;

    redir = malloc(sizeof(t_redir));
    if (!redir)
        return NULL;
    redir->type = type;
    redir->filename = strdup(file);
    if (!redir->filename)
    {
        free(redir);
        return NULL;
    }
    redir->next = NULL;
    return redir;
}

void add_input_redirection(t_command *cmd, t_redir *redir)
{
    if (!cmd || !redir)
        return;
    
    if (!cmd->in_redir)
    {
        cmd->in_redir = redir;
    }
    else
    {
        t_redir *current = cmd->in_redir;
        while (current->next)
            current = current->next;
        current->next = redir;
    }
}

void add_output_redirection(t_command *cmd, t_redir *redir)
{
    if (!cmd || !redir)
        return;
    if (!cmd->out_redir)
    {
        cmd->out_redir = redir;
    }
    else
    {
        t_redir *current = cmd->out_redir;
        while (current->next)
            current = current->next;
        current->next = redir;
    }
}

void free_redirections(t_redir *redir)
{
    t_redir *current = redir;
    t_redir *next;
    
    while (current)
    {
        next = current->next;
        free(current->filename);
        free(current);
        current = next;
    }
}

int has_redirections(t_command *cmd)
{
    return (cmd && (cmd->in_redir != NULL || cmd->out_redir != NULL));
}

int handle_input_redirection(t_command *cmd)
{
    t_redir *redir;
    int fd;

    fd = -1;
    redir = cmd->in_redir;
    while (redir)
    {
        if (redir->type == TK_LESS)
        {
            if (fd != -1)
                close(fd);
            fd = open(redir->filename, O_RDONLY);
            if (fd == -1)
            {
                perror(redir->filename);
                return -1;
            }
        }
        redir = redir->next;
    }
    if (fd != -1)
    {
        dup2(fd, STDIN_FILENO);
        close(fd);
    }
    return 0;
}

int handle_output_redirection(t_command *cmd)
{
    t_redir *redir;
    int fd;
    
    redir = cmd->out_redir;
    fd = -1;
    while (redir)
    {
        if (redir->type == TK_GREAT)
        {
            if (fd != -1)
                close(fd);
            fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1)
            {
                perror(redir->filename);
                return -1;
            }
        }
        else if (redir->type == TK_DGREAT)
        {
            if (fd != -1)
                close(fd);
            fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd == -1)
            {
                perror(redir->filename);
                return -1;
            }
        }
        redir = redir->next;
    }
    if (fd != -1)
    {
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    return 0;
}

int execute_single_with_redirections(t_command *cmd, t_env_struct *env_struct)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1)
    {
        perror("fork");
        return (1);
    }
    if (pid == 0)
    {
        if (handle_input_redirection(cmd) == -1)
            return(1);
        if (handle_output_redirection(cmd) == -1)
            return(1);
        if (is_builtin(cmd->argv[0]))
        {
            execute_builtin(cmd, env_struct);
            return(0);
        }
        else
            ft_execute_command(cmd, env_struct);
    }
    else
        waitpid(pid, &status, 0);
    return (0);
}
