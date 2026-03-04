#include "ti_msp_dl_config.h"
#include "motor.h"
#include "button.h"
#include "pid.h"
#include "Bluetooth.h"

#define resolution 10000

#define motor_button_dut_wide 4

motor_button_dut motor_button_dut_function[motor_button_dut_wide] = {0};

static void motor_button_callback_founction(void)
{
    for(uint8_t i=0;i<4;i++)
    {
        if(motor_button_dut_function[i] != 0)
        {
            motor_button_dut_function[i]();
        }
    }
}

//开关电机
void motor_STBY_change(void)
{
    motor_button_callback_founction();
    DL_GPIO_togglePins(motor_enable_gpio_PORT, motor_enable_gpio_PIN_1_PIN);
}


void motor_init(void)
{   
    //电机按钮触发
    button_register_callback(motor_STBY_change,0);

    //蓝牙按钮9触发
    Bluetooth_assistant_button_register_callback(motor_STBY_change,9);

    DL_TimerG_startCounter(motor_pwm_INST);
}




//设置pwm
//分辨率为 resolution 10000
static void control_pwm_L(int32_t pwm_L)
{   
    pwm_L = pwm_L * (resolution/100);
    DL_TimerG_setCaptureCompareValue(motor_pwm_INST,pwm_L,GPIO_motor_pwm_C0_IDX);
}

static void control_pwm_R(int32_t pwm_R)
{
    pwm_R = pwm_R * (resolution/100);
    DL_TimerG_setCaptureCompareValue(motor_pwm_INST,pwm_R,GPIO_motor_pwm_C1_IDX);
}



//正反转代码
static void wheel_L_back(void) //左轮正转
{
    DL_GPIO_setPins(motor_control_gpio_PORT, motor_control_gpio_BIN1_PIN);
    DL_GPIO_clearPins(motor_control_gpio_PORT, motor_control_gpio_BIN2_PIN);
}

static void wheel_L_front(void) //左轮反转
{
    DL_GPIO_clearPins(motor_control_gpio_PORT, motor_control_gpio_BIN1_PIN);
    DL_GPIO_setPins(motor_control_gpio_PORT, motor_control_gpio_BIN2_PIN);
}

static void wheel_R_back(void) //右轮正转
{
    DL_GPIO_setPins(motor_control_gpio_PORT, motor_control_gpio_AIN1_PIN);
    DL_GPIO_clearPins(motor_control_gpio_PORT, motor_control_gpio_AIN2_PIN);
}

static void wheel_R_front(void) //右轮反转
{
    DL_GPIO_clearPins(motor_control_gpio_PORT, motor_control_gpio_AIN1_PIN);
    DL_GPIO_setPins(motor_control_gpio_PORT, motor_control_gpio_AIN2_PIN);
}


//pwm  占空比  
void motor_w_L_pwm(int32_t pwm)
{
    if(pwm >= 0)
    {
        wheel_L_front();
        control_pwm_L(pwm);
    }
    else
    {
        wheel_L_back();
        control_pwm_L(-pwm);
    }
}

//pwm  占空比  
void motor_w_R_pwm(int32_t pwm)
{
    if(pwm >= 0)
    {
        wheel_R_front();
        control_pwm_R(pwm);
    }
    else
    {
        wheel_R_back();
        control_pwm_R(-pwm);
    }
}



void motor_button_register_callback(motor_button_dut cb,int32_t sit)
{
    switch (sit) 
    {
        case 0: motor_button_dut_function[0] = cb; break;
        case 1: motor_button_dut_function[1] = cb; break;
        case 2: motor_button_dut_function[2] = cb; break;
        case 3: motor_button_dut_function[3] = cb; break;
        default:
            break;
    }        
}
