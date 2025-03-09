/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sys_calls1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 23:55:44 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 01:42:34 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	safe_open(const char *pathname, int flags)
{
	int	fd;

	fd = open(pathname, flags, 0644);
	if (fd == -1)
		exit(cp_perror("%s: %s\n", pathname, strerror(errno)));
	return (fd);
}

void	safe_close(int fd)
{
	if (close(fd) == -1)
		exit(cp_perror("unable to close fd \"%d\"\n", fd));
}

ssize_t	safe_read(int fd, char *buff, size_t n_bytes)
{
	ssize_t	return_value;

	return_value = read(fd, buff, n_bytes);
	if (return_value == -1)
		exit(cp_perror("unable to read %d bytes from \"%d\"\n", \
		(int)n_bytes, fd));
	return (return_value);
}

ssize_t	safe_write(int fd, char *buff, size_t n_bytes)
{
	ssize_t	return_value;

	return_value = write(fd, buff, n_bytes);
	if (return_value == -1)
		exit(cp_perror("syscall write failed\n"));
	if ((size_t)return_value != n_bytes)
		exit(cp_perror("partial write of %d/%d bytes to \"%d\"\n", \
		(int)return_value, (int)n_bytes, fd));
	return (return_value);
}
