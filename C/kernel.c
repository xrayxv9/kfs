#include "multiboot.h"

display_ctx_t	g_display;
multi_screen	g_all_windows[TOTAL_SCREEN];
multi_screen	*g_current_window = &g_all_windows[PRIMARY_SCREEN];
uint32_t		g_pitch = 0;
t_mouse			g_mouse = {0};
volatile uint32_t	g_ticks = 0;


void kernel_main(uint32_t magic, struct multiboot_info *mbi) {
    uint8_t *glyphs;

    if (magic != 0x2BADB002) return;            /* not start with multiboot launcher */
    if (!CHECK_FLAG(mbi->flags, 12)) return;    /* no framebuffer */
    if (mbi->framebuffer_bpp != 32) return;     /* this code write only 32bits pixels */

    glyphs = init_font(&(g_display.char_size));
    if (glyphs == 0x0){
		return;
	}

	g_display.fb = (uint32_t *)(uintptr_t)mbi->framebuffer_addr;
    g_display.pitch = mbi->framebuffer_pitch;
    g_display.width = mbi->framebuffer_width;
    g_display.height = mbi->framebuffer_height;
    g_display.glyphs = glyphs;
    g_display.cursor_x = 0;
    g_display.cursor_y = 0;
	g_display.writting_x = 0;
    g_display.writting_y = 0;
	g_pitch = g_display.pitch / 4;
	g_mouse.brush = 42;
	g_mouse.brush_color = 0x00FF0000;


	init_multi_screen();
	PIC_remap(0x20, 0x28);
	IRQ_clear_mask(IRQ_TIMER);
	IRQ_clear_mask(IRQ_KEYBOARD);
	IRQ_clear_mask(IRQ_SLAVE);
	IRQ_clear_mask(IRQ_MOUSE);
	idt_init();

	/* Heavy work (screen slide) runs here with interrupts enabled, so the
	 * keyboard IRQ is never starved by a long timer handler */
	uint32_t last_tick = g_ticks;
	while (1) {
		__asm__ volatile ("hlt" ::: "memory");
		if (g_ticks != last_tick) {
			last_tick = g_ticks;
			update_screen_slide();
		}
	}
}
