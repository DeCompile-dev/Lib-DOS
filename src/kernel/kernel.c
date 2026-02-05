#include "print/print.h"
#include "serial/serial.h"
#include "idt/idt.h"
#include "pic/pic.h"
#include "keyboard/keyboard.h"
#include "console/console.h"

extern void irq1_handler(void);

void kernel_main(void) {
    serial_init();
    clear_screen();

    idt_init();
    pic_remap();
    
    idt_set_gate(33, (uint32_t)irq1_handler, 0x08, 0x8E);
    keyboard_init();
    
    asm volatile("sti");
    
    console_init();
    
    while(1) {
        if (keyboard_has_input()) {
            char c = keyboard_getchar();
            console_putchar(c);
        }
    }
}