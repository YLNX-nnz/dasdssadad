#include "ti_msp_dl_config.h"
#include "led.h"
#include "delay.h"


void open_led(void)
{
    DL_GPIO_setPins(led_w_PORT,led_w_PIN_0_PIN);
}

void close_led(void)
{
    DL_GPIO_clearPins(led_w_PORT,led_w_PIN_0_PIN);
}


void led_light_1s(void)
{
    open_led();
    volatile static uint32_t acc = 0;
    if(acc == 5)
    {
        close_led();
        acc = 0;
    }
    acc++;
}
