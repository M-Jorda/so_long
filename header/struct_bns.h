/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_bns.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 17:37:39 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 15:08:24 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_BNS_H
# define STRUCT_BNS_H

# include "../lib/MLX42/include/MLX42/MLX42.h"

typedef struct s_sprites
{
	mlx_image_t	*wall;
	mlx_image_t	*floor;
	mlx_image_t	*collectible;
	mlx_image_t	*exit;
	mlx_image_t	**player;
	mlx_image_t	*spider;
}	t_sprites;

typedef struct s_map
{
	int			width;
	int			height;
	int			grid_width;
	int			grid_height;
	char		**map;
}	t_map;

typedef struct s_game
{
	mlx_t		*mlx;
	t_map		*map_2d;
	t_sprites	*sprites;
	char		**map_temp;
	int			nb_collectibles;
	int			nb_collected;
	int			x_player;
	int			y_player;
	int			or_player;
	int			move;
	int			exit_xy[2];
}	t_game;

#endif