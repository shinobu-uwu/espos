#pragma once

#include <stdint.h>

#define SYSTEM_BASE 0x600C0000
#define SYSTEM_PERIP_CLK_EN0_REG (SYSTEM_BASE + 0x0010)
#define SYSTEM_PERIP_RST_EN0_REG (SYSTEM_BASE + 0x0018)

#define IO_MUX_BASE 0x60009000
#define IO_MUX_GPIO21_REG (volatile uint32_t *)(IO_MUX_BASE + 0x54)

#define UART0_BASE 0x60000000
#define UART0 ((struct uart_regs *)UART0_BASE)

#define UART_FIFO_LEN 128
#define UART_TXFIFO_CNT_S 16
#define UART_TXFIFO_CNT_M 0x03FF
#define UART_ST_UTX_OUT_S 4
#define UART_ST_UTX_OUT_M 0x0F

struct uart_regs {
    volatile uint32_t fifo;           // 0x00
    volatile uint32_t int_raw;        // 0x04
    volatile uint32_t int_st;         // 0x08
    volatile uint32_t int_ena;        // 0x0C
    volatile uint32_t int_clr;        // 0x10
    volatile uint32_t clkdiv;         // 0x14
    volatile uint32_t rx_filt;        // 0x18
    volatile uint32_t status;         // 0x1C
    volatile uint32_t conf0;          // 0x20
    volatile uint32_t conf1;          // 0x24
    volatile uint32_t lowpulse;       // 0x28
    volatile uint32_t highpulse;      // 0x2C
    volatile uint32_t rx_idle_conf;   // 0x30
    volatile uint32_t flow_conf;      // 0x34
    volatile uint32_t sleep_conf;     // 0x38
    volatile uint32_t swfc_conf0;     // 0x3C
    volatile uint32_t swfc_conf1;     // 0x40
    volatile uint32_t txbrk_conf;     // 0x44
    volatile uint32_t idle_conf;      // 0x48
    volatile uint32_t rs485_conf;     // 0x4C
    volatile uint32_t at_cmd_precnt;  // 0x50
    volatile uint32_t at_cmd_postcnt; // 0x54
    volatile uint32_t at_cmd_gaptout; // 0x58
    volatile uint32_t at_cmd_char;    // 0x5C
    volatile uint32_t mem_conf;       // 0x60
    volatile uint32_t mem_tx_status;  // 0x64
    volatile uint32_t mem_rx_status;  // 0x68
    volatile uint32_t fsm_status;     // 0x6C
    volatile uint32_t pospulse;       // 0x70
    volatile uint32_t negpulse;       // 0x74
    uint32_t reserved_78;             // 0x78
    volatile uint32_t date;           // 0x7C
};

void uart_init();

void uart_putc(char c);

void uart_puts(const char *s);

void uart_flush(void);
