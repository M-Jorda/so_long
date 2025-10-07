/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/15 13:23:28 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

static inline void	ft_isexitgood(t_game **game)
{
	uint16_t	x;
	uint16_t	y;

	if ((*game)->nb_collected != (*game)->nb_collectibles)
		return ;
	x = (*game)->exit_xy[0];
	y = (*game)->exit_xy[1];
	mlx_image_to_window((*game)->mlx, (*game)->sprites->exit, x * H_W,
		y * H_W);
}

int	ft_collect(t_collect **collect, uint16_t xy[2])
{
	uint8_t	i;

	i = -1;
	while (collect[++i])
	{
		if (xy[0] == collect[i]->x && xy[1] == collect[i]->y)
			return (collect[i]->actual_floor % 2);
	}
	return (-1);
}

int	ft_monster(t_monster **monster, uint16_t xy[2])
{
	uint8_t	i;

	i = -1;
	while (monster[++i])
	{
		if (xy[0] == monster[i]->x && xy[1] == monster[i]->y)
			return (monster[i]->actual_floor % 2);
	}
	return (-1);
}

mlx_image_t	*ft_getfloor(t_game **game, uint16_t *xy)
{
	// unsigned int	i;
	uint8_t		num;
	uint16_t	yx[2];
	char			c;

	// i = -1;
	// while (++i)
	// {
	c = (*game)->map_2d->map[xy[1]][xy[0]];
	if (c == 'P')
		num = (*game)->player->actual_floor;
	else if (c == 'C' || c == 'L' || c == 'M')
		num = ft_collect((*game)->collect, xy);
	else if (c < 60)
		num = (*game)->map_2d->map[xy[1]][xy[0]] - '0';
	else
		num = ft_monster((*game)->monster, xy);
	// ft_printerr("%d, %c\n", num, c);
	if (!(*game)->sprites->floor[0] || !(*game)->sprites->floor[1])
		return (NULL);
	yx[0] = xy[1];
	yx[1] = xy[0];
	ft_floor(game, yx, num);
	// mlx_image_to_window((*game)->mlx, (*game)->sprites->floor[num % 2],
	// 	xy[0] * H_W, xy[1] * H_W);
		
	// }
	return ((*game)->sprites->floor[num % 2]);
}

static inline int	ft_direction(uint16_t *xy, uint16_t *new_xy)
{
	if (xy[0] < new_xy[0])
		return (7);
	else if (xy[0] > new_xy[0])
		return (6);
	else if (xy[1] < new_xy[1])
		return (4);
	else
		return (5);
}

static inline void	ft_move(t_game **game, uint16_t **xy, uint16_t *new_xy)
{
	mlx_image_t	*floor;
	char		**map;
	char		c;

	map = (*game)->map_2d->map;
	floor = ft_getfloor(game, *xy);
	mlx_image_to_window((*game)->mlx, floor,
		(*xy)[0] * H_W, (*xy)[1] * H_W);
	c = map[new_xy[1]][new_xy[0]];
	if (c == 'C' || c == 'L' || c == 'M')
	{
		if (c == 'C')
			(*game)->nb_collected++;
		map[new_xy[1]][new_xy[0]] = '0';
		ft_isexitgood(game);
	}
	mlx_image_to_window((*game)->mlx, (*game)->sprites->player[ft_direction(*xy, new_xy)],
		new_xy[0] * H_W, new_xy[1] * H_W);
	(*xy)[1] = new_xy[1];
	(*xy)[0] = new_xy[0];
}

static inline void	ft_exit(t_game **game)
{
	if ((*game)->nb_collected != (*game)->nb_collectibles)
		return ;
}

void	ft_move_player(t_game **game, uint16_t **xy, uint16_t *new_xy, char **map)
{
	if (map[new_xy[1]][new_xy[0]] == '1')
		return ;
	else if (map[new_xy[1]][new_xy[0]] == 'E')
	{
		ft_exit(game);
		return ;
	}
	if (*xy[0] != new_xy[0] || *xy[1] != new_xy[1])
		ft_printf("move: %d\n", (*game)->move++);
	ft_move(game, xy, new_xy);
}
