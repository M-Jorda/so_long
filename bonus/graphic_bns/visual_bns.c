/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:16:40 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:05:04 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

static void	ft_ceps(t_game **game, char c, int *i)
{
	if (c == 'E')
		mlx_image_to_window((*game)->mlx, (*game)->sprites->wall,
			i[1] * H_W, i[0] * H_W);
	else if (c == 'P')
		mlx_image_to_window((*game)->mlx, (*game)->sprites->player[2],
			i[1] * H_W, i[0] * H_W);
	else if (c == 'C')
		mlx_image_to_window((*game)->mlx, (*game)->sprites->collectible,
			i[1] * H_W, i[0] * H_W);
	else
		mlx_image_to_window((*game)->mlx, (*game)->sprites->spider,
			i[1] * H_W, i[0] * H_W);
}

void	ft_wall_floor(t_game **game, t_sprites *sprite, char **map, int *i)
{
	if (map[i[0]][i[1]] == '1')
		mlx_image_to_window((*game)->mlx, sprite->wall,
			i[1] * H_W, i[0] * H_W);
	else
		mlx_image_to_window((*game)->mlx, sprite->floor,
			i[1] * H_W, i[0] * H_W);
}

/**
 * @brief Displays the visual representation of the game map.
 * 
 * This function is responsible for displaying the visual representation of the
 * game map. It loops through the 2D map array and places each cell's image at
 * the appropriate position in the game window using the MLX library.
 * 
 * @param game Pointer to the game structure.
 * @param map The 2D map array containing the cells.
 */
void	ft_visual(t_game **game, t_sprites *sprite, char **map)
{
	int	i[2];

	if (!game || !*game || !(*game)->map_2d || !map)
		return ;
	i[0] = -1;
	while (++i[0] < (*game)->map_2d->grid_height)
	{
		i[1] = -1;
		while (++i[1] < (*game)->map_2d->grid_width)
		{
			if (!map[i[0]] || !map[i[0]][i[1]])
				return ;
			ft_wall_floor(game, sprite, map, i);
			if (map[i[0]][i[1]] == 'C' || map[i[0]][i[1]] == 'E'
					|| map[i[0]][i[1]] == 'P' || map[i[0]][i[1]] == 'S')
				ft_ceps(game, map[i[0]][i[1]], i);
		}
	}
	ft_prtmove(*game);
}
