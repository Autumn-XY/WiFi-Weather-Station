#include "systick.h"

void delay_ms(u32 ms)
{
    SysTick->CTRL &=~ (1<<2);                    // 关闭计数器
    SysTick->LOAD = ms*9000-1;             // 设置重装值（9000个时钟周期 = 1ms）
		SysTick->VAL  = 0;                    // 清零计数器
    SysTick->CTRL |= (1 << 0);            // 使能计数器

    while (!(SysTick->CTRL & (1 << 16))); // 等待计数完成（COUNTFLAG置位）
    
    SysTick->CTRL &=~(1<<0);                    // 关闭计数器（可选）
}

void delay_us(u32 us)
{
    SysTick->CTRL &= ~(1 << 2);  // 选择外部时钟源（HCLK/8，72MHz/8=9MHz → 1us=9个时钟周期）
    SysTick->LOAD = us * 9 - 1;  // 设置重装值，9个时钟周期=1us
    SysTick->VAL  = 0;           // 清零当前计数值
    SysTick->CTRL |= (1 << 0);   // 使能SysTick计数器
    
    while (!(SysTick->CTRL & (1 << 16)));  // 等待计数完成标志位
    
    SysTick->CTRL &= ~(1 << 0);  // 关闭计数器
}

volatile uint32_t g_ms = 0;   // 全局 1 ms 计数

/* SysTick 中断里累加 */
void SysTick_Handler(void)
{
    g_ms++;
}
