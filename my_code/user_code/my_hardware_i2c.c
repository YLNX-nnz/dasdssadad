#include "ti_msp_dl_config.h"
#include "my_hardware_i2c.h"
#include "delay.h"


//  用的话只把下面这个改成自己的
//      I2C_MPU6050_INST

void hardware_i2c_write_data(uint8_t target_address,uint8_t* TxPacket,uint8_t I2C_TX_PACKET_SIZE)
{   
    while (
        DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
        ;

    DL_I2C_fillControllerTXFIFO(I2C_MPU6050_INST, TxPacket, I2C_TX_PACKET_SIZE);

    while (!(
        DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
        ;

    DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
        DL_I2C_CONTROLLER_DIRECTION_TX, I2C_TX_PACKET_SIZE);

    delay_us(5);

    if (DL_I2C_getControllerStatus(I2C_MPU6050_INST) & 
    DL_I2C_CONTROLLER_STATUS_ERROR)
    {
        // 断点
    }

    while (
        DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
        ;
    
}

void hardware_i2c_receive_data(uint8_t target_address,uint8_t register_address,uint8_t* RxPacket,uint8_t I2C_RX_PACKET_SIZE)
{   
    uint8_t TxPacket[1] = {register_address};

    while (
        DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
        ;

    // while (!(
    //     DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
    //     ;

    DL_I2C_fillControllerTXFIFO(I2C_MPU6050_INST, TxPacket, 1);

    // while (!(
    //     DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
    //     ;

    DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
        DL_I2C_CONTROLLER_DIRECTION_TX, 1);

    //delay_us(5);

    if (DL_I2C_getControllerStatus(I2C_MPU6050_INST) & 
    DL_I2C_CONTROLLER_STATUS_ERROR)
    {
        uint8_t error = 1;
    }

    while (
        DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
        ;

    // while (!(
    //     DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
    //     ;

    //delay_us(5);

    DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
        DL_I2C_CONTROLLER_DIRECTION_RX, I2C_RX_PACKET_SIZE);

    // 等待传输结束
    while (DL_I2C_getControllerStatus(I2C_MPU6050_INST) &
       DL_I2C_CONTROLLER_STATUS_BUSY);

    for (uint8_t i = 0; i < I2C_RX_PACKET_SIZE; i++) {
        while (DL_I2C_isControllerRXFIFOEmpty(I2C_MPU6050_INST))
            ;
        RxPacket[i] = DL_I2C_receiveControllerData(I2C_MPU6050_INST);
    }

}