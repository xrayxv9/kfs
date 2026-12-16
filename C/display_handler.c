#include "multiboot.h"

void	cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end){
	for (uint32_t y = coo_y_begin; y < coo_y_end; y++){
		for (uint32_t x = coo_x_begin; x < coo_x_end; x++){
			put_pixel(x, y, BLACK); //watchout
		}
	}
}

void display_screen(void)
{
    uint32_t saved_x = g_display.cursor_x;
    uint32_t saved_y = g_display.cursor_y;
	uint8_t c;

    for (uint32_t y = 0; y < HEIGHT_CHAR_SCREEN; y++) {
        for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN - 1; x++) {
            c = g_current_window->characters[y][x];
            if (c == 0 || c == '\n')
                break;

            g_display.cursor_x = x * CHAR_WIDTH;
            g_display.cursor_y = y * g_display.char_size;
            display_char(c, g_current_window->colors[y][x]);
        }
    }
	
    g_display.cursor_x = saved_x;
    g_display.cursor_y = saved_y;
}

void fill_current_window_pixel_buffer(void)
{
	char c;
	
    for (uint32_t y = 0; y < HEIGHT_CHAR_SCREEN; y++) {
        for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN - 1; x++) {
            c = g_current_window->characters[y][x];
            if (c == 0 || c == '\n')
                break;

            g_display.cursor_x = x * CHAR_WIDTH;
            g_display.cursor_y = y * g_display.char_size;
			fill_characters_current_window_pixel_buffer(c, g_current_window->colors[y][x]);
        }
    }
}

void	refresh(){
	cls(0, g_display.width, 0, g_display.height);
	display_screen();
}

void scroll() {
	uint8_t	c;

	refresh_mouse_pre_movement();
	for (uint32_t y = 1; y < HEIGHT_CHAR_SCREEN; y++) {
		for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN; x++) {
			c = g_current_window->characters[y][x];
			g_current_window->characters[y - 1][x] = c;
			g_current_window->colors[y - 1][x] = g_current_window->colors[y][x];
		}
	}

	//Clear the last screen row
	for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN; x++) {
		g_current_window->characters[HEIGHT_CHAR_SCREEN - 1][x] = 0x0;
	}
	
	cls(0, g_display.width, g_display.height - CHAR_HEIGHT / 2, g_display.height);
	shiftup_line_pixels_array(1);
	refresh_post_movement();
}

void put_pixel(uint32_t x, uint32_t y, uint32_t color){
	/* During a slide the framebuffer belongs to the animation: only draw off-screen */
	if (!is_screen_sliding()){
		g_display.fb[y * g_pitch + x] = color;
	}
	g_current_window->pixel_buff[y * g_display.width + x] = color;
}

void shiftup_line_pixels_array(uint32_t nline) {
	uint32_t pixel_offset = nline * CHAR_HEIGHT;
	if (pixel_offset >= g_display.height) {
		return;
	}

	uint32_t pixel_lines = g_display.height - pixel_offset;
	uint32_t remaining_fb_pixels = pixel_lines * g_pitch;
	uint32_t remaining_window_pixels = pixel_lines * g_display.width;

	memmove(g_display.fb, g_display.fb + g_pitch * pixel_offset,
		remaining_fb_pixels * sizeof(*g_display.fb));
	memmove(g_current_window->pixel_buff,
		g_current_window->pixel_buff + g_display.width * pixel_offset,
		remaining_window_pixels * sizeof(*g_current_window->pixel_buff));
}

void print_prompt(){
	uint32_t	colors[6];

	if (g_current_window->index == PRIMARY_SCREEN){
		colors[0] = 0x00FF8000;
		colors[1] = 0x00ff7700;
		colors[2] = 0x00FF6F00;
		colors[3] = 0x00FF6700;
		colors[4] = 0x00FF5E00;
		colors[5] = 0x00FF5600;
	} else if (g_current_window->index == SECONDARY_SCREEN){
		colors[0] = 0x0055FF00;
		colors[1] = 0x0066FF00;
		colors[3] = 0x0077FF00;
		colors[2] = 0x0088FF00;
		colors[4] = 0x0099FF00;
		colors[5] = 0x00BBFF00;
	} else{
		colors[0] = 0x001B07E1;
		colors[1] = 0x00240AD7;
		colors[3] = 0x002D0CCD;
		colors[2] = 0x00360FC3;
		colors[4] = 0x003F12B9;
		colors[5] = 0x005117A5;
	}
	write_char('K', colors[0]);
	write_char('F', colors[1]);
	write_char('S', colors[2]);
	write_char('-', colors[3]);
	write_char('1', colors[4]);
	write_char(' ', WHITE);
	write_char('>', colors[5]);
	write_char(' ', WHITE);

}

