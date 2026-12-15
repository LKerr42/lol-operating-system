[bits 64]

global BITMAP_PTR

BITMAP_SIZE           equ 102400 ; give the bitmap a buffer of 100 kibibytes

section .bitmap

BITMAP_PTR:
    resb BITMAP_SIZE