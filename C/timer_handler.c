#include "multiboot.h"

static uint32_t horizontal[16][3] = {
    {0x00FF8000, 0x00FF8000, 0x00FF8000},
    {0x00FF7700, 0x00FF7700, 0x00FF7700},
    {0x00FF6F00, 0x00FF6F00, 0x00FF6F00},
    {0x00FF6700, 0x00FF6700, 0x00FF6700},
    {0x00FF5E00, 0x00FF5E00, 0x00FF5E00},
    {0x00FF5600, 0x00FF5600, 0x00FF5600},
    {0x00FF4E00, 0x00FF4E00, 0x00FF4E00},
    {0x00FF4500, 0x00FF4500, 0x00FF4500},
    {0x00FF3D00, 0x00FF3D00, 0x00FF3D00},
    {0x00FF3500, 0x00FF3500, 0x00FF3500},
    {0x00FF2C00, 0x00FF2C00, 0x00FF2C00},
    {0x00FF2400, 0x00FF2400, 0x00FF2400},
    {0x00FF1C00, 0x00FF1C00, 0x00FF1C00},
    {0x00FF1300, 0x00FF1300, 0x00FF1300},
    {0x00FF0B00, 0x00FF0B00, 0x00FF0B00},
    {0x00FF0000, 0x00FF0000, 0x00FF0000}
};

static uint32_t diagonal[16][3] = {
    {0x0000FF00, 0x0011FF00, 0x0022FF00},
    {0x0011FF00, 0x0022FF00, 0x0033FF00},
    {0x0022FF00, 0x0033FF00, 0x0044FF00},
    {0x0033FF00, 0x0044FF00, 0x0055FF00},
    {0x0044FF00, 0x0055FF00, 0x0066FF00},
    {0x0055FF00, 0x0066FF00, 0x0077FF00},
    {0x0066FF00, 0x0077FF00, 0x0088FF00},
    {0x0077FF00, 0x0088FF00, 0x0099FF00},
    {0x0088FF00, 0x0099FF00, 0x00AAFF00},
    {0x0099FF00, 0x00AAFF00, 0x00BBFF00},
    {0x00AAFF00, 0x00BBFF00, 0x00CCFF00},
    {0x00BBFF00, 0x00CCFF00, 0x00DDFF00},
    {0x00CCFF00, 0x00DDFF00, 0x00EEFF00},
    {0x00DDFF00, 0x00EEFF00, 0x00FFFF00},
    {0x00EEFF00, 0x00FFFF00, 0x00FFFF00},
    {0x00FFFF00, 0x00FFFF00, 0x00FFFF00}
};

static uint32_t arround[16][3] = {
    {0x000000FF, 0x000000FF, 0x000000FF},
    {0x000902F5, 0x000902F5, 0x000902F5},
    {0x001205EB, 0x001205EB, 0x001205EB},
    {0x001B07E1, 0x001B07E1, 0x001B07E1},
    {0x00240AD7, 0x00240AD7, 0x00240AD7},
    {0x002D0CCD, 0x002D0CCD, 0x002D0CCD},
    {0x00360FC3, 0x00360FC3, 0x00360FC3},
    {0x003F12B9, 0x003F12B9, 0x003F12B9},
    {0x004814AF, 0x004814AF, 0x004814AF},
    {0x005117A5, 0x005117A5, 0x005117A5},
    {0x005A199B, 0x005A199B, 0x005A199B},
    {0x00631C91, 0x00631C91, 0x00631C91},
    {0x006C1F87, 0x006C1F87, 0x006C1F87},
    {0x0075217D, 0x0075217D, 0x0075217D},
    {0x007E2473, 0x007E2473, 0x007E2473},
    {0x008A2BE2, 0x008A2BE2, 0x008A2BE2}
};

static uint8_t counter = 0;

void	*choose_gradiant(){
	static uint8_t gradiant = 0;
	uint32_t (*current_array)[3] = 0x0;
	switch (gradiant){
		case 0:
			current_array = arround;
			break ;
		case 1:
			current_array = horizontal;
			break ;
		case 2:
			current_array = diagonal;
			break ;
	}
	gradiant = gradiant == 2 ? 0: gradiant + 1;
	return current_array;
}

void	print_cursor(){
	uint32_t (*current_array)[3] = choose_gradiant();

	for (uint32_t y = 0; y < 16; y++){
		for (uint32_t x = 0; x < 3; x++){
			put_pixel(g_display.cursor_x + x, g_display.cursor_y + y, current_array[y][x]);
		}
	}
}
void	hide_cursor(){
	cls(g_display.cursor_x, g_display.cursor_x + 3, g_display.cursor_y, g_display.cursor_y + 16);
}

void	reset_counter(){
	counter = 0;
}

void	timer_handler(){
	static bool hidden = true;
	g_ticks++;	/* the slide is rendered in kernel_main's loop, not inside the IRQ */
	if (counter == 60){
		hidden ? print_cursor() : hide_cursor();
		hidden = !hidden;
		counter = 0;
	} else{
		counter++;
	}
	PIC_sendEOI(1);
}