void	display_mouse(uint32_t x, uint32_t y){
	static const uint8_t	cursor[16][8] = {
		{1, 0, 0, 0, 0, 0, 0, 0},
		{1, 1, 0, 0, 0, 0, 0, 0},
		{1, 2, 1, 0, 0, 0, 0, 0},
		{1, 2, 2, 1, 0, 0, 0, 0},
		{1, 2, 2, 2, 1, 0, 0, 0},
		{1, 2, 2, 2, 2, 1, 0, 0},
		{1, 2, 2, 2, 2, 2, 1, 0},
		{1, 2, 2, 2, 2, 2, 2, 1},
		{1, 2, 2, 2, 2, 1, 1, 1},
		{1, 2, 2, 1, 2, 1, 0, 0},
		{1, 2, 1, 0, 1, 2, 1, 0},
		{1, 1, 0, 0, 1, 2, 1, 0},
		{1, 0, 0, 0, 0, 1, 2, 1},
		{0, 0, 0, 0, 0, 1, 2, 1},
		{0, 0, 0, 0, 0, 0, 1, 1},
		{0, 0, 0, 0, 0, 0, 0, 1},
	};
	for (uint8_t virtual_y = 0; virtual_y < CHAR_HEIGHT; virtual_y++){
		for (uint8_t virtual_x = 0; virtual_x  < CHAR_WIDTH; virtual_x++){
			if (cursor[virtual_y][virtual_x] != 0){
				put_pixel(virtual_x + x, virtual_y + y, cursor[virtual_y][virtual_x] == 1 ? WHITE : 0x00FF6F00);
			}
		}
	}
}

void erase_characters_buff() {
	for (uint32_t y = 0; y < HEIGHT_CHAR_SCREEN; y++) {
		bzero(g_current_window->characters[y], WIDTH_CHAR_SCREEN + 1);
	}
}

void	clear(unsigned char *args) {
	refresh_mouse_pre_movement();
	if (!strcmp(CONVERT("drawings"), args)) {
		refresh();
	} else {
		cls(0, g_display.width, 0, g_display.height);	
		g_display.writting_x = 0;
		g_display.writting_y = 0;
		g_display.cursor_x = 0;
		g_display.cursor_y = 0;
		erase_characters_buff();
	}
	refresh_post_movement();
}

void	draw(void)
{
	int32_t	half;
	int32_t	px;
	int32_t	py;

	half = (int32_t)g_mouse.brush / 2;

	refresh_mouse_pre_movement();
	for (int32_t y = -half; y <= half; y++)
	{
		for (int32_t x = -half; x <= half; x++)
		{
			px = (int32_t)g_mouse.x + x;
			py = (int32_t)g_mouse.y + y;
			if (px >= 0 && py >= 0 && px < (int32_t)WIDTH && py < (int32_t)HEIGHT)
				put_pixel((uint32_t)px, (uint32_t)py, g_mouse.brush_color);
		}
	}
	refresh_post_movement();
}

void	eraser(){
	refresh_mouse_pre_movement();
	for (int32_t y =  0 - g_mouse.brush / 2; y <= g_mouse.brush / 2; y++){
		for (int32_t x = 0 - g_mouse.brush / 2; x <= g_mouse.brush / 2; x++){
			if ((int32_t)g_mouse.x + x >= 0x0 && (int32_t)g_mouse.y + y >= 0x0){
				put_pixel(g_mouse.x + x, g_mouse.y + y, BLACK);
			}
		}
	}
	refresh_post_movement();
}

void	display_back(uint32_t x, uint32_t y, uint32_t colors[16][8]){
	for (uint8_t virtual_y = 0; virtual_y < CHAR_HEIGHT; virtual_y++){
		for (uint8_t virtual_x = 0; virtual_x  < CHAR_WIDTH; virtual_x++){
			put_pixel(virtual_x + x, virtual_y + y, colors[virtual_y][virtual_x]);
		}
	}
}
