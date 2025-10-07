/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_bns.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 19:18:35 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

mlx_image_t	*ft_life_img(mlx_image_t **heart, int life, uint16_t *x)
{
	if (life % 2 == 0)
	{
		if (life == 2)
			*x = 0;
		else if (life == 4)
			*x = 1;
		else
			*x = 2;
		return (heart[1]);
	}
	if (life == 3)
		*x = 1;
	else
		*x = 2;
	return (heart[2]);
}

bool	ft_life_minus(t_game **game, uint16_t *yx)
{
	mlx_image_t		*img;

	if (!((*game)->player->last_hit <= (*game)->time - 2))
		return (false);
	img = ft_life_img((*game)->sprites->heart, (*game)->player->life, &yx[1]);
	(*game)->player->last_hit = (*game)->time;
	ft_img_to_window((*game)->mlx, (*game)->sprites->wall, yx);
	ft_img_to_window((*game)->mlx, img, yx);
	(*game)->player->life -= 1;
	return (true);
}

bool	ft_hit_by_monster(t_game **game)
{
	uint16_t	yx[2];

	yx[0] = 0;
	yx[1] = 0;
	ft_life_minus(game, yx);
	if ((*game)->player->life == 0)
	{
		ft_printerr("You're dead\n");
		ft_end(game);
		exit(0);
	}
	return (true);
}