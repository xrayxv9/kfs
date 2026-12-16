#include "multiboot.h"

__attribute__((section(".gdt")))
uint8_t	g_gdt[7 * 8] = {
	/* 0x00 : Null descriptor */
	GDT_ENTRY(0, 0, 0, 0),

	/* 0x08 : Kernel code (ring 0) */
	GDT_ENTRY(0, 0xFFFFFU, EXECUTABLE_AREA_RING_ZERO, 0xCU),

	/* 0x10 : Kernel data (ring 0) */
	GDT_ENTRY(0, 0xFFFFFU, READ_WRITE_AREA_RING_ZERO, 0xCU),

	/* 0x18 : Kernel 'stack' it is the same thing as Kernel data (ring 0) */
	GDT_ENTRY(0, 0xFFFFFU, READ_WRITE_AREA_RING_ZERO, 0xCU),

	/* 0x20 : User code (ring 3) */
	GDT_ENTRY(0, 0xFFFFFU, EXECUTABLE_AREA_RING_THREE, 0xCU),

	/* 0x28 : User data (ring 3) */
	GDT_ENTRY(0, 0xFFFFFU, READ_WRITE_AREA_RING_THREE, 0xCU),

	/* 0x28 : User 'stack' same as User data (ring 3) */
	GDT_ENTRY(0, 0xFFFFFU, READ_WRITE_AREA_RING_THREE, 0xCU)
};

gdtr_t	gdtr = {
	.base = 0x00000800U,
	.limit = (uint16_t)(sizeof(g_gdt) - 1U)
};
