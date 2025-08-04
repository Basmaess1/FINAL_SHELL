#include "parsing.h"

t_redir *add_redirection(t_redir **redir_list, t_token_type type, char *filename)
{
    t_redir *new;

    new = malloc(sizeof(t_redir));
    if (!new)
        return NULL;
    new->type = type;
    new->filename = ft_strdup(filename);
    new->next = NULL;

    if (!*redir_list)
        *redir_list = new;
    else
    {
        t_redir *cur = *redir_list;
        while (cur->next)
            cur = cur->next;
        cur->next = new;
    }
    return (new);
}

t_token *add_token(t_token **last, char *value, t_token_type type)
{
    t_token *new;

    new = malloc(sizeof(t_token));
    if (!new)
        return (NULL);
    new->value = value;
    new->type = type;
    new->next = NULL;
    if (*last)
        (*last)->next = new;
    *last = new;
    return (new);
}
