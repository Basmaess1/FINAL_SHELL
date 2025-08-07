#include "parsing.h"

// static size_t get_word_len(const char *input, size_t i)
// {
//     size_t len;

//     len = 0;
//     while (input[i + len] && !ft_isspace(input[i + len]) &&
//            !is_operator(&input[i + len]) &&
//            input[i + len] != '\'' && input[i + len] != '"')
//         len++;
//     return (len);
// }

// void *token_status()
// {
//     static int status;

//     return (&status);
// }

int token_status(int set)
{
    static int status;
    if (set >= 0)
        status = set;
    return status;
}

static int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

static int is_operator(const char *s)
{
    return (*s == '|' || *s == '<' || *s == '>');
}

static t_token_type get_operator_type(const char *s)
{
    if (s[0] == '|' && s[1] == '|')
        return (-1);
    if (s[0] == '>' && s[1] == '>')
        return (TK_DGREAT);
    if (s[0] == '<' && s[1] == '<')
        return (TK_HEREDOC);
    if (s[0] == '>')
        return (TK_GREAT);
    if (s[0] == '<')
        return (TK_LESS);
    if (s[0] == '|')
        return (TK_PIPE);
    return (TK_END);
}

static size_t get_word_len(const char *input, size_t i)
{
    size_t len = 0;

    while (input[i + len] && !ft_isspace(input[i + len]) && 
           !is_operator(&input[i + len]))
    {
        if (input[i + len] == '"' || input[i + len] == '\'')
        {
            char quote = input[i + len];
            len++; // Include opening quote
            while (input[i + len] && input[i + len] != quote)
                len++;
            if (input[i + len] == quote)
                len++; // Include closing quote
        }
        else
        {
            len++;
        }
    }
    return (len);
}

static char *process_mixed_word(const char *input, size_t start, size_t len)
{
    char *result = malloc(len + 1);
    if (!result)
        return NULL;
    
    size_t result_pos = 0;
    size_t i = start;
    size_t end = start + len;
    
    while (i < end)
    {
        if (input[i] == '"' || input[i] == '\'')
        {
            char quote = input[i];
            i++; // Skip opening quote
            
            // Copy content inside quotes (without the quotes themselves)
            while (i < end && input[i] != quote)
            {
                result[result_pos++] = input[i];
                i++;
            }
            if (i < end && input[i] == quote)
                i++; // Skip closing quote
        }
        else
        {
            // Copy regular character
            result[result_pos++] = input[i];
            i++;
        }
    }
    
    result[result_pos] = '\0';
    return result;
}


// static size_t get_word_len(const char *input, size_t i)
// {
//     size_t len = 0;

//     while (input[i + len] && !ft_isspace(input[i + len]) && 
//            !is_operator(&input[i + len]))
//     {
//         if (input[i + len] == '"' || input[i + len] == '\'')
//         {
//             char quote = input[i + len];
//             len++;
//             while (input[i + len] && input[i + len] != quote)
//                 len++;
//             if (input[i + len] == quote)
//                 len++;
//         }
//         else
//         {
//             len++;
//         }
//     }
//     return (len);
// }

static size_t get_quote_len(const char *input, size_t i, char quote)
{
    size_t len;

    len = 0;
    while (input[i + len] && input[i + len] != quote)
        len++;
    return (len);
}

static void handle_quoted(const char *input, size_t *i, t_token **last, t_token **head)
{
    char quote;
    char *value;
    size_t len;
    int quote_type;
    char *quote_name;
    t_token *new;

    quote = input[(*i)++];
    len = get_quote_len(input, *i, quote);
    if (input[*i + len] != quote)
    {
        if (quote == '\'')
            quote_name = "single quote";
        else
            quote_name = "double quote";
        fprintf(stderr, "minishell: syntax error: unclosed %s\n", quote_name);
        token_status(2);
        return ;
    }
    value = ft_strndup(input + *i, len);
    if (!value)
        return ;
    quote_type = 0;
    if (quote == '\'')
        quote_type = 1;
    else if (quote == '"')
        quote_type = 2;
    new = add_token(last, value, TK_WORD);
    if (new)
        new->quote_type = quote_type;
    if (!*head)
        *head = *last;
    *i += len;
    if (input[*i])
        (*i)++;
}

static void handle_operator(const char *input, size_t *i, t_token **last, t_token **head)
{
    t_token_type type;
    size_t op_len;
    char *value;

    if (input[*i] == '|' && input[*i + 1] == '|')
    {
        fprintf(stderr, "minishell: syntax error near unexpected token `||'\n");
        token_status(2);
        return ;
    }
    type = get_operator_type(&input[*i]);
    if (type == TK_DGREAT || type == TK_HEREDOC)
        op_len = 2;
    else
        op_len = 1;
    value = ft_strndup(input + *i, op_len);
    add_token(last, value, type);
    if (!*head)
        *head = *last;
    *i += op_len;
}

