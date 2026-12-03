/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_handler_helpers.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:40 by elara-va          #+#    #+#             */
/*   Updated: 2026/12/03 12:35:38 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	determine_x_facing_west(t_player_res *player, char **map, double x_step)
{
	double	potential_new_x;
	int		grid_coords[2];

	potential_new_x = player->coords[X] + x_step - COLLISION_MARGIN;
	grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
	grid_coords[Y] = player->coords[Y] / WORLD_SIDE_LENGTH;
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
	return (INVALID_NEW_X);
}

int	determine_x_facing_east(t_player_res *player, char **map, double x_step)
{
	double	potential_new_x;
	int		grid_coords[2];

	potential_new_x = player->coords[X] + x_step + COLLISION_MARGIN;
	grid_coords[X] = potential_new_x / WORLD_SIDE_LENGTH;
	grid_coords[Y] = player->coords[Y] / WORLD_SIDE_LENGTH;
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
	return (INVALID_NEW_X);
}

int	determine_y_facing_north(t_player_res *player, char **map, double y_step)
{
	double	potential_new_y;
	int		grid_coords[2];

	potential_new_y = player->coords[Y] - y_step - COLLISION_MARGIN;
	grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
	grid_coords[X] = player->coords[X] / WORLD_SIDE_LENGTH;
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
	return (INVALID_NEW_Y);
}

int	determine_y_facing_south(t_player_res *player, char **map, double y_step)
{
	double	potential_new_y;
	int		grid_coords[2];

	potential_new_y = player->coords[Y] - y_step + COLLISION_MARGIN;
	grid_coords[Y] = potential_new_y / WORLD_SIDE_LENGTH;
	grid_coords[X] = player->coords[X] / WORLD_SIDE_LENGTH;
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
	return (INVALID_NEW_Y);
}
