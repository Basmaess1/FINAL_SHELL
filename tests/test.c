#include "minishell.h"

typedef struct s_env{
    char *line;
    struct s_env *next;
}t_env;

void create_node(t_env **l, char *str)
{
    t_env *tmp;
    t_env *new_node;
    tmp = *l;

    new_node = malloc(sizeof(t_env));
    new_node->line = strdup(str);
    new_node->next = NULL;
    if (*l == NULL)
    {
        *l = new_node;
        return;
    }

    while (tmp->next)
        tmp = tmp->next;

    tmp->next = new_node;
}

t_env *env_to_env(char **env)
{
    int i;
    t_env *env_liste;

    i = 0;
    env_liste = NULL;
    while(env[i])
    {
        create_node(&env_liste, env[i]);
        i++;
    }
    return (env_liste);
}

int main(int ac, char **av, char **env)
{
    int i;
    t_env *w;

    i = 0;
    w = env_to_env(env);
    while(w)
    {
        printf("%s\n", w->line);
        w = w->next;
    }
}