#include "multiboot.h"

void	display_outline_square(void)
{
	int32_t		half = (int32_t)g_mouse.brush / 2;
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
	int32_t		half = (int32_t)g_mouse.brush / 2;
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
	for (int32_t y =  0 - g_mouse.brush / 2; y <= g_mouse.brush / 2; y++){
		for (int32_t x = 0 - g_mouse.brush / 2; x <= g_mouse.brush / 2; x++){
			if ((int32_t)g_mouse.x + x >= 0x0 && (int32_t)g_mouse.y + y >= 0x0){
				put_pixel(g_mouse.x + x, g_mouse.y + y, color);
			}
		}
	}
}

void	fill_circle(uint32_t color){
	int32_t	half = (int32_t)g_mouse.brush / 2;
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
