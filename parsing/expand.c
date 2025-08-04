#include "parsing.h"

char *expand_var(const char *arg, int exit_status)
{
    if (ft_strcmp(arg, "$?") == 0)
        return ft_itoa(exit_status);
    return ft_strdup(arg);
}