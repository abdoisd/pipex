/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 11:04:30 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/31 15:10:24 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	open_infile_(char **argv, int *fd)
{
	int	fd_infile;

	fd_infile = open(argv[1], O_RDONLY);
	if (fd_infile == -1)
		exit_("open", fd);
	if (dup2(fd_infile, 0) == -1)
	{
		close(fd_infile);
		exit_("dup2", fd);
	}
	close(fd_infile);
}

int	open_outfile_(int argc, char **argv, int here_doc, int fd[2])
{
	int	fd_outfile;

	if (here_doc)
		fd_outfile = open(argv[argc - 1], O_APPEND | O_WRONLY | O_CREAT, 0644);
	else
		fd_outfile = open(argv[argc - 1], O_WRONLY | O_CREAT, 0644);
	if (fd_outfile == -1)
		exit_("open", fd);
	return (fd_outfile);
}
