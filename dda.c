#include "cub3d.h"
#include <math.h>

// Draw a vertical line in the image buffer with a single color
void vertical_line(t_img img, int x, int draw_start, int draw_end, int color)
{
    int y;

    // Clamp start and end to image boundaries
    if (draw_start < 0)
        draw_start = 0;
    if (draw_end >= img.line_len / (img.bpp / 8))
        draw_end = img.line_len / (img.bpp / 8) - 1;

    for (y = draw_start; y <= draw_end; y++)
    {
        char *pixel = img.addr + (y * img.line_len + x * (img.bpp / 8));
        *(unsigned int *)pixel = color;
    }
}



void dda(t_mlx *mlx_data, t_data *data, t_img middle_img_buffer)
{
    double camera_step = (double)1.074 / (double)mlx_data->win_width;
    double start_angle = data->player.angle - (1.074 / 2);
    t_ray ray;

	int x = -1;
    while (++x < mlx_data->win_width)
    {
        double ray_angle = start_angle + x * camera_step;
        ray.dir_x = cos(ray_angle);
        ray.dir_y = sin(ray_angle);
		/*
			output:
			ray.dir_x:-0.511895
			ray.dir_y:-0.859048



			what's the core meaning of this output here???
			both are negative...
			i'm thinking this way, because i already saw that the algorithm the now which direction in the map we should go work...
			like this...




			

		*/
		/*
			it's negative...
			what's the core logic of this???
		*/
		/*
			those names are really weird as fuck...
			i feel like they describe the real core mechanism that i don't undertand right now...
			i'm talking about ray_pos and map...
			i see player position is more clear and pleyer cell position is more clear...
			it's not more clear actually...
			i'm seeing the new perspective right now, i should just ask more question, and i'll integrate and reconsolidate this...
			new perspective...
			what are your questions???...
			double ray_pos_x = data->player.x;
       		double ray_pos_y = data->player.y;
			int map_x = (int)ray_pos_x;
        	int map_y = (int)ray_pos_y;
			from where does names came from, make the unconscious conscious for me???
		*/
        double ray_pos_x = data->player.x;
        double ray_pos_y = data->player.y;
        ray.delta_dist_x = fabs(1 / ray.dir_x);
        ray.delta_dist_y = fabs(1 / ray.dir_y);
        int map_x = (int)ray_pos_x;
        int map_y = (int)ray_pos_y;
		/*why there's no change here???*/
		printf("player angle in radian inside dda:%f\n", data->player.angle);
		printf("ray angle in radian inside dda:%f\n", ray_angle);
        if (ray.dir_x < 0)
        {
            ray.step_x = -1;
            ray.side_dist_x = (ray_pos_x - map_x/*what's the core meaning of this here???, that's also weird*/) * ray.delta_dist_x;
        }
        else
        {
            ray.step_x = 1;
            ray.side_dist_x = (map_x + 1.0 - ray_pos_x) * ray.delta_dist_x;
        }

        if (ray.dir_y < 0)
        {
            ray.step_y = -1;
            ray.side_dist_y = (ray_pos_y - map_y) * ray.delta_dist_y;
        }
        else
        {
            ray.step_y = 1;
            ray.side_dist_y = (map_y + 1.0 - ray_pos_y) * ray.delta_dist_y;
        }


		ray.hit = 0;
        while (ray.hit == 0)
        {
            if (ray.side_dist_x < ray.side_dist_y)
            {
                ray.side_dist_x += ray.delta_dist_x;
                map_x += ray.step_x;
                ray.side = 0;
            }
            else
            {
                ray.side_dist_y += ray.delta_dist_y;
                map_y += ray.step_y;
                ray.side = 1;
            }

            if (data->map.grid[map_y][map_x] == '1')
                ray.hit = 1;
        }
		// printf("map_x:%d\n", map_x);
		// printf("map_y:%d\n", map_y);
        if (ray.side == 0)
            ray.perp_wall_dist = ray.side_dist_x * cos(ray_angle - data->player.angle);
        else
            ray.perp_wall_dist = ray.side_dist_y * cos(ray_angle - data->player.angle);
        int line_height = (int)(mlx_data->win_height / ray.perp_wall_dist);
        int draw_start =  mlx_data->win_height / 2 - (line_height / 2);
        int draw_end = mlx_data->win_height / 2 + (line_height / 2);
		vertical_line(middle_img_buffer, x, draw_start, draw_end, 0xFFFFFF);
    }
}
