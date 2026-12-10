/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hayilmaz <hayilmaz@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 21:54:14 by hayilmaz          #+#    #+#             */
/*   Updated: 2026/12/09 22:56:12 by hayilmaz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	fill_square(t_map *map, t_sq *best)
{
	int	i;
	int	j;

	i = best->row;
	while (i < best->row + best->size)
	{
		j = best->col;
		while (j < best->col + best->size)
		{
			map->grid[i][j] = map->full;
			j++;
		}
		i++;
	}
}

void	print_map(t_map *map, t_sq *best)
{
	int	i;

	fill_square(map, best);
	i = 0;
	while (i < map->rows)
	{
		ft_putstr(map->grid[i]);
		ft_putstr("\n");
		i++;
	}
}
