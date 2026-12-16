#include "multiboot.h"

inline void	printk(uint32_t printedLen) {
	uint32_t    ebp;
	uint32_t    esp;
	
	__asm__ volatile ("mov %%esp, %0" : "=r"(esp));
	__asm__ volatile ("mov %%ebp, %0" : "=r"(ebp));

	uint32_t stack_len = ebp - esp;
	if (printedLen > stack_len) {
		printf("The asked printedLen is greater than the actual stack len. Asked %d in len of %d\n", printedLen, stack_len);
		return;
	}

	printf("esp: %p    ebp: %p    stack_len: %d    asked_printlen: %d\n", &esp, &ebp, stack_len, printedLen);

	for (; esp < ebp; esp += 8) {
		printf("esp addr: %x, esp value: %x, esp ascii: %c\n", &esp, esp, esp);
	}
}
