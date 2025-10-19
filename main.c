#include "cub3d.h"

int init_mlx(t_data data)
{
    data.mlx_ptr = mlx_init();
    if(!data.mlx_ptr)
    {
        printf("Error initializing MiniLibX\n");
        return 1;
    }
    data.win_ptr = mlx_new_window(data.mlx_ptr, WINDOW_WIDTH, WINDOW_HEIGHT, "cub3d");
    if (!data.win_ptr)
    {
        printf("Error: mlx_new_window() failed.\n");
        free_all(&data);
        return (1);
    }
    return (0) ;
}
int main(int argc, char **argv)
{
    if(argc != 2)
    {
        printf("Usage: %s <map_file>\n", argv[0]);
        return 1;
    }
    t_data data;
    init_mlx(data);
    return 0;
}
