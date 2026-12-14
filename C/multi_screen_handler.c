#include "multiboot.h"

static uint8_t g_current_screen = PRIMARY_SCREEN;

void common_parts(){
	g_current_window->writting_y = g_display.writting_y;
	g_current_window->writting_x = g_display.writting_x;
	g_current_window->cursor_y = g_display.cursor_y;
	g_current_window->cursor_x = g_display.cursor_x;

	g_current_window = &g_all_windows[g_current_screen];

	g_display.cursor_x = g_current_window->cursor_x;
	g_display.cursor_y = g_current_window->cursor_y;
	g_display.writting_x = g_current_window->writting_x ;
	g_display.writting_y = g_current_window->writting_y ;
	refresh();
	if (!g_current_window->init){
		print_prompt();
		g_current_window->init = true;
	}
}

void switch_right_screen(){
	if (g_current_screen != TERTIARY_SCREEN){
		g_current_screen++;
		common_parts();
	}
}

void switch_left_screen(){
	if (g_current_screen != PRIMARY_SCREEN){
		g_current_screen--;
		common_parts();
	}
}

void	init_multi_screen(){
	uint32_t size_line = sizeof(g_all_windows[0].characters[0]);
	for (uint32_t i = 0; i < 3; i++){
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
	printf("%s\n", ASCII);
	print_prompt();
}
