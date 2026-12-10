/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:18:32 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 22:48:40 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	validate_header_chars(t_map *map)
{
	if (!is_printable(map->empty) || !is_printable(map->obstacle))
		return (0);
	if (!is_printable(map->full))
		return (0);
	if (map->empty == map->obstacle || map->empty == map->full)
		return (0);
	if (map->obstacle == map->full)
		return (0);
	else
		return (1);
}

int	validate_characters(t_map *map)
{
	int		i;
	int		j;
	char	c;

	i = 0;
	while (i < map->rows)
	{
		j = 0;
		while (j < map->cols)
		{
			c = map->grid[i][j];
			if (c != map->empty && c != map->obstacle)
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	validate_map(t_map *map)
{
	if (map->cols <= 0)
		return (0);
	if (!validate_header_chars(map))
		return (0);
	return (validate_characters(map));
}
