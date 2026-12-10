/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:37:16 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 22:48:20 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	ft_memcpy(char *dest, char *src, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		dest[i] = src[i];
		i++;
	}
}

char	*grow_buffer(char *old, int len, int new_cpcty)
{
	char	*new;

	new = malloc(new_cpcty + 1);
	if (!new)
	{
		if (old)
			free(old);
		return (NULL);
	}
	if (old)
	{
		ft_memcpy(new, old, len);
		free(old);
	}
	return (new);
}

int	read_all(int fd, t_map *map)
{
	int	cpcty;
	int	ret;

	cpcty = BUF_SIZE;
	map->len = 0;
	map->buf = grow_buffer(NULL, 0, cpcty);
	ret = 1;
	while (map->buf && ret > 0)
	{
		if (map->len == cpcty)
		{
			cpcty = cpcty * 2;
			map->buf = grow_buffer(map->buf, map->len, cpcty);
		}
		if (map->buf)
			ret = read(fd, map->buf + map->len, cpcty - map->len);
		if (map->buf && ret > 0)
			map->len = map->len + ret;
	}
	if (!map->buf)
		return (0);
	map->buf[map->len] = '\0';
	return (ret == 0 && map->len > 0);
}
