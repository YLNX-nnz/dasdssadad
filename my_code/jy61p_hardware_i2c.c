#include "ti_msp_dl_config.h"
#include "jy61p_hardware_i2c.h"
#include "my_hardware_i2c.h"
#include "delay.h"

static jy61p_struction jy61p_data = {0};

static uint8_t address = 0x50;
static uint8_t key_open_data[3] = {0x69,0x88,0xB5};
static uint8_t save_data[3] = {0x00,0x00,0x00};
static uint8_t calsw_data[3] = {0x01,0x04,0x00}; //航向角置零


static uint8_t angle_address = 0x3D;
static uint8_t angle_Rx_package[6] = {0};

void jy61p_hardware_i2c_Z_clear(void)
{
    hardware_i2c_write_data(address,key_open_data,3);
    delay_ms(100);
    hardware_i2c_write_data(address,calsw_data,3);
    delay_ms(100);
    hardware_i2c_write_data(address,save_data,3);
    delay_ms(100);
}

void jy61p_hardware_i2c_init(void)
{
   jy61p_hardware_i2c_Z_clear();
}


void jy61p_hardware_i2c_calculate(void)
{
    jy61p_data.roll  = (int16_t)((angle_Rx_package[1]<<8)|angle_Rx_package[0]) / 32768.0 * 180.0; //°
    jy61p_data.pitch = (int16_t)((angle_Rx_package[3]<<8)|angle_Rx_package[2]) / 32768.0 * 180.0; //°
    jy61p_data.yaw   = (int16_t)((angle_Rx_package[5]<<8)|angle_Rx_package[4]) / 32768.0 * 180.0; //°
}


void jy61p_hardware_i2c_process(void)
{
    hardware_i2c_receive_data(address,angle_address,angle_Rx_package,6);
    jy61p_hardware_i2c_calculate();
}



//以下是返回函数
float get_hard_jy61p_pitch(void)
{
    return jy61p_data.pitch;
}
float get_hard_jy61p_roll(void)
{
    return jy61p_data.roll;
}
float get_hard_jy61p_yaw(void)
{
    return jy61p_data.yaw;
}
int16_t get_hard_jy61p_ax(void)
{
    return jy61p_data.ax;
}
int16_t get_hard_jy61p_ay(void)
{
    return jy61p_data.ay;
}
int16_t get_hard_jy61p_az(void)
{
    return jy61p_data.az;
}
int16_t get_hard_jy61p_gx(void)
{
    return jy61p_data.gx;
}
int16_t get_hard_jy61p_gy(void)
{
    return jy61p_data.gy;
}
int16_t get_hard_jy61p_gz(void)
{
    return jy61p_data.gz;
}













// static uint8_t wei = 2;
// static uint8_t get_data_group[12] = {0};

// static int16_t yaw = 0;

// static void jy61p_read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group);

// //jy61p初始化
// void jy61p_i2c_init(void)
// {



// }

// //jy61p进程函数
// void jy61p_process(void)
// {
//     read_register(address,register_address,wei,get_data_group);

//     yaw = ((int16_t)get_data_group[1])<<8 | ((int16_t)get_data_group[0]);



// }


// static void jy61p_read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group)
// {

//     i2c_start();
//     i2c_write_byte(address);
//     i2c_write_byte(register_address);
    
    
//     i2c_start();
//     i2c_write_byte(address | 0x01);
//     for(uint8_t i = 0; i < wei; i++)
//     {
//         get_data_group[i] = i2c_get_byte();
//         if(i == wei-1)
//         {
//             send_response(1);
//         }
//         else
//         {
//             send_response(0);
//         }
//     }
//     i2c_stop();
// }
