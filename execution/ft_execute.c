#include "execution.h"

char	**ft_free_split(char **res)
{
	int	i;

	i = 0;
	while (res[i])
		free (res[i++]);
	free(res);
	return (NULL);
}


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
int	search_for(char *cmd)
{
	int i = 0;

	while (cmd[i])
	{
		if (cmd[i] == '/')
			return (1);
		i++;
	}
	return (0);
}

char *get_pathh(t_command *liste)
{
    struct stat fileStat;
    char *path_env;
    char **str;
    char *join;
    int i;

	i =0;
    if (search_for(liste->argv[0]))
    {
        if (stat(liste->argv[0], &fileStat) == -1)
        {
            if (errno == ENOENT)
                fprintf(stderr, "%s: No such file or directory\n", liste->argv[0]);
            else if (errno == ENOTDIR)
                fprintf(stderr, "%s: Not a directory\n", liste->argv[0]);
            else
                perror("stat");
            return NULL;
        }
        if (S_ISDIR(fileStat.st_mode))
        {
            printf("%s: is a directory\n", liste->argv[0]);
            return NULL;
        }
        if (access(liste->argv[0], X_OK) == -1)
        {
            perror(liste->argv[0]);
            return NULL;
        }
        return strdup(liste->argv[0]);
    }
    path_env = getenv("PATH");
    if (!path_env)
        return NULL;
    str = ft_split(path_env, ':');
	while(str[i])
	{
		join = ft_strjoin(str[i], "/");
		join = ft_strjoin(join, liste->argv[0]);
        if (stat(join, &fileStat) == 0 && !S_ISDIR(fileStat.st_mode) &&
            access(join, X_OK) == 0)
        {
			ft_free_split(str);
            return join;
        }
        free(join);
		i++;
	}
    ft_free_split(str);
    return NULL;
}


int ft_execute_command(t_command *liste, t_env_struct *env_struct)
{
    char    *cmd_path;
    int status = 0;

    signal(SIGQUIT, SIG_DFL);
    signal(SIGINT, SIG_DFL);
    cmd_path = get_pathh(liste);
	if(!cmd_path)
	{
		printf("%s: command not found\n", liste->argv[0]);
		return 127;
	}
    pid_t pid = fork();
	if (pid == 0)
	{
        execve(cmd_path, liste->argv, env_struct->envv);
		perror("execve");
		if(errno == EACCES)
        	exit(127);
		else
			exit(1);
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
