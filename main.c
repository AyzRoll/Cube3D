#include "cub3d.h"

int key_handler(int keycode, t_mlx *mlx_data)
{
    (void)mlx_data;
    // printf("keycode:%d\n", keycode);
    if (keycode == 65307)
        exit(0);
    return (0);
}

void    put_pixel_to_img(t_img *img, int x, int y, int color)
{
    char    *pixel_offset;

    pixel_offset = img->addr + (y * img->line_len /*Offset to the beginning of the row (y-coordinate)
        */+ x * (img->bpp / 8)/*Offset to the specific pixel in that row (x-coordinate)*/);
    *(unsigned int *)pixel_offset = color;
}

void    img_building(t_img *img, int width, int height, int ceiling_color, int floor_color)
{
    int x, y;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            if (y < height / 2)
            {
                put_pixel_to_img(img, x, y, ceiling_color);
            }
            else
            {
                put_pixel_to_img(img, x, y, floor_color);
            }
        }
    }
}

void    cell_and_floor_drawing(t_mlx *mlx_data, int ceiling_color, int floor_color)
{
    t_img img;

    img.img = mlx_new_image(mlx_data->mlx, mlx_data->win_width, mlx_data->win_height);
    img.addr = mlx_get_data_addr(img.img, &img.bpp, &img.line_len, &img.endian);
    img_building(&img, mlx_data->win_width, mlx_data->win_height, ceiling_color, floor_color);
    mlx_put_image_to_window(mlx_data->mlx, mlx_data->win, img.img, 0, 0);
}

int main(void)
{
	/*
		what are the variable that will change the img i'm seeing in the first frame??? 
		where's the player...
		the direction of the player...
		grid map(what the world looks like around them)???
		i don't understand alot of thing on the dda algorithm...
		how the dda algorithm should fit inside the whole system???...
		what are the parts of the system that i didtn't implement yet???

		problem:i implemented the dda algorithm, i put it inside the system, i see an img but i see the same img even if i changed...
		the map of the player or it's direction
		going in the path of understanding any detail of the dda algorithm first and then build the other parts around it...
		building the other parts around it and then understand the dda algorithm later...






		i have the angle of the player...
		what's the relation of the angle player and it's position in the map and the map itself???
		what makes it really look into a certain walls???...
		there's not phisical thing...
		there's the map, there's the positin of the player inside it, and there's it's direction...
		but makes it really look right???
		i mean look to the walls that are right




		what's the core logic knowing the direction of the world in radian???...
		i guess the code expects degrees but i'm using radian(i'm saying this because i'm saying that radian can be negative)...
		but i guess that's not true.

	

		there's the direction of the player
		that's the question:how to know which direction in the map to start casting rays???
	*/
    t_mlx mlx_data;

    if (init_mlx(&mlx_data))/*i changed things here*/
	{
        return (1);
	}
	t_data data = init_data(&mlx_data);/*i changed also things here*/	




	/*hooks*/
    mlx_key_hook(mlx_data.win, key_handler, &mlx_data);



	/*rendering*/
    cell_and_floor_drawing(&mlx_data, data.colors.ceiling, data.colors.floor);
	t_img middle_img_buffer;
	middle_img_buffer.img = mlx_new_image(mlx_data.mlx, mlx_data.win_width, mlx_data.win_height);
    middle_img_buffer.addr = mlx_get_data_addr(middle_img_buffer.img, &middle_img_buffer.bpp, &middle_img_buffer.line_len, &middle_img_buffer.endian);
	dda(&mlx_data, &data, middle_img_buffer);
	mlx_put_image_to_window(mlx_data.mlx, mlx_data.win, middle_img_buffer.img, 0, 0);

























	int screen_width;
	int screen_height;
	mlx_get_screen_size(mlx_data.mlx, &screen_width, &screen_height);
	printf("Screen size: %d x %d\n", screen_width, screen_height);
    mlx_loop(mlx_data.mlx);
    return 0;
}