static void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
{
    size_t len;
    char *value;
    size_t start = *i;
    char *quote_name;
    int has_quotes = 0;

    len = get_word_len(input, *i);
    
    // Check for unclosed quotes in the word and detect if word contains quotes
    size_t j = start;
    while (j < start + len)
    {
        if (input[j] == '"' || input[j] == '\'')
        {
            has_quotes = 1;
            char quote = input[j];
            j++; // Skip opening quote
            
            // Find closing quote
            while (j < start + len && input[j] != quote)
                j++;
            
            if (j >= start + len || input[j] != quote)
            {
                // Unclosed quote error
                if (quote == '\'')
                    quote_name = "single quote";
                else
                    quote_name = "double quote";
                fprintf(stderr, "minishell: syntax error: unclosed %s\n", quote_name);
                token_status(2);
                return;
            }
            j++;
        }
        else
        {
            j++;
        }
    }
    
    // If word contains quotes, process it to join quoted and unquoted parts
    if (has_quotes)
        value = process_mixed_word(input, start, len);
    else
        value = ft_strndup(input + *i, len);
    
    if (!value)
        return;
    
    add_token(last, value, TK_WORD);
    if (!*head)
        *head = *last;
    *i += len;
}


// static void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
// {
//     size_t len;
//     char *value;
//     size_t start = *i;
//     char *quote_name;

//     len = get_word_len(input, *i);
    
//     // Check for unclosed quotes in the word
//     size_t j = start;
//     while (j < start + len)
//     {
//         if (input[j] == '"' || input[j] == '\'')
//         {
//             char quote = input[j];
//             j++; // Skip opening quote
            
//             // Find closing quote
//             while (j < start + len && input[j] != quote)
//                 j++;
            
//             if (j >= start + len || input[j] != quote)
//             {
//                 // Unclosed quote error
//                 if (quote == '\'')
//                     quote_name ="single quote";
//                 else
//                     quote_name= "double quote";
//                 fprintf(stderr, "minishell: syntax error: unclosed %s\n", quote_name);
//                 token_status(2);
//                 return;
//             }
//             j++;
//         }
//         else
//         {
//             j++;
//         }
//     }
//     value = ft_strndup(input + *i, len);
//     if (!value)
//         return ;
//     add_token(last, value, TK_WORD);
//     if (!*head)
//         *head = *last;
//     *i += len;
// }


t_token *tokenize(const char *input)
{
    size_t i;
    t_token *head;
    t_token *last;

    i = 0;
    head = NULL;
    last = NULL;
    token_status(0);
    
    while (input[i])
    {
        while (ft_isspace(input[i]))
            i++;
        if (!input[i])
            break;
        
        // Check if we're starting with a standalone quote
        if ((input[i] == '\'' || input[i] == '"'))
        {
            // Look ahead to see if this quote is immediately followed by non-space, non-operator chars
            size_t temp_i = i + 1;
            char quote = input[i];
            
            // Skip to closing quote
            while (input[temp_i] && input[temp_i] != quote)
                temp_i++;
            
            if (input[temp_i] == quote)
                temp_i++; // Skip closing quote
            
            // Check if there's more non-space, non-operator content after the quote
            if (input[temp_i] && !ft_isspace(input[temp_i]) && !is_operator(&input[temp_i]))
            {
                // This is a mixed word like "hello"world - handle as word
                handle_word(input, &i, &last, &head);
            }
            else
            {
                // This is a standalone quoted string - handle as quote
                handle_quoted(input, &i, &last, &head);
            }
        }
        else if (is_operator(&input[i]))
            handle_operator(input, &i, &last, &head);
        else
            handle_word(input, &i, &last, &head);
            
        if (token_status(-1) == 2)
            break;
    }
    
    if (token_status(-1) == 2)
    {
        free_tokens(head);
        return (NULL);
    }
    
    add_token(&last, NULL, TK_END);
    if (!head)
        head = last;
    return (head);
}


// t_token *tokenize(const char *input)
// {
//     size_t i;
//     t_token *head;
//     t_token *last;

//     i = 0;
//     head = NULL;
//     last = NULL;
//     token_status(0);
//     while (input[i])
//     {
//         while (ft_isspace(input[i]))
//             i++;
//         if (!input[i])
//             break ;
        
//         // Check if it's a standalone quote (like "hello") or embedded quote (like a="hello")
//         if (input[i] == '\'' || input[i] == '"')
//         {
//             // Look back to see if there are non-space characters before this quote
//             size_t j = i;
//             while (j > 0 && !ft_isspace(input[j-1]))
//                 j--;
            
//             if (j == i)  // Quote is at start of word - use handle_quoted()
//                 handle_quoted(input, &i, &last, &head);
//             else  // Quote is embedded - use handle_word()
//                 handle_word(input, &i, &last, &head);
//         }
//         else if (is_operator(&input[i]))
//             handle_operator(input, &i, &last, &head);
//         else
//             handle_word(input, &i, &last, &head);
            
//         if (token_status(-1) == 2)
//             break ;
//     }
//     if (token_status(-1) == 2)
//     {
//         free_tokens(head);
//         return (NULL);
//     }
//     add_token(&last, NULL, TK_END);
//     if (!head)
//         head = last;
//     return (head);
// }

// t_token *tokenize(const char *input)
// {
//     size_t i;
//     t_token *head;
//     t_token *last;

//     i = 0;
//     head = NULL;
//     last = NULL;
//     token_status(0);
//     while (input[i])
//     {
//         while (ft_isspace(input[i]))
//             i++;
//         if (!input[i])
//             break ;
//         if (input[i] == '\'' || input[i] == '"')
//             handle_quoted(input, &i, &last, &head);
//         else if (is_operator(&input[i]))
//             handle_operator(input, &i, &last, &head);
//         else
//             handle_word(input, &i, &last, &head);
//         if (token_status(-1) == 2)
//             break ;
//     }
//     if (token_status(-1) ==2)
//     {
//         free_tokens(head);
//         return (NULL);
//     }
//     add_token(&last, NULL, TK_END);
//     if (!head)
//         head = last;
//     return (head);
// }
