#include "multiboot.h"

void	display_outline_square(void)
{
	int32_t		half = (int32_t)g_mouse.brush >> 1;
	int32_t		px;
	int32_t		py;
	uint32_t	color = g_mouse.brush_color;

	for (int32_t y = -half; y < half; y++)
	{
		for (int32_t x = -half; x < half; x++)
		{
			if (y == -half || y == half - 1 || x == -half || x == half - 1)
			{
				px = (int32_t)g_mouse.x + x;
				py = (int32_t)g_mouse.y + y;
				if (px >= 0 && py >= 0 && px < (int32_t)WIDTH && py < (int32_t)HEIGHT)
					put_pixel((uint32_t)px, (uint32_t)py, color);
			}
		}
	}
}

void	display_outline_circle(){
	int32_t		half = (int32_t)g_mouse.brush >> 1;
	int32_t		r_sq = half * half;
	int32_t		inner_sq = (half > 1) ? (half - 1) * (half - 1) : 0;
	int32_t		px;
	int32_t		py;
	uint32_t	color = g_mouse.brush_color;

	if (half <= 0)
		return ;
	for (int32_t y = -half; y <= half; y++)
	{
		for (int32_t x = -half; x <= half; x++)
		{
			int32_t dist_sq = x * x + y * y;
			if (dist_sq < r_sq && dist_sq >= inner_sq)
			{
				px = (int32_t)g_mouse.x + x;
				py = (int32_t)g_mouse.y + y;
				if (px >= 0 && py >= 0 && px < (int32_t)WIDTH && py < (int32_t)HEIGHT)
					put_pixel((uint32_t)px, (uint32_t)py, color);
			}
		}
	}
}

void	fill_square(uint32_t color){
	int32_t brush_size = g_mouse.brush >> 1;
	uint32_t mouse_x = g_mouse.x;
	uint32_t mouse_y = g_mouse.y;
	int32_t dx;
	int32_t dy;

	for (int32_t y =  0 - brush_size; y <= brush_size; y++){
		for (int32_t x = 0 - brush_size; x <= brush_size; x++){
			dx = mouse_x + x;
			dy = mouse_y + y;
			if (dx >= 0x0 && dy >= 0x0 && dx < WIDTH && dy < HEIGHT){
				put_pixel(dx, dy , color);
			}
		}
	}
}

void	fill_circle(uint32_t color){
	int32_t	half = (int32_t)g_mouse.brush >> 1;
	int32_t	r_sq = half * half;
	int32_t	px;
	int32_t	py;

	for (int32_t y = -half; y <= half; y++)
	{
		for (int32_t x = -half; x <= half; x++)
		{
			if (x * x + y * y <= r_sq)
			{
				px = (int32_t)g_mouse.x + x;
				py = (int32_t)g_mouse.y + y;
				if (px >= 0 && py >= 0 && px < (int32_t)WIDTH && py < (int32_t)HEIGHT)
					put_pixel((uint32_t)px, (uint32_t)py, color);
			}
		}
	}
}

void	display_outline_shapes(){
	switch (g_mouse.shape){
		case SQUARE:
			display_outline_square();
			break;
		case CIRCLE:
			display_outline_circle();
			break;
	}
}

void fill_shapes(bool eraser){
	switch (g_mouse.shape){
		case SQUARE:
			fill_square(eraser ? BLACK : g_mouse.brush_color);
			break;
		case CIRCLE:
			fill_circle(eraser ? BLACK : g_mouse.brush_color);
			break;
	}

}
