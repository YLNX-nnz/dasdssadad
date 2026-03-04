#include "ti_msp_dl_config.h"
#include "Eight_way_sensor.h"
#include "delay.h"

static volatile uint8_t data;

//  0 : 没有检测到线
//  1 : 检测到线
static volatile uint8_t has_line_been_detected;  

//CH1————CH8
//  -35 -25 -15 -5   5 15 25 35
volatile int32_t eight_way_data;

static int32_t data_ch[8]={-35 ,-25 ,-15 ,-5 , 5 ,15 ,25 ,35};

//读取八路通道数值
static uint8_t get_CH1(void);
static uint8_t get_CH2(void);
static uint8_t get_CH3(void);
static uint8_t get_CH4(void);
static uint8_t get_CH5(void);
static uint8_t get_CH6(void);
static uint8_t get_CH7(void);
static uint8_t get_CH8(void);

//数值判断
//放入data中
static void data_judge(void);

//数值转换
static void data_change(void);

//模块初始化
void Eight_way_sensor_init(void)
{
    DL_Timer_startCounter(eight_way_sensor_timer_INST);
    NVIC_EnableIRQ(eight_way_sensor_timer_INST_INT_IRQN);
}

//获取八路传感器实际值
int32_t get_Eight_way_data(void)
{
    return eight_way_data;
}
//获取是否检测到线
uint8_t get_has_line_been_detected(void)
{   
    return has_line_been_detected;
}

//定时器进程函数
void Eight_way_sensor_process(void)
{
   
    data_judge();
    data_change();

}



static void data_change(void)
{   
    eight_way_data = 0;

    uint8_t ccm = 0x01;

    for(int i = 0;i<8;i++)
    {
        if(i==0 || i==7)
        {
            if((data & 0x01) && (data != 0x03))
            {
                eight_way_data = data_ch[0];

                has_line_been_detected = 1;
                break;
            }
            if((data & 0x80) && (data != 0xC0))
            {
                eight_way_data = data_ch[7];

                has_line_been_detected = 1;
                break;
            }
            ccm <<= 1;
        }

        else if((i>0) && (i<7))
        {   
            if(data & ccm)
            {
                if(data & (ccm>>1))
                {
                    eight_way_data = (data_ch[i]+data_ch[i-1])/2;
                        
                }
                else if(data & (ccm<<1))
                {
                    eight_way_data = (data_ch[i]+data_ch[i+1])/2;
                        
                }
                else 
                {
                    eight_way_data = data_ch[i];
                        
                }
                has_line_been_detected = 1;
                break;
            }
            ccm <<= 1;
        }
        
        //如果上面全部都没跳出for循环
        if(i == 7) 
        {
            has_line_been_detected = 0;
            break;
        } 
    }
}



static void data_judge(void)
{   
    data = 0;
    uint8_t judge = 0x01;

    if(get_CH1())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH2())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH3())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH4())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH5())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH6())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH7())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
    if(get_CH8())
    {
        data = data | judge;
    }
    else 
    {
        data = data & (~judge);
    }
    judge <<= 1;
}





static uint8_t get_CH1(void)
{
    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH2(void)
{
    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);
    
    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH3(void)
{
    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH4(void)
{
    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH5(void)
{
    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH6(void)
{
    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH7(void)
{
    DL_GPIO_clearPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t get_CH8(void)
{
    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO0_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO1_PIN);

    DL_GPIO_setPins(Eight_way_sensor_PORT, Eight_way_sensor_AO2_PIN);

    delay_us(5);

    if(DL_GPIO_readPins(Eight_way_sensor_PORT,Eight_way_sensor_OUT_PIN)!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}



//定时器中断
void eight_way_sensor_timer_INST_IRQHandler(void)
{
    switch (DL_Timer_getPendingInterrupt(eight_way_sensor_timer_INST)) {
        case DL_TIMER_IIDX_ZERO:

            Eight_way_sensor_process();

            break;
        default:
            break;
    }
   
}