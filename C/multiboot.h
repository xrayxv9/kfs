#ifndef BOOT_H
#define BOOT_H

/****************************************/
/*				EXTERNAL LIBS			*/
/****************************************/


#include <stdbool.h>
#include <stdarg.h>

// Obtained By looking at the objdump -t of the font.o
extern char _binary_Lat15_Terminus16_psf_start[];
extern char _binary_Lat15_Terminus16_psf_end[];
extern char _binary_Lat15_Terminus16_psf_size[];

/****************************************/
/*				ASCII ART				*/
/****************************************/

#define ASCII \
	"			  Hello world 42\n\n"			\
    "         +++++          +++[>+>++>\n"		\
    "        +++>++        ++>+++++>+++++\n"	\
    "       +>+++++       ++>+        ++++\n"	\
    "      +++ >+++       ++++        ++>+\n"	\
    "     +++  ++++                   ++>+\n"	\
    "    +++   ++++                  +++>\n"	\
    "   +++    ++++                 ++++\n"		\
    "  +>+     ++++               ++++\n"		\
    " +++      +>++             ++++\n"			\
    "++++++++>+++++++++       ++++\n"			\
    "++>+++++++++++++++     +<<<\n"				\
    "          <<<<        <<<<\n"				\
    "          <<<<       <-]>\n"				\
    "          >>>>       >>----.++++<<<<<\n"	\
    "          <<>>       >>>>++.--<<<<<<.\n"

/****************************************/
/*				MACROS					*/
/****************************************/

#define CHECK_FLAG(flags,bit)   ((flags) & (1 << (bit)))
#define CONVERT(chain) ((uint8_t * ) chain)

/* Creates a GDT entry with macro */
#define GDT_ENTRY(base, limit, access, flags) \
	(uint8_t)((limit) & 0xFFU), \
	(uint8_t)(((limit) >> 8) & 0xFFU), \
	(uint8_t)((base) & 0xFFU), \
	(uint8_t)(((base) >> 8) & 0xFFU), \
	(uint8_t)(((base) >> 16) & 0xFFU), \
	(uint8_t)((access) & 0xFFU), \
	(uint8_t)(((((limit) >> 16) & 0x0FU) | (((flags) & 0x0FU) << 4))), \
	(uint8_t)(((base) >> 24) & 0xFFU)

/****************************************/
/*				DEFINE					*/
/****************************************/

#define PSF_FONT_MAGIC				0x0436
#define IDT_MAX_DESCRIPTORS			256
#define PIC_READ_IRR                0x0a    /* OCW3 irq ready next CMD read */
#define PIC_READ_ISR                0x0b    /* OCW3 irq service next CMD read */
#define LSHIFT_SCANCODE_PRESSED		0x2A
#define LSHIFT_SCANCODE_RELEASED	0xAA
#define RSHIFT_SCANCODE_PRESSED		0x36
#define RSHIFT_SCANCODE_RELEASED	0xB6
#define CAPSLOCK_SCANCODE			0x3A
#define CTRL_SCANCODE				0x1D
#define CTRL_SCANCODE_RELEASE		0x9D
#define ALT_SCANCODE				0x38
#define ALT_SCANCODE_RELEASE		0xD8

#define LEFT_ARROW_SCANCODE			0x4B
#define LEFT_ARROW_SCANCODE_RELEASE 0xCB

#define RIGHT_ARROW_SCANCODE		0x4D
#define RIGHT_ARROW_SCANCODE_RELEASE 0xCD

#define UP_ARROW_SCANCODE			0x48
#define UP_ARROW_SCANCODE_RELEASE	0xC8

#define DOWN_ARROW_SCANCODE			0x50
#define DOWN_ARROW_SCANCODE_RELEASE	0xD0

#define ENTER_SCANCODE				0x1C
#define ENTER_SCANCODE_RELEAS		0x9C


#define WHITE						0x00FFFFFF
#define BLACK						0x00000000

// PIC = Programmable Interrupt Controller
#define PIC1			0x20		/* Master's address */
#define PIC2			0xA0		/* Slave's address */
#define PIC1_COMMAND	PIC1		/* Master's command 'port' */
#define PIC1_DATA		(PIC1+1)	/* Master's data 'port' */
#define PIC2_COMMAND	PIC2		/* Slave's command 'port' */
#define PIC2_DATA		(PIC2+1)	/* Slave's data 'port' */
#define PIC_EOI			0x20		/* Data to send once the interrupt has been taken care of */

// ICW = Initialization command Words (a code to init PIC)
// ICW2: vector's offset, to not say that you keyboard interrupt is a system interupt 
// ICW3: Tells how the Master / Slave are wired
// ICW4: Additional information system related

