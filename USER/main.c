#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "key.h"
#include <stdio.h>
/************************************************
 ALIENTEK 战舰STM32F103开发板 实验4
 串口实验-HAL库函数版
 技术支持：www.openedv.com
 淘宝店铺： http://eboard.taobao.com 
 关注微信公众平台微信号："正点原子"，免费获取STM32资料。
 广州市星翼电子科技有限公司  
 作者：正点原子 @ALIENTEK
************************************************/

int main(void)
{
	u8 len;	
	u16 times=0;
	
    HAL_Init();                    	 	//初始化HAL库    
    Stm32_Clock_Init(RCC_PLL_MUL9);   	//设置时钟,72M
	delay_init(72);               		//初始化延时函数
	uart_init(115200);					//初始化串口
	uart2_init(57600);				//初始化串口2
	LED_Init();							//初始化LED	
	KEY_Init();							//初始化按键
	
    while(1)
    {
			
       	if(USART_RX_STA&0x8000)
		{					   
			len=USART_RX_STA&0x3fff;//得到此次接收到的数据长度
			printf("\r\ntransfer:\r\n");
			for (u8 i =0; i<len; ++i) {
				printf("%02x",USART_RX_BUF[i]);
			}
			HAL_UART_Transmit(&UART2_Handler,(uint8_t*)USART_RX_BUF,len,1000);	//发送接收到的数据
			while(__HAL_UART_GET_FLAG(&UART1_Handler,UART_FLAG_TC)!=SET);		//等待发送结束
			printf("\r\n\r\n");//插入换行
			USART_RX_STA=0;
		}else
		{
			times++;
			if(times%500==0)
			{
				// printf("\r\nUSART COM TEST\r\n");
			}
			if(times%30==0)LED0=!LED0;//闪烁LED,提示系统正在运行.
			delay_ms(10);   
		} 

		if (times%1000==0) {

			printf("\r\nFrom Fingerprint Model: %d\r\n", USART2_RX_STA);
			for (u8 i =0; i<USART2_RX_STA; ++i) {
				printf("%02x",USART2_RX_BUF[i]);
			}
			printf("\r\n\r\n");//插入换行
			
			USART2_RX_STA=0;
			
		}
    }
}
