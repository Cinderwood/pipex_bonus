/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 16:56:51 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/02/20 22:50:39 by wsunwoo          ###   ########.fr       */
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

/* --------------------------------- main.c --------------------------------- */

// int			main(int argc, char **argv, char **envp);
// void		check_args(int argc, char **argv, bool *heredoc);
// void		error(char *error_message);

/* ---------------------------- heredoc_handler.c --------------------------- */

// int			heredoc_handler(void);

#endif