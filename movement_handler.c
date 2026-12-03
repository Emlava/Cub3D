/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_handler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 20:04:56 by elara-va          #+#    #+#             */
/*   Updated: 2026/12/03 12:39:10 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static int	determine_angle_of_mov(int keycode, int viewing_angle,
	double *angle_of_mov)
{
	if (keycode == XK_a)
		*angle_of_mov = viewing_angle + 90;
	else if (keycode == XK_w)
		*angle_of_mov = viewing_angle;
	else if (keycode == XK_d)
		*angle_of_mov = viewing_angle - 90;
	else if (keycode == XK_s)
		*angle_of_mov = viewing_angle - 180;
	else
		return (INVALID_KEY);
	*angle_of_mov = normalize_angle_in_degrees(*angle_of_mov);
	return (0);
}

static int	determine_new_coords(t_player_res *player, t_map_res *map_res,
	double angle_of_mov)
{
	double	x_step;
	double	y_step;
	int		ret;

	x_step = UNITS_PER_STEP * cos(degrees_to_rad(angle_of_mov));
	y_step = UNITS_PER_STEP * sin(degrees_to_rad(angle_of_mov));
	if (angle_of_mov >= 90 && angle_of_mov <= 270)
		ret = determine_x_facing_west(player, map_res->map, x_step);
	else
		ret = determine_x_facing_east(player, map_res->map, x_step);
	if (angle_of_mov <= 180)
		ret += determine_y_facing_north(player, map_res->map, y_step);
	else
		ret += determine_y_facing_south(player, map_res->map, y_step);
	return (ret);
}

static int	move_player(int keycode, t_params *params_ptr)
{
	double		angle_of_mov;

	if (determine_angle_of_mov(keycode, params_ptr->player->viewing_angle,
			&angle_of_mov) == INVALID_KEY
		|| determine_new_coords(params_ptr->player, params_ptr->map_res,
			angle_of_mov) == INVALID_MOVEMENT)
		return (PLAYER_WAS_NOT_MOVED);
	return (0);
}

int	movement(int keycode, void *params)
{
	t_params	*params_ptr;

	params_ptr = params;
	if (keycode == XK_Left)
	{
		params_ptr->player->viewing_angle += ROTATION_SPEED;
		params_ptr->player->viewing_angle
			= normalize_angle_in_degrees(params_ptr->player->viewing_angle);
	}
	else if (keycode == XK_Right)
	{
		params_ptr->player->viewing_angle -= ROTATION_SPEED;
		params_ptr->player->viewing_angle
			= normalize_angle_in_degrees(params_ptr->player->viewing_angle);
	}
	else if (move_player(keycode, params_ptr) == PLAYER_WAS_NOT_MOVED)
		return (0);
	render_frame(params_ptr->player, params_ptr->mlx_res, params_ptr->map_res);
	return (0);
}
