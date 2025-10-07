/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_loader_bns.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 16:32:20 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:03:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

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
static inline mlx_texture_t	*ft_resize_texture(t_game **game,
	mlx_texture_t *sprite, char **map)
{
	mlx_texture_t	*resized;

	if (!sprite)
		return (NULL);
	resized = (mlx_texture_t *) malloc(sizeof(mlx_texture_t));
	if (!resized)
		ft_err_parse(game, map);
	resized->height = H_W;
	resized->width = H_W;
	resized->bytes_per_pixel = sprite->bytes_per_pixel;
	resized->pixels = malloc(H_W * H_W
			* sprite->bytes_per_pixel);
	if (!resized->pixels)
		ft_err_parse(game, map);
	ft_loop(&resized, sprite, H_W, H_W);
	mlx_delete_texture(sprite);
	return (resized);
}

mlx_image_t	*ft_getsprite(t_game **game, char *path, char **map)
{
	mlx_texture_t	*txture;
	mlx_image_t		*sprite;

	txture = ft_resize_texture(game, mlx_load_png(path), map);
	if (!txture)
	{
		ft_free_vctr((void **) map);
		ft_err(game, INV_TXTURE, STD_ERR);
	}
	sprite = mlx_texture_to_image((*game)->mlx, txture);
	mlx_delete_texture(txture);
	return (sprite);
}

void	ft_load_player(t_game **game, t_sprites **sprites, char **map)
{
	uint8_t	i;

	(*sprites)->player
		= (mlx_image_t **) malloc(sizeof(mlx_image_t *) * 5);
	if (!(*game)->sprites->player)
		ft_err_parse(game, map);
	(*sprites)->player[0] = ft_getsprite(game, PATH_PLAYER_B_BNS, map);
	(*sprites)->player[1] = ft_getsprite(game, PATH_PLAYER_R_BNS, map);
	(*sprites)->player[2] = ft_getsprite(game, PATH_PLAYER_F_BNS, map);
	(*sprites)->player[3] = ft_getsprite(game, PATH_PLAYER_L_BNS, map);
	(*sprites)->player[4] = NULL;
	i = -1;
	while (++i < 4)
		if (!(*sprites)->player[i])
			ft_err_parse(game, map);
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
	(*sprites)->collectible = ft_getsprite(game, PATH_COLL_BNS, map);
	if (!(*sprites)->collectible)
		ft_err_parse(game, map);
	(*sprites)->floor = ft_getsprite(game, PATH_FLOOR_BNS, map);
	if (!(*sprites)->floor)
		ft_err_parse(game, map);
	(*sprites)->wall = ft_getsprite(game, PATH_WALL_BNS, map);
	if (!(*sprites)->wall)
		ft_err_parse(game, map);
	(*sprites)->exit = ft_getsprite(game, PATH_EXIT_BNS, map);
	if (!(*sprites)->exit)
		ft_err_parse(game, map);
	(*sprites)->spider = ft_getsprite(game, PATH_SPIDER_BNS, map);
	if (!(*sprites)->spider)
		ft_err_parse(game, map);
	ft_load_player(game, sprites, map);
}
