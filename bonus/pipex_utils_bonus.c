/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 10:39:14 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 17:44:19 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	check_final_cmd_2_(char *cmd_path, char **f_c_s, int fd[2], int fd2[2])
{
	if (access(cmd_path, F_OK | X_OK) == -1)
	{
		free(cmd_path);
		close_fds_(fd);
		close_fds_(fd2);
		cexit_("you: command not found: ", f_c_s);
	}
}

void	read_from_stdin_write_to_fd1_(int fd[2])
{
	close(fd[0]);
	if (dup2(fd[1], 1) == -1)
	{
		close(fd[1]);
		exit_("dup2", NULL);
	}
	close(fd[1]);
}

void	check_args_(int argc, char **argv)
{
	if (argc < 5)
		exit_("Invalid number of arguments", NULL);
	if (_str_n_cmp(argv[1], "here_doc", 8) == 0)
	{
		if (argc < 6)
			exit_("Invalid number of arguments", NULL);
	}
}

int	pipe_and_fork_(int *fd)
{
	int	pid;

	if (pipe(fd) == -1)
		exit_("pipe", NULL);
	pid = fork();
	if (pid == -1)
		exit_("fork", fd);
	return (pid);
}

void	open_tmp_file_(int here_doc)
{
	int	fd_tmpfile;

	if (here_doc == 1)
	{
		fd_tmpfile = open("/tmp/tmpfile", O_RDONLY);
		if (fd_tmpfile == -1)
			exit_("open", NULL);
		if (dup2(fd_tmpfile, 0) == -1)
			exit2_(NULL, NULL, NULL, fd_tmpfile);
		close(fd_tmpfile);
	}
}
