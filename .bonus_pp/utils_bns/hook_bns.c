/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook_bns.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 08:53:38 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

static void	ft_wasd(mlx_key_data_t keydata, uint16_t (*new_xy)[2])
{
	if (keydata.key == MLX_KEY_A && keydata.action == MLX_PRESS)
		(*new_xy)[0] -= 1;
	else if (keydata.key == MLX_KEY_D && keydata.action == MLX_PRESS)
		(*new_xy)[0] += 1;
	else if (keydata.key == MLX_KEY_W && keydata.action == MLX_PRESS)
		(*new_xy)[1] -= 1;
	else if (keydata.key == MLX_KEY_S && keydata.action == MLX_PRESS)
		(*new_xy)[1] += 1;
}

void	ft_printmove(t_game *game)
{
	uint8_t	i;

	i = -1;
	while (++i < 3)
		mlx_image_to_window(game->mlx, game->sprites->wall,
			i * H_W, game->map_2d->height - H_W);
	ft_prtmove(game);
}

void	ft_movehook(mlx_key_data_t keydata, void *param)
{
	t_game		**game;
	char		**map;
	uint16_t	*xy[2];
	uint16_t	new_xy[2];

	game = (t_game **) param;
	xy[0] = (uint16_t *) &(*game)->player->x;
	xy[1] = (uint16_t *) &(*game)->player->y;
	map = (*game)->map_2d->map;
	new_xy[0] = *xy[0];
	new_xy[1] = *xy[1];
	ft_wasd(keydata, &(new_xy));
	ft_shoot(keydata, game);
	// ft_printerr("OK\n");
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
	{
		ft_printerr("ESC\n");
		ft_end(game);
		exit(0);
	}
	if (!ft_monster_hit(game, new_xy, map))
		ft_move_player(game, xy, new_xy, map);
	ft_printmove(*game);
	// printf("%f\n", (*game)->time);
}

void			ft_realtime(void *param)
{
	t_game **game;

	game = (t_game **) param;
	(*game)->time = mlx_get_time();
	// ft_printerr("TIME\n");
	if (!(*game)->proj->active && !(*game)->proj->explo)
		return ;
	// ft_printerr("NO TIME\n");
	if ((*game)->proj->explo)
		ft_explo_end(game);
	else if ((*game)->proj->last_move <= (*game)->time - 0.1)
		ft_proj_on(game, &(*game)->proj->x, &(*game)->proj->y, (*game)->proj->dir);
}