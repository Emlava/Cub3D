/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_handler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 20:04:56 by elara-va          #+#    #+#             */
/*   Updated: 2026/12/02 20:57:55 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	determine_angle_of_mov(int keycode, int viewing_angle, double *angle_of_mov)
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

static int	determine_x(t_player_res *player, char **map, double angle_of_mov)
{
	double	x_step;
	double	potential_new_x;
	int		grid_coords[2];

	x_step = UNITS_PER_STEP * cos(degrees_to_rad(angle_of_mov));
	grid_coords[Y] = player->coords[Y] / WORLD_SIDE_LENGTH;
	if (angle_of_mov < 90 || angle_of_mov > 270)
	{
		potential_new_x = player->coords[X] + x_step + COLLISION_MARGIN;
		grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
		while (potential_new_x > player->coords[X] + COLLISION_MARGIN
			&& wall_check(grid_coords, map))
		{
			potential_new_x -= 1;
			grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
		}
		if (potential_new_x > player->coords[X] + COLLISION_MARGIN)
		{
			player->coords[X] = potential_new_x - COLLISION_MARGIN;
			return (0);
		}
	}
	else
	{
		potential_new_x = player->coords[X] + x_step - COLLISION_MARGIN;
		grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
		while (potential_new_x < player->coords[X] - COLLISION_MARGIN
			&& wall_check(grid_coords, map))
		{
			potential_new_x += 1;
			grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
		}
		if (potential_new_x < player->coords[X] - COLLISION_MARGIN)
		{
			player->coords[X] = potential_new_x + COLLISION_MARGIN;
			return (0);
		}
	}
	return (-1);
}

static int	determine_y(t_player_res *player, char **map, double angle_of_mov)
{
	double	y_step;
	double	potential_new_y;
	int		grid_coords[2];

	y_step = UNITS_PER_STEP * sin(degrees_to_rad(angle_of_mov));
	grid_coords[X] = player->coords[X] / WORLD_SIDE_LENGTH;
	if (angle_of_mov > 180)
	{
		potential_new_y = player->coords[Y] - y_step + COLLISION_MARGIN;
		grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
		while (potential_new_y > player->coords[Y] + COLLISION_MARGIN
			&& wall_check(grid_coords, map))
		{
			potential_new_y -= 1;
			grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
		}
		if (potential_new_y > player->coords[Y] + COLLISION_MARGIN)
		{
			player->coords[Y] = potential_new_y - COLLISION_MARGIN;
			return (0);
		}
	}
	else
	{
		potential_new_y = player->coords[Y] - y_step - COLLISION_MARGIN;
		grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
		while (potential_new_y < player->coords[Y] - COLLISION_MARGIN
			&& wall_check(grid_coords, map))
		{
			potential_new_y += 1;
			grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
		}
		if (potential_new_y < player->coords[Y] - COLLISION_MARGIN)
		{
			player->coords[Y] = potential_new_y + COLLISION_MARGIN;
			return (0);
		}
	}
	return (-1);
}

// LEFT OFF HERE: declare grid_coords here instead, as well as x and y steps
// First check if the potential new coords +- the collision margin are valid,
// if not, use the current approach to define each coordinate separately
// Keep the managment of ret in mind
static int	determine_new_coords(t_player_res *player, t_map_res *map_res,
	double angle_of_mov)
{
	int		ret;

	ret = determine_x(player, map_res->map, angle_of_mov);
	ret += determine_y(player, map_res->map, angle_of_mov);
	return (ret);
}

int	move_player(int keycode, t_params *params_ptr)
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
