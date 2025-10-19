/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 10:56:34 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 18:23:34 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

t_fd	child_process_(int cmd_index, char **argv, char **env, int fd[2])
{
	int		pid;
	char	*cmd_path;
	char	**full_cmd_splited;
	t_fd	fd_res;
	int		fd2[2];

	pid = pipe_and_fork_(fd2);
	if (pid == 0)
	{
		full_cmd_splited = _split(argv[cmd_index], " ");
		if (full_cmd_splited == NULL)
			exit_("split", fd);
		cmd_path = get_cmd_path_(argv[cmd_index], full_cmd_splited, env);
		check_final_cmd_2_(cmd_path, full_cmd_splited, fd, fd2);
		dup2(fd[0], 0);
		close_fds_(fd);
		dup2(fd2[1], 1);
		close_fds_(fd2);
		exec_(cmd_path, full_cmd_splited);
	}
	close_fds_(fd);
	fd_res.fd0 = fd2[0];
	fd_res.fd1 = fd2[1];
	return (fd_res);
}

int	here_doc_(char **argv)
{
	char	*line;
	char	*limiter_nline;
	int		fd_tmpfile;

	if (_str_n_cmp(argv[1], "here_doc", 8) != 0)
		return (0);
	fd_tmpfile = open("/tmp/tmpfile", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd_tmpfile == -1)
		exit_("open", NULL);
	limiter_nline = _join(argv[2], "\n");
	line = get_next_line(0);
	while (_str_n_cmp(line, limiter_nline, _str_len(line)) != 0)
	{
		_put_str(line, fd_tmpfile);
		free(line);
		line = get_next_line(0);
	}
	free(line);
	free(limiter_nline);
	close(fd_tmpfile);
	return (1);
}

int	first_child_porcess_(char **argv, char **env, int here_doc, int *fd)
{
	int		pid;
	char	*cmd_path;
	char	**full_cmd_splited;

	pid = pipe_and_fork_(fd);
	if (pid == 0)
	{
		if (here_doc == 0)
			open_infile_2_(argv, fd, here_doc);
		full_cmd_splited = _split(argv[2 + here_doc], " ");
		if (full_cmd_splited == NULL)
			exit_2_("split", fd, here_doc);
		cmd_path = get_cmd_path_(argv[2 + here_doc], full_cmd_splited, env);
		c_f_c(cmd_path, full_cmd_splited, fd, here_doc);
		if (dup2(fd[1], 1) == -1)
			exit2_(fd, cmd_path, full_cmd_splited, -1);
		close_fds_(fd);
		exec_(cmd_path, full_cmd_splited);
	}
	if (here_doc)
		if (unlink("/tmp/tmpfile") == -1)
			exit_("unlink", NULL);
	return (here_doc);
}

int	last_process_(char **argv, char **env, int fd[2], t_fd n)
{
	char	*cmd_path;
	char	**full_cmd_splited;
	int		fd_outfile;
	int		pid;

	pid = fork();
	if (pid == 0)
	{
		fd_outfile = open_outfile_(n.fd0, argv, n.fd1, fd);
		full_cmd_splited = _split(argv[n.fd0 - 2], " ");
		if (full_cmd_splited == NULL)
			exit_("split", NULL);
		cmd_path = get_cmd_path_(argv[n.fd0 - 2], full_cmd_splited, env);
		check_final_cmd_(cmd_path, full_cmd_splited, fd);
		dup2(fd[0], 0);
		close_fds_(fd);
		if (dup2(fd_outfile, 1) == -1)
			exit2_(fd, cmd_path, full_cmd_splited, fd_outfile);
		close(fd_outfile);
		exec_(cmd_path, full_cmd_splited);
	}
	close_fds_(fd);
	return (pid);
}

int	main(int argc, char **argv, char **env)
{
	int		here_doc;
	int		i;
	int		last_pid;
	int		fd[2];
	t_fd	fd_res;

	check_args_(argc, argv);
	here_doc = here_doc_(argv);
	open_tmp_file_(here_doc);
	first_child_porcess_(argv, env, here_doc, fd);
	i = 0;
	while (++i < argc - 4 - here_doc)
	{
		fd_res = child_process_(i + 2 + here_doc, argv, env, fd);
		fd[0] = fd_res.fd0;
		fd[1] = fd_res.fd1;
	}
	fd_res.fd0 = argc;
	fd_res.fd1 = here_doc;
	last_pid = last_process_(argv, env, fd, fd_res);
	waitpid(last_pid, &i, 0);
	while (wait(NULL) != -1)
		;
	return ((i >> 8) & 255);
}
