
/*
 * H-BIOS linker script
 *
 * The platform must provide the FLASH and RAM origins and sizes.
 * Do not flash an image linked with placeholder memory values.
 */

OUTPUT_FORMAT("elf64-ha64")
OUTPUT_ARCH(ha64)

ENTRY(_start)

MEMORY
{
    FLASH (rx)  : ORIGIN = HB_FLASH_ORIGIN, LENGTH = HB_FLASH_LENGTH
    RAM   (rwx) : ORIGIN = HB_RAM_ORIGIN,   LENGTH = HB_RAM_LENGTH
}

SECTIONS
{
    . = ORIGIN(FLASH);

    .text :
    {
        __hb_flash_start = .;

        KEEP(*(.text.startup))
        *(.text)
        *(.text.*)

        . = ALIGN(16);
        __hb_text_end = .;
    } > FLASH

    .rodata :
    {
        . = ALIGN(16);
        *(.rodata)
        *(.rodata.*)
        __hb_rodata_end = .;
    } > FLASH

    .data :
    {
        . = ALIGN(16);
        __hb_data_load = LOADADDR(.data);
        __hb_data_start = .;

        *(.data)
        *(.data.*)

        __hb_data_end = .;
    } > RAM AT> FLASH

    .bss (NOLOAD) :
    {
        . = ALIGN(16);
        __hb_bss_start = .;

        *(.bss)
        *(.bss.*)
        *(COMMON)

        __hb_bss_end = .;
    } > RAM

    .bootinfo (NOLOAD) :
    {
        . = ALIGN(16);
        __hb_boot_info = .;
        . += 2992;
    } > RAM

    .stack (NOLOAD) :
    {
        . = ALIGN(16);
        __hb_stack_bottom = .;
        . += 16384;
        __hb_stack_top = .;
    } > RAM

    __hb_flash_end = LOADADDR(.data) + SIZEOF(.data);
    __hb_ram_end = ORIGIN(RAM) + LENGTH(RAM);

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
    }

    ASSERT(__hb_flash_end <= ORIGIN(FLASH) + LENGTH(FLASH),
           "H-BIOS exceeds FLASH capacity")

    ASSERT(__hb_stack_top <= __hb_ram_end,
           "H-BIOS stack exceeds RAM capacity")
}
