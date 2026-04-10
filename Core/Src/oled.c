#include "main.h"
#include "oled.h"

extern I2C_HandleTypeDef hi2c1;

// OLED字库
static const uint8_t OLED_Font[][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 空格
    {0x00,0x00,0x3E,0x5B,0x4F,0x5B,0x3E,0x00}, // !
    {0x00,0x00,0x00,0x42,0x7F,0x40,0x00,0x00}, // "
    {0x00,0x00,0x42,0x61,0x51,0x49,0x46,0x00}, // #
    {0x00,0x00,0x21,0x41,0x45,0x4B,0x31,0x00}, // $
    {0x00,0x00,0x18,0x14,0x12,0x7F,0x10,0x00}, // %
    {0x00,0x00,0x27,0x45,0x45,0x45,0x39,0x00}, // &
    {0x00,0x00,0x3C,0x4A,0x49,0x49,0x30,0x00}, // *
    {0x00,0x00,0x01,0x71,0x09,0x05,0x03,0x00}, // (
    {0x00,0x00,0x36,0x49,0x49,0x49,0x36,0x00}, // )
    {0x00,0x00,0x06,0x49,0x49,0x29,0x1E,0x00}  // *
};

static uint8_t OLED_GRAM[128][8];

void OLED_WriteCmd(uint8_t cmd) {
    HAL_I2C_Mem_Write(&hi2c1, 0x78<<1, 0x00, I2C_MEMADD_SIZE_8BIT, &cmd, 1, 100);
}

void OLED_WriteData(uint8_t data) {
    HAL_I2C_Mem_Write(&hi2c1, 0x78<<1, 0x40, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
}

// 初始化
void OLED_Init(void) {
    HAL_Delay(100);
    OLED_WriteCmd(0xAE); // 关闭显示
    OLED_WriteCmd(0xD5); // 设置时钟分频
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8); // 设置驱动路数
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3); // 设置显示偏移
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40); // 设置显示开始行
    OLED_WriteCmd(0x8D); // 电荷泵设置
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0x20); // 设置内存寻址模式
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0xA1); // 段重定义设置
    OLED_WriteCmd(0xC8); // COM扫描方向
    OLED_WriteCmd(0xDA); // 设置COM硬件引脚配置
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81); // 对比度设置
    OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xD9); // 设置预充电周期
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDB); // 设置VCOMH取消选择级别
    OLED_WriteCmd(0x30);
    OLED_WriteCmd(0xA4); // 全局显示开启
    OLED_WriteCmd(0xA6); // 设置显示方式为正常显示
    OLED_WriteCmd(0xAF); // 开启显示
    OLED_Clear();
}

// 清屏
void OLED_Clear(void) {
    uint8_t i,j;
    for(i=0;i<8;i++) {
        for(j=0;j<128;j++) {
            OLED_GRAM[j][i] = 0;
        }
    }
    OLED_Refresh();
}

// 刷新显示
void OLED_Refresh(void) {
    uint8_t i,j;
    for(i=0;i<8;i++) {
        OLED_WriteCmd(0xB0+i);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for(j=0;j<128;j++) {
            OLED_WriteData(OLED_GRAM[j][i]);
        }
    }
}

// 显示字符
void OLED_ShowChar(uint8_t x, uint8_t y, char ch) {
    uint8_t i;
    if(ch < ' ' || ch > '~') ch = ' ';
    ch -= ' ';
    for(i=0;i<8;i++) {
        OLED_GRAM[x+i][y] = OLED_Font[ch][i];
    }
}

// 显示字符串
void OLED_ShowString(uint8_t x, uint8_t y, char *str) {
    uint8_t i=0;
    while(str[i] != '\0') {
        OLED_ShowChar(x+i*8, y, str[i]);
        i++;
    }
}

// 显示数字
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len) {
    uint8_t i,t;
    for(i=0;i<len;i++) {
        t = num / 10000;
        num = num * 10 % 100000;
        OLED_ShowChar(x+i*8, y, t+'0');
    }
}
