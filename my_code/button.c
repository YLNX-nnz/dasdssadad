#include "ti_msp_dl_config.h"
#include "button.h"


//按钮
#define motor_enable_button 0
#define project_state_1 1
#define project_state_2 2
#define project_state_3 3

//旋钮
#define knob_swith_1 4
#define knob_swith_2 5
#define knob_swith_3 6
//旋钮死区
#define KNOB_THRESHOLD  4000

//函数指针数组
//用于储存外部的函数
static button_cb_t func[10]={0};

//按钮要用的标志位
static uint8_t state_0[4] = {1,1,1,1};
static uint8_t state_1[4] = {1,1,1,1};
static uint8_t button_state[4] = {0};

//旋钮要用的标志位
static uint16_t adc_0[4] = {0};
static uint16_t adc_1[4] = {0};
static int32_t knob_swith_state[4] = {0,0,0,0};

//1到3分别为 commom_button 1到3哪个触发
uint8_t which_button_set = 0;

//adc转换完成标志位
static uint8_t all_adc_finish = 0;

//外部调用的注册函数
//  cb 是函数名  
//  sit 是你想注册进那个函数 //下面是sit等于多少时的传入
//  0   电机驱动模块启动按钮功能函数 
//  1   按钮1功能函数 
//  2   按钮2功能函数 
//  3   按钮3功能函数 
//  4   旋钮1左旋功能函数 
//  5   旋钮1右旋功能函数 
//  6   旋钮2左旋功能函数 
//  7   旋钮2右旋功能函数 
//  8   旋钮3左旋功能函数 
//  9   旋钮3右旋功能函数 
void button_register_callback(button_cb_t cb,int32_t sit)
{
    switch (sit) 
    {
        case 0: func[0] = cb; break;
        case 1: func[1] = cb; break;
        case 2: func[2] = cb; break;
        case 3: func[3] = cb; break;
        case 4: func[4] = cb; break;
        case 5: func[5] = cb; break;
        case 6: func[6] = cb; break;
        case 7: func[7] = cb; break;
        case 8: func[8] = cb; break;
        case 9: func[9] = cb; break;
        default:
            break;
    }        
}


uint8_t get_which_button_set(void)
{
    uint8_t which_button = which_button_set;
    which_button_set = 0;
    return which_button;
}


//以下函数用做在外部读取旋钮的ADC值
uint16_t get_switch_1_adc(void)
{
    return adc_0[1];
}
uint16_t get_switch_2_adc(void)
{
    return adc_0[2];
}
uint16_t get_switch_3_adc(void)
{
    return adc_0[3];
}


//以下是每个按钮按下到松开瞬间的功能函数
void motor_enable_button_function(void)//电机驱动模块启动按钮
{
    if(func[0] != NULL)
    {
        func[0]();
    }
}
void project_state_1_function(void)//按钮1
{
    if(func[1] != NULL)
    {
        func[1]();
    }
}
void project_state_2_function(void)//按钮2
{
    if(func[2] != NULL)
    {
        func[2]();
    }
}
void project_state_3_function(void)//按钮3
{
    if(func[3] != NULL)
    {
        func[3]();
    }
}

//以下是每个旋钮按左旋或右旋的功能函数
//自己编写
void knob_swith_1_left_function(void)
{
    if(func[4] != NULL)
    {
        func[4]();
    }
}
void knob_swith_1_right_function(void)
{
    if(func[5] != NULL)
    {
        func[5]();
    }
}
void knob_swith_2_left_function(void)
{
    if(func[6] != NULL)
    {
        func[6]();
    }
}
void knob_swith_2_right_function(void)
{
    if(func[7] != NULL)
    {
        func[7]();
    }
}
void knob_swith_3_left_function(void)
{
    if(func[8] != NULL)
    {
        func[8]();
    }
}
void knob_swith_3_right_function(void)
{
    if(func[9] != NULL)
    {
        func[9]();
    }
}



//按钮初始化
void button_init()
{   
    //打开定时器中断
    NVIC_EnableIRQ(button_timer_INST_INT_IRQN);
    DL_Timer_startCounter(button_timer_INST);

}

//旋钮初始化
void knob_swith_init(void)
{
    //打开ADC中断
    NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);
    DL_ADC12_startConversion(ADC12_0_INST);
}

//旋钮重启ADC转换
static void knob_swith_ADC_restart(void)
{   
    
    DL_ADC12_enableConversions(ADC12_0_INST);

    DL_ADC12_startConversion(ADC12_0_INST);
    
}

