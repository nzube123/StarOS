#include <stddef.h>
#include <string.h>
#include "io.h"
#include "types.h"
#include "kernel.h"

void con_scroll(IOState *io) {
    uint16_t *buf = (uint16_t*)0xB8000;
    uint16_t *src = buf + 80;
    uint16_t *dst = buf;
    for (int i = 0; i < 24 * 80; i++) {
        dst[i] = src[i];
    }
    for (int i = 0; i < 80; i++) {
        dst[24 * 80 + i] = 0x0000;
    }
    io->console_y = 23;
    io->console_x = 0;
}

void con_init(IOState *io) {
    if (!io) return;
    memset(io, 0, sizeof(IOState));
    io->console_cursor = 0;
    io->console_x = 0;
    io->console_y = 0;
    io->console_color = COLOR_WHITE;
    io->keyboard_state = 0;
    io->screen_lock = 0;
    con_cursor(io, 0, 0);
    con_clear(io);
}

void con_print(IOState *io, const char *str, uint8_t color) {
    if (!str) return;
    con_setColor(io, color);
    while (*str) {
        con_putchar(io, *str++, color);
    }
}

void con_putchar(IOState *io, char c, uint8_t color) {
    if (!io) return;
    uint16_t *buf = (uint16_t*)0xB8000;
    uint16_t idx = io->console_y * 80 + io->console_x;
    if (c == 0x08 && io->console_x > 0) {
        io->console_x--;
        idx -= 2;
        buf[idx] = 0x0000;
        return;
    }
    if (c == 0x09) {
        io->console_x = (io->console_x + 8) & ~7;
        return;
    }
    if (c == 0x0A) {
        io->console_x = 0;
        io->console_y++;
        if (io->console_y >= 24) con_scroll(io);
        return;
    }
    if (c == 0x0D) {
        io->console_x = 0;
        return;
    }
    if (c == 0x0C) {
        con_clear(io);
        return;
    }
    buf[idx] = (uint16_t)(((uint16_t)color << 8) | c);
    io->console_x++;
    if (io->console_x >= 80) {
        io->console_x = 0;
        io->console_y++;
        if (io->console_y >= 24) con_scroll(io);
    }
}

void con_cursor(IOState *io, uint8_t x, uint8_t y) {
    if (!io) return;
    io->console_x = x;
    io->console_y = y;
    uint16_t cursor_pos = (y * 80) + x;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(cursor_pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)(cursor_pos >> 8));
}

void con_setColor(IOState *io, uint8_t color) {
    if (!io) return;
    io->console_color = color & 0x0F;
}

void con_clear(IOState *io) {
    if (!io) return;
    uint16_t *buf = (uint16_t*)0xB8000;
    for (int i = 0; i < 80 * 25; i++) {
        buf[i] = 0x0000;
    }
    io->console_x = 0;
    io->console_y = 0;
    con_cursor(io, 0, 0);
}

uint8_t con_readkey(IOState *io) {
    if (!io) return 0;
    if (inb(0x64) & 0x01) {
        uint8_t scancode = inb(0x60);
        io->keyboard_state = scancode;
        if (scancode & 0x80) return 0;
        static const char sc_ascii[128] = {
            [0x01]=27, [0x02]='1', [0x03]='2', [0x04]='3', [0x05]='4',
            [0x06]='5', [0x07]='6', [0x08]='7', [0x09]='8', [0x0A]='9',
            [0x0B]='0', [0x0C]='-', [0x0D]='=', [0x0E]=8,
            [0x0F]='\t', [0x10]='q', [0x11]='w', [0x12]='e', [0x13]='r',
            [0x14]='t', [0x15]='y', [0x16]='u', [0x17]='i', [0x18]='o',
            [0x19]='p', [0x1A]='[', [0x1B]=']', [0x1C]=10,
            [0x1E]='a', [0x1F]='s', [0x20]='d', [0x21]='f', [0x22]='g',
            [0x23]='h', [0x24]='j', [0x25]='k', [0x26]='l', [0x27]=';',
            [0x28]='\'', [0x29]='`', [0x2B]='\\', [0x2C]='z',
            [0x2D]='x', [0x2E]='c', [0x2F]='v', [0x30]='b', [0x31]='n',
            [0x32]='m', [0x33]=',', [0x34]='.', [0x35]='/', [0x39]=' ',
        };
        return sc_ascii[scancode];
    }
    return 0;
}

void con_setcursor(IOState *io, uint8_t visible) {
    (void)io;
    outb(0x3D4, 0x0A);
    uint8_t value = inb(0x3D5);
    outb(0x3D5, visible ? (uint8_t)(value & 0xDF) : (uint8_t)(value | 0x20));
}

int con_waitkey(IOState *io) {
    (void)io;
    while (1) {
        if (inb(0x64) & 0x01) {
            uint8_t sc = inb(0x60);
            if (sc >= 0x0E && sc <= 0x2C) return sc;
        }
    }
    return -1;
}

void con_nl(IOState *io) {
    con_putchar(io, 0x0A, io->console_color);
}

void con_error(IOState *io, const char *msg) {
    con_print(io, msg, COLOR_LIGHTRED);
}

void con_ok(IOState *io, const char *msg) {
    con_print(io, msg, COLOR_LIGHTGREEN);
}

void con_printf(IOState *io, const char *format, ...) {
    if (!io || !format) return;
    con_print(io, format, COLOR_WHITE);
}
