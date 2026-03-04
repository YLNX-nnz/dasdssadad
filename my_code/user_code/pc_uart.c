#include "pc_uart.h"
#include "ti_msp_dl_config.h"
#include "string.h"
#include "stdio.h"


void PC_SendString(char *str)
{
    while (*str)
    {
        
        DL_UART_Main_transmitDataBlocking(UART_ch340_INST, *str++);

        
    }
}




//printf重定义
int fputc(int c, FILE * stream){
    DL_UART_Main_transmitDataBlocking(UART_ch340_INST,c);
    return c;
}

int fputs(const char* restrict s,FILE * restrict stream){
    uint16_t i,len;
    len=strlen(s);
    for(i=0;i<len;i++){
        DL_UART_Main_transmitDataBlocking(UART_ch340_INST,s[i]);
    }
    return len;
}

int puts(const char *_ptr){
    int count=fputs(_ptr,stdout);
    count += fputs("\n",stdout);
    return count;
}