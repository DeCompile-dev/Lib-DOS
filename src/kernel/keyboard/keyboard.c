#include "keyboard.h"
#include "../pic/pic.h"

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

static char keyboard_buffer[256];
static int buffer_read = 0;
static int buffer_write = 0;

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    asm volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static const char scancode_to_ascii[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

void keyboard_handler(void) {
    unsigned char scancode = inb(KEYBOARD_DATA_PORT);
    
    if (scancode < 58) {
        char c = scancode_to_ascii[scancode];
        if (c != 0) {
            keyboard_buffer[buffer_write] = c;
            buffer_write = (buffer_write + 1) % 256;
        }
    }
    
    pic_send_eoi(1);
}

extern void irq1_handler(void);

void keyboard_init(void) {
    buffer_read = 0;
    buffer_write = 0;
}

char keyboard_getchar(void) {
    while (buffer_read == buffer_write);
    
    char c = keyboard_buffer[buffer_read];
    buffer_read = (buffer_read + 1) % 256;
    return c;
}

int keyboard_has_input(void) {
    return buffer_read != buffer_write;
}