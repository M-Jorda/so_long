/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bns.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 12:41:56 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

void	*ft_get_malloc(t_game **game, uint32_t size, char **map)
{
	void	*temp;

	if (!size)
		ft_err_parse(game, map);
	temp = malloc(size);
	if (!temp)
		ft_err_parse(game, map);
	return (temp);
}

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
	*game = (t_game *) ft_get_malloc(game, sizeof(t_game), map);
	(*game)->map_2d = (t_map *) ft_get_malloc(game, sizeof(t_map), map);
	(*game)->map_2d->width = ft_strlen(map[0]) * H_W;
	(*game)->map_2d->height = ft_count_arr(map) * H_W;
	// ft_printerr("Ping ft_initialising ... 1\n");
	(*game)->mlx = mlx_init((*game)->map_2d->width,
		(*game)->map_2d->height, NAME, true);
	// ft_printerr("Ping ft_initialising ... 1\n");
	if (!(*game)->mlx)
		ft_err(game, ERR_MALL_M, ENOMEM);
	// ft_printerr("Ping ft_initialising ... 1\n");
	(*game)->nb_collected = 0;
	(*game)->nb_monsters = 0;
	(*game)->nb_floors = -1;
	(*game)->nb_collectibles = 0;
	(*game)->map_2d->grid_height = ft_count_arr(map);
	(*game)->map_2d->grid_width = ft_strlen(map[0]);
	(*game)->map_2d->map = (char **) ft_get_malloc(game, sizeof(char *)
			* ((*game)->map_2d->grid_height + 1), map);
	// ft_printerr("Ping ft_initialising ... 1\n");
	ft_getsprites(game, &(*game)->sprites, map);
	// ft_printerr("Ping ft_initialising ... 2\n");
	ft_initiate_player(game, map);
	// ft_printerr("Ping ft_initialising ... 3\n");
	ft_initiate_proj(game, 0, 0, -1);
	// ft_printerr("Ping ft_initialising ... 4\n");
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
		|| (c == 'C' && !(*game)->sprites->collectible[0])
		|| (c == 'L' && !(*game)->sprites->collectible[1])
		|| (c == 'M' && !(*game)->sprites->collectible[2])
		|| (c == 'B' && !(*game)->sprites->monster[0])
		|| (c == 'R' && !(*game)->sprites->monster[1])
		|| (c == 'G' && !(*game)->sprites->monster[2])
		|| (c == 'H' && !(*game)->sprites->monster[3])
		|| (c == 'S' && !(*game)->sprites->monster[4])
		|| (c == 'P' && !(*game)->sprites->player)
		|| (c == 'E' && !(*game)->sprites->exit))
		return (true);
	(*game)->map_2d->map[y][x] = c;
	return (false);
}

// static mlx_image_t	*ft_floor(t_game *game)
// {
// 	mlx_image_t	*img;
// 	long		ran;

// 	ran = ft_ran(1, 60);
// 	// ft_printerr("%d\n", ran);
// 	if (ran % 5 == 1)
// 		img = game->sprites->floor[1];
// 	// else if (ran % 5 == 2)
// 	// 	img = game->sprites->floor[0];
// 	else
// 		img = game->sprites->floor[0];
// 	return (img);
// }

// t_floor	*ft_floor(mlx_image_t *img, unsigned int xy[2])
// {
// 	t_floor	*floor;

// 	floor = (t_floor *) malloc(sizeof(t_floor));
// 	if (!floor)
// 		return (NULL);
// 	floor->x = xy[0];
// 	floor->y = xy[0];
// 	floor->img = img;
// 	return (floor);
// }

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

void	ft_counter(t_game **game, char **map, int x, int y)
{
	if (map[y][x] != '1')
		((*game)->nb_floors)++;
	if (map[y][x] == 'C' || map[y][x] == 'M' || map[y][x] == 'L')
		((*game)->nb_collectibles)++;
	else if (map[y][x] == 'B' || map[y][x] == 'R' || map[y][x] == 'G'
			|| map[y][x] == 'H' || map[y][x] == 'S')
		((*game)->nb_monsters)++;
	else if (map[y][x] == 'P')
	{
		(*game)->player->actual_floor = ft_itoa(ft_ran(6, 8))[0];
		(*game)->x_player = x;
		(*game)->y_player = y;
		(*game)->player->x = x;
		(*game)->player->y = y;
		// ft_printerr("pos: %d/%d\n", x, y);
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

	// while (*map)
	// {
	// 	ft_printerr("%s\n", *map);
	// 	map++;
	// }
	// ft_printerr("Ping initialize_game_map ... 1\n");
	ft_initialising(&game, map);
	// ft_printerr("Ping initialize_game_map ... 2\n");
	ft_malloc(&game, map);
	y = -1;
	while (map[++y])
	{
		// ft_printerr("before: %s\n", map[y]);
		x = -1;
		while (map[y][++x])
		{
			ft_counter(&game, map, x, y);
			if (ft_getcell(&game, x, y, map[y][x]))
				ft_err_parse(&game, map);
		}
		game->map_2d->map[y][x] = '\0';
		// ft_printerr("after: %s\n", map[y]);
	}
	// while (*map)
	// {
	// 	ft_printerr("%s\n", *map);
	// 	map++;
	// }
	game->map_2d->map[y] = NULL;
	ft_check_map(&game, game->map_2d->map);
	if (!ft_ispath_good(&game))
	{
		ft_free_vctr((void **) map);
		ft_err(&game, BAD_PATH, STD_ERR);
	}
	// ft_printerr("Ping initialize_game_map ... 3\n");
	ft_initiate_sprites(&game, game->map_2d->map);
	// ft_printerr("\n%s\n\n", game->map_2d->map[1]);
	*game_ptr = game;
}
