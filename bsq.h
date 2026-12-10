/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:12:27 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 23:08:26 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BSQ_H
# define BSQ_H

# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

# define BUF_SIZE 65536

typedef struct s_map
{
	int		rows;
	int		cols;
	int		len;
	char	empty;
	char	full;
	char	obstacle;
	char	**grid;
	char	*buf;
}	t_map;

typedef struct s_sq
{
	int	row;
	int	col;
	int	size;
}	t_sq;

void	init_map(t_map *map);
void	clean_map(t_map *map);

int		ft_strlen(char *str);
void	ft_putstr(char *str);
int		ft_min2(int a, int b);
int		ft_min3(int a, int b, int c);
int		is_printable(char c);

int		atoi_bsq(char *s, int len);
int		parse_first_line(t_map *map);
int		end_line(t_map *map, int pos);
int		make_map(t_map *map, int pos);
int		map_parser(t_map *map);

void	ft_memcpy(char *dest, char *src, int n);
char	*grow_buffer(char *old, int len, int new_cpcty);
int		read_all(int fd, t_map *map);

int		validate_characters(t_map *map);
int		validate_map(t_map *map);
int		validate_header_chars(t_map *map);

int		solve(t_map *map, t_sq *best);
void	swap_rows(int **rows);
int		allocate_rows(t_map *map, int **rows);
void	solve_row(t_map *map, int i, int **rows, t_sq *best);
int		dp_value(t_map *map, int **rows, int i, int j);

void	fill_square(t_map *map, t_sq *best);
void	print_map(t_map *map, t_sq *best);

#endif