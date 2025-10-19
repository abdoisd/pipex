/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/01 18:13:50 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 18:23:52 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	open_infile_2_(char **argv, int *fd, int here_doc)
{
	int	fd_infile;

	fd_infile = open(argv[1], O_RDONLY);
	if (fd_infile == -1)
	{
		exit_("open", fd);
		if (here_doc)
			unlink("/tmp/tmpfile");
	}
	if (dup2(fd_infile, 0) == -1)
	{
		close(fd_infile);
		exit_("dup2", fd);
		if (here_doc)
			unlink("/tmp/tmpfile");
	}
	close(fd_infile);
}

void	exit_2_(char *message, int *fd, int here_doc)
{
	if (here_doc)
		unlink("/tmp/tmpfile");
	if (errno == 0)
		_put_str_endl(message, 2);
	else
		perror(message);
	if (fd != NULL)
		close_fds_(fd);
	exit(EXIT_FAILURE);
}

void	c_f_c(char *cmd_path, char **full_cmd_splited, int fd[2], int here_doc)
{
	if (access(cmd_path, F_OK | X_OK) == -1)
	{
		if (here_doc)
			unlink("/tmp/tmpfile");
		free(cmd_path);
		close_fds_(fd);
		cexit_("you: command not found: ", full_cmd_splited);
	}
}
