#include "ti_msp_dl_config.h"
#include "delay.h"

void delay_s(uint8_t s)
{
    delay_cycles(80000000*s);
}


void delay_ms(uint32_t ms)
{
    delay_cycles(80000*ms);
}

void delay_us(uint16_t us)
{
    delay_cycles(80*us);
}