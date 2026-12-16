#include "multiboot.h"

static uint8_t g_current_screen = PRIMARY_SCREEN;

typedef enum direction {
	LEFT = 0,
	RIGHT = 1,
} direction;

static uint32_t g_screen_pixel_buffers[TOTAL_SCREEN][WIDTH * HEIGHT];

void slide_screen(direction d, uint32_t *old_screen_pixel_buff, uint32_t *new_screen_pixel_buff) {
	if (d != LEFT && d != RIGHT) {
		printf("Invalid screen slide direction\n");
		return;
	}

	uint32_t step = g_display.width / 40;
	if (step == 0) {
		step = 1;
	}

	for (uint32_t offset = 0; offset < g_display.width;) {
		uint32_t move = g_display.width - offset;
		if (move > step) {
			move = step;
		}
		offset += move;

		uint32_t old_width = g_display.width - offset;
		for (uint32_t y = 0; y < g_display.height; y++) {
			uint32_t *fb_line = g_display.fb + y * g_pitch;
			uint32_t *old_line = old_screen_pixel_buff + y * g_pitch;
			uint32_t *new_line = new_screen_pixel_buff + y * g_pitch;

			if (d == LEFT) {
				memmove(fb_line, old_line + offset, old_width * sizeof(uint32_t));
				memmove(fb_line + old_width, new_line, offset * sizeof(uint32_t));
			} else {
				memmove(fb_line + offset, old_line, old_width * sizeof(uint32_t));
				memmove(fb_line, new_line + old_width, offset * sizeof(uint32_t));
			}
		}
	}
}

void common_parts(direction d){
	uint32_t *previous_pixel_buff = g_current_window->pixel_buff;
	memmove(previous_pixel_buff, g_display.fb, g_pitch * g_display.height * sizeof(uint32_t));
	g_current_window->writting_y = g_display.writting_y;
	g_current_window->writting_x = g_display.writting_x;
	g_current_window->cursor_y = g_display.cursor_y;
	g_current_window->cursor_x = g_display.cursor_x;

	g_current_window = &g_all_windows[g_current_screen];

	g_display.cursor_x = g_current_window->cursor_x;
	g_display.cursor_y = g_current_window->cursor_y;
	g_display.writting_x = g_current_window->writting_x;
	g_display.writting_y = g_current_window->writting_y;

	fill_current_window_pixel_buffer();
	slide_screen(d, previous_pixel_buff, g_current_window->pixel_buff);

	if (!g_current_window->init){
		print_prompt();
		g_current_window->init = true;
	}
	memmove(g_current_window->pixel_buff, g_display.fb,
		g_pitch * g_display.height * sizeof(uint32_t));
}

void switch_right_screen(){
	if (g_current_screen != TERTIARY_SCREEN){
		g_current_screen++;
		common_parts(RIGHT);
	}
}

void switch_left_screen(){
	if (g_current_screen != PRIMARY_SCREEN){
		g_current_screen--;
		common_parts(LEFT);
	}
}

void	init_multi_screen(){
	uint32_t size_line = sizeof(g_all_windows[0].characters[0]);
	for (uint32_t i = 0; i < 3; i++){
		g_all_windows[i].pixel_buff = g_screen_pixel_buffers[i];
		bzero(g_all_windows[i].pixel_buff, sizeof(g_screen_pixel_buffers[i]));
		for (uint32_t x = 0; x < HEIGHT_CHAR_SCREEN; x++){
			bzero(g_all_windows[i].characters[x], size_line);
			bzero(g_all_windows[i].colors[x], size_line);
		}
		g_all_windows[i].index = i;
		g_all_windows[i].writting_y = 0;
		g_all_windows[i].writting_x = 0;
		g_all_windows[i].cursor_x = 0;
		g_all_windows[i].cursor_y = 0;
		g_all_windows[i].written_line = 0;
		g_all_windows[i].virtual_y = 900;
		if (i == PRIMARY_SCREEN){
			g_all_windows[i].init = true;
		} else{
			g_all_windows[i].init = false;
		}
	}
	memmove(g_all_windows[PRIMARY_SCREEN].pixel_buff, g_display.fb,
		g_pitch * g_display.height * sizeof(uint32_t));
	printf("%s\n", ASCII);
	print_prompt();
	memmove(g_all_windows[PRIMARY_SCREEN].pixel_buff, g_display.fb,
		g_pitch * g_display.height * sizeof(uint32_t));
}
