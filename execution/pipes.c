#include "minishell.h"

// void pipe_time(t_command *liste, t_env_struct *env_struct)
// {
//     t_command *l;
//     l = liste;
// 	int prev_fd = -1;
//     int fd[2];
//     pid_t pid;
// 	char *cmd;
// 	while(l)
// 	{
// 		if (l->next)
// 			pipe(fd);
// 		pid = fork();
//     	if (pid == -1)
//     	{
// 			perror("fork");
//         	exit(1);
//     	}
//     	if (pid == 0)
//     	{
// 			if (prev_fd != -1)
//             {
// 				dup2(prev_fd, 0);
//                 close(prev_fd);
//             }
//             if (l->next)
//             {
// 				close(fd[0]);
//                 dup2(fd[1], 1);
//                 close(fd[1]);
//             }
//             cmd = malloc(strlen("/bin/") + strlen(l->argv[0]) + 1);
//             if (!cmd)
// 				exit(EXIT_FAILURE);
//             strcpy(cmd, "/bin/");
//             strcat(cmd, l->argv[0]);
//             //seul_cmd(liste, env_struct);
//             //execve(cmd, l->argv, t->envv);
//             perror("execve");
//             free(cmd);
//             exit(EXIT_FAILURE);
//     	}
//     	 if (prev_fd != -1)
//             close(prev_fd);
//         if (l->next)
//         {
//             close(fd[1]);
//             prev_fd = fd[0];
//         }
//         l = l->next;
// 	}
//      while (wait(NULL) > 0);
// }





void pipe_time(t_command *liste, t_env_struct *env_struct)
{
    t_command *current = liste;
    int prev_fd = -1;
    int fd[2];
    pid_t pid;
    
    while (current)
    {
        if (current->next)
        {
            if (pipe(fd) == -1)
            {
                perror("pipe");
                exit(1);
            }
        }
        pid = fork();
        if (pid == -1)
        {
            perror("fork");
            exit(1);
        }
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
            if (is_builtin(current->argv[0]))
            {
                execute_builtin(current, env_struct);
                exit(0);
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
    while (wait(NULL) > 0);
}


// f_exexve(cmd, env)
// {
//     path = NULL;
//     find_path(env)
//     while ()
//     {
//         strcmp(env->varaible, PATH)
//         path = strdup(env->value)
//     }
//     return(path);
// }
// if (path)
//     s_path = split(path, ':');
// access(f_ok) x_ok
// /usr/bin/ls

// int     f(cmd, env, int file_fd)
// {
//     int p_fd[2];
//     pipe
//     fork
//     dup2 (p_fd[1])
//     f_execve()
//     return (p_fd[0])
// }

// void p_b(int ac, **cmd, env)
// {
//     int file_fd;
//     while(ac - 1)
//     file_fd = f(cmd[0], env, file_fd);
//     last_p;
//     fork
// }
