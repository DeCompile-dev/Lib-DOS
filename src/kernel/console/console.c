#include "console.h"
#include "print/print.h"
#include "commands.h"

static char command_buffer[MAX_COMMAND_LEN];
static int buffer_idx = 0;
static char test[256];

void console_init() {
    buffer_idx = 0;
    for(int i = 0; i < MAX_COMMAND_LEN; i++) command_buffer[i] = 0;
    
    clear_screen();
    draw_header("!! Welcome to Lib-DOS !!", 0x1F);
    draw_header("Developed by: Adam", 0x1F);
    printf("\n> ");
}

static int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

static int strncmp(const char* s1, const char* s2, int n) {
    while (n && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) return 0;
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

void execute_command(char* cmd) {
    printf("\n");
    if (strcmp(cmd, "help") == 0) {
        printf("Available commands: help, clear, hello, sysstat, echo");
    } else if (strcmp(cmd, "clear") == 0) {
        clear_screen();
        draw_header("!! Welcome to Lib-DOS !!", 0x1F);
    } else if (strcmp(cmd, "hello") == 0) {
        printf("Hello from the kernel!");
        printf("%c", test);
    } else if (strcmp(cmd, "sysstat") == 0) {
        print_string_color("====================\n", 0x0E);
        printf("OS Name: Lib-DOS\n");
        printf("Status: Running\n");
        print_string_color("====================\n", 0x0E);
    } else if (strncmp(cmd, "echo ", 5) == 0) {
        printf("%s", cmd + 5);
    } else if (cmd[0] != 0) {
        print_string_color("[UNKNOWN]: ", 0x04);
        printf("%s", cmd);
    }
    
    if (strcmp(cmd, "clear") != 0) {
        printf("\n> ");
    } else {
        printf("> ");
    }
}

void console_putchar(char c) {
    if (c == '\n') {
        command_buffer[buffer_idx] = '\0';
        execute_command(command_buffer);
        buffer_idx = 0;
        for(int i = 0; i < MAX_COMMAND_LEN; i++) command_buffer[i] = 0;
    } else if (c == '\b') {
        if (buffer_idx > 0) {
            buffer_idx--;
            command_buffer[buffer_idx] = 0;
            print_backspace();
        }
    } else {
        if (buffer_idx < MAX_COMMAND_LEN - 1) {
            command_buffer[buffer_idx++] = c;
            printf("%c", c);
        }
    }
}