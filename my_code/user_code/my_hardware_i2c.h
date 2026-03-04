
//这个文件的函数可以用于所有I2C通信的模块

//2026年2月23日留言
//因为未知原因，不可用于jy61p陀螺仪模块，通信时会出现卡顿和卡死等问题

#ifndef MY_HARDWARE_I2C_H
#define MY_HARDWARE_I2C_H

//  写寄存器数据
//  target_address ：目标地址
//  TxPacket ：要发的数据包，一般是一个寄存器地址+要写入的数据（注意！目前支持写入的数据最多7个）
//  I2C_TX_PACKET_SIZE ：数据长度，最多为8
void hardware_i2c_write_data(uint8_t target_address,uint8_t* TxPacket,uint8_t I2C_TX_PACKET_SIZE);

//  读寄存器数据
//  target_address ：目标地址
//  register_address ：要读的寄存器的地址
//  RxPacket ：要收的数据包
//  I2C_RX_PACKET_SIZE ：数据长度
void hardware_i2c_receive_data(uint8_t target_address,uint8_t register_address,uint8_t* RxPacket,uint8_t I2C_RX_PACKET_SIZE);




#endif