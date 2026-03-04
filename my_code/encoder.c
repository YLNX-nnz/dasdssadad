#include "ti_msp_dl_config.h"
#include "encoder.h"
#include "delay.h"

#define timer_interrupt_timer 20   //每多少豪秒进中断
#define encoder_accuracy 13    //编码器精度
#define wheel_circumference 0.15        //轮子的周长，单位 m
#define reduction_ratio 20     //电机减速比
  
//距离
static int64_t distance_L;
static int64_t distance_R;

//距离(用于处理数据)
static int64_t distance_L_copy;
static int64_t distance_R_copy;

//角速度
static float motor_L_angle_speed; 
static float motor_R_angle_speed; 
//线速度
static float wheel_L_speed; 
static float wheel_R_speed; 
//小车速度
static float car_speed;

//编码器初始化
void encoder_init(void)
{   
    NVIC_EnableIRQ(encoder_gpio_GPIOA_INT_IRQN);
    NVIC_EnableIRQ(encoder_gpio_GPIOB_INT_IRQN);

    DL_Timer_startCounter(encoder_timer_INST);
    NVIC_EnableIRQ(encoder_timer_INST_INT_IRQN);
}

//电机编码器4倍频数据计算
static void encoder_four_fold_frequency_data_calculation(void)
{
    

    motor_L_angle_speed = ((float)distance_L_copy*(1000.0f/timer_interrupt_timer))/(4.0f*reduction_ratio * encoder_accuracy);
    motor_R_angle_speed = ((float)distance_R_copy*(1000.0f/timer_interrupt_timer))/(4.0f*reduction_ratio * encoder_accuracy);

    wheel_L_speed = motor_L_angle_speed * wheel_circumference;
    wheel_R_speed = motor_R_angle_speed * wheel_circumference;

    car_speed = (wheel_L_speed + wheel_R_speed)/2;

    distance_L_copy = 0;
    distance_R_copy = 0;
}


//电机编码器4倍频
static void encoder_four_fold_frequency(void)
{
    
    uint32_t gpioA = DL_GPIO_getEnabledInterruptStatus(GPIOA,encoder_gpio_encoder_capture_L_PIN | encoder_gpio_encoder_capture_R_PIN);
    uint32_t gpioB = DL_GPIO_getEnabledInterruptStatus(GPIOB,encoder_gpio_E1B_PIN | encoder_gpio_E2B_PIN);

    //左轮编码器A相触发
    if(gpioA & encoder_gpio_encoder_capture_L_PIN)
    {
        if(DL_GPIO_readPins(encoder_gpio_encoder_capture_L_PORT, encoder_gpio_encoder_capture_L_PIN))   //上升沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_E2B_PORT, encoder_gpio_E2B_PIN))
            {
                distance_L++;
                distance_L_copy++;
            }
            else
            {
                distance_L--;
                distance_L_copy--;
            }
        }

        else   //下降沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_E2B_PORT, encoder_gpio_E2B_PIN))
            {
                distance_L--;
                distance_L_copy--;
            }
            else
            {
                distance_L++;
                distance_L_copy++;
            }
        }

        DL_GPIO_clearInterruptStatus(GPIOA, encoder_gpio_encoder_capture_L_PIN);
    }

    //右轮编码器A相触发
    if(gpioA & encoder_gpio_encoder_capture_R_PIN)
    {
        if(DL_GPIO_readPins(encoder_gpio_encoder_capture_R_PORT, encoder_gpio_encoder_capture_R_PIN))   //上升沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_E1B_PORT, encoder_gpio_E1B_PIN))
            {
                distance_R--;
                distance_R_copy--;
            }
            else
            {
                distance_R++;
                distance_R_copy++;
            }
        }

        else   //下降沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_E1B_PORT, encoder_gpio_E1B_PIN))
            {
                distance_R++;
                distance_R_copy++;
            }
            else
            {
                distance_R--;
                distance_R_copy--;
            }
        }

        DL_GPIO_clearInterruptStatus(GPIOA, encoder_gpio_encoder_capture_R_PIN);
    }

    //左轮编码器B相触发
    if(gpioB & encoder_gpio_E2B_PIN)
    {
        if(DL_GPIO_readPins(encoder_gpio_E2B_PORT, encoder_gpio_E2B_PIN))   //上升沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_encoder_capture_L_PORT, encoder_gpio_encoder_capture_L_PIN))
            {
                distance_L--;
                distance_L_copy--;
            }
            else
            {
                distance_L++;
                distance_L_copy++;
            }
        }

        else   //下降沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_encoder_capture_L_PORT, encoder_gpio_encoder_capture_L_PIN))
            {
                distance_L++;
                distance_L_copy++;
            }
            else
            {
                distance_L--;
                distance_L_copy--;
            }
        }

        DL_GPIO_clearInterruptStatus(GPIOB, encoder_gpio_E2B_PIN);
    }

    //右轮编码器B相触发
    if(gpioB & encoder_gpio_E1B_PIN)
    {
        if(DL_GPIO_readPins(encoder_gpio_E1B_PORT, encoder_gpio_E1B_PIN))   //上升沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_encoder_capture_R_PORT, encoder_gpio_encoder_capture_R_PIN))
            {
                distance_R++;
                distance_R_copy++;
            }
            else
            {
                distance_R--;
                distance_R_copy--;
            }
        }

        else   //下降沿触发
        {
            if(DL_GPIO_readPins(encoder_gpio_encoder_capture_R_PORT, encoder_gpio_encoder_capture_R_PIN))
            {
                distance_R--;
                distance_R_copy--;
            }
            else
            {
                distance_R++;
                distance_R_copy++;
            }
        }

        DL_GPIO_clearInterruptStatus(GPIOB, encoder_gpio_E1B_PIN);
    }

} 


//传参函数
float get_wheel_L_distance(void)
{
    return distance_L;
}
float get_wheel_R_distance(void)
{
    return distance_R;
}
float get_wheel_L_angle_speed(void)
{
    return motor_L_angle_speed;
}
float get_wheel_R_angle_speed(void)
{
    return motor_R_angle_speed;
}
float get_wheel_L_speed(void)
{
    return wheel_L_speed;
}
float get_wheel_R_speed(void)
{
    return wheel_R_speed;
}
float get_car_speed(void)
{
    return car_speed;
}




//外部中断组中断
void GROUP1_IRQHandler(void)
{
    encoder_four_fold_frequency();
}


//定时器中断
void encoder_timer_INST_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(encoder_timer_INST)) {
        case DL_TIMER_IIDX_ZERO:

            encoder_four_fold_frequency_data_calculation();

            break;
        default:
            break;
    }
   
}