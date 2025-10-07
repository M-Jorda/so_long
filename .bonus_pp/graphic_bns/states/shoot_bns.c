/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shoot_bns.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 21:41:02 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

void	ft_projectil(t_game **game, uint16_t y, uint16_t x, uint8_t dir)
{
	mlx_image_t	*img;
	uint16_t	yx[2];

	yx[0] = y;
	yx[1] = x;
	// ft_printerr("%c\n", (*game)->map_2d->map[y][x]);
	(*game)->proj->active = true;
	if (!ft_isproj_move_ok(*game, yx))
		return (ft_proj_explo(game, yx));
	if (dir == 0 || dir == 2)
		img = (*game)->sprites->projectile[0];
	else
		img = (*game)->sprites->projectile[1];
	// ft_printerr("WHYYYYY\n");
	ft_img_to_window((*game)->mlx, img, yx);
	(*game)->proj->x = x;
	(*game)->proj->y = y;
	(*game)->proj->active = true;
	(*game)->proj->dir = dir;
	(*game)->proj->last_move = (*game)->time;
}

void	ft_shoot(mlx_key_data_t keydata, t_game **game)
{
	uint16_t	yx[2];

	yx[0] = (*game)->player->y;
	yx[1] = (*game)->player->x;
	if ((*game)->proj->active)
		return ;
	// ft_printerr("%d/%d\n", yx[1], yx[0]);
	if (keydata.key == MLX_KEY_UP && keydata.action == MLX_RELEASE)
		ft_projectil(game, yx[0] - 1, yx[1], 0);
	else if (keydata.key == MLX_KEY_RIGHT && keydata.action == MLX_RELEASE)
		ft_projectil(game, yx[0], yx[1] + 1, 1);
	else if (keydata.key == MLX_KEY_DOWN && keydata.action == MLX_RELEASE)
		ft_projectil(game, yx[0] + 1, yx[1], 2);
	else if (keydata.key == MLX_KEY_LEFT && keydata.action == MLX_RELEASE)
		ft_projectil(game, yx[0], yx[1] - 1, 3);
}