#ifndef _INTERRUPT_H_
#define _INTERRUPT_H_

extern uint8_t enable_group1_irq;

void mpu6050_hardware_i2c_interrupt_init(void);

void jy61p_software_i2c_interrupt_init(void);


#endif  /* #ifndef _INTERRUPT_H_ */