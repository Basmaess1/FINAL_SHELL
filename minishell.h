#ifndef MINISHELL_H
# define MINISHELL_H

#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <ctype.h>
 #include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
# include "parsing/parsing.h"
# include "execution/execution.h"

extern int g_status;

void sig_handler(int sig);
void sig_handler_child(int sig);
#endif