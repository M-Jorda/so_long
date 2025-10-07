/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   macro.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 12:07:15 by jjorda            #+#    #+#             */
/*   Updated: 2025/03/21 14:17:27 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MACRO_H
# define MACRO_H

/* ********************************** ERROR ********************************* */

// ENOMEM: Out of memory error code
// ENOENT: No such file or directory error code
// EACCES: Permission denied

# define INV_NUM_ARG	"Invalid number of arguments."
# define EMPTY_ARG		"The argument can't be empty."
# define INV_ARG_FORMAT	"Invalid format of argument. '*.ber' awaiting."
# define INV_MLX_INIT	"mlx_init failed."
# define ERR_MALL_M		"Cannot allocate memory."
# define PERMISSION		"Permission denied."
# define BAD_FD			"Bad file descriptor."
# define NOT_A_FILE		"No such file or directory."
# define EMPTY_FILE		"The file is empty."

# define ERR_MAP_SHAPE	"The map is not rectangular."
# define ERR_MAP_WALL	"The map is not enclosed by walls."
# define NO_COLLECTIBLE	"The map does not contain any collectibles."
# define NO_PLAYER		"The map does not contain a player."
# define TOOMUCH_PLAYER	"The map contains more than one player."
# define NO_EXIT		"The map does not contain an exit."
# define TOOMUCH_EXIT	"The map contains more than one exit."
# define UNAUTHORIZED	"The map contains unauthorized characters."
# define BAD_PATH		"The path is not valid."

# define WIN			"Well Played, you won"

# define PLAYER			'P'
# define START			PLAYER
# define EXIT			'E'
# define COLLECTIBLE	'C'
# define WALL			'1'
# define EMPTY			'0'

# define STD_ERR		1

/* ********************************** MACRO ********************************* */
# ifndef H_W
#  define H_W 64
# endif

# define INV_TXTURE			"This png doesn't exist."

/* ********************************** BONUS ********************************* */

# define LIFE				'L'
# define MANA				'M'
# define BAT				'B'
# define CRABE				'R'
# define GHOST				'G'
# define GREEN_GHOST		'H'
# define SPIDER				'S'

/* ********************************** PATH ********************************** */

/*									MANDATORY								  */

# define PATH_FLOOR			"./mandatory/sprites/floor.png"
# define PATH_WALL			"./mandatory/sprites/wall.png"
# define PATH_HERO			"./mandatory/sprites/hero.png"
# define PATH_COLLECTIBLE	"./mandatory/sprites/collectible.png"
# define PATH_EXIT			"./mandatory/sprites/exit.png"

/*									 BONUS									  */

# define PATH_FLOOR_BNS		"./bonus/sprites_bns/floor.png"
# define PATH_WALL_BNS		"./bonus/sprites_bns/wall.png"
// # define PATH_HERO_BNS		"./bonus/sprites_bns/hero.png"
# define PATH_COLL_BNS		"./bonus/sprites_bns/collectible.png"
# define PATH_EXIT_BNS		"./bonus/sprites_bns/exit.png"
# define PATH_SPIDER_BNS	"./bonus/sprites_bns/spider.png"
# define PATH_PLAYER_F_BNS	"./bonus/sprites_bns/player/front.png"
# define PATH_PLAYER_B_BNS	"./bonus/sprites_bns/player/back.png"
# define PATH_PLAYER_L_BNS	"./bonus/sprites_bns/player/left.png"
# define PATH_PLAYER_R_BNS	"./bonus/sprites_bns/player/right.png"

/*									BONUS_PP								  */

# define PATH_HEART_F		"./bonus_pp/sprites/hearts/full.png"
# define PATH_HEART_H		"./bonus_pp/sprites/hearts/half.png"
# define PATH_HEART_E		"./bonus_pp/sprites/hearts/empty.png"

# define PATH_P_S_F			"./bonus_pp/sprites/player/front.png"
# define PATH_P_S_B			"./bonus_pp/sprites/player/back.png"
# define PATH_P_S_L			"./bonus_pp/sprites/player/left.png"
# define PATH_P_S_R			"./bonus_pp/sprites/player/right.png"
# define PATH_P_M_F			"./bonus_pp/sprites/player/move/front.png"
# define PATH_P_M_B			"./bonus_pp/sprites/player/move/back.png"
# define PATH_P_M_L			"./bonus_pp/sprites/player/move/left.png"
# define PATH_P_M_R			"./bonus_pp/sprites/player/move/right.png"

# define PATH_PRO_START_X	"./bonus_pp/sprites/projectile/start_x.png"
# define PATH_PRO_START_Y	"./bonus_pp/sprites/projectile/start_y.png"
# define PATH_PRO_EXPLO		"./bonus_pp/sprites/projectile/explo.png"
# define PATH_PRO_END		"./bonus_pp/sprites/projectile/end.png"
# define PATH_PRO_END_1		"./bonus_pp/sprites/projectile/end_1.png"
# define PATH_PRO_END_2		"./bonus_pp/sprites/projectile/end_2.png"

# define PATH_COLLECTIBLE_1	"./bonus_pp/sprites/collectibles/collectible_1.png"
# define PATH_COLLECTIBLE_2	"./bonus_pp/sprites/collectibles/collectible_2.png"
# define PATH_COLLECTIBLE_3	"./bonus_pp/sprites/collectibles/collectible_3.png"

# define PATH_FLOOR_1		"./bonus_pp/sprites/floors/floor_1.png"
# define PATH_FLOOR_2		"./bonus_pp/sprites/floors/floor_2.png"
# define PATH_FLOOR_3		"./bonus_pp/sprites/floors/floor_3.png"

# define PATH_BAT			"./bonus_pp/sprites/monsters/bat.png"
# define PATH_CRABE			"./bonus_pp/sprites/monsters/crabe.png"
# define PATH_GHOST			"./bonus_pp/sprites/monsters/ghost.png"
# define PATH_G_GHOST		"./bonus_pp/sprites/monsters/green_ghost.png"
# define PATH_SPIDER		"./bonus_pp/sprites/monsters/spider.png"

# ifndef NAME
#  define NAME "So_long, and thanks for the fish"
# endif

#endif