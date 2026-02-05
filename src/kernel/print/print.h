#ifndef PRINT_H
#define PRINT_H

#include <stdarg.h>
#include <stdint.h>

void print_char(char c);
void print_char_color(char c, uint8_t color);
void print_string(const char* str);
void print_string_color(const char* str, uint8_t color);
void print_newline(void);
void clear_screen(void);
void print_backspace(void);
void update_cursor(int x, int y);

void printf(const char* format, ...);
void print(const char* format, ...);

void draw_header(const char* title, uint8_t color);

#endif