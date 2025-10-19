/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/30 11:00:01 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/30 11:04:51 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*get_directories_(char **env)
{
	int	i;

	i = -1;
	while (env[++i])
	{
		if (_str_n_cmp("PATH", env[i], 4) == 0)
			return (_substr(env[i], 5, _str_len(env[i]) - 5));
	}
	return (NULL);
}

char	*get_cmd_path_3_(char *cmd, char **split_res, int i)
{
	char	*test;
	char	*temp;

	temp = _join("/", cmd);
	if (temp == NULL)
	{
		_free_2d_char(split_res);
		return (NULL);
	}
	test = _join(split_res[i], temp);
	free(temp);
	if (test == NULL)
	{
		_free_2d_char(split_res);
		return (NULL);
	}
	return (test);
}

char	*get_cmd_path_2_(char *cmd, char **env)
{
	char	*direcotries;
	char	**split_res;
	int		i;
	char	*test;

	direcotries = get_directories_(env);
	if (direcotries == NULL)
		return (NULL);
	split_res = _split(direcotries, ":");
	free(direcotries);
	if (split_res == NULL)
		return (NULL);
	i = -1;
	while (split_res[++i])
	{
		test = get_cmd_path_3_(cmd, split_res, i);
		if (access(test, F_OK | X_OK) == 0)
		{
			_free_2d_char(split_res);
			return (test);
		}
	}
	return (NULL);
}

char	*get_cmd_path_(char *full_cmd, char **full_cmd_splited, char **env)
{
	char	*cmd_path;

	if (access(full_cmd, F_OK | X_OK) == -1)
	{
		if (access(full_cmd_splited[0], F_OK | X_OK) == -1)
			cmd_path = get_cmd_path_2_(full_cmd_splited[0], env);
		else
			cmd_path = full_cmd_splited[0];
	}
	else
		cmd_path = _strdup(full_cmd);
	return (cmd_path);
}

void	exec_(char *cmd_path, char **full_cmd_splited)
{
	if (execve(cmd_path, full_cmd_splited, NULL) == -1)
	{
		free(cmd_path);
		_free_2d_char(full_cmd_splited);
	}
}
