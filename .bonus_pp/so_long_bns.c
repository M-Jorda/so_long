/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 12:45:17 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/so_long_bonus_pp.h"

// mlx_image_t	*ft_changecollect(t_game **game, char *path)
// {
// 	mlx_image_t		*img;
// 	mlx_texture_t	*txture;

// 	txture = ft_resize_texture(mlx_load_png(path), (*game)->map_2d->width,
// 		(*game)->map_2d->height);
// 	if (!txture)
// 		ft_err(game, ERR_MALL_M, ENOMEM);
// 	mlx_delete_image((*game)->mlx, (*game)->sprites->collectible);
// 	img = mlx_texture_to_image((*game)->mlx, txture);
// 	mlx_image_to_window((*game)->mlx, img, );
// 	(*game)->sprites->collectible
// }

// void	ft_changecollectibles(void *param)
// {
// 	static int	times;
// 	t_game		**game;

// 	game = (t_game **) param;
// 	if (times % 3 == 1)
// 	{
// 		(*game)->sprites->collectible = ft_changecollec(game, PATH_COLLECTIBLE_1);
// 	}
// }

/**
 * @brief Main function to start the game loop.
 * 
 * This function initialfizes the visual representation of the game map and starts
 * the main game loop using the MLX library. It is responsible for rendering the
 * game map and handling user inputs.
 * 
 * @param game Pointer to the game structure.
 */
void	so_long(t_game **game)
{
	mlx_texture_t	*icon;

	// ft_printmap(*game, (*game)->map_2d->map);
	// ft_printerr("Ping so_long ... 0\n");
	icon = mlx_load_png(PATH_BAT);
	mlx_set_icon((*game)->mlx, icon);
	mlx_delete_texture(icon);
	// ft_printerr("Ping so_long ... 1\n");
	ft_visual(game, (*game)->map_2d->map);
	// ft_printerr("Ping so_long ... 2\n");
	mlx_loop_hook((*game)->mlx, &ft_realtime, (void *) game);
	mlx_key_hook((*game)->mlx, &ft_movehook, (void *) game);
	// ft_printerr("Ping so_long ... 3\n");
	mlx_loop((*game)->mlx);
}
