/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ctosun <ctosun@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:11:18 by ctosun            #+#    #+#             */
/*   Updated: 2026/12/09 23:03:48 by ctosun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	print_error(void)
{
	write(1, "map error\n", 10);
}

void	process(int fd)
{
	t_map	map;
	t_sq	best;

	init_map(&map);
	if (fd < 0 || !read_all(fd, &map) || !map_parser(&map)
		|| !validate_map(&map) || !solve(&map, &best))
		print_error();
	else
	{
		print_map(&map, &best);
	}
	clean_map(&map);
}

int	main(int argc, char **argv)
{
	int	i;
	int	fd;

	if (argc == 1)
		process(0);
	i = 1;
	while (i < argc)
	{
		fd = open(argv[i], O_RDONLY);
		process(fd);
		if (fd >= 0)
			close(fd);
		if (i < argc - 1)
			write(1, "\n", 1);
		i++;
	}
	return (0);
}
