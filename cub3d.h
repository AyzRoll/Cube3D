# ifndef CUB3D_H
# define CUB3D_H
#include "mlx/mlx.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
/*
	you should think of this file as a four part header...
	one for map, player, textures and colors...
	one for mlx(i'm also using textures here)...
	one for raycasting...
	and functions declarations
*/






















/*
		map
		textures
		floor and ceiling colors
		player variables
*/

typedef struct s_player
{
	double x;
	double y;
	double angle;
	double dir_x;
	double dir_y;
}   t_player;

typedef struct s_map
{
    char    **grid;
    int     width;
    int     height;
}   t_map;


typedef struct s_textures
{
	char    *north;
    char    *south;
    char    *east;
    char    *west;
	int     width;
	int     height;
}   t_textures;

typedef struct s_colors
{
	int floor;
    int ceiling;
}   t_colors;


typedef struct s_data
{
	t_map       map;
	t_textures  textures;
	t_colors    colors;
	t_player    player;
}   t_data;




























/*mlx:*/
typedef struct s_img
{
	void    *img;
	char    *addr;
	int     bpp;
	int     line_len;
	int     endian;
}   t_img;

typedef struct s_mlx
{
    void        *mlx;
    void        *win;
    int         win_width;
    int         win_height;
    t_textures  textures;
	t_img     	img;
}   t_mlx;









































/*ray_casting struct*/
typedef struct s_ray
{
    double  dir_x;
    double  dir_y;
    double  side_dist_x;
    double  side_dist_y;
    double  delta_dist_x;
    double  delta_dist_y;
    double  perp_wall_dist;
    int     step_x;
    int     step_y;
    int     hit;
    int     side;
}   t_ray;
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>

// int main()
// {
// 	char arr1[5] = {'a', 'w'};

// 	printf("arr1:%s\n", arr1 + 1);// why it prints e and not a garbage value or something, why the compiler go to the next char and not to the next pointer ???
// 	//it's always moving to the next char, it's not moving  to the next pointer
// 	// arr++;// this is unvalid because arrays are constant pointers



// 	//truth1: we move to the next char not to the next pointer because they type is char



// 	// but:

// 	// char *arr2[] = {"anas", "wa3r", NULL};
// 	char **arr2 = malloc(sizeof(char *) * 3);

// 	arr2[0] = "anas";
// 	arr2[1] = "wa3r";
// 	arr2[2] = NULL;

// 	printf("arr2:%p\n", arr2);// this is the address of the pointer
// 	printf("check:%s\n", *arr2 + 1);// this is the address inside the pointer
// 	printf("check:%c\n", *(*(arr2 + 1) + 2));// this is character itself
// }

// int main(int argc, char *const *__argv[])
// {
// 	// int fork_return_value = fork();
// 	execve("/bin/ls", __argv, NULL);
// }















/*functions:*/
int 	init_mlx(t_mlx *mlx_data);
t_data 	init_data(t_mlx *mlx_data);
void 	dda(t_mlx *mlx_data, t_data *data, t_img middle_img_buffer);
void	vertical_line(t_img img, int x, int draw_start, int draw_end, int color);
#endif