/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 22:25:52 by aisdaoun          #+#    #+#             */
/*   Updated: 2025/01/01 16:26:47 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <errno.h>
# include <stdio.h>
# include <fcntl.h>
# include <string.h>
# include <sys/wait.h>

# include "../libft/libft.h"

void	exit_(char *message, int *fd);
char	*get_cmd_path_(char *full_cmd, char **full_cmd_splited, char **env);
void	exec_(char *cmd_path, char **full_cmd_splited);
void	open_infile_(char **argv, int *fd);
void	check_final_cmd_(char *cmd_path, char **full_cmd_splited, int fd[2]);
void	close_fds_(int fd[2]);
void	exit2_(int *fd, char *cmd_path, char **full_cmd_splited, int _fd);
void	cexit_(char *m1, char **full_cmd_splited);
int		open_outfile_(int argc, char **argv, int here_doc, int fd[2]);

#endif
