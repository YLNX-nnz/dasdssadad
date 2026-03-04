
//此文件通信方式采用软件I2C
//此文件是比较正常的读取和解算mpu6050的值，没什么高级算法，并且有一定零飘
//建议用MPU6050文件夹下的mpu6050相关部分，那个带dmp库解算，并且用了dma，效率会高好多，缺点是启动后要静置5秒进行测算，否则z轴角度会一直飘

#ifndef MY_MPU6050_H
#define MY_MPU6050_H


void my_mpu6050_init(void);

void my_mpu6050_process(void);

void mpu6050_read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group);




//以下代码被废弃

// void MPU6050_write_byte(uint8_t target_address,uint8_t* TxPacket,uint8_t I2C_TX_PACKET_SIZE);

// void MPU6050_receive_byte(uint8_t target_address,uint8_t register_address,uint8_t* RxPacket,uint8_t I2C_RX_PACKET_SIZE);




#endif