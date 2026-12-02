/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:57:15 by elara-va          #+#    #+#             */
/*   Updated: 2026/12/02 19:01:25 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

void	correct_fishbowl_effect(t_player_res *player)
{
	double	ray_and_view_diff;
	double	diff_in_radians;

	ray_and_view_diff = player->viewing_angle - player->curr_r_angle;
	diff_in_radians = degrees_to_rad(ray_and_view_diff);
	player->curr_r_length *= cos(diff_in_radians);
}

void	determine_texture_of_wall(t_column *column, t_player_res *player,
	t_mlx_res *mlx_res)
{
	if (column->e_wall_type == NORTH)
	{
		column->texture = &mlx_res->north;
		column->texture->offset[X]
			= (int)player->curr_h_wall_intersection[X] % WORLD_SIDE_LENGTH;
	}
	else if (column->e_wall_type == SOUTH)
	{
		column->texture = &mlx_res->south;
		column->texture->offset[X]
			= (int)player->curr_h_wall_intersection[X] % WORLD_SIDE_LENGTH;
	}
	else if (column->e_wall_type == WEST)
	{
		column->texture = &mlx_res->west;
		column->texture->offset[X]
			= (int)player->curr_v_wall_intersection[Y] % WORLD_SIDE_LENGTH;
	}
	else
	{
		column->texture = &mlx_res->east;
		column->texture->offset[X]
			= (int)player->curr_v_wall_intersection[Y] % WORLD_SIDE_LENGTH;
	}
	column->texture->offset[Y] = 0;
}

void	draw_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->size_line) + (x * (img->bits_per_pixel / 8));
	*((unsigned int *)dst) = color;
}
