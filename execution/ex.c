#include "execution.h"
// ft_strcmp
// ft_strcpy

void ft_setenv(char *cwd, t_env_struct *env_struct)
{
	t_env *env = env_struct->env;
	char *old_path = NULL;
	while(env)
	{
		if (strcmp(env->var, "PWD") == 0)
		{
			old_path = ft_strdup(env->value);
			free(env->value);
			env->value = strdup(cwd);
			break ;
		}
		env = env->next;
	}
	if(old_path)
	{
		env = env_struct->env;
		while(env)
		{
			if(strcmp(env->var, "OLDPWD") == 0)
			{
				free(env->value);
				env->value = old_path;
				break ;
			}
			env = env->next;
		}
	}
}

void cd(t_command *liste, t_env_struct *env_struct)
{
	char *cwd;

	if(chdir(liste->argv[1]) == -1)
	{
		perror("chdir");
		return ;
	}
	cwd = getcwd(NULL, 0);
	//if (cwd == NULL)
		//get cwd manullay meaning build it 
	//change pwd and pwd values
	ft_setenv(cwd, env_struct);
	free(cwd);
}

void get_path(t_env_struct *env_struct)
{
	int i;

	i = 0;
	int j;
	while(env_struct->envv[i])
	{
		if (strncmp(env_struct->envv[i], "PWD=", 4) == 0)
		{
			j = 4;
			while(env_struct->envv[i][j])
			{
				printf("%c",env_struct->envv[i][j]);
				j++;
			}
			printf("\n");
			break ;
		}
		i++;
	}
}

void env(char **env)
{
	int	i;

	i = 0;
	while(env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
}
int is_builtin(char *cmd)
{
    if (!cmd)
        return 0;
    return (strcmp(cmd, "echo") == 0 || strcmp(cmd, "cd") == 0 || 
            strcmp(cmd, "pwd") == 0 || strcmp(cmd, "export") == 0 || 
            strcmp(cmd, "unset") == 0 || strcmp(cmd, "env") == 0 || 
            strcmp(cmd, "exit") == 0);
}

int execute_builtin(t_command *liste, t_env_struct *env_struct)
{
    char *path;
	int exit_status = 0;

    if (strcmp(liste->argv[0], "echo") == 0)
        ft_echo(liste);
    else if (strcmp(liste->argv[0], "pwd") == 0)
    {
        path = getcwd(NULL, 0);
        if (!path)
            get_path(env_struct);
        else
        {
            printf("%s\n", path);
            free(path);
        }
    }
    else if (strcmp(liste->argv[0], "env") == 0)
        env(env_struct->envv);
    else if (strcmp(liste->argv[0], "export") == 0)
    {
        if (liste->args_nbr == 1)
		{
            ft_export(env_struct->env);
		}
        else
            ft_export1(liste, env_struct);
    }
    else if (strcmp(liste->argv[0], "unset") == 0)
        ft_unset(liste, env_struct);
    else if (strcmp(liste->argv[0], "cd") == 0 && liste->argv[1])
				cd(liste, env_struct);
    else if (strcmp(liste->argv[0], "exit") == 0)
        		exit_fct(liste);
	return(exit_status);
}

int	fct(t_command *liste, t_env_struct *env_struct)
{
	int status;

	status = 0;
	if (liste->next != NULL)
    {
        status = pipe_time(liste, env_struct);
    }
    else
	{
		if (has_redirections(liste))
        {
           status = execute_single_with_redirections(liste, env_struct);
        }
		else
		{
			if (is_builtin(liste->argv[0]))
        		status = execute_builtin(liste, env_struct);
    		else
    		{
				if(liste->argv[0][0] == '/')
				{
					printf("%s: No such file or directory\n", liste->argv[0]);
					return (126);
				}
        		pid_t pid = fork();
        		if (pid == 0)
				{
            		ft_execute_command(liste, env_struct);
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
				}
        		else
            		perror("fork");
			}
		}
    }
	return(status);
}
