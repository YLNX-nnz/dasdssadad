
//jy61p因未知原因无法使用硬件I2C

#ifndef JY61P_HARDWARE_I2C_H
#define JY61P_HARDWARE_I2C_H

void jy61p_hardware_i2c_init(void);

void jy61p_hardware_i2c_process(void);

void jy61p_hardware_i2c_Z_clear(void);

typedef struct {
    float pitch;
    float roll;
    float yaw;
    int16_t ax;
    int16_t ay;
    int16_t az;
    int16_t gx;
    int16_t gy;
    int16_t gz;
} jy61p_struction;


//以下是返回函数
float get_hard_jy61p_pitch(void);
float get_hard_jy61p_roll(void);
float get_hard_jy61p_yaw(void);

int16_t get_hard_jy61p_ax(void);
int16_t get_hard_jy61p_ay(void);
int16_t get_hard_jy61p_az(void);

int16_t get_hard_jy61p_gx(void);
int16_t get_hard_jy61p_gy(void);
int16_t get_hard_jy61p_gz(void);

#endif
