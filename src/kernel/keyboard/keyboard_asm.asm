[BITS 32]

extern keyboard_handler

global irq1_handler

irq1_handler:
    pusha
    call keyboard_handler
    popa
    iret