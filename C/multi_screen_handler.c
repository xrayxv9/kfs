#include "multiboot.h"

static uint8_t g_current_screen = PRIMARY_SCREEN;

typedef enum direction {
	LEFT = 0,
	RIGHT = 1,
} direction;

static uint32_t g_primary_screen_pixel_buffer[WIDTH * HEIGHT];
static uint32_t g_secondary_screen_pixel_buffer[WIDTH * HEIGHT];
static uint32_t g_tertiary_screen_pixel_buffer[WIDTH * HEIGHT];
static uint32_t *const g_screen_pixel_buffers[TOTAL_SCREEN] = {
	g_primary_screen_pixel_buffer,
	g_secondary_screen_pixel_buffer,
	g_tertiary_screen_pixel_buffer,
};

static struct {
	direction direction;
	uint32_t *old_buffer;
	uint32_t *new_buffer;
	uint32_t offset;
	uint32_t step;
	bool active;
} g_screen_slide;

bool is_screen_sliding(void) {
	return g_screen_slide.active;
}

/* Copies 4 bytes at a time (rep movsl) instead of byte per byte: a full frame is ~8 MB */
static inline void copy_pixels(uint32_t *dst, const uint32_t *src, uint32_t count) {
	__asm__ volatile ("cld; rep movsl"
		: "+D"(dst), "+S"(src), "+c"(count)
		:
		: "memory");
}

static void copy_framebuffer_to_pixel_buffer(uint32_t *pixel_buffer) {
	for (uint32_t y = 0; y < g_display.height; y++) {
		memmove(pixel_buffer + y * g_display.width, g_display.fb + y * g_pitch,
			g_display.width * sizeof(uint32_t));
	}
}

void slide_screen(direction d, uint32_t *old_screen_pixel_buff, uint32_t *new_screen_pixel_buff) {
	if (d != LEFT && d != RIGHT) {
		printf("Invalid screen slide direction\n");
		return;
	}

	g_screen_slide.direction = d;
	g_screen_slide.old_buffer = old_screen_pixel_buff;
	g_screen_slide.new_buffer = new_screen_pixel_buff;
	g_screen_slide.offset = 0;
	g_screen_slide.step = g_display.width / 24;
	g_screen_slide.step = g_screen_slide.step == 0 ? 1 : g_screen_slide.step;
	g_screen_slide.active = true;
}

void update_screen_slide(void) {
	if (!g_screen_slide.active) {
		return;
	}

	uint32_t move = g_display.width - g_screen_slide.offset;
	if (move > g_screen_slide.step) {
		move = g_screen_slide.step;
	}
	g_screen_slide.offset += move;

	/* Last frame: no IRQ must write into the new buffer between the copy and the end
	 * of the slide, otherwise that pixel would never reach the framebuffer */
	bool last_frame = g_screen_slide.offset == g_display.width;
	if (last_frame) {
		__asm__ volatile ("cli" ::: "memory");
	}

	uint32_t old_width = g_display.width - g_screen_slide.offset;
	for (uint32_t y = 0; y < g_display.height; y++) {
		uint32_t *fb_line = g_display.fb + y * g_pitch;
		uint32_t *old_line = g_screen_slide.old_buffer + y * g_display.width;
		uint32_t *new_line = g_screen_slide.new_buffer + y * g_display.width;

		if (g_screen_slide.direction == LEFT) {
			copy_pixels(fb_line, old_line + g_screen_slide.offset, old_width);
			copy_pixels(fb_line + old_width, new_line, g_screen_slide.offset);
		} else {
			copy_pixels(fb_line + g_screen_slide.offset, old_line, old_width);
			copy_pixels(fb_line, new_line + old_width, g_screen_slide.offset);
		}
	}

	if (last_frame) {
		g_screen_slide.active = false;
		__asm__ volatile ("sti" ::: "memory");
	}
}

void common_parts(direction d){
	/* put_pixel already mirrors every pixel into pixel_buff: no need to read back the
	 * framebuffer (slow). Hide the blinking cursor so it is not frozen on the old screen */
	hide_cursor();
	uint32_t *previous_pixel_buff = g_current_window->pixel_buff;
	g_current_window->writting_y = g_display.writting_y;
	g_current_window->writting_x = g_display.writting_x;
	g_current_window->cursor_y = g_display.cursor_y;
	g_current_window->cursor_x = g_display.cursor_x;

	g_current_window = &g_all_windows[g_current_screen];

	g_display.cursor_x = g_current_window->cursor_x;
	g_display.cursor_y = g_current_window->cursor_y;
	g_display.writting_x = g_current_window->writting_x;
	g_display.writting_y = g_current_window->writting_y;

	/* Start the slide first: while it is active put_pixel only writes into the
	 * new window's buffer, so the prompt is drawn off-screen and revealed by the slide */
	slide_screen(d, previous_pixel_buff, g_current_window->pixel_buff);

	if (!g_current_window->init){
		print_prompt();
		g_current_window->init = true;
	}
}

void switch_right_screen(){
	if (!g_screen_slide.active && g_current_screen != TERTIARY_SCREEN){
		g_current_screen++;
		common_parts(RIGHT);
	}
}

void switch_left_screen(){
	if (!g_screen_slide.active && g_current_screen != PRIMARY_SCREEN){
		g_current_screen--;
		common_parts(LEFT);
	}
}

void	init_multi_screen(){
	uint32_t size_line = sizeof(g_all_windows[0].characters[0]);
	for (uint32_t i = 0; i < 3; i++){
		g_all_windows[i].pixel_buff = g_screen_pixel_buffers[i];
		bzero(g_all_windows[i].pixel_buff, WIDTH * HEIGHT * sizeof(uint32_t));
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
	copy_framebuffer_to_pixel_buffer(g_all_windows[PRIMARY_SCREEN].pixel_buff);
	printf("%s\n", ASCII);
	print_prompt();
	copy_framebuffer_to_pixel_buffer(g_all_windows[PRIMARY_SCREEN].pixel_buff);
}
