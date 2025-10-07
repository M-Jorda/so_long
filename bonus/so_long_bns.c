/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 12:45:17 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:03:26 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/so_long_bonus.h"

/**
 * @brief Main function to start the game loop.
 * 
 * This function initializes the visual representation of the game map and starts
 * the main game loop using the MLX library. It is responsible for rendering the
 * game map and handling user inputs.
 * 
 * @param game Pointer to the game structure.
 */
void	so_long(t_game **game)
{
	ft_visual(game, (*game)->sprites, (*game)->map_2d->map);
	mlx_key_hook((*game)->mlx, &ft_movehook, (void *) game);
	mlx_loop((*game)->mlx);
}
