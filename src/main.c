/**
 * f407-min  ·  A1 第 1 步 / u5
 *
 * 目标：同一件事（把 PF9 拉高再拉低），两种写法，量出各自的耗时。
 *
 *   A 写法：GPIOF->BSRR = (1u << 9);      一条 store
 *   B 写法：GPIOF->ODR |= (1u << 9);      load + 改 + store
 *
 * 计时用 DWT->CYCCNT —— Cortex-M4 内核自带的周期计数器，CPU 走一个周期它加 1。
 * 不用示波器，不用逻辑分析仪。
 *
 * 当前 SYSCLK = HSI 16MHz → 1 个周期 = 62.5ns
 *
 * 规则：只引 CMSIS 器件头，不引任何 HAL / 标准库头。
 */

#include "stm32f407xx.h"

#define N 1000      /* 每组循环次数：摊薄循环开销，把单次差异放大到看得见 */

volatile uint32_t g_bsrr_cycles;   /* A：1000 次循环总共花了多少周期 */
volatile uint32_t g_odr_cycles;    /* B：同上 */

int main(void)
{
    uint32_t i;

    /* 0. 前置：PF9/PF10 配成输出（同 u3） */
    RCC->AHB1ENR |= (1u << 5);
    GPIOF->MODER &= ~((3u << 18) | (3u << 20));
    GPIOF->MODER |=  ((1u << 18) | (1u << 20));

    /* 1. 打开 DWT 周期计数器
          DEMCR.TRCENA  是总闸，这道不开，CYCCNT 一动不动
          CTRL.CYCCNTENA 是分闸，只管 CYCCNT 这一个计数器 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;

    /* 2. A 组：BSRR，两次都是单条 store */
    DWT->CYCCNT = 0;
    for (i = 0; i < N; i++)
    {
        GPIOF->BSRR = (1u << 9);    /* PF9 → 高（灭） */
        GPIOF->BSRR = (1u << 25);   /* PF9 → 低（亮） */
    }
    g_bsrr_cycles = DWT->CYCCNT;

    /* 3. B 组：ODR，每次都得先把值读回来才能改 */
    DWT->CYCCNT = 0;
    for (i = 0; i < N; i++)
    {
        GPIOF->ODR |=  (1u << 9);   /* load → orr → store */
        GPIOF->ODR &= ~(1u << 9);   /* load → and → store */
    }
    g_odr_cycles = DWT->CYCCNT;

    while (1)
    {
        /* 停在这里，灯是亮的（B 组最后一步把 PF9 拉低了） */
    }
}
