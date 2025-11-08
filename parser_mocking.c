/* init_data.c */
#include <stdio.h>
#include <stdlib.h>
#include "cub3d.h"
#include <stddef.h>

#define PI 3.14159265358979323846

/* Helper to convert RGB to int */
int rgb_to_int(int r, int g, int b)
{
    return (r << 16) | (g << 8) | b;
}

/* Initialize mock data */
t_data init_data(t_mlx *mlx_data)
{


	/*there's something weird here\n*/
    t_data data;

    /* --- Map --- */
	static char *grid[] = {
		"11111111111111111111",
		"10000000000000000001",
		"10000000000000000001",
		"10000000000000000001",
		"10000000000000000001",
		"10000100000000000001",
		"10000100000100001001",
		"11110111110111111001",
		"10000100000000000001",
		"10000100000000000001",
		"1000000000N000000001",
		"10000111111111111001",
		"10000000000000000001",
		"10111111100111111101",
		"10000000100000000001",
		"10000000100000000001",
		"10001111111111100001",
		"10000000000000000001",
		"11111111111111111111",
		NULL
	};

    data.map.grid = grid;
    data.map.width = 21;
    data.map.height = 20;

    /* --- Textures --- */
    data.textures.north = "./textures/north.xpm";
    data.textures.south = "./textures/south.xpm";
    data.textures.east  = "./textures/east.xpm";
    data.textures.west  = "./textures/west.xpm";

    /* --- Colors --- */
    data.colors.floor   = rgb_to_int(220, 100, 0);  // brown
    data.colors.ceiling = rgb_to_int(100, 100, 255); // sky blue
	
    /* --- Player --- */
	/*
		there's no player direction here...
		i'm not using it also in the dda algorithm...
		the direction of the player is the angle
	*/
	data.player.x = 10.5;   // center of the cell containing 'N'
	data.player.y = 4.5;
	data.player.angle = 4.712;   // looking up(from above perspective)
	printf("player angle in radian:%f\n", data.player.angle);
	return (data);
}
