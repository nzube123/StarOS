#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

void *memset(void *dst, int value, size_t size) {
    uint8_t *p = dst;
    while (size--) *p++ = (uint8_t)value;
    return dst;
}

void *memcpy(void *dst, const void *src, size_t size) {
    uint8_t *d = dst;
    const uint8_t *s = src;
    while (size--) *d++ = *s++;
    return dst;
}

int memcmp(const void *a, const void *b, size_t size) {
    const uint8_t *p = a;
    const uint8_t *q = b;
    while (size--) {
        if (*p != *q) return *p < *q ? -1 : 1;
        p++;
        q++;
    }
    return 0;
}

size_t strlen(const char *s) {
    size_t n = 0;
    while (*s++) n++;
    return n;
}

char *strcpy(char *dst, const char *src) {
    char *p = dst;
    while ((*p++ = *src++));
    return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i]; i++) dst[i] = src[i];
    for (; i < n; i++) dst[i] = 0;
    return dst;
}

int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

int strncmp(const char *a, const char *b, size_t n) {
    while (n && *a && *a == *b) { a++; b++; n--; }
    if (n == 0) return 0;
    return (unsigned char)*a - (unsigned char)*b;
}

static void append(char *dst, size_t size, size_t *used, const char *src) {
    while (*src && *used + 1 < size) dst[(*used)++] = *src++;
    dst[*used] = 0;
}

static void append_uint(char *dst, size_t size, size_t *used,
                        uint32_t value, unsigned base, int hex) {
    char digits[32];
    char *p = digits;
    if (value == 0) *p++ = '0';
    while (value) {
        unsigned digit = value % base;
        *p++ = hex ? (digit < 10 ? '0' + digit : 'a' + digit - 10)
                   : '0' + digit;
        value /= base;
    }
    while (p != digits && *used + 1 < size) dst[(*used)++] = *--p;
    dst[*used] = 0;
}

int snprintf(char *dst, size_t size, const char *format, ...) {
    va_list args;
    size_t used = 0;
    va_start(args, format);
    if (!dst || size == 0) return 0;
    dst[0] = 0;
    while (*format) {
        if (*format != '%' || format[1] == 0) {
            if (used + 1 < size) dst[used++] = *format;
        } else {
            format++;
            if (*format == 's') append(dst, size, &used, va_arg(args, const char *));
            else if (*format == 'c') {
                if (used + 1 < size) dst[used++] = (char)va_arg(args, int);
            } else if (*format == 'd' || *format == 'i') {
                int value = va_arg(args, int);
                if (value < 0) {
                    if (used + 1 < size) dst[used++] = '-';
                    append_uint(dst, size, &used, (uint32_t)(-value), 10, 0);
                } else append_uint(dst, size, &used, (uint32_t)value, 10, 0);
            } else if (*format == 'u') append_uint(dst, size, &used, va_arg(args, unsigned), 10, 0);
            else if (*format == 'l') {
                format++;
                if (*format == 'u') append_uint(dst, size, &used, va_arg(args, unsigned long), 10, 0);
                else if (*format == 'x') append_uint(dst, size, &used, va_arg(args, unsigned long), 16, 1);
            } else if (*format == 'x') append_uint(dst, size, &used, va_arg(args, unsigned), 16, 1);
            else if (*format == '%') {
                if (used + 1 < size) dst[used++] = '%';
            } else {
                if (used + 1 < size) dst[used++] = '%';
                if (used + 1 < size) dst[used++] = *format;
            }
        }
        format++;
    }
    dst[used] = 0;
    va_end(args);
    return (int)used;
}
