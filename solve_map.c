/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hayilmaz <hayilmaz@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 21:37:41 by hayilmaz          #+#    #+#             */
/*   Updated: 2026/12/09 21:42:01 by hayilmaz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	dp_value(t_map *map, int **rows, int i, int j)
{
	if (map->grid[i][j] == map->obstacle)
		return (0);
	if (i == 0 || j == 0)
		return (1);
	return (ft_min3(rows[0][j - 1], rows[0][j], rows[1][j - 1]) + 1);
}

void	solve_row(t_map *map, int i, int **rows, t_sq *best)
{
	int	j;

	j = 0;
	while (j < map->cols)
	{
		rows[1][j] = dp_value(map, rows, i, j);
		if (rows[1][j] > best->size)
		{
			best->size = rows[1][j];
			best->row = i;
			best->col = j;
		}
		j++;
	}
}

int	allocate_rows(t_map *map, int **rows)
{
	rows[0] = malloc(sizeof(int) * map->cols);
	if (rows[0] == NULL)
		return (0);
	rows[1] = malloc(sizeof(int) * map->cols);
	if (rows[1] == NULL)
	{
		free(rows[0]);
		return (0);
	}
	return (1);
}

void	swap_rows(int **rows)
{
	int	*tmp;

	tmp = rows[0];
	rows[0] = rows[1];
	rows[1] = tmp;
}

int	solve(t_map *map, t_sq *best)
{
	int	i;
	int	*rows[2];

	best->size = 0;
	best->row = 0;
	best->col = 0;
	if (allocate_rows(map, rows) == 0)
		return (0);
	i = 0;
	while (i < map->rows)
	{
		solve_row(map, i, rows, best);
		swap_rows(rows);
		i++;
	}
	if (best->size > 0)
	{
		best->row = best->row - best->size + 1;
		best->col = best->col - best->size + 1;
	}
	free(rows[0]);
	free(rows[1]);
	return (1);
}