#define ICW1_ICW4		0x01		/* Indicates that ICW4 will be present */
#define ICW1_SINGLE		0x02		/* Single (cascade) mode */
#define ICW1_INTERVAL4	0x04		/* Call address interval 4 (8) */
#define ICW1_LEVEL		0x08		/* Level triggered (edge) mode */
#define ICW1_INIT		0x10		/* Initialization - required! */

#define ICW4_8086		0x01		/* 8086/88 (MCS-80/85) mode */
#define ICW4_AUTO		0x02		/* Auto (normal) EOI */
#define ICW4_BUF_SLAVE	0x08		/* Buffered mode/slave */
#define ICW4_BUF_MASTER	0x0C		/* Buffered mode/master */
#define ICW4_SFNM		0x10		/* Special fully nested (not) */

#define CASCADE_IRQ 2

#define WIDTH		1920
#define HEIGHT		1080
#define	CHAR_HEIGHT	16
#define	CHAR_WIDTH			8
#define WIDTH_CHAR_SCREEN	241		/* 1920 ÷ 8 = 240 + 1 (\0)*/
#define HEIGHT_CHAR_SCREEN	68		/* 1080 ÷ 16 ≈ 67.5 -> 68*/

#define TIMER				11932				/* arround 100Mhz, 1 tick every 10ms */

#define PROMPT_SIZE			64
#define PROMPT_SIZE_CHAR	9

#define IRQ_TIMER			0
#define IRQ_KEYBOARD		1
#define IRQ_SLAVE			2
#define IRQ_MOUSE			12

#define MOUSE_DATA_PORT			0x60
#define MOUSE_CMD_PORT			0x64
#define MOUSE_ACTIVATE_CMD		0xA8
#define MOUSE_READ_CONFIG		0x20
#define MOUSE_WRITE_CONFIG		0x60

#define EXECUTABLE_AREA_RING_ZERO		0x9A
#define READ_WRITE_AREA_RING_ZERO		0x92

#define EXECUTABLE_AREA_RING_THREE		0xFA
#define READ_WRITE_AREA_RING_THREE		0xF2

#define MAX_BUFFER_SIZE_ERASER			42


/****************************************/
/*				ENUM					*/
/****************************************/

typedef enum {
	PRIMARY_SCREEN = 0,
	SECONDARY_SCREEN,
	TERTIARY_SCREEN,
	TOTAL_SCREEN,
} e_screens;

typedef	enum {
	CIRCLE = 0,
	SQUARE,
} e_shape;

/****************************************/
/*				TYPEDEF					*/
/****************************************/

typedef unsigned char		uint8_t;
typedef unsigned short		uint16_t;
typedef unsigned int		uint32_t;
typedef unsigned long long	uint64_t;
typedef unsigned int		uintptr_t;

typedef signed char			int8_t;
typedef signed short		int16_t;
typedef signed int			int32_t;
typedef signed long long	int64_t;
typedef signed int			intptr_t;

typedef int (*callfn)(va_list *args);


/****************************************/
/*				STRUCT					*/
/****************************************/

struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    
    uint32_t syms[4];				/* Union pour la table des symboles (aout ou elf) : prend 16 octets */

    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    
    /* VBE info (VESA info) */
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;

    /* Framebuffer configuration (aigned at buffer offset) */
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t  framebuffer_bpp;
    uint8_t  framebuffer_type;
    
    /* end of struct / color mask buffer */
    union {
        struct {
            uint32_t framebuffer_palette_addr;
            uint16_t framebuffer_palette_num_colors;
        };
        struct {
            uint8_t framebuffer_red_field_position;
            uint8_t framebuffer_red_mask_size;
            uint8_t framebuffer_green_field_position;
            uint8_t framebuffer_green_mask_size;
            uint8_t framebuffer_blue_field_position;
            uint8_t framebuffer_blue_mask_size;
        };
    };
} __attribute__((packed));

typedef struct multiboot_info multiboot_info_t;

typedef struct position{
	uint32_t x_offset;
	uint32_t y_offset;
} t_position;

typedef struct {
    uint16_t magic;							/* Magic bytes for identification. */
    uint8_t fontMode;						/* PSF font mode. */
    uint8_t characterSize;					/* PSF character size. */
} __attribute__((packed)) PSF1_Header;

// Interrupt description Table
typedef struct {
	uint16_t    isr_low;					/* The lower 16 bits of the ISR's address */
	uint16_t    kernel_cs;					/* The GDT segment selector that the CPU will load into CS before calling the ISR */
	uint8_t     reserved;					/* Set to zero */
	uint8_t     attributes;					/* Type and attributes; see the IDT page */
	uint16_t    isr_high;					/* The higher 16 bits of the ISR's address */
} __attribute__((packed)) idt_entry_t;

