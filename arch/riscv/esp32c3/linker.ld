OUTPUT_FORMAT(elf32-littleriscv)

ENTRY (_start)

MEMORY
{
	DRAM(rw) : ORIGIN = 0x3FC80000, LENGTH = 384K
	FLASH(rx) : ORIGIN = 0x42000000, LENGTH = 4M
	IRAM(rx) : ORIGIN = 0x40380000, LENGTH = 384K
}

SECTIONS
{
    .text :
    {
			_text_start = .;
			KEEP(*(.boot))
			*(.text)
			*(.text.*)

			*(.rodata)
			*(.rodata.*)
			_text_end = .;
    } > IRAM

	.data :
	{
		. = ALIGN(4);
			_data_start = .;

			*(.data)
			*(.data.*)
		. = ALIGN(4);

			_data_end = .;
	} > DRAM

	.bss : 
	{
		. = ALIGN(4);
		_bss_start = .;
		*(.bss)
		*(.bss.*)
		*(COMMON)
		. = ALIGN(4);
		_bss_end = .;
	} > DRAM

	_stack_top = ORIGIN(DRAM) + LENGTH(DRAM);
	_data_load_start = LOADADDR(.data);
}
