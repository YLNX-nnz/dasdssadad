#ifndef MOTOR_H
#define MOTOR_H


void motor_init(void);

void motor_w_L_pwm(int32_t pwm);

void motor_w_R_pwm(int32_t pwm);

void motor_STBY_change(void);


//电机启动按钮
typedef void (*motor_button_dut)(void);

//把函数放进机启动按钮执行队列里
// cb  函数名
// sit  pid执行顺序 0——3
void motor_button_register_callback(motor_button_dut cb,int32_t sit);



#endif