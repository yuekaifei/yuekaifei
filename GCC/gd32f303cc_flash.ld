/*
 * Linker script for GD32F303CCT6A (Cortex-M4)
 *   Flash : 256 KB @ 0x08000000
 *   SRAM  :  48 KB @ 0x20000000
 *
 * Layout matches the GNU startup file shipped in the repo
 * (Firmware/CMSIS/GD/GD32F30x/Source/GNU/startup_gd32f303x_hd.c),
 * which copies .data / clears .bss using a section table it locates
 * via the symbols defined below:
 *   _vStackTop, __section_table_start, __data_section_table_end,
 *   __bss_section_table, __bss_section_table_end
 */

ENTRY(Reset_Handler)

MEMORY
{
    MFlash256 (rx)  : ORIGIN = 0x08000000, LENGTH = 256K
    RamLoc48  (rwx) : ORIGIN = 0x20000000, LENGTH = 48K
}

/* Top of stack = end of RAM (full descending stack) */
_vStackTop = ORIGIN(RamLoc48) + LENGTH(RamLoc48);

/* Minimum sizes reserved for heap and stack (link-time sanity check) */
_Min_Heap_Size  = 0x200;
_Min_Stack_Size = 0x400;

SECTIONS
{
    /* Interrupt vectors + code + read-only data -> Flash */
    .text : ALIGN(4)
    {
        FILL(0xff)
        KEEP(*(.isr_vector))

        /* Startup / reset code that runs before RW/BSS init */
        *(.after_vectors .after_vectors.*)

        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)

        /* C++ static constructors / destructors (kept for completeness) */
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
        __preinit_array_start = .;
        KEEP(*(.preinit_array))
        __preinit_array_end = .;
        . = ALIGN(4);
        __init_array_start = .;
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))
        __init_array_end = .;
        . = ALIGN(4);
        __fini_array_start = .;
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array))
        __fini_array_end = .;
    } > MFlash256

    /* ARM exception unwind tables */
    .ARM.extab : ALIGN(4)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > MFlash256

    .ARM.exidx : ALIGN(4)
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > MFlash256

    /*
     * Section table consumed by the startup code. It stores the
     * load/exec addresses and sizes needed to relocate .data and
     * zero .bss at reset. The table lives in Flash.
     */
    .section_table : ALIGN(4)
    {
        __section_table_start = .;

        /* .data entries: <load addr> <exec addr> <size> */
        __data_section_table = .;
        LONG(LOADADDR(.data));
        LONG(ADDR(.data));
        LONG(SIZEOF(.data));
        __data_section_table_end = .;

        /* .bss entries: <exec addr> <size> */
        __bss_section_table = .;
        LONG(ADDR(.bss));
        LONG(SIZEOF(.bss));
        __bss_section_table_end = .;

        __section_table_end = .;
    } > MFlash256

    /* Initialised data: resides in Flash, copied to RAM at startup */
    .data : ALIGN(4)
    {
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RamLoc48 AT > MFlash256

    /* Zero-initialised data */
    .bss (NOLOAD) : ALIGN(4)
    {
        _sbss = .;
        __bss_start__ = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = .;
    } > RamLoc48

    /* Reserve room for heap and stack, and fail the link if it won't fit */
    ._user_heap_stack (NOLOAD) : ALIGN(8)
    {
        PROVIDE(end = .);
        PROVIDE(_end = .);
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } > RamLoc48

    /DISCARD/ :
    {
        *(.ARM.attributes)
    }
}
