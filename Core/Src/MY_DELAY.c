/******************************************
*******************************************
文件：MY_DELAY.c
功能：延时相关接口
创建时间：2021-07-26 宋宏昊
最后修改：2021-07-26 宋宏昊
参考：1、https://zhuanlan.zhihu.com/p/349024420
*******************************************
******************************************/
#include "MY_DELAY.h"

/******************************************
名称：my_delay_ms
功能：ms级延时
参数：延时时间（ms）
返回值：无
说明：无
******************************************/
void my_delay_ms(uint16_t n)
{
	HAL_Delay(n);															//使用HAL库的延时函数
}
///******************************************
//名称：my_delay_us_init
//功能：us级延时初始化
//参数：系统时钟（例如：）
//返回值：无
//说明：无
//******************************************/
//void my_delay_us_init(uint8_t SYSCLK)
//{
//     fac_us=SYSCLK; 
//}
/******************************************
名称：my_delay_us
功能：us级延时
参数：延时时间（us）
返回值：无
说明：无
******************************************/
void my_delay_us(uint32_t n)
{
	uint32_t startval,tickn,delays,wait, sysc;

	startval = SysTick->VAL;
	tickn = HAL_GetTick();
	sysc = HAL_RCC_GetSysClockFreq() / 1000;  //SystemCoreClock / (1000U / uwTickFreq);
	delays =n * sysc/1000; //sysc / 1000 * udelay;
	if(delays > startval)
	{
		while(HAL_GetTick() == tickn);
		wait = sysc + startval - delays;
		while(wait < SysTick->VAL);
	}
	else
	{
		wait = startval - delays;
		while(wait < SysTick->VAL && HAL_GetTick() == tickn);
	}
}