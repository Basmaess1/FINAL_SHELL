#include "execution.h"

int check_n(t_command *liste, int *flag)
{
    int i;
    int j;

    i = 1;
    while (i < liste->args_nbr)
    {                 
        if (liste->argv[i][0] == '-')
        {
            j = 1;
            while (liste->argv[i][j] && liste->argv[i][j] == 'n')
            {
                *flag = 1;
                j++;
            }
            if (liste->argv[i][j] && liste->argv[i][j] != 'n')
            {
                *flag = 0;
                return (i);
            }
            i++;
        }
        else
            return (i);
    }
    return (i);
}

void    ft_echo(t_command *liste)
{
    int i;
    int flag;
    t_command *l;
    l = liste;
    flag = 0;

    i = check_n(l, &flag);
    while (i < l->args_nbr)
    {
        printf("%s", l->argv[i]);
        if (i + 1 < l->args_nbr)
            printf(" ");
        i++;
    }
    if (flag == 0)
        printf("\n");
}
