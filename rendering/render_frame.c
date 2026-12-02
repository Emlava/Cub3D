/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_frame.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:58:34 by elara-va          #+#    #+#             */
/*   Updated: 2026/12/02 19:14:52 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

static void	draw_ceiling(t_column *column, int wall_start_position, t_img *img,
	int color)
{
	while (column->y < wall_start_position)
	{
		draw_pixel(img, column->nbr, column->y, color);
		column->y += 1;
	}
}

static void	draw_wall_slice(int projected_wall_height, t_mlx_res *mlx_res,
	t_column *column, int wall_units_outside_window)
{
	int			i;
	int			color;
	t_texture	*texture;
	double		texture_y_step;
	double		texture_x_step;

	i = 0;
	texture = column->texture;
	texture_y_step = (double)texture->size[Y] / projected_wall_height;
	texture_x_step = (double)texture->size[X] / WORLD_SIDE_LENGTH;
	texture->offset[X] *= texture_x_step;
	if (wall_units_outside_window)
		texture->offset[Y] += wall_units_outside_window * texture_y_step;
	while (i < projected_wall_height && column->y < mlx_res->window_size[Y])
	{
		color = *((unsigned int *)(texture->addr
					+ (int)texture->offset[Y] * texture->size_line
					+ (int)texture->offset[X] * (texture->bits_per_pixel / 8)));
		draw_pixel(&mlx_res->img, column->nbr, column->y, color);
		column->y += 1;
		i += 1;
		texture->offset[Y] += texture_y_step;
	}
}

static void	draw_floor(t_column *column, int window_height, t_img *img,
	int color)
{
	while (column->y < window_height)
	{
		draw_pixel(img, column->nbr, column->y, color);
		column->y += 1;
	}
}

static void	draw_column(t_mlx_res *mlx_res, t_player_res *player,
	t_map_res *map_res, t_column *column)
{
	int	projected_wall_height;
	int	wall_start_position;
	int	wall_units_outside_window;

	projected_wall_height = round((WORLD_SIDE_LENGTH / player->curr_r_length)
			* player->d_to_proj_plane);
	wall_start_position = (mlx_res->window_size[Y] / 2)
		- (projected_wall_height / 2);
	if (wall_start_position < 0)
	{
		wall_units_outside_window = -wall_start_position;
		wall_start_position = 0;
	}
	else
		wall_units_outside_window = 0;
	column->y = 0;
	draw_ceiling(column, wall_start_position, &mlx_res->img, map_res->ceiling);
	determine_texture_of_wall(column, player, mlx_res);
	draw_wall_slice(projected_wall_height, mlx_res, column,
		wall_units_outside_window);
	draw_floor(column, mlx_res->window_size[Y], &mlx_res->img, map_res->floor);
}

void	render_frame(t_player_res *player, t_mlx_res *mlx_res,
	t_map_res *map_res)
{
	t_column	column;

	player->curr_r_angle
		= normalize_angle_in_degrees(player->viewing_angle + (FOV / 2));
	column.nbr = 0;
	while (column.nbr < mlx_res->window_size[X])
	{
		column.e_wall_type = cast_ray(player, map_res);
		correct_fishbowl_effect(player);
		draw_column(mlx_res, player, map_res, &column);
		player->curr_r_angle -= player->angle_between_rays;
		player->curr_r_angle
			= normalize_angle_in_degrees(player->curr_r_angle);
		column.nbr += 1;
	}
	mlx_put_image_to_window(mlx_res->mlx_id, mlx_res->win, mlx_res->img.id,
		0, 0);
}
