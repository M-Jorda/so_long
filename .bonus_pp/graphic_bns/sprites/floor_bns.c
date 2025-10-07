/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_bns.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:48:55 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

// mlx_image_t	*ft_getfloor(t_game **game, uint16_t *xy)
// {
// 	// unsigned int	i;
// 	uint8_t		num;
// 	uint16_t	yx[2];
// 	char			c;

// 	// i = -1;
// 	// while (++i)
// 	// {
// 	c = (*game)->map_2d->map[xy[1]][xy[0]];
// 	if (c == 'P')
// 		num = (*game)->player->actual_floor;
// 	else if (c == 'C' || c == 'L' || c == 'M')
// 		num = ft_collect((*game)->collect, xy);
// 	else if (c < 60)
// 		num = (*game)->map_2d->map[xy[1]][xy[0]] - '0';
// 	else
// 		num = ft_monster((*game)->monster, xy);
// 	// ft_printerr("%d, %c\n", num, c);
// 	if (!(*game)->sprites->floor[0] || !(*game)->sprites->floor[1])
// 		return (NULL);
// 	yx[0] = xy[1];
// 	yx[1] = xy[0];
// 	ft_floor(game, yx, num);
// 	// mlx_image_to_window((*game)->mlx, (*game)->sprites->floor[num % 2],
// 	// 	xy[0] * H_W, xy[1] * H_W);
		
// 	// }
// 	return ((*game)->sprites->floor[num % 2]);
// }

void	ft_load_floor(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*game)->sprites->floor =
		(mlx_image_t **) malloc(sizeof(mlx_image_t *) * 3);
	(*sprites)->floor[0] = ft_getsprite(game, PATH_FLOOR_1);
	(*sprites)->floor[1] = ft_getsprite(game, PATH_FLOOR_2);
	(*sprites)->floor[2] = NULL;
	i = -1;
	while (++i < 2)
		if (!(*sprites)->floor[i])
			ft_err_parse(game, map);
}

bool	ft_is_wall(t_game *game, uint16_t yx[2])
{
	if (game->map_2d->map[yx[0]][yx[1]] == '1')
		return (true);
	return (false);
}
