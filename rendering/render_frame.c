/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_frame.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elara-va <elara-va@student.42belgium.be    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:58:34 by elara-va          #+#    #+#             */
/*   Updated: 2026/11/30 20:28:13 by elara-va         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3D.h"

static void	correct_fishbowl_effect(t_player_res *player)
{
	double	ray_and_view_diff;
	double	diff_in_radians;

	ray_and_view_diff = player->viewing_angle - player->curr_r_angle;
	diff_in_radians = degrees_to_rad(ray_and_view_diff);
	player->curr_r_length *= cos(diff_in_radians);
	return ;
}

static void	determine_texture_of_wall(t_column *column, t_player_res *player,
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
	return ;
}

static void	draw_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->size_line) + (x * (img->bits_per_pixel / 8));
	*((unsigned int*)dst) = color;
	return ;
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
		color = *((unsigned int*)(texture->addr
			+ (int)texture->offset[Y] * texture->size_line
			+ (int)texture->offset[X] * (texture->bits_per_pixel / 8)));
		draw_pixel(&mlx_res->img, column->nbr, column->y, color);
		column->y += 1;
		i += 1;
		texture->offset[Y] += texture_y_step;
	}
	return ;
}

static void	draw_column(t_mlx_res *mlx_res, t_player_res *player, t_map_res *map_res,
	t_column *column)
{
	int	projected_wall_height;
	int	wall_start_position;
	int	wall_units_outside_window;
	
	// if (player->curr_r_length < 1)
	// 	player->curr_r_length = 1;
	projected_wall_height = round((WORLD_SIDE_LENGTH / player->curr_r_length)
		* player->d_to_proj_plane);
	//
	if (column->nbr == 0)
		printf("Current ray length: %f, Projected wall height: %d\n", player->curr_r_length, projected_wall_height);
	//

	wall_start_position = (mlx_res->window_size[Y] / 2)
		- (projected_wall_height / 2);
	if (wall_start_position < 0) // Projected wall is taller than screen
	{
		wall_units_outside_window = -wall_start_position;
		wall_start_position = 0;
	}
	else
		wall_units_outside_window = 0;
	column->y = 0;

	// Draw ceiling slice
	while (column->y < wall_start_position)
	{
		draw_pixel(&mlx_res->img, column->nbr, column->y, map_res->ceiling);
		column->y += 1;
	}
	
	determine_texture_of_wall(column, player, mlx_res);
	draw_wall_slice(projected_wall_height, mlx_res, column,
		wall_units_outside_window);

	// Draw floor slice
	while (column->y < mlx_res->window_size[Y])
	{
		draw_pixel(&mlx_res->img, column->nbr, column->y, map_res->floor);
		column->y += 1;
	}
	return ;
}

void	render_frame(t_player_res *player, t_mlx_res *mlx_res,
	t_map_res *map_res)
{
	t_column	column;

	player->curr_r_angle = player->viewing_angle + (FOV / 2);
	if (player->curr_r_angle > 359)
		player->curr_r_angle -= 360;
	column.nbr = 0;
	while (column.nbr < mlx_res->window_size[X])
	{
		column.e_wall_type = cast_ray(player, map_res);
		correct_fishbowl_effect(player);
		draw_column(mlx_res, player, map_res, &column);
		player->curr_r_angle -= player->angle_between_rays;
		if (player->curr_r_angle < 0)
			player->curr_r_angle += 360;
		column.nbr += 1;
	}
	mlx_put_image_to_window(mlx_res->mlx_id, mlx_res->win, mlx_res->img.id, 0, 0);
	return ;
}
