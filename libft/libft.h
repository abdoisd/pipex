/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:53 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:54:53 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <unistd.h>
# include <stdlib.h>

int			_str_len(char *str);
void		_put_str(char *str, int fd);
void		_put_str_endl(char *str, int fd);
int			_char_is_in_str(char c, char *str);

char		*_strdup(char *str);
char		*_join(char *s1, char *s2);

char		**_split(char *str, char *set);
int			_is_digit(char c);
long long	_stoi(char *str);
void		_free_2d_char(char **_2d_arr);

int			_min(int nbr1, int nbr2);
int			_max(int a, int b);

int			_stoi_base(char *str, char *base);
int			_str_n_cmp(const char *str1, const char *str2, size_t n);
char		*_substr(char const *s, unsigned int start, size_t len);

#endif
