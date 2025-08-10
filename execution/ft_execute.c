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

int ft_execute_command(t_command *liste, t_env_struct *env_struct)
{
    char *cmd_path;
    signal(SIGQUIT, SIG_DFL);
    signal(SIGINT, SIG_DFL);
    cmd_path = malloc(strlen("/bin/") + strlen(liste->argv[0]) + 1);
    if (!cmd_path)
        return(EXIT_FAILURE);
    strcpy(cmd_path, "/bin/");
    strcat(cmd_path, liste->argv[0]);
    execve(cmd_path, liste->argv, env_struct->envv);
    free(cmd_path);
    cmd_path = malloc(strlen("/usr/bin/") + strlen(liste->argv[0]) + 1);
    if (!cmd_path)
        return(EXIT_FAILURE);
    strcpy(cmd_path, "/usr/bin/");
    strcat(cmd_path, liste->argv[0]);
    execve(cmd_path, liste->argv, env_struct->envv);
    free(cmd_path);
    printf("%s: command not found\n", liste->argv[0]);
    return(127);
}
