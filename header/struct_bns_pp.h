/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct_bns++.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 17:37:39 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:30:22 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_BNS_PP_H
# define STRUCT_BNS_PP_H

# include "../lib/MLX42/include/MLX42/MLX42.h"

typedef struct s_sprites
{
	mlx_image_t		**floor;
	mlx_image_t		**collectible;
	mlx_image_t		**monster;
	mlx_image_t		**player;
	mlx_image_t		**projectile;
	mlx_image_t		**heart;
	mlx_image_t		*wall;
	mlx_image_t		*exit;
}	t_sprites;

typedef struct s_map
{
	int			width;
	int			height;
	int			grid_width;
	int			grid_height;
	char		**map;
}	t_map;

typedef struct s_monster
{
	uint16_t	x;
	uint16_t	y;
	uint8_t		life;
	uint8_t		actual_floor;
	mlx_image_t	*img;
}	t_monster;

typedef struct s_collect
{
	uint16_t	x;
	uint16_t	y;
	uint8_t		action;
	uint8_t		actual_floor;
	mlx_image_t	*img;
}	t_collect;

typedef struct s_proj
{
	uint16_t	x;
	uint16_t	y;
	uint16_t	old_yx[2];
	uint8_t		dir;
	double		last_move;
	bool		active;
	uint8_t		explo_yx[2];
	bool		explo;
}	t_proj;

typedef struct s_player
{
	uint16_t	x;
	uint16_t	y;
	uint16_t	exp;
	uint16_t	move;
	uint8_t		life;
	uint8_t		mana;
	uint8_t		level;
	uint8_t		collected;
	uint8_t		actual_floor;
	int			last_hit;
}	t_player;

typedef struct s_game
{
	mlx_t		*mlx;
	t_map		*map_2d;
	t_sprites	*sprites;
	t_player	*player;
	t_proj		*proj;
	t_monster	**monster;
	t_collect	**collect;
	double		time;
	char		**map_temp;
	int			nb_collectibles;
	uint8_t		nb_monsters;
	uint8_t		nb_floors;
	int			nb_collected;
	int			x_player;
	int			y_player;
	int			move;
	int			exit_xy[2];
}	t_game;

#endif