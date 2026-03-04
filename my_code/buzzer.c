#include "ti_msp_dl_config.h"
#include "delay.h"
#include "buzzer.h"



void open_buzzer(void)
{
    DL_GPIO_clearPins(buzzer_enable_gpio_PORT, buzzer_enable_gpio_PIN_2_PIN);
}

void close_buzzer(void)
{
    DL_GPIO_setPins(buzzer_enable_gpio_PORT, buzzer_enable_gpio_PIN_2_PIN);
}

void buzzer_ring_1s(void)
{
    open_buzzer();
    volatile static uint32_t acc = 0;
    if(acc == 5)
    {
        close_buzzer();
        acc = 0;
    }
    acc++;
}


