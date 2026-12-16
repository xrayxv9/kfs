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
	if (args_len > 2){
		memmove(args, line + 1, args_len - 2);
		args[args_len - 2] = 0x0;
	}else {
		bzero(args, args_len);
	}


	if (!strcmp(CONVERT("brush"), command)){
		uint32_t num = atoi(args);
		if (num % 2 == 0 && num <= 42){
			g_mouse.brush = num;
			printf("Brush changed to %d\n", num);
		}
		else {
			printf("Your number has to be even and inferior to 42\n");
		}
	} else if (!strcmp(CONVERT("clear"), command)) {
		clear(args);
	} else if (!strcmp(CONVERT("help"), command)){
		if (!*args){
			printf("You can see more info for each commande by typing /help <cmd>\n");
			printf("/brush <size>: Changes the brush size\n");
			printf("/color <hexa>: Gives the hexadecimal number of the color you want to draw with\n");
			printf("/clear <flag>: clear the screen depending on the flag\n");
			printf("/shape <name>: Changes the shape of your brush\n");
		} else if (!strcmp(CONVERT("brush"), args)){
			printf("You can only put an even number as a brush size and under 42\n");
		} else if (!strcmp(CONVERT("color"), args)){
			printf("Changes the color for the brush, has to start with 0x00\n");
			printf("presets: red, green, cyan, yellow, pink, blue\n");
		} else if (!strcmp(CONVERT("clear"), args)){
			printf("Clear the screen, if 'drawings' is provided, it only clears the drawings not the text\n");
		} else if (!strcmp(CONVERT("clear"), args)){
			printf("Changes the brush to either square or the default circle\n");
		} else {
			printf("Unknown command\n");
		}
	} else if (!strcmp(CONVERT("color"), command)){
		if (!strcmp(CONVERT("blue"), args)){
			g_mouse.brush_color = 0x000000FF;
		}
		else if (!strcmp(CONVERT("red"), args)){
			g_mouse.brush_color = 0x00FF0000;
		}
		else if (!strcmp(CONVERT("green"), args)){
			g_mouse.brush_color = 0x0000FF00;
		}
		else if (!strcmp(CONVERT("yellow"), args)){
			g_mouse.brush_color = 0x00FFFF00;
		}
		else if (!strcmp(CONVERT("cyan"), args)){
			g_mouse.brush_color = 0x0000FFFF;
		}
		else if (!strcmp(CONVERT("pink"), args)){
			g_mouse.brush_color = 0x00FF00FF;
		}
		else{
			uint32_t num = atoi_hex(args);
			g_mouse.brush_color = num;
		}
	} else if (!strcmp(CONVERT("shape"), command)){
		if (!strcmp(CONVERT("square"), args)){
			g_mouse.shape = SQUARE;
			printf("shape changed to square\n");
		}
		else{
			g_mouse.shape = CIRCLE;
			printf("shape changed to circle\n");
		}
	} else if (!strcmp(CONVERT("print"), command)){
		printf("number 0: %d\n", 0);
		printf("number 10: %d\n", 10);
	}
	else {
		printf("Unknown Command\n");
	}
}
