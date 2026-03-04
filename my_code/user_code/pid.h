#ifndef PID_H
#define PID_H

typedef struct my_pid 
{
    float target;
    float actual;

    float error_0;
    float error_1;
    float error_2;

    float p;
    float i;
    float d;

    float outcome;

    float error_ki;
    float error_kd;
    
} pid_configration;

//pid初始化
void pid_init(void);

//对pid赋值
void pid_data_init(pid_configration* pid,float p,float i,float d);

void pid_target_init(pid_configration* pid,float target);

void pid_actual_init(pid_configration* pid,float actual);

//清除累计误差
void pid_clear_ki(pid_configration* pid);

//进行一次pid运算
//放进pid_register_callback函数里(定时器多的话也可以不用PID的定时器)
void pid_timer_function(pid_configration* pid);

float pid_get_outcome(pid_configration* pid); 

//定时器队列
typedef void (*pid_timer_dut)(void);

//把函数放进pid定时器执行队列里
// cb  函数名
// sit  pid执行顺序 0——3
void pid_register_callback(pid_timer_dut cb,int32_t sit);


#endif