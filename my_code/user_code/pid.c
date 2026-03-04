#include "ti_msp_dl_config.h"
#include "pid.h"
#include "delay.h"

#define pid_timer_dut_wide 4


static pid_timer_dut pid_timer_dut_function[pid_timer_dut_wide] = {0};


//pid初始化
void pid_init(void)
{
    NVIC_EnableIRQ(pid_timer_INST_INT_IRQN);
    DL_Timer_startCounter(pid_timer_INST);
}

//数据更新
static void pid_data_updata(pid_configration* pid)
{
    pid->error_0 = pid->target - pid->actual;
    pid->error_1 = pid->error_0;
    pid->error_2 = pid->error_1;

    pid->error_ki = pid->error_0 + pid->error_ki;
    pid->error_kd = pid->error_0 - pid->error_1;

}

static void pid_limitation(pid_configration* pid)
{
    float out = pid->outcome;

    //积分限幅
    if(pid->error_ki > 600) {pid->error_ki = 600;}
    if(pid->error_ki < -600) {pid->error_ki = -600;}

    if(out >100) {out = 100;} 
    if(out <-100) {out = -100;} 
}


//位置式pid
void pid_location_updata(pid_configration* pid)
{
    pid_data_updata(pid);

    pid->outcome = pid->error_0*pid->p + pid->error_ki*pid->i + pid->error_kd*pid->d;
}

//增量式pid
void pid_increase_updata(pid_configration* pid)
{
    pid_data_updata(pid);

    pid->outcome = pid->p*(pid->error_0 - pid->error_1)
                 + pid->i*pid->error_0
                 + pid->d*(pid->error_0 - 2*pid->error_1 + pid->error_2);
              
}


//定义p  i  d
void pid_data_init(pid_configration* pid,float p,float i,float d)
{
    pid->p = p;
    pid->i = i;
    pid->d = d;

    pid->error_ki = 0;
    pid->error_kd = 0;
}

//
void pid_target_init(pid_configration* pid,float target)
{
    pid->target = target;
}


void pid_actual_init(pid_configration* pid,float actual)
{
    pid->actual = actual;
}


float pid_get_outcome(pid_configration* pid)
{
    return pid->outcome;
}

void pid_clear_ki(pid_configration* pid)
{
    pid->error_ki = 0;
}


void pid_register_callback(pid_timer_dut cb,int32_t sit)
{
    switch (sit) 
    {
        case 0: pid_timer_dut_function[0] = cb; break;
        case 1: pid_timer_dut_function[1] = cb; break;
        case 2: pid_timer_dut_function[2] = cb; break;
        case 3: pid_timer_dut_function[3] = cb; break;
        default:
            break;
    }        
}

//对pid进行运算得出outcome
void pid_timer_function(pid_configration* pid)
{
    pid_data_updata(pid);
    pid_location_updata(pid);   //位置式pid
    pid_limitation(pid);
}




//定时器中断
void pid_timer_INST_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(pid_timer_INST)) {
        case DL_TIMER_IIDX_ZERO:
        
           for(int i=0;i<pid_timer_dut_wide;i++)
           {
                if(pid_timer_dut_function[i] !=0)
                {
                    pid_timer_dut_function[i]();
                }      
           }

            break;
        default:
            break;
    }
   
}