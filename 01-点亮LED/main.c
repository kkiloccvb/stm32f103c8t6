#include "stm32f10x.h"

int main(void)
{
	// 1. 使能 GPIOC 时钟
			RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	// 2. 配置 PC13
			GPIO_InitTypeDef gpio;
			gpio.GPIO_Pin   = GPIO_Pin_13;// Pin 13
			gpio.GPIO_Speed  = GPIO_Speed_50MHz;// 输出速度 50MHz
			gpio.GPIO_Mode   = GPIO_Mode_Out_PP;// 推挽输出 Push-Pull
			GPIO_Init(GPIOC, &gpio);
	// 3. 点亮 LED（PC13 低电平亮）
			GPIO_ResetBits(GPIOC, GPIO_Pin_13);// 输出 0 → LED 亮
	// GPIO_SetBits(GPIOC, GPIO_Pin_13);  // 输出 1 → LED 灭
    while (1) {
        // LED 先亮在这里，后面的课程再改闪烁
    }
}
