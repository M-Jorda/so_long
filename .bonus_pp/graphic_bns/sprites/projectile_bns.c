/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projectile_bns.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 10:04:26 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

void	ft_load_prjectile(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*game)->sprites->projectile =
		(mlx_image_t **) malloc(sizeof(mlx_image_t *) * 7);
	if (!(*game)->sprites->projectile)
		ft_err_parse(game, map);
	(*sprites)->projectile[0] = ft_getsprite(game, PATH_PRO_START_Y);
	// ft_printerr("Ping ft_load_prjectile ... 2\n");
	(*sprites)->projectile[1] = ft_getsprite(game, PATH_PRO_START_X);
	// ft_printerr("Ping ft_load_prjectile ... 3\n");
	(*sprites)->projectile[2] = ft_getsprite(game, PATH_PRO_EXPLO);
	(*sprites)->projectile[3] = ft_getsprite(game, PATH_PRO_END);
	(*sprites)->projectile[4] = ft_getsprite(game, PATH_PRO_END_1);
	(*sprites)->projectile[5] = ft_getsprite(game, PATH_PRO_END_2);
	// ft_printerr("Ping ft_load_prjectile ... 4\n");
	(*sprites)->projectile[6] = NULL;
	i = -1;
	while (++i < 3)
		if (!(*sprites)->projectile[i])
			ft_err_parse(game, map);
}

void	ft_initiate_proj(t_game **game, uint16_t y, uint16_t x, int dir)
{
	if (y < 0 || x < 0 || dir < -1)
		ft_err(game, "Error", STD_ERR);
	(*game)->proj = malloc(sizeof(t_proj));
	(*game)->proj->x = x;
	(*game)->proj->y = y;
	(*game)->proj->dir = dir;
	(*game)->proj->explo = false;
	if (dir ==  -1)
		(*game)->proj->active = false;
	else
		(*game)->proj->active = true;
}

bool	ft_isproj_move_ok(t_game *game, uint16_t *yx)
{
	char	c;

	c = game->map_2d->map[yx[0]][yx[1]];
	if (c == 'S' || c == 'G' || c == 'H' || c == 'R' || c == 'B' || c == 'E')
		return (false);
	if (c == '1')
		return (false);
	return (true);
}

mlx_image_t	*ft_getimg(t_game *game, uint16_t *yx)
{
	t_sprites	*sprites;

	sprites = game->sprites;
	if (ft_is_collectible(game, yx))
		return (sprites->collectible[ft_getcollectible(game, yx)]);
	if (ft_is_monster(game, yx))
		return (sprites->monster[ft_get_monster_type(game, yx)]);
	// ft_printerr("WALL\n");
	return (sprites->wall);
}

static void	ft_printimg(t_game **game, uint16_t yx[2], int *booly)
{
	ft_img_to_window((*game)->mlx, ft_getimg(*game, yx), yx);
	(*booly)++;
}

void ft_explo_end(t_game **game)
{
	static int	booly;
    uint16_t 	yx[2];

    yx[0] = (*game)->proj->explo_yx[0];
    yx[1] = (*game)->proj->explo_yx[1];
    if ((*game)->proj->last_move <= (*game)->time - 0.6)
    {
		(*game)->proj->explo = false;
		booly = 0;
		if (ft_is_wall(*game, yx))
			ft_img_to_window((*game)->mlx, ft_getimg(*game, yx), yx);
		else if (ft_is_monster(*game, yx))
			ft_kill_monster(game, yx);
    }
    else if ((*game)->proj->last_move <= (*game)->time - 0.4)
    {
		if (booly == 2)
			ft_printimg(game, yx, &booly);
        ft_img_to_window((*game)->mlx, (*game)->sprites->projectile[5], yx);
    }
    else if ((*game)->proj->last_move <= (*game)->time - 0.2)
    {
		if (booly == 1)
			ft_printimg(game, yx, &booly);
        ft_img_to_window((*game)->mlx, (*game)->sprites->projectile[4], yx);
    }
    else
    {
		if (booly == 0)
			ft_printimg(game, yx, &booly);
        ft_img_to_window((*game)->mlx, (*game)->sprites->projectile[2], yx);
    }
}

