/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_loader_bns.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 16:32:20 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/so_long_bonus_pp.h"

/**
 * @brief Loops through the original texture to resize it.
 * 
 * This function copies pixels from the original texture to the resized texture
 * based on the new dimensions.
 * It calculates the source and destination indices for each pixel and copies
 * the pixel data.
 * 
 * @param resize Pointer to the resized texture.
 * @param original The original texture.
 * @param height The height of the resized texture.
 * @param width The width of the resized texture.
 */
static void	ft_loop(mlx_texture_t **resize, mlx_texture_t *original,
	uint32_t height, uint32_t width)
{
	uint32_t	src[2];
	uint32_t	index[2];
	uint32_t	i[2];
	uint32_t	j;

	i[0] = -1;
	while (++(i[0]) < height)
	{
		i[1] = -1;
		while (++(i[1]) < width)
		{
			src[0] = (i[1] * original->width) / width;
			src[1] = (i[0] * original->height) / height;
			index[0] = (src[1] * original->width + src[0])
				* original->bytes_per_pixel;
			index[1] = (i[0] * width + i[1]) * (*resize)->bytes_per_pixel;
			j = -1;
			while (++j < original->bytes_per_pixel)
				(*resize)->pixels[index[1] + j]
					= original->pixels[index[0] + j];
		}
	}
}

/**
 * @brief Resizes a given texture to the specified height and width.
 * 
 * This function allocates memory for the resized texture and copies the pixels
 * from the original texture.
 * It initializes the resized texture's dimensions and pixel data.
 * If the original texture is NULL, it returns NULL.
 * 
 * @param sprite The original texture.
 * @param height The height of the resized texture.
 * @param width The width of the resized texture.
 * @return mlx_texture_t* The resized texture.
 */
mlx_texture_t	*ft_resize_texture(mlx_texture_t *sprite,
	uint32_t height, uint32_t width)
{
	mlx_texture_t	*resized;

	if (!sprite)
		return (NULL);
	resized = (mlx_texture_t *) malloc(sizeof(mlx_texture_t));
	resized->height = height;
	resized->width = width;
	resized->bytes_per_pixel = sprite->bytes_per_pixel;
	resized->pixels = malloc(height * width * sprite->bytes_per_pixel);
	ft_loop(&resized, sprite, height, width);
	mlx_delete_texture(sprite);
	return (resized);
}

mlx_image_t	*ft_getsprite(t_game **game, char *path)
{
	mlx_texture_t	*txture;
	mlx_image_t		*sprite;

	txture = ft_resize_texture(mlx_load_png(path), H_W, H_W);
	if (!txture)
		return (NULL);
	sprite = mlx_texture_to_image((*game)->mlx, txture);
	mlx_delete_texture(txture);
	return (sprite);
}

/**
 * @brief Loads and resizes the game sprites.
 * 
 * This function allocates memory for the sprites structure and loads the game
 * sprites from files.
 * It resizes the sprites to the appropriate dimensions and assigns them to the
 * sprites structure.
 * If any allocation or loading fails, it calls the error handling function.
 * 
 * @param game Pointer to the game structure.
 * @param sprites Pointer to the sprites structure.
 * @param map The game map.
 */
void	ft_getsprites(t_game **game, t_sprites **sprites, char **map)
{
	(*game)->sprites = (t_sprites *) malloc(sizeof(t_sprites));
	if (!(*game)->sprites)
		ft_err_parse(game, map);
	ft_load_collect(game, sprites, map);
	ft_load_monster(game, sprites, map);
	ft_load_floor(game, sprites, map);
	(*sprites)->wall = ft_getsprite(game, PATH_WALL);
	if (!(*sprites)->wall)
		ft_err_parse(game, map);
	(*sprites)->exit = ft_getsprite(game, PATH_EXIT);
	if (!(*sprites)->exit)
		ft_err_parse(game, map);
	ft_load_player(game, sprites, map);
}

void	ft_initiate_sprites(t_game **game, char **map)
{
	uint16_t	xy[2];
	
	(*game)->collect = (t_collect **) malloc(sizeof(t_collect) *
		(*game)->nb_collectibles);
	(*game)->monster = (t_monster **) malloc(sizeof(t_monster) *
		(*game)->nb_monsters);
	// ft_printerr("Ping ft_initiate_sprites ... 1\n");
	xy[1] = -1;
	while (map[++(xy[1])])
	{
		xy[0] = -1;
		while (map[xy[1]][++(xy[0])])
		{
			if (map[xy[1]][(xy[0])] == 'E')
			{	
				(*game)->exit_xy[0] = xy[0];
				(*game)->exit_xy[1] = xy[1];
			}
			ft_initiate_collect(game, xy, map[xy[1]][xy[0]]);
			ft_initiate_monsters(game, xy, map[xy[1]][xy[0]]);
			if (map[xy[1]][xy[0]] == '0')
			{
				map[xy[1]][xy[0]] = ft_itoa(ft_ran(6, 8))[0];
			}
			// ft_printerr("%c", map[xy[1]][xy[0]]);
		}
		// ft_printerr("\n");
	}
	// ft_printerr("Ping ft_initiate_sprites ... DONE\n");
}
