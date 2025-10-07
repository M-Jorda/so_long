/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_arg_bns.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 19:16:14 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 11:40:21 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

static inline char	*ft_readmapfile(t_game **game, char *file)
{
	char	*line;
	int		fd;
	int		bytes_read;

	fd = ft_openfile(file, O_RDONLY);
	line = (char *) malloc(sizeof(char) * (4096 + 1));
	if (!line)
		ft_err(game, ERR_MALL_M, ENOMEM);
	bytes_read = read(fd, line, 4096);
	close(fd);
	if (bytes_read < 0)
	{
		free(line);
		ft_err(game, EMPTY_FILE, STD_ERR);
	}
	line[bytes_read] = '\0';
	return (line);
}

/**
 * @brief Reads the map file and initializes the game structure.
 * 
 * This function opens the map file, reads its contents, splits it into lines,
 * and initializes the game structure.
 * It handles file reading errors and calls the error handling function if any
 * error occurs.
 * 
 * @param game Pointer to the game structure.
 * @param file The path to the map file.
 */
static inline void	ft_getmap(t_game **game, char *file)
{
	char	**map;
	char	*line;

	line = ft_readmapfile(game, file);
	map = ft_split(line, '\n');
	if (!map)
		ft_err(game, ERR_MALL_M, ENOMEM);
	free(line);
	initialize_game_map(game, map);
	ft_free_vctr((void **) map);
	ft_check_map(game, (*game)->map_2d->map);
	if (!ft_ispath_good(game))
		ft_err(game, BAD_PATH, STD_ERR);
}

/**
 * @brief Checks the command line arguments and initializes the game map.
 * 
 * This function checks the command line arguments to ensure the correct number
 * of arguments are provided and the map file has the correct format. It then
 * initializes the game map by reading the map file and storing its contents
 * in the game structure.
 * 
 * @param argc The argument count.
 * @param file The map file name.
 * @param game Pointer to the game structure.
 * @return char** Returns NULL.
 */
void	ft_check_arg(int argc, char *file, t_game **game)
{
	int		size_file;

	if (argc != 2)
		ft_err(game, INV_NUM_ARG, STD_ERR);
	if (!file)
		ft_err(game, EMPTY_ARG, STD_ERR);
	size_file = ft_strlen(file);
	if (ft_strcmp(&file[size_file - 4], ".ber"))
		ft_err(game, INV_ARG_FORMAT, STD_ERR);
	ft_getmap(game, file);
}

char	**ft_copymap(t_game *game, char **map)
{
	char	**new_map;
	int		i;
	int		j;

	new_map = (char **) malloc((sizeof(char *))
			* (game->map_2d->grid_height + 1));
	if (!new_map)
		ft_err(&game, INV_ARG_FORMAT, STD_ERR);
	i = -1;
	while (++i < game->map_2d->grid_height)
	{
		new_map[i] = malloc(sizeof(char) * (game->map_2d->grid_width + 1));
		if (!new_map[i])
			ft_err(&game, INV_ARG_FORMAT, STD_ERR);
		j = -1;
		while (++j < game->map_2d->grid_width)
			new_map[i][j] = map[i][j];
		new_map[i][j] = '\0';
	}
	new_map[i] = NULL;
	return (new_map);
}
