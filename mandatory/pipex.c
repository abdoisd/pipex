/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 17:57:10 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 18:20:21 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	check_args_nbr_(int argc)
{
	if (argc != 5)
		exit_("invalid number of arguments", NULL);
}

void	child_process_1_(int fd[2], char **argv, char **env)
{
	char	*cmd_path;
	char	**full_cmd_splited;

	open_infile_(argv, fd);
	full_cmd_splited = _split(argv[2], " ");
	if (full_cmd_splited == NULL)
		exit2_(fd, NULL, NULL, -1);
	cmd_path = get_cmd_path_(argv[2], full_cmd_splited, env);
	check_final_cmd_(cmd_path, full_cmd_splited, fd);
	if (dup2(fd[1], 1) == -1)
		exit2_(fd, cmd_path, full_cmd_splited, -1);
	close_fds_(fd);
	exec_(cmd_path, full_cmd_splited);
}

void	child_process_2_(int fd[2], char **argv, char **env)
{
	int		fd_outfile;
	char	*cmd_path;
	char	**full_cmd_splited;

	fd_outfile = open(argv[4], O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd_outfile == -1)
		exit_("open", fd);
	full_cmd_splited = _split(argv[3], " ");
	if (full_cmd_splited == NULL)
		exit2_(fd, NULL, NULL, fd_outfile);
	cmd_path = get_cmd_path_(argv[3], full_cmd_splited, env);
	check_final_cmd_(cmd_path, full_cmd_splited, fd);
	if (dup2(fd[0], 0) == -1)
		exit2_(fd, cmd_path, full_cmd_splited, fd_outfile);
	close_fds_(fd);
	if (dup2(fd_outfile, 1) == -1)
		exit2_(fd, cmd_path, full_cmd_splited, fd_outfile);
	close(fd_outfile);
	exec_(cmd_path, full_cmd_splited);
}

int	main(int argc, char **argv, char **env)
{
	int	fd[2];
	int	pid1;
	int	pid2;
	int	status;

	check_args_nbr_(argc);
	if (pipe(fd) == -1)
		exit_("pipe", NULL);
	pid1 = fork();
	if (pid1 == -1)
		exit_("fork", fd);
	if (pid1 == 0)
		child_process_1_(fd, argv, env);
	pid2 = fork();
	if (pid2 == -1)
		exit_("fork", fd);
	if (pid2 == 0)
		child_process_2_(fd, argv, env);
	close_fds_(fd);
	waitpid(pid2, &status, 0);
	wait(NULL);
	return ((status >> 8) & 255);
}
