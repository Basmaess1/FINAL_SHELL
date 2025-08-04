#include "parsing.h"

char *random_fct(void)
{
    int fd;
    char buffer;
    char str[9];
    int i;
    i = 0;
    fd = open("/dev/random",O_RDONLY);
    while (i < 9)
    {
        read(fd,&buffer,1);
        if(ft_isalnum(buffer))
        {
            str[i++] = buffer;
        }
    }
    str[i] = '\0';
    close(fd);
    return (ft_strjoin("/tmp/",str));
}

int single_heredoc(t_redir *red)
{
    int fd;
    char *str;
    int pid;
    char *filename;

    filename = random_fct() ;
    fd = open(filename, O_CREAT | O_WRONLY, 0664);
    signal(SIGINT, SIG_IGN);
    pid = fork();
    if (pid == 0)
    {
        //
        while (1)
        {
            str = readline("heredoc<<  ");
            if(!str || (ft_strcmp(str, red->filename) == 0))
                break ;
            write(fd,str,ft_strlen(str));
            write(fd, "\n",1);
        }
        close(fd);
        // free
        exit(0);//success
    }
    wait(NULL);
    close(fd);
    red->filename = ft_strdup(filename);
    return (0);

    // if (WIFEXITED(status))
    //     return (WEXITSTATUS(status));//success
    // return (1);//failed
}

int handle_heredoc(t_command *cmd)
{
    t_command *tmp;
    t_redir *red;

    tmp = cmd;
    while(tmp)
    {
        red = tmp->in_redir;
        while (red)
        {
            if(red->type == TK_HEREDOC)
            {
                if (single_heredoc(red) == 1)
                {
                    return (0);//error
                }
            }
            red = red->next;
        }
        tmp = tmp->next;
    }
    return (1);
}