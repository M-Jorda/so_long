/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printmap_bns.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/14 17:37:17 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

static inline void	ft_x(t_game *game)
{
	int	x;

	x = -1;
	ft_printerr("  ");
	while (++x < game->map_2d->grid_width)
	{
		if (x < 10)
			ft_printerr(" ");
		ft_printerr("%d", x);
	}
	ft_printerr("\n");
}

void	ft_printmap(t_game *game, char **map)
{
	int	x;
	int	y;

	ft_x(game);
	x = -1;
	while (++x < game->map_2d->grid_height)
	{
		y = -1;
		ft_printerr("%d: ", x);
		while (++y < game->map_2d->grid_width)
		{
			if (map[x][y] == '1')
				ft_printerr("\033[31m%c", map[x][y]);
			else
				ft_printerr("\033[32m%c", map[x][y]);
			ft_printerr(" ");
		}
		ft_printerr("\n");
	}
}
