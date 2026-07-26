.section .boot, "ax", @progbits
.global _start
.type _start, @function

_start:
    # Disable Interrupts
    csrci mstatus, 8

    # Setup Stack Pointer
    lui sp, %hi(_stack_top)
    addi sp, sp, %lo(_stack_top)

    # Zero the BSS section
    lui a0, %hi(_bss_start)
    addi a0, a0, %lo(_bss_start)
    lui a1, %hi(_bss_end)
    addi a1, a1, %lo(_bss_end)
    bgeu a0, a1, .L_bss_done
.L_bss_loop:
    sw zero, 0(a0)
    addi a0, a0, 4
    bltu a0, a1, .L_bss_loop
.L_bss_done:

    # Call your OS entry point
    call kmain

1:
    j 1b
