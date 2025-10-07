/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling_bns.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 12:04:41 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:10:50 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

void	ft_clearloop(mlx_t *mlx, mlx_image_t *(*img), unsigned int size)
{
	unsigned int	i;

	if (!img || !(*img))
		return ;
	i = -1;
	while (++i < size)
	{
		if (img[i])
			mlx_delete_image(mlx, img[i]);
	}
	free(img);
}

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
	if (sprites->wall)
		mlx_delete_image((*game)->mlx, sprites->wall);
	if (sprites->floor)
		mlx_delete_image((*game)->mlx, sprites->floor);
	if (sprites->collectible)
		mlx_delete_image((*game)->mlx, sprites->collectible);
	if (sprites->exit)
		mlx_delete_image((*game)->mlx, sprites->exit);
	if (sprites->spider)
		mlx_delete_image((*game)->mlx, sprites->spider);
	ft_clearloop((*game)->mlx, sprites->player, 5);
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

void	*ft_get_malloc(t_game **game, int size, char **map)
{
	void	*temp;

	if (!size)
		ft_err_parse(game, map);
	temp = malloc(size);
	if (!temp)
		ft_err_parse(game, map);
	return (temp);
}
