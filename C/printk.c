#include "multiboot.h"

void	printk(void) {
	uint32_t    ebp;
	uint32_t    esp;
	
	__asm__ volatile ("mov %%esp, %0" : "=r"(esp));
	__asm__ volatile ("mov %%ebp, %0" : "=r"(ebp));

	uint32_t stack_len = ebp - esp;

	for (uint32_t i = 0; i < stack_len; i++) {
		printf("esp: %p | esp value: %x\n", &esp, esp);
		printf("ebp: %p | ebp value: %x\n", &ebp, ebp);
	}
}
