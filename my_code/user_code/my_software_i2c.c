//写给自己的提示
//  看头文件！！！

#include "ti_msp_dl_config.h"
#include "my_software_i2c.h"
#include "delay.h"


//应答位
//0为正常
//1为不正常
uint8_t respond = 1;
uint8_t data_group[64] = {0} ;



//SDA引脚设为输出模式
void SDA_out(void)
{
    DL_GPIO_initDigitalOutput(open_drain_gpio_sda_IOMUX);
    DL_GPIO_setPins(open_drain_gpio_PORT, open_drain_gpio_sda_PIN);
    DL_GPIO_enableOutput(open_drain_gpio_PORT, open_drain_gpio_sda_PIN);
}


//SDA引脚设为输入模式
void SDA_in(void)
{
    DL_GPIO_initDigitalInput(open_drain_gpio_sda_IOMUX);
}


static void delay8us(void)
{
    delay_us(8);
}
static void delay16us(void)
{
    delay_us(16);
}
static void delay32us(void)
{
    delay_us(32);
}


//向时钟线写0或者1
void SCL_w(uint8_t bit)
{
    if (bit == 1) 
    {
        DL_GPIO_setPins(open_drain_gpio_PORT, open_drain_gpio_scl_PIN);
    }
    else 
    {
        DL_GPIO_clearPins(open_drain_gpio_PORT, open_drain_gpio_scl_PIN);
    }
    //delay16us();
    
}

//当i2c通信不稳定时，在SDA_w用以下代码

// void SDA_release(void)
// {
//     SDA_in();   // 切输入模式 = 释放
// }

// void SDA_low(void)
// {
//     SDA_out();
//     DL_GPIO_clearPins(open_drain_gpio_PORT, open_drain_gpio_sda_PIN);
// }

//释放或拉低数据线
//写1：释放
//写0：拉低
//注意：每次接收一个字节或一个应答位前，都应该释放SDA（把数据线的控制权交给从机）
void SDA_w(uint8_t bit)
{
    SDA_out();
    if (bit == 1) 
    {
        DL_GPIO_setPins(open_drain_gpio_PORT, open_drain_gpio_sda_PIN);
        //SDA_release();
    }
    else 
    {
        DL_GPIO_clearPins(open_drain_gpio_PORT, open_drain_gpio_sda_PIN);
        //SDA_low();
    }
    //delay16us();
    
}


//读数据线
uint8_t SDA_r(void)
{
    SDA_in();
    if(DL_GPIO_readPins(open_drain_gpio_PORT, open_drain_gpio_sda_PIN) != 0)
    {   
        //delay16us();
        return 1;
    }
    else 
    {
        //delay16us();
        return 0;
    }

}




//发送起始位
void i2c_start(void)
{   
    SDA_out();
    SCL_w(0);
    SDA_w(1);
    SCL_w(1);
    //delay_us(5);
    SDA_w(0);
    //delay_us(5);
    SCL_w(0);
    //delay_us(5);
}
//发送停止位
void i2c_stop(void)
{   
    SDA_out();
    SCL_w(0);
    SDA_w(0);
    SCL_w(1);
    //delay_us(5);
    SDA_w(1);
    //delay_us(5);
}




//写一位数据
void i2c_write_bit(uint8_t bit)
{
    SDA_out();
    SDA_w(bit);
    //delay_us(2);
    SCL_w(1);
    //delay_us(5);
    SCL_w(0);
    //delay_us(5);
}

//读一位数据
uint8_t i2c_get_bit(void)
{
    SCL_w(0);
    //delay_us(5);
    SCL_w(1);
    //delay_us(5);
    uint8_t a = SDA_r();
    //delay_us(5);
    SCL_w(0);
    return a;
}

//每写一个字节后的应答
void get_response(void)
{   
    SCL_w(0);
    SDA_in();
    SCL_w(1);
    //delay_us(5);
    respond = SDA_r();
    SCL_w(0);
    SDA_out();

}

//每读一个字节后的应答
void send_response(uint8_t measure)
{   
    SDA_out();
    SCL_w(0);
    SDA_w(0);
    //delay_us(5);
    SDA_w(measure);
    SCL_w(1);
    //delay_us(5);
    SCL_w(0);
    SDA_w(1);
}


//写一个字节
void i2c_write_byte(uint8_t data)
{
    SDA_out();
    SCL_w(0);

    uint8_t state = 0;
    uint8_t qqc = 0x80;

    for(int i = 0;i<8;i++)
    {
        state = (qqc & data);

        if(state)
        {
            i2c_write_bit(1);
        }
        else 
        {
            i2c_write_bit(0);
        }

        qqc = qqc >> 1;
    }
}

//读一个字节
uint8_t i2c_get_byte(void)
{   
    SDA_in();

    uint8_t qqc = 0x80;
    uint8_t data = 0x00;

    for(int i = 0;i<8;i++)
    {
        if(i2c_get_bit())
        {
            data = (data | qqc);
        }
        else
        {
            data = (data & (~qqc));
        }

        qqc = qqc >> 1;
    }

    return data;

}




void read_register(uint8_t address, uint8_t register_address, uint8_t wei, uint8_t* get_data_group)
{
    i2c_start();
    i2c_write_byte(address);
    i2c_write_byte(0x6B);
    i2c_stop();

    //delay_ms(100);

    i2c_start();
    i2c_write_byte(address);
    i2c_write_byte(register_address);
    
    
    i2c_start();
    i2c_write_byte(address | 0x01);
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


// void open_jy61p(void)
// {
//     i2c_start();
//     i2c_write_byte(0xa0);
//     i2c_write_byte(0x69);
//     i2c_write_byte(0x88);
//     i2c_write_byte(0xb5);

//     i2c_write_byte(0x00);
//     i2c_write_byte(0x00);
//     i2c_write_byte(0x00);

//     i2c_stop();

// }