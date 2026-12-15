#include "multiboot.h"

static uint8_t *gdt_addr = (uint8_t *)0x00000800;
static gdtr_t	g_gdtr;

void encodeGdtEntry(uint8_t *target, gdt_entry_t source)
{
	// Check the limit to make sure that it can be encoded
    if (source.limit > 0xFFFFF) {printf("GDT cannot encode limits larger than 0xFFFFF");}
    
    // Encode the limit
	// How much memory the segment is allowed
    target[0] = source.limit & 0xFF;
    target[1] = (source.limit >> 8) & 0xFF;
    target[6] = (source.limit >> 16) & 0x0F;
    
    // Encode the base
	// The beginning of the segment
    target[2] = source.base & 0xFF;
    target[3] = (source.base >> 8) & 0xFF;
    target[4] = (source.base >> 16) & 0xFF;
    target[7] = (source.base >> 24) & 0xFF;
    
    // Rules of access to this memory space
    target[5] = source.access_byte;
    
    // This is used to have 4Go of memory instead of 4ko 
    target[6] |= (source.flags << 4);
}


void	init_gdt(void)
{
	/* 0x00 : Null descriptor */
	encodeGdtEntry(gdt_addr + 0 * 8, (gdt_entry_t){
		.base = 0, .limit = 0, .access_byte = 0, .flags = 0
	});

	/* 0x08 : This is the executable space */
	encodeGdtEntry(gdt_addr + 1 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = EXECUTABLE_AREA_RING_ZERO,
		.flags = 0xC
	});

	/* 0x10 : This is the rule for the data, so this space will not be allowed for execution */
	encodeGdtEntry(gdt_addr + 2 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = READ_WRITE_AREA_RING_ZERO,
		.flags = 0xC
	});

	encodeGdtEntry(gdt_addr + 3 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = READ_WRITE_AREA_RING_ZERO,
		.flags = 0xC
	});

	/* 0x18 : User code, allowed for exec but ring 3 */
	encodeGdtEntry(gdt_addr + 4 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = EXECUTABLE_AREA_RING_THREE,
		.flags = 0xC
	});

	/* 0x20 : User data, not allowed to exec and ring 3 */
	encodeGdtEntry(gdt_addr + 5 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = READ_WRITE_AREA_RING_THREE,
		.flags = 0xC
	});

	encodeGdtEntry(gdt_addr + 6 * 8, (gdt_entry_t){
		.base = 0,
		.limit = 0xFFFFF,
		.access_byte = READ_WRITE_AREA_RING_THREE,
		.flags = 0xC
	});
	/* 5 Is the number of GDT entries 8 is a byte and - 1 to not allow 41 bytes to be read but 40 (the CPU counts 1 more sor 39 for us is 40 for him) */
	g_gdtr.limit = (uint16_t)(7 * 8 - 1);
	g_gdtr.base = 0x00000800;

	gdt_flush(&g_gdtr);
}
