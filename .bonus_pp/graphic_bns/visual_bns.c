/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:16:40 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

int	ft_img_to_window(mlx_t *mlx, mlx_image_t *img, uint16_t *yx)
{
	if (!img)
		return (0);
	// ft_printerr("%d, %d\n", yx[0], yx[1]);
	return (mlx_image_to_window(mlx, img, yx[1] * H_W, yx[0] * H_W));
}

// static mlx_image_t	*ft_floorloop(t_game **game, int *yx)
// {
// 	int tot;

// 	tot = (*game)->;
// 	if (tot % 2 == 1)
// 		return ((*game)->sprites->floor[1]);
// 	return ((*game)->sprites->floor[0]);
// }

bool	ft_floor(t_game **game, uint16_t *yx, uint8_t num)
{
	mlx_image_t	*floor;

	// ft_printerr("Ping: %d: %d/%d: %c\n", num, yx[1], yx[0],
	// 	(*game)->map_2d->map[yx[0]][yx[1]]);
	// if (num == 7 || num == 8)
	floor = (*game)->sprites->floor[num % 2];
	// else
		// floor = (*game)->sprites->floor[1];
	// ft_printerr("Ping ft_floor ... 2\n");
	if (!floor)
		return (false);
	return (ft_img_to_window((*game)->mlx, floor, yx));
}

static int	ft_collect(t_game **game, t_sprites *sprites, char c, uint16_t *i)
{
	int	j;
	int	img;
	int	floor;

	j = -1;
	while (++j < (*game)->nb_collectibles)
	{
		// ft_printerr("Ping ... before\n");
		// ft_printerr("num: %d\n", (*game)->collect[j]->actual_floor);
		if ((*game)->collect[j]->x == i[1] && (*game)->collect[j]->y == i[0])
		{
			floor = ft_floor(game, i, (*game)->collect[j]->actual_floor);
			break ;
		}
		// ft_printerr("Ping ... after\n");
	}
	// ft_printerr("Floor collect\n");
	if (c == 'C')
		img = ft_img_to_window((*game)->mlx, sprites->collectible[0], i);
	else if (c == 'L')
		img = ft_img_to_window((*game)->mlx, sprites->collectible[1], i);
	else
		img = ft_img_to_window((*game)->mlx, sprites->collectible[2], i);
	// ft_printerr("Ping ft_collect ... 2\n");
	// ft_printerr("Ping ft_collect ... 3\n");
	if (img < 0 && floor < 0)
		return (img);
	return (-1);
}

void	ft_prtheart(t_game **game)
{
	uint16_t	yx[2];

	yx[0] = 0;
	yx[1] = -1;
	while (++yx[1] < 3)
		ft_img_to_window((*game)->mlx, (*game)->sprites->heart[0], yx);
}

static int	ft_epw(t_game **game, t_sprites *sprites, char c, uint16_t *i)
{
	int	img;
	int	floor;

	// ft_printerr("Ping ft_epw ... 1\n");
	floor = false;
	if (c == 'E')
	img = ft_img_to_window((*game)->mlx, sprites->exit, i);
	else if (c == '1')
	img = ft_img_to_window((*game)->mlx, sprites->wall, i);
	else
	{
		// ft_printerr("Floor player\n");
		floor = ft_floor(game, i, (*game)->player->actual_floor);
		img = ft_img_to_window((*game)->mlx, sprites->player[0], i);
	}
	// ft_printerr("Ping ft_epw ... 2: %d, %d\n", img, floor);
	if (img < 0 && floor < 0)
		return (img);
	return (-1);
}

static int	ft_monster(t_game **game, t_sprites *sprites, char c, uint16_t *i)
{
	uint16_t	j;
	int	img;
	int	floor;

	floor = false;
	j = -1;
	while (++j < (*game)->nb_monsters)
	{
		// ft_printerr("ICI, nb: %d: %d/%d : %d/%d\n",(*game)->nb_monsters, i[1], i[0], (*game)->monster[j]->x, (*game)->monster[j]->y);
		if ((*game)->monster[j]->x == i[1] && (*game)->monster[j]->y == i[0])
		{
			// ft_printerr("OK\n");
			floor = ft_floor(game, i, (*game)->monster[j]->actual_floor);
			break ;
		}
	}
	if (c == 'B')
		img = ft_img_to_window((*game)->mlx, sprites->monster[0], i);
	else if (c == 'R')
		img = ft_img_to_window((*game)->mlx, sprites->monster[1], i);
	else if (c == 'G')
		img = ft_img_to_window((*game)->mlx, sprites->monster[2], i);
	else if (c == 'H')
		img = ft_img_to_window((*game)->mlx, sprites->monster[3], i);
	else
		img = ft_img_to_window((*game)->mlx, sprites->monster[4], i);
	if (img < 0 && floor < 0)
		return (img);
	return (-1);
}

void	ft_prtmove(t_game *game)
{
	uint16_t	bottom;

	bottom = game->map_2d->height - H_W;
	// ft_printerr("height: %i\n", bottom);
	mlx_resize_image(mlx_put_string(game->mlx, "Mov", 0, bottom), H_W, H_W);
	mlx_resize_image(mlx_put_string(game->mlx, "e: ", H_W, bottom), H_W, H_W);
	mlx_resize_image(mlx_put_string(game->mlx, ft_itoa(game->move), 2 * H_W, bottom), H_W, H_W);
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
void	ft_visual(t_game **game, char **map)
{
	char			c;
	// bool			is_imgok;
	uint16_t	i[2];

	// is_imgok = true;
	if (!game || !*game || !(*game)->map_2d || !map)
		return ;
	i[0] = -1;
	while (++i[0] < (uint8_t) (*game)->map_2d->grid_height)
	{
		i[1] = -1;
		while (++i[1] < (uint8_t) (*game)->map_2d->grid_width)
		{
			if (!map[i[0]] || !map[i[0]][i[1]])
				return ;
			c = map[i[0]][i[1]];
			// ft_printerr("%d/%d - %c\n", i[0], i[1], c);
			// ft_printerr("Ping ft_visual ... %d\n", i[0]);
			if (c >= '6' && c <= '8')
				ft_floor(game, i, c - '0');
			else if (c == 'C' || c == 'L' || c == 'M')
				ft_collect(game, (*game)->sprites, c, i);
			else if (c == 'E' || c == 'P' || c == '1')
				ft_epw(game, (*game)->sprites, c, i);
			else
				ft_monster(game, (*game)->sprites, c, i);
			// ft_printerr("Ping ft_visual ... %d\n", i[1]);
		}
		// ft_printerr("\n");
		// ft_printerr("Ping ... %d\n", i[0]);
	}
	ft_prtmove(*game);
	ft_prtheart(game);
	// ft_printerr("Ping ... DONE");
}
