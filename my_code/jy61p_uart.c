#include "ti_msp_dl_config.h"
#include "jy61p_uart.h"
#include "delay.h"


uint8_t jy61p_open_key_h[4] = {0xFF,0xAA,0x69,0x88};
uint8_t jy61p_open_key_l[1] = {0xB5};
uint8_t jy61p_reset_Z_h[4] = {0xFF,0xAA,0x01,0x04};
uint8_t jy61p_reset_Z_l[1] = {0x00};
uint8_t jy61p_save_h[4] = {0xFF,0xAA,0x00,0x00};
uint8_t jy61p_save_l[1] = {0x00};

void jy61p_uart_Z_clear(void)
{
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_open_key_h,4);
	delay_ms(1);
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_open_key_l,1);
	delay_ms(200);
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_reset_Z_h,4);
	delay_ms(1);
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_reset_Z_l,1);
	delay_s(1);
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_save_h,4);
	delay_ms(1);
	DL_UART_Extend_fillTXFIFO(UART_WIT_INST,jy61p_save_l,1);
}

void jy61p_uart_init(void)
{
	
	WIT_Init();
	jy61p_uart_Z_clear();
}


