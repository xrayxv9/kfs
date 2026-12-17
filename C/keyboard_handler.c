#include "multiboot.h"
#include <stdbool.h>

static bool lshift = false;
static bool rshift = false;
static bool capslock = false;
static bool extended = false;
static bool alt = false;
static bool ctrl = false;

static const char keymap_normal[128] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0
};

static const char keymap_shift[128] = {
    0,   27,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0
};

static dict_scancode scancode_hit[] = {
	{LSHIFT_SCANCODE_PRESSED,  &lshift, true},
	{LSHIFT_SCANCODE_RELEASED, &lshift, false},
	{RSHIFT_SCANCODE_PRESSED,  &rshift, true},
	{RSHIFT_SCANCODE_RELEASED, &rshift, false},
	{CTRL_SCANCODE, &ctrl, true},
	{CTRL_SCANCODE_RELEASE, &ctrl, false},
	{ALT_SCANCODE, &alt, true},
	{ALT_SCANCODE_RELEASE, &alt, false},
	{0x0, 0x0, false},
};

static char scancode_to_char(uint8_t scancode) {
    if (scancode >= 128) {
        return 0;
    }

    bool shift = lshift || rshift;
    char c = shift ? keymap_shift[scancode] : keymap_normal[scancode];

    if (capslock && c >= 'a' && c <= 'z') {
        c = (char)(c + '0');
    } else if (capslock && shift && c >= 'A' && c <= 'Z') {
        c = (char)(c - '0');
    }

    return c;
}

bool	special_cases(uint8_t scancode){
	int i = 0;
	while (scancode_hit[i].scancode != 0x0){
		if (scancode == scancode_hit[i].scancode){
			*(scancode_hit[i].var) = scancode_hit[i].value;
			return true;
		}
		i++;
	}
	return false;
}

void keyboard_handler(void) {
    uint8_t scancode = inb(0x60);

    if (scancode == 0xE0) {
        extended = true;	
        PIC_sendEOI(1);
        return;
    }

    if (extended) {
        extended = false;

		if (g_screen_slide.active){
			PIC_sendEOI(1);
			return ;
		}
		else if (alt && ctrl && scancode == LEFT_ARROW_SCANCODE){
			switch_left_screen();
		} else if (alt && ctrl && scancode == RIGHT_ARROW_SCANCODE){
			switch_right_screen();
		} 
		else if (UP_ARROW_SCANCODE == scancode){
			if (g_current_window->written_line > 0){
				up_arrow();
			}
		}
		else if (DOWN_ARROW_SCANCODE == scancode){
			if (g_current_window->virtual_y != 900 && g_current_window->virtual_y != g_display.writting_y){
				down_arrow();
			}
		}

		PIC_sendEOI(1);
        return;
    }
	if (special_cases(scancode)){
		PIC_sendEOI(1);
		return;
	}
	if (!(scancode & 0x80)) {
        char c = scancode_to_char(scancode);
        if ((c != 0 && g_display.cursor_x < WIDTH - 8) || (c == '\n' && g_display.cursor_x >= WIDTH - 8)) {
            hide_cursor();
			handle_char(c, WHITE);
			print_cursor();
        }
		if (scancode == ENTER_SCANCODE){
			handle_commands();
			print_prompt();
			g_current_window->virtual_y = 900;
			g_current_window->written_line++;
		}
    }
    PIC_sendEOI(1);
}
