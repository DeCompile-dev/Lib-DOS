#include "print.h"
#include "../serial/serial.h"

static unsigned short* video_memory = (unsigned short*)0xB8000;
static int cursor_x = 0;
static int cursor_y = 0;
static const int VGA_WIDTH = 80;
static const int VGA_HEIGHT = 25;
static uint8_t current_color = 0x0F;

static inline void outb(unsigned short port, unsigned char val) {
    asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void update_cursor(int x, int y) {
    unsigned short pos = y * VGA_WIDTH + x;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

void print_char_color(char c, uint8_t color) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= VGA_HEIGHT) cursor_y = 0;
        update_cursor(cursor_x, cursor_y);
        return;
    }
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    int offset = cursor_y * VGA_WIDTH + cursor_x;
    video_memory[offset] = (color << 8) | c;
    cursor_x++;
    update_cursor(cursor_x, cursor_y);
}

void print_char(char c) {
    print_char_color(c, current_color);
}

void print_string(const char* str) {
    while (*str) print_char(*str++);
}

void print_string_color(const char* str, uint8_t color) {
    while (*str) print_char_color(*str++, color);
}

void print_newline(void) {
    print_char('\n');
}

void clear_screen(void) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        video_memory[i] = (0x0F << 8) | ' ';
    }
    cursor_x = 0;
    cursor_y = 0;
    update_cursor(cursor_x, cursor_y);
}

void print_backspace(void) {
    if (cursor_x > 2) {
        cursor_x--;
        int offset = cursor_y * VGA_WIDTH + cursor_x;
        video_memory[offset] = (0x0F << 8) | ' ';
        update_cursor(cursor_x, cursor_y);
    }
}

void draw_header(const char* title, uint8_t color) {
    int old_x = cursor_x;
    int old_y = cursor_y;
    cursor_x = 0;
    for(int i = 0; i < VGA_WIDTH; i++) print_char_color(' ', color);
    int len = 0;
    while(title[len]) len++;
    cursor_x = (VGA_WIDTH - len) / 2;
    print_string_color(title, color);
    cursor_x = old_x;
    cursor_y = (old_y < 1) ? 1 : old_y;
    update_cursor(cursor_x, cursor_y);
}

void printf(const char* format, ...) {
    va_list args;
    va_start(args, format);
    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {
                case 'd': case 'i': {
                    int n = va_arg(args, int);
                    if (n < 0) { print_char('-'); n = -n; }
                    char buf[12]; int i = 0;
                    if (n == 0) print_char('0');
                    else {
                        while (n > 0) { buf[i++] = '0' + (n % 10); n /= 10; }
                        while (i > 0) print_char(buf[--i]);
                    }
                    break;
                }
                case 's': print_string(va_arg(args, char*)); break;
                case 'c': print_char((char)va_arg(args, int)); break;
                case '%': print_char('%'); break;
            }
        } else {
            print_char(*format);
        }
        format++;
    }
    va_end(args);
}

void print(const char* format, ...) {
    va_list args;
    va_start(args, format);
    const char* fmt = format;
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd':
                case 'i': {
                    int num = va_arg(args, int);
                    char buf[12];
                    int i = 0;
                    int n = num;
                    if (n < 0) {
                        serial_write_char('-');
                        n = -n;
                    }
                    if (n == 0) {
                        serial_write_char('0');
                    } else {
                        while (n > 0) {
                            buf[i++] = '0' + (n % 10);
                            n /= 10;
                        }
                        while (i > 0) {
                            serial_write_char(buf[--i]);
                        }
                    }
                    break;
                }
                case 'x': {
                    unsigned int num = va_arg(args, unsigned int);
                    serial_write_string("0x");
                    char buf[9];
                    int i = 0;
                    if (num == 0) {
                        serial_write_char('0');
                    } else {
                        while (num > 0) {
                            int digit = num & 0xF;
                            buf[i++] = digit < 10 ? '0' + digit : 'A' + (digit - 10);
                            num >>= 4;
                        }
                        while (i > 0) {
                            serial_write_char(buf[--i]);
                        }
                    }
                    break;
                }
                case 's': {
                    const char* s = va_arg(args, const char*);
                    serial_write_string(s);
                    break;
                }
                case 'c': {
                    char c = (char)va_arg(args, int);
                    serial_write_char(c);
                    break;
                }
                case '%':
                    serial_write_char('%');
                    break;
                default:
                    serial_write_char('%');
                    serial_write_char(*fmt);
                    break;
            }
        } else {
            serial_write_char(*fmt);
        }
        fmt++;
    }
    va_end(args);
}