typedef struct {
	uint16_t	limit;
	uint32_t	base;
} __attribute__((packed)) idtr_t;

typedef struct {
    uint32_t	*fb;
    uint32_t	pitch;
    uint32_t	width;
    uint32_t	height;
    uint8_t		*glyphs;
	uint32_t	char_size;
	uint32_t	cursor_y;
    uint32_t	cursor_x;
	uint32_t	writting_y;
	uint32_t	writting_x;
} display_ctx_t;

typedef struct {
	uint32_t	writting_x;
	uint32_t	writting_y;
	uint32_t	cursor_x;
	uint32_t	cursor_y;
	uint8_t		characters[HEIGHT_CHAR_SCREEN][WIDTH_CHAR_SCREEN];
	uint32_t	colors[HEIGHT_CHAR_SCREEN][WIDTH_CHAR_SCREEN];
	uint8_t		index;
	uint8_t		written_line;
	bool		init;
	uint32_t	virtual_y;

} multi_screen;

typedef struct {
	const char	key;
	callfn		fn;
} dict;

typedef struct {
	uint8_t	scancode;
	bool		*var;
	bool		value;
} dict_scancode;

typedef struct{
	uint32_t	x;
	uint32_t	y;
	uint8_t		left_click;
	uint8_t		right_click;
	uint8_t		cycle;
	uint8_t		packet[3];
	uint32_t	colors[MAX_BUFFER_SIZE_ERASER][MAX_BUFFER_SIZE_ERASER];
	int32_t		saved_y;
	int32_t		saved_x;
	int8_t		brush;
	uint32_t	brush_color;
	e_shape		shape;
	bool		drawing_mode;
} t_mouse;

typedef struct {
    uint32_t base;
    uint32_t limit;
    uint8_t  access_byte;
    uint8_t  flags;
} gdt_entry_t;

typedef struct __attribute__((packed)) {
    uint16_t limit;
    uint32_t base;
} gdtr_t;

/****************************************/
/*				GLOBALS					*/
/****************************************/

extern display_ctx_t g_display;
extern multi_screen	g_all_windows[TOTAL_SCREEN];
extern multi_screen	*g_current_window;
extern uint32_t		g_pitch;
extern t_mouse		g_mouse;

/****************************************/
/*					GDT					*/
/****************************************/

/****************************************/
/*				FUNCTION				*/
/****************************************/

void		idt_init();
void		PIC_remap(int offset1, int offset2);
void		IRQ_set_mask(uint8_t IRQline);
void		IRQ_clear_mask(uint8_t IRQline);
uint8_t		*init_font(uint32_t *out_charsize);
void		outb(uint16_t port, uint8_t val);
uint8_t		inb(uint16_t port);
void		PIC_sendEOI(uint8_t irq);
uint32_t	ft_putstr(char *str, uint32_t color);
uint32_t	strlen(uint8_t *s);
uint32_t	strcmp(uint8_t *s1, uint8_t *s2);
int			calc_len(int num);
char		*itoa(int num, char *s, uint32_t len, char *base);
int			printf(const char *str, ...);
void		cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end);
void		memmove(void *dst, void *src, uint32_t size);
void		bzero(void *dest, uint32_t size);
void		scroll();
void		switch_left_screen();
void		switch_right_screen();
void		refresh();
void		timer_handler();
void		mouse_handler();
void		put_pixel(uint32_t x, uint32_t y, uint32_t color);
void		handle_char(uint8_t c, uint32_t color);
void		write_char(uint8_t c, uint32_t color);
void		display_char(uint8_t c, uint32_t color);
void		hide_cursor();
void		print_cursor();
void		print_prompt();
void		init_multi_screen();
void		up_arrow();
void		down_arrow();
void		shiftup_line_pixels_array(uint32_t nline);
void		display_mouse(uint32_t x, uint32_t y);
void		display_back(uint32_t x, uint32_t y, uint32_t colors[MAX_BUFFER_SIZE_ERASER][MAX_BUFFER_SIZE_ERASER]);
void		refresh_post_movement();
void		refresh_mouse_pre_movement();
void		handle_commands();
void		draw();
int			atoi(uint8_t *txt);
void		eraser();
uint32_t	atoi_hex(const uint8_t *txt);
void		clear(unsigned char *args);
void		display_init(struct multiboot_info *mbi, uint8_t *glyphs);
void		init_gdt(void);
void		gdt_flush(const gdtr_t *gdtr);
void		display_outline_shapes();
void		fill_shapes(bool eraser);




#endif
