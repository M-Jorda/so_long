/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 14:54:09 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

void	ft_initiate_player(t_game **game, char **map)
{
	t_player	*player;

	(*game)->x_player = 0;
	(*game)->y_player = 0;
	(*game)->move = 0;
	player = (t_player *) ft_get_malloc(game, sizeof(t_player), map);
	player->x = 0;
	player->y = 0;
	player->life = 6;
	player->mana = 3;
	player->exp = 0;
	player->level = 0;
	player->move = 0;
	player->collected = 0;
	player->last_hit = 2;
	(*game)->player = player;
}

static void	ft_load_heart(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*sprites)->heart = (mlx_image_t **) malloc(sizeof(mlx_image_t *) * 4);
	if (!(*sprites)->heart)
		ft_err_parse(game, map);
	// ft_printerr("Ping ft_load_prjectile ... 1\n");
	(*sprites)->heart[0] = ft_getsprite(game, PATH_HEART_F);
	// ft_printerr("Ping ft_load_prjectile ... 2\n");
	(*sprites)->heart[1] = ft_getsprite(game, PATH_HEART_H);
	// ft_printerr("Ping ft_load_prjectile ... 3\n");
	(*sprites)->heart[2] = ft_getsprite(game, PATH_HEART_E);
	// ft_printerr("Ping ft_load_prjectile ... 4\n");
	(*sprites)->heart[3] = NULL;
	i = -1;
	while (++i < 3)
		if (!(*sprites)->heart[i])
			ft_err_parse(game, map);
	// ft_printerr("Ping ft_load_prjectile ... 5\n");
}

void	ft_load_player(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*game)->sprites->player =
		(mlx_image_t **) malloc(sizeof(mlx_image_t *) * 9);
	if (!(*game)->sprites->player)
		ft_err_parse(game, map);
	(*sprites)->player[0] = ft_getsprite(game, PATH_P_S_F);
	(*sprites)->player[1] = ft_getsprite(game, PATH_P_S_B);
	(*sprites)->player[2] = ft_getsprite(game, PATH_P_S_L);
	(*sprites)->player[3] = ft_getsprite(game, PATH_P_S_R);
	(*sprites)->player[4] = ft_getsprite(game, PATH_P_M_F);
	(*sprites)->player[5] = ft_getsprite(game, PATH_P_M_B);
	(*sprites)->player[6] = ft_getsprite(game, PATH_P_M_L);
	(*sprites)->player[7] = ft_getsprite(game, PATH_P_M_R);
	(*sprites)->player[8] = NULL;
	i = -1;
	while (++i < 8)
		if (!(*sprites)->player[i])
			ft_err_parse(game, map);
	ft_load_prjectile(game, sprites, map);
	ft_load_heart(game, sprites, map);
}