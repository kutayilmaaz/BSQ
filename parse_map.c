/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:13:54 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 23:09:16 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	atoi_bsq(char *s, int len)
{
	long	n;
	int		i;

	if (len <= 0)
		return (-1);
	n = 0;
	i = 0;
	while (i < len)
	{
		if (s[i] < '0' || s[i] > '9')
			return (-1);
		else
		{
			n = n * 10 + (s[i] - '0');
		}
		if (n > 2147483647)
			return (-1);
		i++;
	}
	if (n == 0)
	{
		return (-1);
	}
	return ((int)n);
}

int	parse_first_line(t_map *map)
{
	int	i;

	i = 0;
	while (i < map->len && map->buf[i] != '\n')
		i++;
	if (i >= map->len || i < 4)
		return (-1);
	map->empty = map->buf[i - 3];
	map->obstacle = map->buf[i - 2];
	map->full = map->buf[i - 1];
	map->rows = atoi_bsq(map->buf, i - 3);
	if (map->rows <= 0)
		return (-1);
	return (i + 1);
}

int	end_line(t_map *map, int pos)
{
	while (pos < map->len && map->buf[pos] != '\n')
		pos++;
	return (pos);
}

int	make_map(t_map *map, int pos)
{
	int	row;
	int	end;

	map->grid = malloc(sizeof(char *) * map->rows);
	if (!map->grid)
		return (0);
	row = 0;
	while (pos < map->len)
	{
		end = end_line(map, pos);
		if (row >= map->rows || end >= map->len)
			return (0);
		if (row == 0)
			map->cols = end - pos;
		else if (end - pos != map->cols)
			return (0);
		map->buf[end] = '\0';
		map->grid[row] = map->buf + pos;
		pos = end + 1;
		row++;
	}
	return (row == map->rows);
}

int	map_parser(t_map *map)
{
	int	pos;

	pos = parse_first_line(map);
	if (pos < 0)
		return (0);
	if (map->rows > (map->len - pos) / 2)
		return (0);
	return (make_map(map, pos));
}
