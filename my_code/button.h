#ifndef BUTTON_H
#define BUTTON_H

//2025年2月6日留言
//旋钮模块就是一坨大的，我这个精度极差,旋钮越靠右，波动越大
//打算用蓝牙模块+手机进行调参

//2025年2月20日留言
//DL_GPIO_readPins()这个函数返回的是位掩码，因此引脚一多，某些引脚高电平时的返回值赋值给uint8_t类型的变量不为一
//motor_button这个引脚声明就是这样，无论怎么改到剩下的能用的引脚，都会出现上面那个问题

//定义函数指针类型
typedef void (*button_cb_t)(void);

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
void button_register_callback(button_cb_t cb, int32_t sit);


void button_init(void);

void knob_swith_init(void);

//哪个按钮触发
//返回值为1到3，对应common_button 1——3
uint8_t get_which_button_set(void);

//回传旋钮adc的原始值
uint16_t get_switch_1_adc(void);

uint16_t get_switch_1_adc(void);

uint16_t get_switch_1_adc(void);

//在外部应该放在while(1)里
void knob_swith_loop(void);



#endif

