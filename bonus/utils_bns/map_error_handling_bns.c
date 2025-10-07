/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_error_handling_bns.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 20:47:55 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:05:55 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus.h"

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
	ft_free_vctr((void **) map);
	ft_err(game, ERR_MALL_M, ENOMEM);
}
