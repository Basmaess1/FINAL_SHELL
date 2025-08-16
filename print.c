/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 20:51:20 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/12 20:51:20 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void print_tokens(t_token *head) 
{
    t_token *t;
    const char *type_names[] = { "WORD", "PIPE", "OR", "LESS", "GREAT", "DGREAT", "HEREDOC", "END" };
    t = head;
    while (t && t->type != TK_END)
    {
        printf("[%s] %s\n", type_names[t->type], t->value);
        t = t->next;
    }
}


void print_redirs(t_redir *r)
{
    while (r)
    {
        if (r->type == TK_GREAT)
            printf("  Output Redir: > %s\n", r->filename);
        else if (r->type == TK_DGREAT)
            printf("  Output Redir: >> %s\n", r->filename);
        else if (r->type == TK_LESS)
            printf("  Input Redir: < %s\n", r->filename);
        else if (r->type == TK_HEREDOC)
            printf("  Heredoc: << %s\n", r->filename);
        r = r->next;
    }
}

void print_commands(t_command *cmd)
{
    int i;
    int cmd_num = 1;
    while (cmd)
    {
        printf("Command #%d:\n", cmd_num++);
        if (!cmd->argv || !cmd->argv[0])
            printf("  (no argv)\n");
        else {
            i = 0;
            while (cmd->argv[i])
            {
                printf("  argv[%d]: %s\n", i, cmd->argv[i]);
                i++;
            }
        }
        print_redirs(cmd->in_redir);
        print_redirs(cmd->out_redir);
        cmd = cmd->next;
    }
}

// void print_commands(t_command *cmd)
// {
//     int i;

//     while (cmd)
//     {
//         i = 0;
//         printf("Command:\n");
//         while (cmd->argv && cmd->argv[i])
//         {
//             printf("  argv[%d]: %s\n", i, cmd->argv[i]);
//             i++;
//         }
//         print_redirs(cmd->in_redir);
//         print_redirs(cmd->out_redir);
//         cmd = cmd->next;
//     }
// }

// void print_commands(t_command *cmd)
// {
//     int i = 0;

//     while (cmd)
//     {
//         printf("Command:\n");
//         while (cmd->argv && cmd->argv[i])
//         {
//             printf("  argv[%d]: %s\n", i, cmd->argv[i]);
//             i++;
//         }
//         i = 0;
//         cmd = cmd->next;
//     }
// }
