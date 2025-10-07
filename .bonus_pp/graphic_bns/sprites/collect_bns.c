/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collect_bns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:50:45 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

void	ft_load_collect(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*game)->sprites->collectible =
		(mlx_image_t **) malloc(sizeof(mlx_image_t *) * 4);
	(*sprites)->collectible[0] = ft_getsprite(game, PATH_COLLECTIBLE_1);
	(*sprites)->collectible[1] = ft_getsprite(game, PATH_COLLECTIBLE_2);
	(*sprites)->collectible[2] = ft_getsprite(game, PATH_COLLECTIBLE_3);
	(*sprites)->collectible[3] = NULL;
	i = -1;
	while (++i < 3)
		if (!(*sprites)->collectible[i])
			ft_err_parse(game, map);
}

static t_collect	*ft_collect(mlx_image_t *img, uint16_t xy[2], uint8_t action)
{
	t_collect	*collect;

	collect = (t_collect *) malloc(sizeof(t_collect));
	if (!collect)
		return (NULL);
	collect->actual_floor = ft_ran(6, 8);
	// ft_printerr("ran: %d\n", collect->actual_floor);
	collect->x = xy[0];
	collect->y = xy[1];
	collect->action = action;
	collect->img = img;
	return (collect);
}

uint8_t	ft_getcollectible(t_game *game, uint16_t yx[2])
{
	char	c;

	c = game->map_2d->map[yx[0]][yx[1]];
	if (c == 'C')
		return (0);
	if (c == 'L')
		return (1);
	if (c == 'M')
		return (2);
	return (-1);
}

bool	ft_is_collectible(t_game *game, uint16_t yx[2])
{
	char	c;

	c = game->map_2d->map[yx[0]][yx[1]];
	if (c == 'C' || c == 'L' || c == 'M')
		return (true);
	return (false);
}

bool	ft_initiate_collect(t_game **game, uint16_t xy[2], char c)
{
	static uint16_t	num;
	t_collect		*collect;

	// ft_printerr("collect: %d\n", num);
	if (c == 'L')
		collect = ft_collect((*game)->sprites->collectible[0], xy, 1);
	else if (c == 'M')
		collect = ft_collect((*game)->sprites->collectible[1], xy, 2);
	else if (c =='C')
		collect = ft_collect((*game)->sprites->collectible[2], xy, 3);
	else
		return (true);
	if (!collect)
		return (false);
	(*game)->collect[num] = collect;
	num++;
	return (true);
}
