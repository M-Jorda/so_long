/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_error_handling_bns.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 20:47:55 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

/**
 * @brief Handles parsing errors by freeing the map and calling the error
 * handler.
 * 
 * This function is called when there is an error during the parsing of the map.
 * It frees the allocated memory for the map and then calls the general error
 * handler to display an error message and terminate the program.
 * 
 * @param game Pointer to the game structure.
 * @param map The map to be freed.
 */
void	ft_err_parse(t_game **game, char **map)
{
	if (map)
		ft_free_vctr((void **) map);
	ft_err(game, ERR_MALL_M, ENOMEM);
}

// /**
//  * @brief Handles map errors by closing the file descriptor, freeing allocated
//  * memory, and calling the error handler.
//  * 
//  * This function is called when there is an error related to the map, such as
//  * memory allocation failure or file reading issues. It closes the file
//  * descriptor,
//  * frees any allocated memory for the map and other resources, and then calls the
//  * general error handler to display an error message and terminate the program.
//  * 
//  * @param map The map to be freed.
//  * @param mall The allocated memory to be freed.
//  * @param fd The file descriptor to be closed.
//  */
// void	ft_map_err(char **map, char *mall, int fd)
// {
// 	int
// 	close(fd);
// 	if (mall)
// 		free(mall);
// 	if (map)
// 	{
		
// 	}
// 		ft_free_vctr((void **) map);
// 	ft_err(NULL, ERR_MALL_M, ENOMEM);
// }

/**
 * @brief Handles map parsing errors by freeing the map and calling the error
 * handler with specific error details.
 * 
 * This function is called when there is a specific error during the parsing of
 * the map.
 * It frees the allocated memory for the map and then calls the general error
 * handler
 * with specific error details to display an error message and terminate the
 * program.
 * 
 * @param map The map to be freed.
 * @param err_name The error message to be displayed.
 * @param err_num The error number to be passed to the error handler.
//  */
// void	ft_map_err_parsing(t_game **game, char **map, char *err_name,
// 	int err_num)
// {
// 	(void)
// 	ft_err(game, err_name, err_num);
// }
