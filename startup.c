#include <stdint.h>

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;

extern int main(void);

void Reset_Handler(void) {
    uint32_t *data_rom = &_sidata;
    uint32_t *data_ram = &_sdata;
    
    while (data_ram < &_edata) {
        *data_ram++ = *data_rom++;
    }
    
    uint32_t *bss = &_sbss;
    while (bss < &_ebss) {
        *bss++ = 0;
    }
    
    main();
    while (1);
}

void Default_Handler(void) {
    while (1);
}

__attribute__((section(".isr_vector")))
const void (*VectorTable[])(void) = {
    (const void (*)(void))&_estack,
    Reset_Handler,
    Default_Handler, // NMI
    Default_Handler, // HardFault
    Default_Handler, // MemManage
    Default_Handler, // BusFault
    Default_Handler, // UsageFault
    0, 0, 0, 0,
    Default_Handler, // SVC
    Default_Handler, // DebugMon
    0,
    Default_Handler, // PendSV
    Default_Handler  // SysTick
};
