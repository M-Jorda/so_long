/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_bns.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 14:40:14 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

static bool	ft_isgood(char c)
{
	if (c == '1')
		return (false);
	return (true);
}

static inline int	*ft_gonext(int i, int *xy, int *new_xy)
{
	new_xy[0] = xy[0];
	new_xy[1] = xy[1];
	if (i == 0)
		new_xy[1] = xy[1] - 1;
	else if (i == 1)
		new_xy[0] = xy[0] + 1;
	else if (i == 2)
		new_xy[1] = xy[1] + 1;
	else
		new_xy[0] = xy[0] - 1;
	return (new_xy);
}

static inline bool	ft_initiate(char **map, int *xy, int path)
{
	unsigned int	x;
	unsigned int	y;

	x = (unsigned int) xy[0];
	y = (unsigned int) xy[1];
	if (path == 0)
		return (ft_isgood(map[y - 1][x]));
	if (path == 1)
		return (ft_isgood(map[y][x + 1]));
	if (path == 2)
		return (ft_isgood(map[y + 1][x]));
	return (ft_isgood(map[y][x - 1]));
}

static inline void	ft_good_path(t_game **game, int *xy, int *tot, int j)
{
	char	c;
	int		new_xy[2];
	int		i;

	i = -1;
	while (++i < 4)
	{
		if (ft_initiate((*game)->map_temp, xy, i))
		{
			c = (*game)->map_temp[xy[1]][xy[0]];
			if (c == 'E' || c == 'C' || c == 'L' || c == 'M')
				(*tot)++;
			// ft_printmap(*game, (*game)->map_temp);
			(*game)->map_temp[xy[1]][xy[0]] = '1';
			ft_good_path(game, ft_gonext(i, xy, new_xy), tot, ++j);
		}
	}
	if ((*game)->map_temp[xy[1]][xy[0]] == 'C'
			|| (*game)->map_temp[xy[1]][xy[0]] == 'L'
			|| (*game)->map_temp[xy[1]][xy[0]] == 'M')
		(*tot)++;
	(*game)->map_temp[xy[1]][xy[0]] = '1';
}

bool	ft_ispath_good(t_game **game)
{
	int		xy[2];
	int		tot;

	// ft_printerr("isMapGood?\n");
	(*game)->map_temp = ft_copymap(*game, (*game)->map_2d->map);
	xy[0] = (*game)->player->x;
	xy[1] = (*game)->player->y;
	tot = 0;
	ft_good_path(game, xy, &tot, 0);
	ft_free_vctr((void **)(*game)->map_temp);
	if (tot == (*game)->nb_collectibles + 1)
		return (true);
	return (false);
}
