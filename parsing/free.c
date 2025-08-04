#include "parsing.h"
// void free_commands(t_command *cmd)
// {
//     t_command *next;
//     int i;
    
//     t_redir *r, *rn;
//     while (cmd)
//     {
//         next = cmd->next;
//         i = 0;
//         while (cmd->argv && cmd->argv[i])
//         {
//             free(cmd->argv[i]);
//             i++;
//         }
//         free(cmd->argv);
//         r = cmd->redirs;
//         while (r)
//         {
//             rn = r->next;
//             free(r->filename);
//             free(r);
//             r = rn;
//         }
//         free(cmd);
//         cmd = next;
//     }
// }

void free_commands(t_command *cmd)
{
    int i;

    while (cmd)
    {
        i = 0;
        if (cmd->argv)
        {
            while (cmd->argv[i])
                free(cmd->argv[i++]);
            free(cmd->argv);
        }
        t_command *tmp = cmd;
        cmd = cmd->next;
        free(tmp);
    }
}
void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens->next;
		if (tokens->value)
			free(tokens->value);
		free(tokens);
		tokens = tmp;
	}
}
void cleanup_heredoc_files(void)
{
    if (unlink(".heredoc_tmp") < 0)
        perror("unlink heredoc tmp file");
}

