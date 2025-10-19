/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 10:58:19 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 18:23:34 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../mandatory/pipex.h"
# include "../get_next_line_lib/get_next_line.h"

int		pipe_and_fork_(int *fd);
void	check_args_(int argc, char **argv);
void	read_from_stdin_write_to_fd1_(int fd[2]);
void	open_tmp_file_(int here_doc);
void	check_final_cmd_2_(char *cmd_path, char **f_c_s, int fd[2], int fd2[2]);
void	open_infile_2_(char **argv, int *fd, int here_doc);
void	exit_2_(char *message, int *fd, int here_doc);
void	c_f_c(char *cmd_path, char **full_cmd_splited, int fd[2], int here_doc);

typedef struct s_fd
{
	int	fd1;
	int	fd0;
}			t_fd;

#endif
