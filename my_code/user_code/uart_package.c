


//这里面只是一些参考代码而已






#include "ti_msp_dl_config.h"
#include "uart_package.h"
#include "delay.h"

/*

#define HEX_Bluetooth_package_data_wide 2   //数据长度
#define HEX_Bluetooth_package_wide 4        //数据包总长

#define Bluetooth_assistant_button_count 10   //蓝牙助手按钮个数

//状态机标志位
static uint8_t bluetooth_state = 0;

//  蓝牙助手的按钮相关
//  HEX 型数据包                    
//  按钮类型数据包体结构为 {0x10 , 0xXX , 0xXX , 0x01} 第一个数据是包头。第二个数据决定哪个按钮。第三个数据暂时没用处，随便填。第一个数据是包尾
static uint8_t HEX_Bluetooth_package[HEX_Bluetooth_package_wide] = {0}; 

//  蓝牙助手的按钮相关 函数指针数组
static Bluetooth_assistant_button Bluetooth_assistant_button_function[Bluetooth_assistant_button_count] = {0};



void uart_Bluetooth_init(void)
{
    NVIC_ClearPendingIRQ(UART_Bluetooth_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_Bluetooth_INST_INT_IRQN);
}


//蓝牙助手的按钮相关的功能函数  //uart接收中断中运行
static void HEX_Bluetooth_process(void)
{
    static uint8_t status = 0;

    if(bluetooth_state == 0)
    {
        HEX_Bluetooth_package[status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
        if(HEX_Bluetooth_package[status] == 0x10)
        {
            status++;
            bluetooth_state = 1;
        }
    }
    else if (bluetooth_state == 1)
    {   
        for(uint8_t i=0; i<HEX_Bluetooth_package_data_wide; i++)
        {   
            HEX_Bluetooth_package[status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
            status++;
        }
        bluetooth_state = 2;
    }
    else if (bluetooth_state == 2)
    {
        HEX_Bluetooth_package[status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);

        status = 0;
        bluetooth_state = 0;
    }
    
    
}

//蓝牙助手的按钮相关的功能函数  //uart接收中断中运行
static void HEX_Bluetooth_measure(void)
{
    if(HEX_Bluetooth_package[1] == 0x01 && Bluetooth_assistant_button_function[0] !=0)
    {
        Bluetooth_assistant_button_function[0]();
    }
    else if (HEX_Bluetooth_package[1] == 0x02 && Bluetooth_assistant_button_function[1] !=0) 
    {
        Bluetooth_assistant_button_function[1]();
    }
    else if (HEX_Bluetooth_package[1] == 0x03 && Bluetooth_assistant_button_function[2] !=0) 
    {
        Bluetooth_assistant_button_function[2]();
    }
    else if (HEX_Bluetooth_package[1] == 0x04 && Bluetooth_assistant_button_function[3] !=0) 
    {
        Bluetooth_assistant_button_function[3]();
    }
    else if (HEX_Bluetooth_package[1] == 0x05 && Bluetooth_assistant_button_function[4] !=0) 
    {
        Bluetooth_assistant_button_function[4]();
    }
    else if (HEX_Bluetooth_package[1] == 0x06 && Bluetooth_assistant_button_function[5] !=0) 
    {
        Bluetooth_assistant_button_function[5]();
    }
    else if (HEX_Bluetooth_package[1] == 0x07 && Bluetooth_assistant_button_function[6] !=0) 
    {
        Bluetooth_assistant_button_function[6]();
    }
    else if (HEX_Bluetooth_package[1] == 0x08 && Bluetooth_assistant_button_function[7] !=0) 
    {
        Bluetooth_assistant_button_function[7]();
    }
    else if (HEX_Bluetooth_package[1] == 0x09 && Bluetooth_assistant_button_function[8] !=0) 
    {
        Bluetooth_assistant_button_function[8]();
    }
    else if (HEX_Bluetooth_package[1] == 0x10 && Bluetooth_assistant_button_function[9] !=0) 
    {
        Bluetooth_assistant_button_function[9]();
    }
}



void Bluetooth_assistant_button_register_callback(Bluetooth_assistant_button cb,int32_t sit)
{
     switch (sit) 
    {
        case 0: Bluetooth_assistant_button_function[0] = cb; break;
        case 1: Bluetooth_assistant_button_function[1] = cb; break;
        case 2: Bluetooth_assistant_button_function[2] = cb; break;
        case 3: Bluetooth_assistant_button_function[3] = cb; break;
        case 4: Bluetooth_assistant_button_function[4] = cb; break;
        case 5: Bluetooth_assistant_button_function[5] = cb; break;
        case 6: Bluetooth_assistant_button_function[6] = cb; break;
        case 7: Bluetooth_assistant_button_function[7] = cb; break;
        case 8: Bluetooth_assistant_button_function[8] = cb; break;
        case 9: Bluetooth_assistant_button_function[9] = cb; break;
        
        default:
            break;
    }        
}



void UART_Bluetooth_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_Bluetooth_INST)) {
        case DL_UART_MAIN_IIDX_RX:

            HEX_Bluetooth_process();
            HEX_Bluetooth_measure();

            break;
        default:
            break;
    }
}


*/