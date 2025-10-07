/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/14 16:20:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/02/20 17:05:38 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long.h"

static void	ft_wasd(mlx_key_data_t keydata, unsigned int (*new_xy)[2])
{
	if (keydata.key == MLX_KEY_A && keydata.action == MLX_RELEASE)
		(*new_xy)[0] -= 1;
	else if (keydata.key == MLX_KEY_D && keydata.action == MLX_RELEASE)
		(*new_xy)[0] += 1;
	else if (keydata.key == MLX_KEY_W && keydata.action == MLX_RELEASE)
		(*new_xy)[1] -= 1;
	else if (keydata.key == MLX_KEY_S && keydata.action == MLX_RELEASE)
		(*new_xy)[1] += 1;
}

void	ft_movehook(mlx_key_data_t keydata, void *param)
{
	t_game			**game;
	char			**map;
	unsigned int	*xy[2];
	unsigned int	new_xy[2];

	game = (t_game **) param;
	xy[0] = (unsigned int *) &(*game)->x_player;
	xy[1] = (unsigned int *) &(*game)->y_player;
	map = (*game)->map_2d->map;
	new_xy[0] = *xy[0];
	new_xy[1] = *xy[1];
	ft_wasd(keydata, &(new_xy));
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
	{
		ft_end(game);
		exit(0);
	}
	ft_move_player(game, xy, new_xy, map);
}
