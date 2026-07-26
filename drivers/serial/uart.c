#include <drivers/serial/uart.h>

static inline int uart_tx_fifo_full(void) {
    return ((UART0->status >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT_M) >=
           UART_FIFO_LEN;
}

void uart_init() {
    UART0->clkdiv = 115200;
}

void uart_putc(char c) {
    while (uart_tx_fifo_full())
        ; // Spin until there is space
    UART0->fifo = (uint32_t)c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

void uart_flush(void) {
    while (((UART0->status >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT_M) != 0)
        ;
    while (((UART0->fsm_status >> UART_ST_UTX_OUT_S) & UART_ST_UTX_OUT_M) != 0)
        ;
}
