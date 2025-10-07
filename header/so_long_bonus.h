/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 14:41:11 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:11:02 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "macro.h"
# include "../lib/MLX42/include/MLX42/MLX42.h"
# include "../lib/libft/libft.h"
# include "struct_bns.h"
# include <unistd.h>
# include <stdio.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>  
# include <stdlib.h>
# include <errno.h>
# include <string.h>
# include <stdint.h>

void	so_long(t_game **game);
void	ft_check_map(t_game **game, char **map);
// void	ft_map_err(char **map, char *mall, int fd);
// void	ft_map_err_parsing(t_game **game, char **map, char *err_name,
// 			int err_num);
void	ft_getsprites(t_game **game, t_sprites **sprites, char **map);
void	ft_err(t_game **game, char *mess, int ext);
void	ft_err_parse(t_game **game, char **map);
void	ft_visual(t_game **game, t_sprites *sprite, char **map);
void	ft_movehook(mlx_key_data_t keydata, void *param);
void	ft_printmap(t_game *game, char **map);
void	ft_move_player(t_game **game, unsigned int **xy,
			unsigned int *new_xy, char **map);
void	ft_clear_sprites(t_game **game, t_sprites *sprites);
bool	ft_ispath_good(t_game **game);
void	ft_end(t_game **game);
void	ft_check_arg(int argc, char *file, t_game **game);
void	initialize_game_map(t_game **game_ptr, char **map);
char	**ft_copymap(t_game *game, char **map);
void	ft_prtmove(t_game *game);
void	*ft_get_malloc(t_game **game, int size, char **map);

#endif