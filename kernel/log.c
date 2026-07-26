#include <drivers/serial/uart.h>
#include <kernel/log.h>
#include <stdarg.h>
#include <stdint.h>

#define LOG_COLOR_RESET "\033[0m"
#define LOG_COLOR_CYAN "\033[36m"
#define LOG_COLOR_GREEN "\033[32m"
#define LOG_COLOR_YELLOW "\033[33m"
#define LOG_COLOR_RED "\033[31m"

static const char *log_level_name(enum log_level level) {
    switch (level) {
    case LOG_LEVEL_DEBUG:
        return "DEBUG";
    case LOG_LEVEL_INFO:
        return "INFO";
    case LOG_LEVEL_WARN:
        return "WARN";
    case LOG_LEVEL_ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

static const char *log_level_color(enum log_level level) {
    switch (level) {
    case LOG_LEVEL_DEBUG:
        return LOG_COLOR_CYAN;
    case LOG_LEVEL_INFO:
        return LOG_COLOR_GREEN;
    case LOG_LEVEL_WARN:
        return LOG_COLOR_YELLOW;
    case LOG_LEVEL_ERROR:
        return LOG_COLOR_RED;
    default:
        return LOG_COLOR_RESET;
    }
}

static void log_put_uint(uint32_t value, uint32_t base, int uppercase) {
    char buffer[32];
    unsigned int i = 0;
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

    if (value == 0) {
        uart_putc('0');
        return;
    }

    while (value != 0) {
        buffer[i++] = digits[value % base];
        value /= base;
    }

    while (i > 0) {
        uart_putc(buffer[--i]);
    }
}

static void log_put_int(int32_t value) {
    uint32_t magnitude;

    if (value < 0) {
        uart_putc('-');
        magnitude = (uint32_t)(-(value + 1)) + 1;
    } else {
        magnitude = (uint32_t)value;
    }

    log_put_uint(magnitude, 10, 0);
}

static void log_put_pointer(const void *ptr) {
    uintptr_t value = (uintptr_t)ptr;

    uart_puts("0x");
    log_put_uint((uint32_t)value, 16, 0);
}

static void log_vprintf(const char *fmt, va_list args) {
    while (*fmt) {
        if (*fmt != '%') {
            uart_putc(*fmt++);
            continue;
        }

        fmt++;
        switch (*fmt) {
        case '%':
            uart_putc('%');
            break;
        case 'c':
            uart_putc((char)va_arg(args, int));
            break;
        case 'd':
        case 'i':
            log_put_int((int32_t)va_arg(args, int));
            break;
        case 'u':
            log_put_uint(va_arg(args, unsigned int), 10, 0);
            break;
        case 'x':
            log_put_uint(va_arg(args, unsigned int), 16, 0);
            break;
        case 'X':
            log_put_uint(va_arg(args, unsigned int), 16, 1);
            break;
        case 'p':
            log_put_pointer(va_arg(args, const void *));
            break;
        case 's': {
            const char *s = va_arg(args, const char *);
            uart_puts(s ? s : "(null)");
            break;
        }
        case '\0':
            uart_putc('%');
            return;
        default:
            uart_putc('%');
            uart_putc(*fmt);
            break;
        }

        fmt++;
    }
}

void log_write(enum log_level level, const char *tag, const char *fmt, ...) {
    va_list args;

    uart_puts(log_level_color(level));
    uart_puts("[");
    uart_puts(log_level_name(level));
    uart_puts("] ");
    uart_puts(tag);
    uart_puts(": ");

    va_start(args, fmt);
    log_vprintf(fmt, args);
    va_end(args);

    uart_puts(LOG_COLOR_RESET);
    uart_puts("\r\n");
    uart_flush();
}
