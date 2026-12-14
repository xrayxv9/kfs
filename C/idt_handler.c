#include "multiboot.h"

/****************************************/
/*				STATIC					*/
/****************************************/

static idt_entry_t idt[256];
static idtr_t idtr;
static bool vectors[IDT_MAX_DESCRIPTORS];
extern void* isr_stub_table[];
extern void isr_stub_keyboard(void);
extern void isr_stub_timer(void);
extern void	isr_stub_mouse(void);

// inits a single idt
void idt_set_descriptor(uint8_t vector, void* isr, uint8_t flags) {
    idt_entry_t* descriptor = &idt[vector];

    descriptor->isr_low        = (uint32_t)isr & 0xFFFF;
	// code segment, the space to compute code in the kernel
    descriptor->kernel_cs      = 0x10;
    descriptor->attributes     = flags;
    descriptor->isr_high       = (uint32_t)isr >> 16;
    descriptor->reserved       = 0;
}

/**
 * This function is used to wait for the PS/2 8042 because the CPU is way faster
 * once the value est back at 0 we can send the data we want
 * **/
static void ps2_wait_write(void) {
    while (inb(MOUSE_CMD_PORT) & 0x02) {}
}

static void ps2_wait_read(void) {
    while (!(inb(MOUSE_CMD_PORT) & 0x01)) {}
}

void idt_mouse(){
	uint8_t status;

	idt_set_descriptor(0x2C, isr_stub_mouse, 0x8E);
	vectors[0x2C] = true;

	ps2_wait_write();
	outb(MOUSE_CMD_PORT, MOUSE_ACTIVATE_CMD);

	ps2_wait_write();
	outb(MOUSE_CMD_PORT, 0xD4);
	ps2_wait_write();
	outb(MOUSE_DATA_PORT, 0xF4); /* Enable Data Reporting */

	/* Gets the reception byte to not disrupt cycle == 0 */
	ps2_wait_read();
	(void)inb(MOUSE_DATA_PORT);

	ps2_wait_write();
	outb(MOUSE_CMD_PORT, MOUSE_READ_CONFIG); /* ask for the ps2 to send it's config on port 0x60*/

	ps2_wait_read();
	status = inb(MOUSE_DATA_PORT);

	status |= 0x02; /* enables interrupts */
    status &= ~0x20; /* activates mouse clock a rythm at which it sends informations */

	ps2_wait_write();
	outb(MOUSE_CMD_PORT, MOUSE_WRITE_CONFIG);
	ps2_wait_write();
	outb(MOUSE_DATA_PORT, status);
}

void idt_keyboard(){
	idt_set_descriptor(0x21, isr_stub_keyboard, 0x8E);
	vectors[0x21] = true;
}

void idt_timer(){
	idt_set_descriptor(0x20, isr_stub_timer, 0x8E);
	vectors[0x20] = true;
	outb(0x43, 0x36);			/* Allowd to send regular signal instead of one times */
	outb(0x40, TIMER & 0xFF);	/* High byte */
	outb(0x40, TIMER >> 8);		/* Low byte */
}


void idt_init() {
    idtr.base = (uintptr_t)&idt[0];
    idtr.limit = (uint16_t)sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;

    for (uint8_t vector = 0; vector < 32; vector++) {
        idt_set_descriptor(vector, isr_stub_table[vector], 0x8E);
        vectors[vector] = true;
    }
	idt_keyboard();
	idt_timer();
	idt_mouse();

    __asm__ volatile ("lidt %0" : : "m"(idtr)); // load the new IDT
    __asm__ volatile ("sti"); // set the interrupt flag
}

__attribute__((noreturn)) void exception_handler(){
	while (1){
		__asm__ volatile ("cli;hlt");
	}
}
