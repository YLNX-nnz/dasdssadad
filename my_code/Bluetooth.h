
//本蓝牙模块用的是HC-04
//手机上的蓝牙助手用的是江协科技——串口助手，滑杆部分的代码是按着江协蓝牙助手的设计去写的


#ifndef BLUETOOTH_H
#define BLUETOOTH_H


void Bluetooth_init(void);


typedef void (*Bluetooth_assistant_button)(void);

//  Bluetooth_assistant_button: 函数指针类型
//  sit:  0   蓝牙按钮1  
//  sit:  1   蓝牙按钮2  
//  sit:  2   蓝牙按钮3  
//  sit:  3   蓝牙按钮4  
//  sit:  4   蓝牙按钮5  
//  sit:  5   蓝牙按钮6  
//  sit:  6   蓝牙按钮7  
//  sit:  7   蓝牙按钮8  
//  sit:  8   蓝牙按钮9  
//  sit:  9   蓝牙按钮10  
void Bluetooth_assistant_button_register_callback(Bluetooth_assistant_button cb,int32_t sit);


//
//  sit:  1   滑杆1的值  
//  sit:  2   滑杆2的值   
//  sit:  3   滑杆3的值   
//  sit:  4   滑杆4的值   
//  sit:  5   滑杆5的值   
//  sit:  6   滑杆6的值   
//  sit:  7   滑杆7的值   
//  sit:  8   滑杆8的值   
//  sit:  9   滑杆9的值   
int get_slider_data(uint8_t sit);



#endif