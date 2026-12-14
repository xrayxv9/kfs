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
	unsigned char command[cmd_len];
	unsigned char args[args_len];	

	memmove(command, start_line + 1, cmd_len);
	command[cmd_len - 1] = 0x0;
	memmove(args, start_line + cmd_len + 1, args_len);
	args[args_len - 1] = 0x0;


	if (!strcmp(CONVERT("img"), command)) {
		printf("%s", args);
	}else if (!strcmp(CONVERT("brush"), command)){
		uint32_t num = atoi(args);
		if (num % 2 == 0 && num <= 32){
			g_mouse.brush = num;
			printf("Brush changed to %d\n", num);
		}
		else {
			printf("Your number has to be even and inferior to 42\n");
		}
	}else if (!strcmp(CONVERT("help"), command)){
		if (!*args){
			printf("You can see more info for each commande by typing /help <cmd>\n");
			printf("/brush <size>: Changes the brush size\n");
			printf("/color <hexa>: Gives the hexadecimal number of the color you want to draw with\n");
			printf("/clear <flag>: clear the depending on the flag\n");
		} else if (strcmp(CONVERT("brush"), args)){
			printf("You can only put an even number as a brush size and under 42\n");
		} else if (strcmp(CONVERT("color"), args)){
			printf("Changes the color for the brush, has to start with 0x00\n");
		} else if (strcmp(CONVERT("clear"), args)){
			printf("Clear the screen, if 'drawings' is provided, it only clears the drawings not the text");
		} else {
			printf("Unknown command");
		}
	}else {
		printf("Unknown Command");
	}
}
