/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-29 09:38:09 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/07/08 22:40:44 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_export(t_env	*env)
{
	t_env *tmp;

    tmp = env;
    while(tmp)
    {
        printf("declare -x %s=%s\n", tmp->var, tmp->value);
        tmp = tmp->next;
    }
}

int is_valid_name(char *args)
{
	int	i;

	if(args[0] == '_' && args[1] == '\0')
		return (1);
	if (!(args[0] == '_' || (args[0] >= 'A' && args[0] <= 'Z') || (args[0] >= 'a' && args[0] <= 'z')))
        return (0);
    i = 1;
    while (args[i] && args[i] != '=')
    {
        if (!(args[i] == '_' || (args[i] >= 'A' && args[i] <= 'Z') || 
              (args[i] >= 'a' && args[i] <= 'z') || (args[i] >= '0' && args[i] <= '9')))
            return (0);
        i++;
    }
    return (1);
}

char *extract_var_name(char *arg)
{
	int i = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	if(arg[i] == '\0')
		return (NULL);
	char *name = malloc(i + 1);
	if (!name)
		return NULL;
	for (int j = 0; j < i; j++)
		name[j] = arg[j];
	name[i] = '\0';
	return name;
}

char *extract_var_value(char *arg)
{
	char *equal = strchr(arg, '=');
	if (!equal)
		return NULL;
	return strdup(equal + 1);
}
void add_back(char *var_name, char *value, t_env **env)
{
	t_env *tmp = *env;
    t_env *new_env;
    t_env *last = NULL;

	while (tmp)
    {
        if (strcmp(tmp->var, var_name) == 0)
        {
            if (value)
            {
                if (tmp->value)
                    free(tmp->value);
                tmp->value = strdup(value);
            }
            return ;
        }
        last = tmp;
        tmp = tmp->next;
    }
    new_env = malloc(sizeof(t_env));
	if (!new_env)
        return ;
    new_env->var = strdup(var_name);
	if (value)
    	new_env->value = strdup(value);
	else
		new_env->value = strdup("");
    new_env->next = NULL;
    if (*env == NULL)
        *env = new_env;
    else
        last->next = new_env;
}


char **rebuild_envv(t_env *env)
{
	int count = 0;
	t_env *tmp = env;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	char **envv = malloc(sizeof(char *) * (count + 1));
	if (!envv)
		return NULL;

	int i = 0;
	tmp = env;
	while (tmp)
	{
		int len = strlen(tmp->var) + strlen(tmp->value) + 2;
		char *line = malloc(len);
		if (!line)
		{
			for (int j = 0; j < i; j++)
				free(envv[j]);
			free(envv);
			return NULL;
		}
		strcpy(line, tmp->var);
		strcat(line, "=");
		strcat(line, tmp->value);
		envv[i++] = line;
		tmp = tmp->next;
	}
	envv[i] = NULL;
	return envv;
}

void free_envv(char **envv)
{
	int i = 0;
	if (!envv)
		return;
	while (envv[i])
		free(envv[i++]);
	free(envv);
}

void	ft_export1(t_command *liste, t_env_struct *env_struct)
{
	int i = 1;
	char *var_name;
    char *var_value;

	while(liste->argv[i])
	{
		if(!(var_name = extract_var_name(liste->argv[i])))
		{
			printf("export: '%s': not a valid identifier\n", liste->argv[i]);
			return ;
		}
        if (is_valid_name(var_name))
        {
            var_value = extract_var_value(liste->argv[i]);
            add_back(var_name, var_value, &env_struct->env);
			free_envv(env_struct->envv);
			env_struct->envv = rebuild_envv(env_struct->env);
            if (var_value)
                free(var_value);
        }
        else
        {
            printf("export: '%s': not a valid identifier\n", liste->argv[i]);
        }
		i++;
	}
	if (var_name)
            free(var_name);
}
