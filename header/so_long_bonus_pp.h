/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus_pp.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 14:41:11 by jjorda            #+#    #+#             */
/*   Updated: 2025/04/01 13:07:01 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_PP_H
# define SO_LONG_BONUS_PP_H

# include "macro.h"
# include "../lib/MLX42/include/MLX42/MLX42.h"
# include "../lib/libft/libft.h"
# include "struct_bns_pp.h"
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

void			so_long(t_game **game);
void			ft_check_map(t_game **game, char **map);
// void			ft_map_err(char **map, char *mall, int fd);
// void			ft_map_err_parsing(t_game **game, char **map, char *err_name,
// 					int err_num);
void			ft_err(t_game **game, char *mess, int ext);
void			ft_err_parse(t_game **game, char **map);
void			ft_visual(t_game **game, char **map);
void			ft_movehook(mlx_key_data_t keydata, void *param);
void			ft_printmap(t_game *game, char **map);
void			ft_move_player(t_game **game, uint16_t **xy, uint16_t *new_xy,
					char **map);
void			ft_clear_sprites(t_game **game, t_sprites *sprites);
void			ft_end(t_game **game);
void			ft_check_arg(uint8_t argc, char *file, t_game **game);
char			**ft_copymap(t_game *game, char **map);
// void			ft_closehook(mlx_key_data_t keydata, void *param);
mlx_texture_t	*ft_resize_texture(mlx_texture_t *sprite,
					uint32_t height, uint32_t width);
bool			ft_floor(t_game **game, uint16_t *yx, uint8_t num);
/* ---------------------------------- LOAD ---------------------------------- */

void			ft_load_player(t_game **game, t_sprites **sprites, char **map);
void			ft_load_collect(t_game **game, t_sprites **sprites, char **map);
void			ft_load_floor(t_game **game, t_sprites **sprites, char **map);
void			ft_load_monster(t_game **game, t_sprites **sprites, char **map);
void			ft_load_prjectile(t_game **game, t_sprites **sprites,
					char **map);

/* ------------------------------- PROJECTILE ------------------------------- */

void			ft_shoot(mlx_key_data_t keydata, t_game **game);
void			ft_proj_on(t_game **game, uint16_t *x, uint16_t *y,
					uint8_t dir);
void			ft_proj_explo(t_game **game, uint16_t *yx);
bool			ft_isproj_move_ok(t_game *game, uint16_t *yx);
void			ft_explo_end(t_game **game);

void			ft_prtmove(t_game *game);
bool			ft_monster_hit(t_game **game, uint16_t *new_xy, char **map);
void			ft_kill_monster(t_game **game, uint16_t yx[2]);
int				ft_img_to_window(mlx_t *mlx, mlx_image_t *img, uint16_t *yx);
bool			ft_hit_by_monster(t_game **game);
void			ft_realtime(void *param);

/* -------------------------------- INITIATE -------------------------------- */

void			initialize_game_map(t_game **game_ptr, char **map);
void			ft_initiate_proj(t_game **game, uint16_t y, uint16_t x,
					int dir);
bool			ft_initiate_collect(t_game **game, uint16_t xy[2], char c);
bool			ft_initiate_monsters(t_game **game, uint16_t xy[2], char c);
void			ft_initiate_player(t_game **game, char **map);
void			ft_initiate_sprites(t_game **game, char **map);

/* ----------------------------------- GET ---------------------------------- */

void			ft_getsprites(t_game **game, t_sprites **sprites, char **map);
uint8_t			ft_get_monster_type(t_game *game, uint16_t yx[2]);
uint8_t			ft_getcollectible(t_game *game, uint16_t yx[2]);
mlx_image_t		*ft_getsprite(t_game **game, char *path);
mlx_image_t		*ft_getfloor(t_game **game, uint16_t *xy);
void			*ft_get_malloc(t_game **game, uint32_t size, char **map);

/* ---------------------------------- IS_IT --------------------------------- */

bool			ft_ispath_good(t_game **game);
bool			ft_is_monster(t_game *game, uint16_t yx[2]);
bool			ft_is_collectible(t_game *game, uint16_t yx[2]);
bool			ft_is_wall(t_game *game, uint16_t yx[2]);

#endif