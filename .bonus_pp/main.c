/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 14:31:41 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/so_long_bonus_pp.h"

void	ft_end(t_game **game)
{
	if (!game | !(*game))
		return ;
	// ft_printerr("WHY?? \n");
	if ((*game)->map_2d->map)
	{
		// ft_printerr("Ping ft_end ... 1\n");
		ft_free_vctr((void **)(*game)->map_2d->map);
		// ft_printerr("Ping ft_end ... 2\n");
		free((*game)->map_2d);
		(*game)->map_2d = NULL;
	}
	// ft_printerr("Ping ft_end ... 3\n");
	ft_clear_sprites(game, (*game)->sprites);
	// ft_printerr("Ping ft_end ... 4\n");
	if ((*game)->mlx)
		mlx_terminate((*game)->mlx);
	// ft_printerr("Ping ft_end ... 5\n");
	free(*game);
	*game = NULL;
	game = NULL;
}

/**
 * @brief The main entry point of the program.
 * 
 * This function is the main entry point of the program. It checks the command
 * line arguments, initializes the game structure, and starts the game loop.
 * 
 * @param argc The argument count.
 * @param argv The argument vector.
 * @return int Returns 0 on successful execution.
 */
int32_t	main(int argc, char **argv)
{
	t_game	*game;

	game = NULL;
	// ft_printerr("PING ...\n");
	ft_check_arg(argc, argv[1], &game);
	so_long(&game);
	// ft_printerr("PING ...\n");
	ft_end(&game);
	return (0);
}
