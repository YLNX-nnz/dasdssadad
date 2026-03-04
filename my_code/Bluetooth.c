#include "ti_msp_dl_config.h"
#include "Bluetooth.h"
#include "delay.h"
#include "string.h"
#include <stdlib.h>


#define HEX_Bluetooth_package_data_wide 2   //数据长度
#define HEX_Bluetooth_package_wide 4        //数据包总长

#define String_Bluetooth_package_wide 30        //数据包总长(包含预留长度)

#define Bluetooth_assistant_button_count 10   //蓝牙助手按钮个数
#define Bluetooth_assistant_slider_count 9   //蓝牙助手滑杆个数

//状态机标志位
static uint8_t HEX_bluetooth_state = 0;
static uint8_t String_bluetooth_state = 0;

static uint8_t HEX_caculation_ok = 0;
static uint8_t String_caculation_ok = 0;

//滑杆返回数值
static int slider_data[Bluetooth_assistant_slider_count] = {0};


//  蓝牙助手的按钮相关
//  HEX 型数据包                    
//  按钮类型数据包体结构为 {0x10 , 0xXX , 0xXX , 0x01} 第一个数据是包头。第二个数据决定哪个按钮。第三个数据暂时没用处，随便填。第四个数据是包尾
static uint8_t HEX_Bluetooth_package[HEX_Bluetooth_package_wide] = {0}; 

//  蓝牙助手的滑杆相关
//  String 型数据包                    
//  按钮类型数据包体结构为 []
static char String_Bluetooth_package[String_Bluetooth_package_wide] = {0}; 

//  蓝牙助手的按钮相关 函数指针数组
static Bluetooth_assistant_button Bluetooth_assistant_button_function[Bluetooth_assistant_button_count] = {0};


void Bluetooth_init(void)
{
    NVIC_ClearPendingIRQ(UART_Bluetooth_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_Bluetooth_INST_INT_IRQN);
}


//蓝牙助手的按钮相关的功能函数  //uart接收中断中运行
static void HEX_Bluetooth_process(void)
{
    static uint8_t HEX_status = 0;

    if(HEX_bluetooth_state == 0)
    {
        HEX_Bluetooth_package[HEX_status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
        if(HEX_Bluetooth_package[HEX_status] == 0x10)
        {
            HEX_status++;
            HEX_bluetooth_state = 1;
        }
    }
    else if (HEX_bluetooth_state == 1)
    {   
        for(uint8_t i=0; i<HEX_Bluetooth_package_data_wide; i++)
        {   
            HEX_Bluetooth_package[HEX_status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
            HEX_status++;
        }
        HEX_bluetooth_state = 2;
    }
    else if (HEX_bluetooth_state == 2)
    {
        HEX_Bluetooth_package[HEX_status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);

        HEX_status = 0;
        HEX_bluetooth_state = 0;
        HEX_caculation_ok = 1;
    }  
}

//蓝牙助手的按钮相关的功能函数  //uart接收中断中运行
static void HEX_Bluetooth_measure(void)
{   
    if(HEX_caculation_ok == 1)
    {
        HEX_caculation_ok = 0;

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
}




//蓝牙助手的滑杆相关的功能函数  //uart接收中断中运行
static void String_Bluetooth_process(void)
{
    
    static uint8_t String_status = 0;

    if(String_bluetooth_state == 0)
    {
        String_Bluetooth_package[String_status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
        if(String_Bluetooth_package[String_status] == '[')
        {
            String_status++;
            String_bluetooth_state = 1;
        }
    }
    else if (String_bluetooth_state == 1)
    {   
        String_Bluetooth_package[String_status] = DL_UART_Main_receiveData(UART_Bluetooth_INST);
        if(String_Bluetooth_package[String_status] == ']')
        {
            String_status++;
            String_bluetooth_state = 2;
        }
        else
        {
            String_status++;
        }
    }
    else if (String_bluetooth_state == 2)
    {
        String_Bluetooth_package[String_status] = '\0';

        String_status = 0;
        String_bluetooth_state = 0;
        String_caculation_ok = 1;
    }
}


//自我吐槽：写简单点！！！！！！！！！！！！！！！！！！！ 
//蓝牙助手的按钮相关的功能函数  //uart接收中断中运行
static void String_Bluetooth_measure(void)
{
    if(String_caculation_ok == 1)
    {
        String_caculation_ok = 0;

        uint8_t end_sit = 0;

        uint8_t first_comma_sit = 0;

        uint8_t comma_sit_state = 0;

        for(uint8_t i=0;i<String_Bluetooth_package_wide;i++)
        {
            if(String_Bluetooth_package[i] == ',')
            {   
                if(comma_sit_state == 0)
                {    
                    first_comma_sit = i;
                    comma_sit_state = 1;
                }
                
            }
            else if(String_Bluetooth_package[i] == ']')
            {
                end_sit = i;
                comma_sit_state = 0;
                break;
            }    
        }

        char first_data[7] = {0};   //判断slider的数组
        for(uint8_t i=0;i<first_comma_sit-1;i++)
        {
            first_data[i] = String_Bluetooth_package[i+1];
        }
        first_data[6] = '\0';    //变成字符串

        if(strcmp(first_data, "slider") == 0)
        {
            if(String_Bluetooth_package[first_comma_sit+1] == '1')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[0] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '2')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[1] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '3')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[2] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '4')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[3] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '5')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[4] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '6')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[5] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '7')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[6] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '8')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[7] = atoi(num_data);
            }
            else if(String_Bluetooth_package[first_comma_sit+1] == '9')
            {   
                char num_data[6] = {0};
                uint8_t second_comma_sit = first_comma_sit + 2;
                uint8_t num_data_length = (end_sit-1) - second_comma_sit;

                for(uint8_t i=0;i<num_data_length;i++)
                {
                    num_data[i] = String_Bluetooth_package[i+second_comma_sit+1];
                    if(i == num_data_length-1)
                    num_data[i+1] = '\0';
                }
                slider_data[8] = atoi(num_data);
            }
        }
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


int get_slider_data(uint8_t sit)
{
    int slider_return_data;
    switch (sit) 
    {
        case 1: slider_return_data = slider_data[0]; break;
        case 2: slider_return_data = slider_data[1]; break;
        case 3: slider_return_data = slider_data[2]; break;
        case 4: slider_return_data = slider_data[3]; break;
        case 5: slider_return_data = slider_data[4]; break;
        case 6: slider_return_data = slider_data[5]; break;
        case 7: slider_return_data = slider_data[6]; break;
        case 8: slider_return_data = slider_data[7]; break;
        case 9: slider_return_data = slider_data[8]; break;
        
        default:
            break;
    }
    return slider_return_data;     
}



void UART_Bluetooth_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_Bluetooth_INST)) {
        case DL_UART_MAIN_IIDX_RX:

            HEX_Bluetooth_process();
            HEX_Bluetooth_measure();

            String_Bluetooth_process();
            String_Bluetooth_measure();

            break;
        default:
            break;
    }
}