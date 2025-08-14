#include "parsing.h"

static void handle_unclosed_quote_error(char quote)
{
	if (quote == '\'')
		ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
	else
		ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
	token_status(2);
}

static int validate_quote_in_word(const char *input, size_t start, size_t len, size_t *j)
{
	char quote = input[*j];
	
	(*j)++;
	while (*j < start + len && input[*j] != quote)
		(*j)++;
	if (*j >= start + len || input[*j] != quote)
	{
		handle_unclosed_quote_error(quote);
		return (0);
	}
	(*j)++;
	return (1);
}

static int check_for_quotes(const char *input, size_t start, size_t len)
{
	size_t j = start;

	while (j < start + len)
	{
		if (input[j] == '"' || input[j] == '\'')
		{
			if (!validate_quote_in_word(input, start, len, &j))
				return (-1);
			return (1);
		}
		else
			j++;
	}
	return (0);
}

static char *extract_word_value(const char *input, size_t start, size_t len, int has_quotes)
{
	if (has_quotes)
		return (process_mixed_word(input, start, len));
	else
		return (ft_strndup(input + start, len));
}

void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
{
	size_t len;
	char *value;
	size_t start;
	int quote_check;

	start = *i;
	len = get_word_len(input, *i);
	quote_check = check_for_quotes(input, start, len);
	if (quote_check == -1)
		return ;
	value = extract_word_value(input, start, len, quote_check == 1);
	if (!value)
		return ;
	add_token(last, value, TK_WORD);
	if (!*head)
		*head = *last;
	*i += len;
}


// void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
// {
// 	size_t len;
// 	char *value;
// 	size_t start = *i;
// 	int has_quotes = 0;

// 	len = get_word_len(input, *i);
// 	size_t j = start;
// 	while (j < start + len)
// 	{
// 		if (input[j] == '"' || input[j] == '\'')
// 		{
// 			has_quotes = 1;
// 			char quote = input[j];
// 			j++;
// 			while (j < start + len && input[j] != quote)
// 				j++;
			
// 			if (j >= start + len || input[j] != quote)
// 			{
// 				if (quote == '\'')
//                 {
//                     ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
//                 }
// 				else
//                 {
//                     ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
//                 }
// 				token_status(2);
// 				return;
// 			}
// 			j++;
// 		}
// 		else
// 			j++;
// 	}
// 	if (has_quotes)
// 		value = process_mixed_word(input, start, len);
// 	else
// 		value = ft_strndup(input + *i, len);
	
// 	if (!value)
// 		return ;
// 	add_token(last, value, TK_WORD);
// 	if (!*head)
// 		*head = *last;
// 	*i += len;
// }