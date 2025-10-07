/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 12:41:56 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:10:40 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

/**
 * @brief Initializes the game structure and its components.
 * 
 * This function allocates memory for the game structure and its map component.
 * It initializes the mlx instance with the map dimensions and loads the game
 * sprites.
 * If any allocation fails, it calls the error handling function.
 * 
 * @param game Pointer to the game structure.
 * @param map The game map.
 */
static inline void	ft_initialising(t_game **game, char **map)
{
	mlx_t	*mlx;

	*game = (t_game *) ft_get_malloc(NULL, sizeof(t_game), map);
	(*game)->map_2d = (t_map *) ft_get_malloc(game, sizeof(t_map), map);
	(*game)->map_2d->width = ft_strlen(map[0]) * H_W;
	(*game)->map_2d->height = ft_count_arr(map) * H_W;
	mlx = mlx_init((*game)->map_2d->width,
			(*game)->map_2d->height, NAME, true);
	if (!mlx)
		ft_err(game, ERR_MALL_M, ENOMEM);
	(*game)->mlx = mlx;
	ft_getsprites(game, &(*game)->sprites, map);
	(*game)->nb_collected = 0;
	(*game)->nb_collectibles = 0;
	(*game)->move = 0;
	(*game)->map_2d->grid_height = ft_count_arr(map);
	(*game)->map_2d->grid_width = ft_strlen(map[0]);
	(*game)->or_player = 2;
	(*game)->map_2d->map = (char **)ft_get_malloc(game, sizeof(char *)
			* ((*game)->map_2d->grid_height + 1), map);
}

/**
 * @brief Creates a cell in the game map grid.
 * 
 * This function allocates and assigns the appropriate image to the cell based
 * on the map character.
 * It checks if the game, mlx instance, and sprites are valid before proceeding.
 * If the character corresponds to a valid sprite, it converts the texture to an
 * image and assigns it to the cell.
 * If any error occurs during this process, it returns true.
 * 
 * @param game Pointer to the game structure.
 * @param sprites Pointer to the sprites structure.
 * @param x The x-coordinate of the cell.
 * @param y The y-coordinate of the cell.
 * @param c The character representing the cell type.
 * @return true if an error occurred, false otherwise.
 */
static bool	ft_getcell(t_game **game, int x, int y, char c)
{
	if (!game || !*game || !(*game)->mlx || !(*game)->sprites)
		return (true);
	if ((c == '1' && !(*game)->sprites->wall)
		|| (c == '0' && !(*game)->sprites->floor)
		|| (c == 'C' && !(*game)->sprites->collectible)
		|| (c == 'P' && !(*game)->sprites->player)
		|| (c == 'E' && !(*game)->sprites->exit)
		|| (c == 'S' && !(*game)->sprites->spider))
		return (true);
	(*game)->map_2d->map[y][x] = c;
	return (false);
}

static void	ft_pec(t_game **game, char **map)
{
	int	i;
	int	j;

	i = -1;
	while (map[++i])
	{
		j = -1;
		while (map[i][++j])
		{
			if (map[i][j] == 'P')
			{
				(*game)->x_player = j;
				(*game)->y_player = i;
			}
			else if (map[i][j] == 'E')
			{
				(*game)->exit_xy[0] = j;
				(*game)->exit_xy[1] = i;
			}
		}
	}
}

static inline void	ft_malloc(t_game **game, char **map)
{
	int	y;

	y = -1;
	while (++y < (*game)->map_2d->grid_height)
	{
		(*game)->map_2d->map[y] = (char *)calloc(sizeof(char),
				((*game)->map_2d->grid_width + 1));
		if (!(*game)->map_2d->map[y])
			ft_err_parse(game, map);
	}
}

/**
 * @brief Parses the map and initializes the game map grid.
 * 
 * This function allocates memory for the game map grid and populates it with
 * cells.
 * It counts the number of collectibles and identifies the player's starting
 * position.
 * If any allocation fails, it calls the error handling function.
 * 
 * @param game_ptr Pointer to the game structure.
 * @param map The game map.
 */
void	initialize_game_map(t_game **game_ptr, char **map)
{
	t_game	*game;
	int		x;
	int		y;

	ft_initialising(&game, map);
	ft_malloc(&game, map);
	y = -1;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
		{
			if (map[y][x] == 'C')
				(game->nb_collectibles)++;
			if (ft_getcell(&game, x, y, map[y][x]))
				ft_err_parse(&game, map);
		}
		game->map_2d->map[y][x] = '\0';
	}
	game->map_2d->map[y] = NULL;
	ft_pec(&game, map);
	*game_ptr = game;
}
