/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 14:31:41 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:03:17 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/so_long_bonus.h"

void	ft_end(t_game **game)
{
	if (!game || !(*game))
		return ;
	if ((*game)->map_2d->map)
	{
		ft_free_vctr((void **)(*game)->map_2d->map);
		free((*game)->map_2d);
		(*game)->map_2d = NULL;
	}
	ft_clear_sprites(game, (*game)->sprites);
	if ((*game)->mlx)
		mlx_terminate((*game)->mlx);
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
	ft_check_arg(argc, argv[1], &game);
	so_long(&game);
	ft_end(&game);
	return (0);
}
