/* ************************************************************************** */
/*                                                                            */
/*                                                     __     h  _ _  _| _    */
/*   hook.c                                         __/  \__  i (_(_)(_|(/_   */
/*                                                 /  \__/  \ v  _ _|_        */
/*   By: marvin <marvin@42.fr>                     \__/  \__/ e _>(_| | --    */
/*                                                 /  \__/  \ .  _  _ |       */
/*   Created: 2025/02/08 23:22:09 by marvin        \__/  \__/ f (_)(_)|       */
/*   Updated: 2025/02/12 13:35:09 by marvin           \__/    i               */
/*                                                                            */
/* ************************************************************************** */

#include "MLX42/include/MLX42/MLX42.h"
#include "fractol.h"

void	ft_hook(void *param)
{
	const t_mandelbrot	*mlx = param;

	printf("X: %f | Y %f\n", mlx->x, mlx->y);
}

void my_keyhook(mlx_key_data_t keydata, void *param)
{
    t_mandelbrot *mlx;

    mlx = param;
    if (keydata.key == MLX_KEY_UP)
        mlx->y -= 0.05;
    if (keydata.key == MLX_KEY_DOWN)
        mlx->y += 0.05;
    if (keydata.key == MLX_KEY_LEFT)
        mlx->x -= 0.05;
    if (keydata.key == MLX_KEY_RIGHT)
        mlx->x += 0.05;
    if (keydata.key == MLX_KEY_SPACE)
    {
        mlx->x = 0;
        mlx->y = 0;
        mlx->zoom = 1.;
    }
    if (keydata.key == MLX_KEY_ESCAPE)
        mlx_close_window(mlx->mlx);
}

void my_scrollhook(double xdelta, double ydelta, t_mandelbrot *mlx)
{
    int32_t x;
    int32_t y;
    double factor;
    double zoom_factor;
    double mouse_re;
    double mouse_im;
    double w;
    double h;

    (void)xdelta;
    mlx_get_mouse_pos(mlx->mlx, &x, &y);
    w = (double)x * mlx->image->width / mlx->mlx->width;
    h = (double)y * mlx->image->height / mlx->mlx->height;
    mouse_re = 4.0 * w / mlx->image->height - 2.0;
    mouse_im = 4.0 * h / mlx->image->width - 2.0;
    if (ydelta > 0)
        zoom_factor = 1.0 / 1.5;
    else
        zoom_factor = 1.5;
    factor = (1.0 - zoom_factor) / zoom_factor;
    mlx->x += (mouse_re + mlx->x) * factor;
    mlx->y += (mouse_im + mlx->y) * factor;
    mlx->zoom *= zoom_factor;
}