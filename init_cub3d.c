#include "cub3d.h"

int init_mlx(t_mlx *mlx_data)
{
    mlx_data->mlx = mlx_init();
    if (!mlx_data->mlx)
    {
        printf("Failed to initialize MiniLibX\n");
        return (1);
    }
    mlx_data->win_width = 3840;
    mlx_data->win_height = 2160;
    mlx_data->win = mlx_new_window(mlx_data->mlx, mlx_data->win_width, mlx_data->win_height, "Cub3D World");
    if (!mlx_data->win)
    {
        printf("Failed to create window\n");
        return (1);
    }

    mlx_data->textures.north = mlx_xpm_file_to_image(mlx_data->mlx, "textures/north.xpm", &mlx_data->textures.width, &mlx_data->textures.height);
    mlx_data->textures.south = mlx_xpm_file_to_image(mlx_data->mlx, "textures/south.xpm", &mlx_data->textures.width, &mlx_data->textures.height);
    mlx_data->textures.east  = mlx_xpm_file_to_image(mlx_data->mlx, "textures/east.xpm",  &mlx_data->textures.width, &mlx_data->textures.height);
    mlx_data->textures.west  = mlx_xpm_file_to_image(mlx_data->mlx, "textures/west.xpm",  &mlx_data->textures.width, &mlx_data->textures.height);

    if (!mlx_data->textures.north || !mlx_data->textures.south
        || !mlx_data->textures.east || !mlx_data->textures.west)
    {
        printf("Failed to load one or more textures\n");
        return (1);
    }

    return (0); // Success
}
