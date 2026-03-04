//数据解算部分可以提高效率

#ifndef ENCODER_H
#define ENCODER_H

void encoder_init(void);

float get_wheel_L_distance(void);
float get_wheel_R_distance(void);

float get_wheel_L_angle_speed(void);
float get_wheel_R_angle_speed(void);

float get_wheel_L_speed(void);
float get_wheel_R_speed(void);

float get_car_speed(void);

#endif