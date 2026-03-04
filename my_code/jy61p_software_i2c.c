#include "ti_msp_dl_config.h"
#include "jy61p_software_i2c.h"
#include "my_software_i2c.h"
#include "delay.h"

static jy61p_struct jy61p_data = {0};

static uint8_t target_address = 0x50;
static uint8_t angle_address = 0x3D;    //角度寄存器地址
static uint8_t acceleration_address = 0x34;    //加速度寄存器地址
static uint8_t angle_velocity_address = 0x37;  //角速度寄存器地址

static uint8_t angle_array[6] = {0};
static uint8_t acceleration_array[6] = {0};
static uint8_t angle_velocity_array[6] = {0};

static void get_angle(void);    //获取角度
static void get_acceleration(void);   //获取加速度  
static void get_angle_velocity(void);  //获取角速度

//航向角归零
void jy61p_software_i2c_Z_clear(void)
{   
    //发送从机地址
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    //解锁寄存器
    i2c_write_byte(0x69);
    get_response();
    i2c_write_byte(0x88);
    get_response();
    i2c_write_byte(0xB5);
    get_response();
    i2c_stop();


    //发送从机地址
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    //航向角归零
    i2c_write_byte(0x01);
    get_response();
    i2c_write_byte(0x04);
    get_response();
    i2c_write_byte(0x00);
    get_response();
    i2c_stop();


    //发送从机地址
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    //保存配置
    i2c_write_byte(0x00);
    get_response();
    i2c_write_byte(0x00);
    get_response();
    i2c_write_byte(0x00);
    get_response();
    i2c_stop();

}



void jy61p_software_i2c_init(void)
{
    jy61p_software_i2c_Z_clear();
    NVIC_EnableIRQ(gyro_timer_INST_INT_IRQN);
    DL_Timer_startCounter(gyro_timer_INST);
}


void jy61p_software_i2c_calculate(void)
{
    jy61p_data.pitch  = (int16_t)((angle_array[1]<<8) | angle_array[0]) / 32768.0 * 180.0; //°
    jy61p_data.roll = (int16_t)((angle_array[3]<<8) | angle_array[2]) / 32768.0 * 180.0; //°
    jy61p_data.yaw   = (int16_t)((angle_array[5]<<8) | angle_array[4]) / 32768.0 * 180.0; //°

    jy61p_data.ax = (int16_t)((acceleration_array[1]<<8) | acceleration_array[0]) / 2.048; //mg
    jy61p_data.ay = (int16_t)((acceleration_array[3]<<8) | acceleration_array[2]) / 2.048; //mg
    jy61p_data.az = (int16_t)((acceleration_array[5]<<8) | acceleration_array[4]) / 2.048; //mg

    jy61p_data.gx = (int16_t)((angle_velocity_array[1]<<8) | angle_velocity_array[0]) / 16.384; //°/S
    jy61p_data.gy = (int16_t)((angle_velocity_array[3]<<8) | angle_velocity_array[2]) / 16.384; //°/S
    jy61p_data.gz = (int16_t)((angle_velocity_array[5]<<8) | angle_velocity_array[4]) / 16.384; //°/S
}


void jy61p_software_i2c_process(void)
{
    get_angle();
    get_acceleration();
    get_angle_velocity();
    jy61p_software_i2c_calculate();
}


static void get_angle(void)
{
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    i2c_write_byte(angle_address);
    get_response();

    i2c_start();
    i2c_write_byte((target_address<<1) | 0x01);
    get_response();

    for(uint8_t i=0;i<6;i++)
    {
        angle_array[i] = i2c_get_byte();

        if(i == 5)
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

static void get_acceleration(void)
{
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    i2c_write_byte(acceleration_address);
    get_response();

    i2c_start();
    i2c_write_byte((target_address<<1) | 0x01);
    get_response();

    for(uint8_t i=0;i<6;i++)
    {
        acceleration_array[i] = i2c_get_byte();

        if(i == 5)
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
static void get_angle_velocity(void)
{
    i2c_start();
    i2c_write_byte((target_address<<1) | 0x00);
    get_response();
    i2c_write_byte(angle_velocity_address);
    get_response();

    i2c_start();
    i2c_write_byte((target_address<<1) | 0x01);
    get_response();

    for(uint8_t i=0;i<6;i++)
    {
        angle_velocity_array[i] = i2c_get_byte();

        if(i == 5)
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


//以下是返回函数
float get_soft_jy61p_pitch(void)
{
    return jy61p_data.pitch;
}
float get_soft_jy61p_roll(void)
{
    return jy61p_data.roll;
}
float get_soft_jy61p_yaw(void)
{
    return jy61p_data.yaw;
}
int16_t get_soft_jy61p_ax(void)
{
    return jy61p_data.ax;
}
int16_t get_soft_jy61p_ay(void)
{
    return jy61p_data.ay;
}
int16_t get_soft_jy61p_az(void)
{
    return jy61p_data.az;
}
int16_t get_soft_jy61p_gx(void)
{
    return jy61p_data.gx;
}
int16_t get_soft_jy61p_gy(void)
{
    return jy61p_data.gy;
}
int16_t get_soft_jy61p_gz(void)
{
    return jy61p_data.gz;
}






