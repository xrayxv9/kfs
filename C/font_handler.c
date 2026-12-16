#include "multiboot.h"

uint8_t	*init_font(uint32_t *out_charsize){
	// beginning of the font
	char *font_ptr = _binary_Lat15_Terminus16_psf_start;

	// header of the fonts, followed by the glyphs
	PSF1_Header *header = (PSF1_Header *) font_ptr;

	if (header->magic != PSF_FONT_MAGIC){
		// PSF invalid
		// add a print kernel
		return 0x0;
	}

	if (out_charsize){
		*out_charsize = header->characterSize;
	}

	// Getting the Glyphs
	uint8_t *glyphs = (uint8_t *)(font_ptr + sizeof(PSF1_Header));
	return glyphs;
}


void handle_char(uint8_t c, uint32_t color) {
	if (c == '\n' && g_display.writting_y + 1 >= HEIGHT_CHAR_SCREEN - 1) {
		g_current_window->characters[g_display.writting_y][g_display.writting_x] = c;
		g_current_window->colors[g_display.writting_y][g_display.writting_x] = color;
		scroll();
		g_display.writting_x = 0;
		g_display.writting_y = HEIGHT_CHAR_SCREEN - 2;
		g_display.cursor_x = 0;
		g_display.cursor_y = g_display.writting_y * g_display.char_size;
		return ;
	}

    if (c == '\b') {
		if (g_display.cursor_x > PROMPT_SIZE) {
            g_display.cursor_x -= 8;
			cls(g_display.cursor_x, g_display.cursor_x + 8, g_display.cursor_y, g_display.cursor_y + g_display.char_size);
			g_current_window->characters[g_display.writting_y][g_display.writting_x] = 0x0;
			g_current_window->colors[g_display.writting_y][g_display.writting_x] = 0x0;
			g_display.writting_x--;
			g_current_window->characters[g_display.writting_y][g_display.writting_x] = 0x0;
        }
		return ;
    }

	if (c == '\t'){
		g_current_window->characters[g_display.cursor_y / CHAR_HEIGHT][g_display.cursor_x / CHAR_WIDTH] = c;
		printf(" ");
		printf(" ");
		printf(" ");
		printf(" ");
		return ;
	}
	
	write_char(c, color);
}

// Modify the characters buffer, cursor position and writting position
void write_char(uint8_t c, uint32_t color) {
	if (c == '\n') {
        g_display.cursor_x = 0;
		g_current_window->characters[g_display.writting_y][g_display.writting_x] = c;
		g_display.writting_x = 0;
		g_display.writting_y++;
        g_display.cursor_y += g_display.char_size;
		return;
    }

	cls(g_display.cursor_x, g_display.cursor_x + 8, g_display.cursor_y, g_display.cursor_y + g_display.char_size);
	display_char(c, color);

	g_current_window->characters[g_display.writting_y][g_display.writting_x] = c;
	g_current_window->colors[g_display.writting_y][g_display.writting_x] = color;
	g_display.cursor_x += 8;
	g_display.writting_x += 1;
}

// Only write to the screen, without modifying anything else
void display_char(uint8_t c, uint32_t color) {
	const uint8_t *glyph = g_display.glyphs + (uint32_t)c * g_display.char_size;

	for (uint32_t row = 0; row < g_display.char_size; row++) {
        uint8_t line = glyph[row];
        uint32_t py = g_display.cursor_y + row;
        if (py >= g_display.height)break ;

        for (uint32_t col = 0; col < 8; col++) {
            uint32_t px = g_display.cursor_x + col;
            if (px >= g_display.width) break;

            if (line & (1u << (7 - col))) {
				put_pixel(px, py, color);
            }
        }
    }
}

void fill_characters_current_window_pixel_buffer(uint8_t c, uint32_t color) {
	const uint8_t *glyph = g_display.glyphs + (uint32_t)c * g_display.char_size;

	for (uint32_t row = 0; row < g_display.char_size; row++) {
        uint8_t line = glyph[row];
        uint32_t py = g_display.cursor_y + row;
        if (py >= g_display.height)break ;

        for (uint32_t col = 0; col < 8; col++) {
            uint32_t px = g_display.cursor_x + col;
            if (px >= g_display.width) break;

            if (line & (1u << (7 - col))) {
				g_current_window->pixel_buff[py * g_display.width + px] = color;
            }
        }
    }
}

uint32_t	ft_putstr(char *str, uint32_t color) {
	char *start = str;

	while(*str) {
		handle_char(*str, color);
		str++;	
	}
	return str - start;	
}
