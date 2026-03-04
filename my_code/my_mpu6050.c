#include "ti_msp_dl_config.h"
#include "my_mpu6050.h"
#include "delay.h"
#include "my_software_i2c.h"


static uint8_t target_address = 0x68;


//mpu6050初始化
void my_mpu6050_init(void)
{
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    i2c_write_byte(0x6b);   //启动地址
    get_response();   
    i2c_write_byte(0x00);   // 退出睡眠
    get_response();  
    i2c_stop();
    delay_ms(100);
}

//mpu6050进程函数
void my_mpu6050_process(void)
{

}


void mpu6050_read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group)
{

    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();  
    i2c_write_byte(register_address);
    get_response();  
    
    
    i2c_start();
    i2c_write_byte(address | 0x01);
    get_response();  
    
    for(uint8_t i = 0; i < wei; i++)
    {
        get_data_group[i] = i2c_get_byte();
        if(i == wei-1)
        {
            send_response(1);
        }
        else
        {
            send_response(0);
        }
    }
    i2c_stop();
}










//以下是hardware_i2c的内容,暂时废弃

// #define MPU6050_ADDR  0x68
// static uint8_t gTxPacket[2] = {0x6b};
// static uint8_t gRxPacket[10] = {0};


// void MPU6050_write_byte(uint8_t target_address,uint8_t* TxPacket,uint8_t I2C_TX_PACKET_SIZE)
// {   
//     while (
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
//         ;

//     DL_I2C_fillControllerTXFIFO(I2C_MPU6050_INST, TxPacket, I2C_TX_PACKET_SIZE);

//     while (!(
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
//         ;

//     DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
//         DL_I2C_CONTROLLER_DIRECTION_TX, I2C_TX_PACKET_SIZE);

//     //delay_us(5);

//     while (
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
//         ;
    
// }

// void MPU6050_receive_byte(uint8_t target_address,uint8_t register_address,uint8_t* RxPacket,uint8_t I2C_RX_PACKET_SIZE)
// {   
//     uint8_t TxPacket[1] = {register_address};

//     while (!(
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
//         ;

//     DL_I2C_fillControllerTXFIFO(I2C_MPU6050_INST, TxPacket, 1);

//     while (!(
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
//         ;

//     DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
//         DL_I2C_CONTROLLER_DIRECTION_TX, 1);

//     delay_us(5);

//     while (
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_BUSY)
//         ;

//     while (!(
//         DL_I2C_getControllerStatus(I2C_MPU6050_INST) & DL_I2C_CONTROLLER_STATUS_IDLE))
//         ;

//     delay_us(5);

//     DL_I2C_startControllerTransfer(I2C_MPU6050_INST, target_address,
//         DL_I2C_CONTROLLER_DIRECTION_RX, I2C_RX_PACKET_SIZE);

//     for (uint8_t i = 0; i < I2C_RX_PACKET_SIZE; i++) {
//         while (DL_I2C_isControllerRXFIFOEmpty(I2C_MPU6050_INST))
//             ;
//         RxPacket[i] = DL_I2C_receiveControllerData(I2C_MPU6050_INST);
//     }

// }





















