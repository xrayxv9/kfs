#include "multiboot.h"

void clear_line()
{
	cls(PROMPT_SIZE, WIDTH, g_display.cursor_y, g_display.cursor_y + 16);
	bzero(g_current_window->characters[g_display.writting_y] + PROMPT_SIZE_CHAR, WIDTH_CHAR_SCREEN - PROMPT_SIZE_CHAR);

}

void	common_part(){
	clear_line();
	g_display.writting_x = PROMPT_SIZE_CHAR - 1;
	g_display.cursor_x = PROMPT_SIZE;
	if (g_current_window->virtual_y == g_display.writting_y){
		return ;
	}
	uint8_t *str = g_current_window->characters[g_current_window->virtual_y];
	for (int i = PROMPT_SIZE_CHAR - 1; str[i] && str[i] != '\n'; i++){
		handle_char(str[i], WHITE);
	}
}

uint32_t	find_last_cmd(void)
{
	uint32_t	save;
	uint32_t	iter;

	save = g_current_window->virtual_y;
	if (save == 900)
	{
		if (g_display.writting_y == 0)
			return (save);
		iter = g_display.writting_y - 1;
	}
	else
	{
		if (save == 0)
			return (save);
		iter = save - 1;
	}
	while (1)
	{
		if (g_current_window->characters[iter][0] == 'K'
			&& g_current_window->colors[iter][0] != WHITE)
			return (iter);
		if (iter == 0)
			break ;
		iter--;
	}
	return (save);
}

uint32_t	find_latest_cmd(void)
{
	uint32_t	iter;
	uint32_t	limit;

	limit = g_display.writting_y;
	iter = g_current_window->virtual_y + 1;
	while (iter < limit)
	{
		if (g_current_window->characters[iter][0] == 'K'
			&& g_current_window->colors[iter][0] != WHITE)
			return (iter);
		iter++;
	}
	return (limit);
}

void	up_arrow(){
	g_current_window->virtual_y = find_last_cmd();
	common_part();
}

void	down_arrow(){
	g_current_window->virtual_y = find_latest_cmd();
	common_part();
}
