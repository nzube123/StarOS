#ifndef IO_H
#define IO_H

#include "types.h"
#include "memory.h"
#include "process.h"

typedef struct {
    uint8_t  console_buffer[80 * 25 * 2];
    uint8_t  console_cursor;
    uint8_t  console_x;
    uint8_t  console_y;
    uint8_t  console_color;
    uint8_t  keyboard_state;
    uint8_t  screen_lock;
    uint8_t  _pad[6];
} IOState;

#define COLOR_BLACK   0x00
#define COLOR_BLUE    0x01
#define COLOR_GREEN   0x02
#define COLOR_CYAN    0x03
#define COLOR_RED     0x04
#define COLOR_MAGENTA 0x05
#define COLOR_BROWN   0x06
#define COLOR_LIGHTGRAY 0x07
#define COLOR_DARKGRAY 0x08
#define COLOR_LIGHTBLUE 0x09
#define COLOR_LIGHTGREEN 0x0A
#define COLOR_LIGHTCYAN 0x0B
#define COLOR_LIGHTRED  0x0C
#define COLOR_LIGHTMAGENTA 0x0D
#define COLOR_YELLOW    0x0E
#define COLOR_WHITE     0x0F

void   con_init(IOState *io);
void   con_print(IOState *io, const char *str, uint8_t color);
void   con_putchar(IOState *io, char c, uint8_t color);
void   con_cursor(IOState *io, uint8_t x, uint8_t y);
void   con_clear(IOState *io);
void   con_setColor(IOState *io, uint8_t color);
uint8_t con_readkey(IOState *io);
void   con_setcursor(IOState *io, uint8_t visible);
int    con_waitkey(IOState *io);
void   con_nl(IOState *io);
void   con_error(IOState *io, const char *msg);
void   con_ok(IOState *io, const char *msg);
void   con_printf(IOState *io, const char *format, ...);

#define SC_ANSI_A     0x04
#define SC_ENTER      0x28
#define SC_ESC        0x29
#define SC_BACKSPACE  0x2A
#define SC_TAB        0x2B
#define SC_SPACE      0x2C

static inline uint8_t  inb(uint16_t port) {
    uint8_t val;
    asm volatile("inb %%dx, %%al" : "=a" (val) : "d" (port));
    return val;
}

static inline void outb(uint16_t port, uint8_t val) {
    asm volatile("outb %%al, %%dx" : : "a" (val), "d" (port));
}

static inline uint16_t inw(uint16_t port) {
    uint16_t val;
    asm volatile("inw %%dx, %%ax" : "=a" (val) : "d" (port));
    return val;
}

static inline void outw(uint16_t port, uint16_t val) {
    asm volatile("outw %%ax, %%dx" : : "a" (val), "d" (port));
}

static inline uint32_t inl(uint16_t port) {
    uint32_t val;
    asm volatile("inl %%dx, %%eax" : "=a" (val) : "d" (port));
    return val;
}

static inline void outl(uint16_t port, uint32_t val) {
    asm volatile("outl %%eax, %%dx" : : "a" (val), "d" (port));
}

#endif
