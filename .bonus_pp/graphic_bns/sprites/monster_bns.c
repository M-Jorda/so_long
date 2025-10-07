/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster_bns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 15:47:12 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

void	ft_load_monster(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*game)->sprites->monster =
		(mlx_image_t **) malloc(sizeof(mlx_image_t *) * 6);
	(*sprites)->monster[0] = ft_getsprite(game, PATH_BAT);
	(*sprites)->monster[1] = ft_getsprite(game, PATH_CRABE);
	(*sprites)->monster[2] = ft_getsprite(game, PATH_GHOST);
	(*sprites)->monster[3] = ft_getsprite(game, PATH_G_GHOST);
	(*sprites)->monster[4] = ft_getsprite(game, PATH_SPIDER);
	(*sprites)->monster[5] = NULL;
	i = -1;
	while (++i < 5)
		if (!(*sprites)->monster[i])
			ft_err_parse(game, map);
}

static t_monster	*ft_monster(mlx_image_t *img, uint16_t xy[2])
{
	t_monster	*monster;

	monster = (t_monster *) malloc(sizeof(t_monster));
	if (!monster)
		return (NULL);
	monster->actual_floor = ft_ran(6, 8);
	// ft_printerr("pos: %d/%d\n", xy[0], xy[1]);
	monster->x = xy[0];
	monster->y = xy[1];
	monster->life = 0;
	monster->img = img;
	return (monster);
}

bool	ft_is_monster(t_game *game, uint16_t yx[2])
{
	char	c;

	c = game->map_2d->map[yx[0]][yx[1]];
	if (c == 'B' || c == 'R' || c == 'G' || c == 'H' || c == 'S')
		return (true);
	return (false);
}

uint8_t	ft_get_monster_type(t_game *game, uint16_t yx[2])
{
	char	c;

	c = game->map_2d->map[yx[0]][yx[1]];
	if (c == 'B')
		return (0);
	if (c == 'R')
		return (1);
	if (c == 'G')
		return (2);
	if (c == 'H')
		return (3);
	if (c == 'S')
		return (4);
	return (-1);
}

static uint8_t	ft_get_monster(t_game *game, uint16_t yx[2])
{
	t_monster	**monster;
	uint8_t		num;

	monster = game->monster;
	num = -1;
	while (monster[++num])
	{
		if (monster[num]->x == yx[1] && monster[num]->y == yx[0])
			return (num);
	}
	return (-1);
}

bool	ft_initiate_monsters(t_game **game, uint16_t xy[2], char c)
{
	static uint16_t	num;
	t_monster		*monster;

	// ft_printerr("Ping ... ft_initiate_monsters 1");
	if (c == 'B')
		monster = ft_monster((*game)->sprites->collectible[0], xy);
	else if (c == 'R')
		monster = ft_monster((*game)->sprites->collectible[1], xy);
	else if (c == 'G')
		monster = ft_monster((*game)->sprites->collectible[2], xy);
	else if (c == 'H')
		monster = ft_monster((*game)->sprites->collectible[3], xy);
	else if (c == 'S')
		monster = ft_monster((*game)->sprites->collectible[4], xy);
	else
		return (true);
	if (!monster)
		return (false);
	// ft_printerr("num: %d\n", num);
	(*game)->monster[num] = monster;
	num++;
	// ft_printerr("Ping ... ft_initiate_monsters 1");
	return (true);
}

void	ft_kill_monster(t_game **game, uint16_t yx[2])
{
	t_monster	**monster;
	uint16_t	xy[2];
	uint8_t		num;

	xy[0] = yx[1];
	xy[1] = yx[0];
	num = ft_get_monster(*game, yx);
	monster = (*game)->monster;
	ft_img_to_window((*game)->mlx, ft_getfloor(game, xy), yx);
	(*game)->map_2d->map[yx[0]][yx[1]] = monster[num]->actual_floor;
}