#include "execution.h"

char *ft_strcat(char *dest, char *src)
{
	int i = 0;
	int j = 0;

	while (dest[i])
		i++;
	while (src[j])
	{
		dest[i] = src[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return dest;
}

// char *get_path(t_command *liste, char **env)
// {
//     int i;
//     int j;
//     char **str;
//     struct stat fileStat;

//     i = 0;
//     j = 0;
//     while(env[i])
//     {
//         strncmp("PATH=", env[i], 5);
//         i++;
//     }
//     if(!env[i])
//         return (NULL);
//     str = ft_split(env[i--], ':');
//     while(str[i])
//     {
//         if (stat(str[i], &fileStat)== -1)
//         {
//             perror("stat");
//             return NULL;
//         }
//     }
// }

int ft_execute_command(t_command *liste, t_env_struct *env_struct)
{
    char    *cmd_path;
    int status =0;
    // fork
    signal(SIGQUIT, SIG_DFL);
    signal(SIGINT, SIG_DFL);
    //cmd_path = get_path(liste, env_struct->envv);

    pid_t pid = fork();
	if (pid == 0)
	{
		cmd_path = malloc(strlen("/bin/") + strlen(liste->argv[0]) + 1);
        if (!cmd_path)
            exit(EXIT_FAILURE);
        strcpy(cmd_path, "/bin/");
        strcat(cmd_path, liste->argv[0]);
        execve(cmd_path, liste->argv, env_struct->envv);
        free(cmd_path);
        cmd_path = malloc(strlen("/usr/bin/") + strlen(liste->argv[0]) + 1);
        if (!cmd_path)
            exit(EXIT_FAILURE);
        strcpy(cmd_path, "/usr/bin/");
        strcat(cmd_path, liste->argv[0]);
        execve(cmd_path, liste->argv, env_struct->envv);
        free(cmd_path);
        printf("%s: command not found\n", liste->argv[0]);
        exit(127);
	}
	else if (pid > 0)
	{
		signal(SIGINT, SIG_IGN);
		wait(&status);
		// signal(SIGINT, sig_handler);
		if (WIFEXITED(status))
		{
			return (WEXITSTATUS(status));
		}
		else if (WIFSIGNALED(status))
		{
	        if (WTERMSIG(status) == SIGINT)
		    {
		        write(2, "\n", 1);				
		    }
		    else if (WTERMSIG(status) == SIGQUIT)
		    {
			    write(2, "Quit\n", 5);
		    }
		    return (128 + WTERMSIG(status));
		}
		else
			return (1);
		perror("fork");
    }
    return (status);
}

