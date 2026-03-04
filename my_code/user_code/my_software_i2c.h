//在mspm0g3507中，软件i2c暂时不可以用
//只有两个引脚可以被配置为开漏模式
//用dl库引脚配置模拟出来的i2c暂时不可用

#ifndef MY_SOFTWARE_I2C_H
#define MY_SOFTWARE_I2C_H

// address是从机地址
// register_address是寄存器地址
// wei是从机规定的寄存器位数  // 比如 JY61P陀螺仪规定一个寄存器16bit
// get_data_group是你自己定义的 uint8_t 类型的数组
void read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group);


void i2c_start(void);
void i2c_stop(void);
void i2c_write_byte(uint8_t data);
uint8_t i2c_get_byte(void);
void get_response(void);
void send_response(uint8_t measure);
#endif

