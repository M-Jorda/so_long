/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling_bns.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 12:04:41 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

void	ft_clearloop(mlx_t *mlx, mlx_image_t *(*img), unsigned int size)
{
	unsigned int	i;

	i = -1;
	while (++i < size)
	{
		if (img[i])
			mlx_delete_image(mlx, img[i]);
	}
}

// void	ft_clearmonsters(mlx_t *mlx, mlx_image_t *(*monsters))
// {
// 	if (monsters[])
// }

/**
 * @brief Clears the sprites by deleting their textures.
 * 
 * This function is responsible for freeing the memory allocated for the textures
 * of the sprites. It deletes the textures for the wall, floor, collectible,
 * exit,
 * and player sprites.
 * 
 * @param sprites Pointer to the sprites structure.
 */
void	ft_clear_sprites(t_game **game, t_sprites *sprites)
{
	if (!sprites)
		return ;
	// ft_printerr("Ping ft_clear_sprites ... 1\n");
	ft_clearloop((*game)->mlx, sprites->floor, 3);
	// ft_printerr("Ping ft_clear_sprites ... 2\n");
	ft_clearloop((*game)->mlx, sprites->collectible, 3);
	ft_clearloop((*game)->mlx, sprites->heart, 3);
	// ft_printerr("Ping ft_clear_sprites ... 3\n");
	ft_clearloop((*game)->mlx, sprites->monster, 5);
	// ft_printerr("Ping ft_clear_sprites ... 4\n");
	ft_clearloop((*game)->mlx, sprites->player, 8);
	ft_clearloop((*game)->mlx, sprites->projectile, 6);
	mlx_delete_image((*game)->mlx, sprites->wall);
	// ft_printerr("Ping ft_clear_sprites ... 5\n");
	mlx_delete_image((*game)->mlx, sprites->exit);
	// ft_printerr("Ping ft_clear_sprites ... 6\n");
	// mlx_delete_image((*game)->mlx, sprites->player);
	// ft_printerr("Ping ft_clear_sprites ... 7\n");
	free(sprites);
	sprites = NULL;
}

/**
 * @brief Handles errors by printing an error message, clearing resources, and
 * exiting the program.
 * 
 * This function is called when there is an error in the program. It prints an
 * error
 * message, clears the allocated resources (sprites, images, MLX instance), and
 * then
 * exits the program with the specified exit code.
 * 
 * @param game Pointer to the game structure.
 * @param mess The error message to be displayed.
 * @param ext The exit code.
 */
void	ft_err(t_game **game, char *mess, int ext)
{
	ft_printerr("Error\n");
	if (mess)
		ft_printerr("%s\n", mess);
	ft_end(game);
	if (ext)
		exit(ext);
}
