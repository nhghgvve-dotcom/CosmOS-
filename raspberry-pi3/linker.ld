ENTRY(_start)
SECTIONS {
 . = 0x80000;
 .text : { KEEP(*(.text.boot)) *(.text .text.*) }
 .rodata : { *(.rodata .rodata.*) }
 .data : { *(.data .data.*) }
 .bss (NOLOAD) : { *(.bss .bss.* COMMON) }
 /DISCARD/ : { *(.comment) *(.eh_frame*) *(.note*) }
}
