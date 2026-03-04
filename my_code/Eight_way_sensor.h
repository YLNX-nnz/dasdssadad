#ifndef EIGHT_WAY_SENSOR_H
#define EIGHT_WAY_SENSOR_H

void Eight_way_sensor_init(void);

//获取不同位置转化得到的数字值，分辨率为5
//CH1————CH8
//  -35 -25 -15 -5   5 15 25 35
int32_t get_Eight_way_data(void);

//获取是否检测到线
uint8_t get_has_line_been_detected(void);

#endif