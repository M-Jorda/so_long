/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/15 13:23:28 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:07:21 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

static inline void	ft_isexitgood(t_game **game)
{
	unsigned int	x;
	unsigned int	y;

	if ((*game)->nb_collected != (*game)->nb_collectibles)
		return ;
	x = (*game)->exit_xy[0];
	y = (*game)->exit_xy[1];
	mlx_image_to_window((*game)->mlx, (*game)->sprites->exit, x * H_W,
		y * H_W);
}

static void	ft_orientation(t_game **game, unsigned int *xy,
	unsigned int *new_xy)
{
	if (xy[1] - 1 == new_xy[1])
		(*game)->or_player = 0;
	else if (xy[0] + 1 == new_xy[0])
		(*game)->or_player = 1;
	else if (xy[1] + 1 == new_xy[1])
		(*game)->or_player = 2;
	else if (xy[0] - 1 == new_xy[0])
		(*game)->or_player = 3;
}

static inline void	ft_move(t_game **game, unsigned int **xy,
	unsigned int *new_xy)
{
	char	**map;

	map = (*game)->map_2d->map;
	mlx_image_to_window((*game)->mlx, (*game)->sprites->floor,
		(*xy)[0] * H_W, (*xy)[1] * H_W);
	if (map[new_xy[1]][new_xy[0]] == 'C')
	{
		map[new_xy[1]][new_xy[0]] = '0';
		(*game)->nb_collected++;
		ft_isexitgood(game);
	}
	ft_orientation(game, *xy, new_xy);
	mlx_image_to_window((*game)->mlx,
		(*game)->sprites->player[(*game)->or_player], new_xy[0] * H_W,
		new_xy[1] * H_W);
	(*xy)[1] = new_xy[1];
	(*xy)[0] = new_xy[0];
}

static inline void	ft_exit(t_game **game)
{
	if ((*game)->nb_collected != (*game)->nb_collectibles)
		return ;
	ft_printf("Well played, you won in %d moves.\n", (*game)->move);
	ft_end(game);
	exit(0);
}

void	ft_move_player(t_game **game, unsigned int **xy,
	unsigned int *new_xy, char **map)
{
	if (map[new_xy[1]][new_xy[0]] == '1')
		return ;
	else if (map[new_xy[1]][new_xy[0]] == 'E')
	{
		ft_exit(game);
		return ;
	}
	else if (map[new_xy[1]][new_xy[0]] == 'S')
	{
		ft_printf("you are dead\n");
		ft_end(game);
		exit(0);
	}
	if (*xy[0] != new_xy[0] || *xy[1] != new_xy[1])
		(*game)->move++;
	ft_move(game, xy, new_xy);
}
