#include "ti_msp_dl_config.h"
#include "idle_interrupt.h"

#define idle_timer_dut_wide 5

static idle_interrupt_dut idle_timer_dut_function[idle_timer_dut_wide] = {0}; 


void idle_interrupt_init(void)
{
    DL_TimerA_startCounter(idle_timer_INST);
    NVIC_EnableIRQ(idle_timer_INST_INT_IRQN);
}



void idle_interrupt_register_callback(idle_interrupt_dut cb,int32_t sit)
{
    switch (sit) 
    {
        case 0: idle_timer_dut_function[0] = cb; break;
        case 1: idle_timer_dut_function[1] = cb; break;
        case 2: idle_timer_dut_function[2] = cb; break;
        case 3: idle_timer_dut_function[3] = cb; break;
        case 4: idle_timer_dut_function[4] = cb; break;
        default:
            break;
    }        
}


//定时器中断
void idle_timer_INST_IRQHandler(void)
{
    switch (DL_TimerA_getPendingInterrupt(idle_timer_INST)) {
        case DL_TIMER_IIDX_ZERO:
        
           for(uint8_t i=0;i<idle_timer_dut_wide;i++)
           {
                if(idle_timer_dut_function[i] !=0)
                {
                    idle_timer_dut_function[i]();
                }      
           }

            break;
        default:
            break;
    }
   
}