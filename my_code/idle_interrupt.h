
//这是一个空闲的定时器，可以把各种执行时间短的或者不能被打断的程序丢进这个定时器的中断里，每100ms执行一次中断

#ifndef IDLE_INTERRUPT
#define IDLE_INTERRUPT

void idle_interrupt_init(void);

//定时器队列
typedef void (*idle_interrupt_dut)(void);

//把函数放进空闲定时器执行队列里
// cb  函数名
// sit  空闲定时器执行顺序 0——4
void idle_interrupt_register_callback(idle_interrupt_dut cb,int32_t sit);

#endif