//那个按钮触发的判断函数
void button_measure()
{   
    //触发判断
    for (uint8_t i=0; i<=3; i++) 
    {   
        if(i == motor_enable_button)
        {
            state_1[i] = state_0[i];
            state_0[i] = 
            (DL_GPIO_readPins(motor_button_PORT,
                            motor_button_enable_button_PIN) != 0);
        }
        else if(i == project_state_1)
        {
            state_1[i] = state_0[i];
            state_0[i] = (DL_GPIO_readPins(commom_button_PORT,commom_button_button1_PIN) != 0);
        }
        else if(i == project_state_2)
        {
            state_1[i] = state_0[i];
            state_0[i] = (DL_GPIO_readPins(commom_button_PORT,commom_button_button2_PIN) != 0);
        }
        else if(i == project_state_3)
        {
            state_1[i] = state_0[i];
            state_0[i] = (DL_GPIO_readPins(commom_button_PORT,commom_button_button3_PIN) != 0);
        }
        
        
        //判断后置标志位
        if((state_0[i]) && (state_1[i] == 0))
        {

            button_state[i] = 1;
                
        }
        
        
    }   
}

//哪个按钮触发的进程函数
void button_function(void)
{
    for (uint8_t i=0; i<=3; i++)
    {
        if(i == motor_enable_button && button_state[i] == 1)
        {
            motor_enable_button_function();
            button_state[i] = 0;
            
            which_button_set = 0;
        }
        else if(i == project_state_1 && button_state[i] == 1)
        {
            project_state_1_function();
            button_state[i] = 0;
            
            which_button_set = 1;
        }
        else if(i == project_state_2 && button_state[i] == 1)
        {
            project_state_2_function();
            button_state[i] = 0;
            
            which_button_set = 2;
        }
        else if(i == project_state_3 && button_state[i] == 1)
        {
            project_state_3_function();
            button_state[i] = 0;
            
            which_button_set = 3;
        }
    } 


}



//那个旋钮触发的判断函数
void knob_swith_measure()
{
    for(int i=0;i<4;i++)
    {
        adc_1[i] = adc_0[i];
    }

    adc_0[0] = DL_ADC12_getMemResult(ADC12_0_INST,ADC12_0_ADCMEM_source_adc);
    adc_0[1] = DL_ADC12_getMemResult(ADC12_0_INST,ADC12_0_ADCMEM_button_adc1);
    adc_0[2] = DL_ADC12_getMemResult(ADC12_0_INST,ADC12_0_ADCMEM_button_adc2);
    adc_0[3] = DL_ADC12_getMemResult(ADC12_0_INST,ADC12_0_ADCMEM_button_adc3);
    
    for(int i=0;i<4;i++)
    {
        int16_t diff = adc_0[i] - adc_1[i];

        if(diff > KNOB_THRESHOLD)
        {
            knob_swith_state[i] = 1;
        }
        else if(diff < -KNOB_THRESHOLD)
        {
            knob_swith_state[i] = -1;
        }
        else
        {
            knob_swith_state[i] = 0;
        }
    }
    
}

//哪个旋钮触发的进程函数
void knob_swith_function(void)
{
    for(int i=0;i<4;i++)
    {
        if(i > 0)   //先不管电源读回来的adc
        {
            //判断旋钮1的状态
            if(knob_swith_state[i] == 1 && i == 1)
            {
                knob_swith_1_right_function();
            }
            if(knob_swith_state[i] == -1 && i == 1)
            {
                knob_swith_1_left_function();
            }

            //判断旋钮2的状态
            if(knob_swith_state[i] == 1 && i == 2)
            {
                knob_swith_2_right_function();
            }
            if(knob_swith_state[i] == -1 && i == 2)
            {
                knob_swith_2_left_function();
            }
            
            //判断旋钮3的状态
             if(knob_swith_state[i] == 1 && i == 3)
            {
                knob_swith_3_right_function();
            }
            if(knob_swith_state[i] == -1 && i == 3)
            {
                knob_swith_3_left_function();
            }
        }
    }
}

void knob_swith_loop(void)
{
    if(all_adc_finish == 1)
    {
        all_adc_finish = 0;
        knob_swith_measure();
        knob_swith_function();

        knob_swith_ADC_restart();         
    }
}

//定时器中断
void button_timer_INST_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(button_timer_INST)) {
        case DL_TIMER_IIDX_ZERO:
        
            button_measure();
            button_function();

            
            break;
        default:
            break;
    }
   
}

//ADC中断 
void ADC12_0_INST_IRQHandler(void)
{
     switch (DL_ADC12_getPendingInterrupt(ADC12_0_INST)) {
        case DL_ADC12_IIDX_MEM3_RESULT_LOADED:
        
           all_adc_finish = 1;

            break;
        default:
            break;
    }

}