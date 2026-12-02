/**
 * f407-min  ·  A1 第 1 步 / u2
 *
 * 本步目标：证明工程能编译、能下载、调试器能停在 main。
 * 这一步不点亮任何东西——空循环即可，灯留给 u3 / u4。
 *
 * 规则：只引 CMSIS 器件头，不引任何 HAL / 标准库头。
 */

#include "stm32f407xx.h"    /* 若这一行报错，说明 Options → C/C++ → Define 没填 STM32F407xx */

int main(void)
{
    while (1)
    {
        /* u3 起在这里写 RCC / GPIOF 寄存器 */
    }
}
 