// int	ft_is_collectible(t_game *game, char c, unsigned int *yx)
// {
// 	char	**map;

// 	map = game->map_2d->map;
// 	if (map[yx[0]][yx[1]] == 'C')
// 		return (0);
// 	if (map[yx[0]][yx[1]] == 'L')
// 		return (1);
// 	if (map[yx[0]][yx[1]] == 'M')
// 		return (2);
// 	return (-1);
// }

void	ft_proj_explo(t_game **game, uint16_t *yx)
{
	char		**map;
	uint16_t	xy[2];

	(*game)->proj->active = false;
	map = (*game)->map_2d->map;
	ft_printerr("char x/y - %d/%d: %c\n", yx[1], yx[0], map[yx[0]][yx[1]]);
	xy[0] = (*game)->proj->old_yx[1];
	xy[1] = (*game)->proj->old_yx[0];
	(*game)->proj->explo_yx[1] = yx[1];
	(*game)->proj->explo_yx[0] = yx[0];
	ft_img_to_window((*game)->mlx, ft_getfloor(game, xy), (*game)->proj->old_yx);
	if (ft_is_collectible(*game, xy))
		ft_img_to_window((*game)->mlx, (*game)->sprites->collectible[ft_getcollectible(*game, xy)], xy);
	// if (map[xy[0]][xy[1]] == 'C' || map[xy[0]][xy[1]] == 'L' || map[xy[0]][xy[1]] == 'M')
	// 	ft_img_to_window((*game)->mlx, (*game)->sprites->collectible, (*game)->proj->old_yx);
	// ft_img_to_window((*game)->mlx, (*game)->sprites->projectile[2], yx);
	(*game)->proj->last_move = (*game)->time;
	(*game)->proj->explo = true;
	// map[1];
	// if (map[yx[0]][yx[1]] == '1')
	// 	ft_img_to_window((*game)->mlx, (*game)->sprites->wall, yx);
	ft_printerr("End\n");
}

static void	ft_proj_move(t_game **game, uint16_t *x, uint16_t *y, uint16_t *yx)
{
	uint16_t	xy[2];
	uint16_t	old_yx[2];
	uint8_t		dir;
	// char		**map;

	// map = (*game)->map_2d->map;
	// ft_printmap(*game, map);
	// ft_printerr("Ping %d/%d: %c - %d/%d: %c\n", *x, *y, map[*y][*x], yx[1], yx[0], map[yx[0]][yx[1]]);
	xy[0] = *x;
	xy[1] = *y;
	old_yx[0] = *y;
	old_yx[1] = *x;
	dir = (*game)->proj->dir;
	ft_img_to_window((*game)->mlx, ft_getfloor(game, xy), old_yx);
	if (ft_is_collectible(*game, old_yx))
		ft_img_to_window((*game)->mlx, (*game)->sprites->collectible[ft_getcollectible(*game, old_yx)], old_yx);
	ft_img_to_window((*game)->mlx, (*game)->sprites->projectile[dir % 2], yx);
	*y = yx[0];
	*x = yx[1];
	(*game)->proj->last_move = (*game)->time;
}

void	ft_proj_on(t_game **game, uint16_t *x, uint16_t *y, uint8_t dir)
{
	uint16_t	yx[2];

	if (x < 0 || y < 0 || dir < 0)
		ft_err(game, "Error", STD_ERR);
	yx[0] = *y;
	yx[1] = *x;
	// if ((*game)->map_2d->map[yx[0]][yx[1]] == '1')
	// 	ft_proj_explo(game, yx);
	(*game)->proj->old_yx[0] = *y;
	(*game)->proj->old_yx[1] = *x;
	// ft_printerr("ICI\n");
	if (dir == 0)
		yx[0] -= 1;
	else if (dir == 1)
		yx[1] += 1;
	else if (dir == 2)
		yx[0] += 1;
	else
		yx[1] -= 1;
	// ft_printerr("Ping ft_proj_on\n");
	if (ft_isproj_move_ok(*game, yx))
		ft_proj_move(game, x, y, yx);
	else
		ft_proj_explo(game, yx);
}
