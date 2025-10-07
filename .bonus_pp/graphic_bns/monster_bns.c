/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster_bns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 17:46:28 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 10:24:41 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/so_long_bonus_pp.h"

bool	ft_monster_hit(t_game **game, uint16_t *new_xy, char **map)
{
	char	c;

	c = map[new_xy[1]][new_xy[0]];
	if (c != 'B' && c != 'R' && c != 'G' && c != 'H' && c != 'S')
		return (false);
	if (ft_hit_by_monster(game))
		return (true);
	return (false);
}
