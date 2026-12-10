/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:26:10 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 22:47:25 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	init_map(t_map *map)
{
	map->rows = 0;
	map->cols = 0;
	map->len = 0;
	map->empty = 0;
	map->full = 0;
	map->obstacle = 0;
	map->grid = NULL;
	map->buf = NULL;
}

void	clean_map(t_map *map)
{
	if (map->grid != NULL)
		free(map->grid);
	if (map->buf != NULL)
		free(map->buf);
	map->grid = NULL;
	map->buf = NULL;
}
