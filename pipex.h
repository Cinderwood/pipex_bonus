/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 16:56:51 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 03:49:30 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <errno.h>
# include <sys/wait.h>

# include "libft.h"
# include "ft_fprintf.h"
# include "get_next_line_bonus.h"

# ifndef BUILD_TYPE
#  define BUILD_TYPE "FALLBACK"
# endif

# define ERR "error: "
# define FALLBACK "FALLBACK"
# define MANDATORY "mandatory"
# define BONUS "bonus"
# define HEREDOC "here_doc"
# define PIPEX_PREFIX "pipex: "

typedef struct s_cmd
{
	char	**args;
	int		input;
	int		output;
	int		pipe_fd[2];
}	t_cmd;

/* --------------------------------- main.c --------------------------------- */

int			main(int argc, char **argv, char **envp);
void		check_args(int argc);

/* ------------------------------ sys_calls1.c ------------------------------ */

int			safe_open(const char *pathname, int flags);
void		safe_close(int fd);
ssize_t		safe_read(int fd, char *buff, size_t n_bytes);
ssize_t		safe_write(int fd, char *buff, size_t n_bytes);

/* ------------------------------ sys_calls2.c ------------------------------ */

void		safe_pipe(int fd[2]);
pid_t		safe_fork(void);
void		safe_dup2(int fd1, int fd2);

/* ----------------------------- file_handler.c ----------------------------- */

int			get_infile_fd(char **argv);
int			get_outfile_fd(char **argv);
bool		is_heredoc(char *infile);

/* ---------------------------- heredoc_handler.c --------------------------- */

int			heredoc_handler(const char *delimiter);

/* --------------------------------- wait.c --------------------------------- */

pid_t		*create_waitlist(int argc, char **argv);
int			wait_waitlist(pid_t *waitlist, size_t list_size);
void		free_waitlist(pid_t **waitlist);

/* ----------------------------- command_loop.c ----------------------------- */

void		execute_all(char **argv, pid_t *waitlist, \
char **envp);
int			execute_head(char **argv, pid_t *waitlist, char **envp);
int			execute_body(char **argv, pid_t *waitlist, int read_pipe, \
char **envp);
void		execute_tail(char **argv, pid_t *waitlist, int read_pipe, \
char **envp);

/* --------------------------------- path.c --------------------------------- */

char		**create_args(char *command, char **path_list);
char		*search_valid_path(char *basepath, char **path_list);
char		**get_path_list(char **envp);
void		free_pathlist(char ***path_list);

#endif