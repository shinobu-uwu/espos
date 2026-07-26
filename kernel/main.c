#include <drivers/watchdog.h>
#include <kernel/log.h>
#include <stdbool.h>
#include <stdint.h>

__attribute__((aligned(4))) void int_handler() {
    log_debug("Hello, interrupt!");
    // while (true)
    //     ;
}

__attribute__((noreturn)) void kmain() {
    disable_watchdog();

    // uintptr_t handler_addr = (uintptr_t)int_handler;
    // asm volatile("csrw mtvec, %0" : : "r"(handler_addr));
    //
    // asm volatile("ebreak");
    log_debug("Hello, main\n");

    while (true) {
        asm("wfi");
    }
}
