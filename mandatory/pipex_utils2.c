/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 11:02:13 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 16:26:00 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	cexit_(char *m1, char **full_cmd_splited)
{
	_put_str(m1, 2);
	_put_str_endl(full_cmd_splited[0], 2);
	_free_2d_char(full_cmd_splited);
	exit(127);
}

void	close_fds_(int fd[2])
{
	close(fd[0]);
	close(fd[1]);
}

void	exit_(char *message, int *fd)
{
	if (errno == 0)
		_put_str_endl(message, 2);
	else
		perror(message);
	if (fd != NULL)
		close_fds_(fd);
	exit(EXIT_FAILURE);
}

void	check_final_cmd_(char *cmd_path, char **full_cmd_splited, int fd[2])
{
	if (access(cmd_path, F_OK | X_OK) == -1)
	{
		free(cmd_path);
		close_fds_(fd);
		cexit_("you: command not found: ", full_cmd_splited);
	}
}

void	exit2_(int *fd, char *cmd_path, char **full_cmd_splited, int _fd)
{
	if (cmd_path != NULL)
		free(cmd_path);
	if (full_cmd_splited != NULL)
		_free_2d_char(full_cmd_splited);
	if (_fd != -1)
		close(_fd);
	exit_("exit2", fd);
}
