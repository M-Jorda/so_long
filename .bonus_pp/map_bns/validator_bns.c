/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator_bns.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 17:40:16 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

/**
 * @brief Checks if the given string represents a wall.
 * 
 * This function checks if the given string represents a wall. If the string is
 * in the middle of the map, it checks if the first and last characters are
 * walls.
 * If the string is at the border of the map, it checks if all characters are
 * walls.
 * 
 * @param str The string to be checked.
 * @param middle Indicates if the string is in the middle of the map.
 * @return int Returns 1 if the string represents a wall, otherwise 0.
 */
static int	ft_iswall(char *str, bool middle)
{
	int	i;

	// ft_printerr("%s\n", str);
	if (middle)
	{
		if (str[0] != WALL || str[ft_strlen(str) - 1] != WALL)
			return (0);
	}
	else
	{
		i = -1;
		while (str[++i])
			if (str[i] != WALL)
				return (0);
	}
	return (1);
}

/**
 * @brief Validates the map line for required elements.
 * 
 * This function validates the map line for required elements such as
 * collectibles,
 * player start position, and exit. It updates the respective flags and counts
 * based on the characters found in the line.
 * 
 * @param line The map line to be validated.
 * @param collectible Pointer to the collectible flag.
 * @param player Pointer to the player count.
 * @param exit Pointer to the exit count.
 */
static void	ft_isvalid(char *line, int *player, int *exit)
{
	while (*line)
	{
		if (*line == START)
		{
			if (!(*player))
				*player = 1;
			else
				*player = -1;
		}
		else if (*line == EXIT)
		{
			if (!(*exit))
				*exit = 1;
			else
				*exit = -1;
		}
		line++;
	}
}

/**
 * @brief Checks for unauthorized characters in the map line.
 * 
 * This function checks if the map line contains any unauthorized characters.
 * Authorized characters include walls, empty spaces, player start position,
 * exit, and collectibles.
 * 
 * @param line The map line to be checked.
 * @return int Returns 1 if unauthorized characters are found, otherwise 0.
 */
static int	ft_unauthorized_char(char *line)
{
	while (*line)
	{
		if (*line != WALL
			&& *line != EMPTY
			&& *line != START
			&& *line != EXIT
			&& *line != COLLECTIBLE
			&& *line != LIFE
			&& *line != MANA
			&& *line != BAT
			&& *line != CRABE
			&& *line != GHOST
			&& *line != GREEN_GHOST
			&& *line != SPIDER)
			return (1);
		line++;
	}
	return (0);
}

/**
 * @brief Loops through the map to validate its structure and elements.
 * 
 * This function loops through the map to validate its structure and elements.
 * It checks for required elements, wall boundaries, consistent row lengths,
 * and unauthorized characters. If any validation fails, it calls the error
 * handler with specific error details.
 * 
 * @param map The map to be validated.
 * @param collectible Pointer to the collectible flag.
 * @param player Pointer to the player count.
 * @param exit Pointer to the exit count.
 */
static void	ft_loop(t_game **game, char **map, int *player, int *exit)
{
	size_t	size;
	int		i;

	i = 0;
	size = ft_strlen(map[i]);
	while (++i < (*game)->map_2d->grid_height)
	{
		// ft_printerr("Ping :%s ...\n", map[i]);
		// ft_printerr("Ping ft_check_map ... 1\n");
		if (!(*game)->nb_collectibles || ft_contains_char(map[i], START)
			||ft_contains_char(map[i], EXIT))
			ft_isvalid(map[i], player, exit);
		// ft_printerr("Ping ft_check_map ... 2\n");
		if (*player == -1)
			ft_err(game, TOOMUCH_PLAYER, STD_ERR);
		// ft_printerr("Ping ft_check_map ... 3\n");
		if (*exit == -1)
			ft_err(game, TOOMUCH_EXIT, STD_ERR);
		// ft_printerr("Ping ft_check_map ... 4\n");
		if (!ft_iswall(map[i], 1))
			ft_err(game, ERR_MAP_WALL, STD_ERR);
		// ft_printerr("Ping ft_check_map ... 5\n");
		if (ft_strlen(map[i]) != size)
			ft_err(game, ERR_MAP_SHAPE, STD_ERR);
		// ft_printerr("Ping ft_check_map ... 6\n");
		if (ft_unauthorized_char(map[i]))
			ft_err(game, UNAUTHORIZED, STD_ERR);
		// ft_printerr("Ping ft_check_map ... 7\n");
	}
}

/**
 * @brief Checks the validity of the map.
 * 
 * This function checks the validity of the map by ensuring it has the required
 * elements (collectibles, player start position, exit), proper wall boundaries,
 * consistent row lengths, and no unauthorized characters. If any validation
 * fails,
 * it calls the error handler with specific error details.
 * 
 * @param map The map to be checked.
 */
void	ft_check_map(t_game **game, char **map)
{
	int		player;
	int		exit;
	t_map	*mapp;

	player = 0;
	exit = 0;
	mapp = (*game)->map_2d;
	// ft_printerr("Ping ft_check_map ... 1\n");
	if (!ft_iswall(map[0], 0) || !ft_iswall(map[mapp->grid_height - 1], 0))
		ft_err(game, ERR_MAP_WALL, STD_ERR);
	// ft_printerr("Ping ft_check_map ... 2\n");
	ft_loop(game, map, &player, &exit);
	// ft_printerr("Ping ft_check_map ... 3\n");
	if (!(*game)->nb_collectibles)
		ft_err(game, NO_COLLECTIBLE, STD_ERR);
	// ft_printerr("Ping ft_check_map ... 3\n");
	if (!player)
		ft_err(game, NO_PLAYER, STD_ERR);
	// ft_printerr("Ping ft_check_map ... 4\n");
	if (!exit)
		ft_err(game, NO_EXIT, STD_ERR);
	// ft_printerr("Ping ft_check_map ... 5\n");
}
