#include "multiboot.h"

extern uint8_t stack_bottom[];
extern uint8_t stack_top[];

void	printk(uint32_t printedLen) {
	uint32_t esp;
	__asm__ volatile ("mov %%esp, %0" : "=r"(esp));

	uint32_t bottom = (uint32_t)stack_bottom;
	uint32_t top = (uint32_t)stack_top;
	if (esp < bottom || esp > top) {
		printf("ESP %x is outside kernel stack bounds %x-%x\n", esp, bottom, top);
		return;
	}

	uint32_t available = top - esp;
	if (printedLen > available) {
		printf("Asked length %x exceeds available stack bytes %d\n", printedLen, available);
		return;
	}

	printf("ESP: %x    stack: %x-%x    available: %d    asked: %d\n", esp, bottom, top, available, printedLen);

	uint8_t *stack = (uint8_t *)esp;
	for (uint32_t i = 0; i < printedLen; i++) {
		uint8_t value = stack[i];
		char ascii = (value >= 32 && value <= 126) ? (char)value : '.';
		printf("addr: %x    value: %x    ascii: %c\n", esp + i, (uint32_t)value, ascii);
	}
}
