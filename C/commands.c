#include "multiboot.h"

void 	handle_commands() {
	unsigned char *line = g_current_window->characters[g_display.writting_y - 1] + PROMPT_SIZE_CHAR - 1;
	unsigned char *end_line = line + strlen(line) * sizeof(char);
	unsigned char *start_line = line;

	if (*line != '/')
		return ;
		
	while(*line != ' ' && *line != '\n' && *line != 0x0)
		line++;
	
	uint32_t cmd_len = line - start_line;
	uint32_t args_len = end_line - line;
	unsigned char command[cmd_len + 1];
	unsigned char args[args_len + 1];	

	memmove(command, start_line + 1, cmd_len - 1);
	command[cmd_len] = 0x0;
	memmove(args, start_line + cmd_len + 1, args_len);
	args[args_len] = 0x0;

	if (!strcmp((uint8_t *)"img", command)) {
		image_display_base64_bmp(image, g_display.fb, g_display.width * g_display.height);
	}
}
