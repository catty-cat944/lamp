# include "time.h"
# include "main.h"
# include "OLED.h"
static uint8_t time_hour=0;
static uint8_t time_minute=0;
static uint8_t time_second=0;

static uint8_t  display_flag=1;

static uint32_t last_tick=0;



void Time_Init(uint8_t hour,uint8_t minute ,uint8_t second)
{
	if (hour >23U||minute>59U||second>59U)
	{
		return ;
	}
	time_hour =hour ;
	time_minute =minute ;                 
	time_second =second ;
    display_flag = 1U;

}

//更新时间并显示
void Time_Display(void )
{
	volatile uint32_t now_tick=HAL_GetTick ();
	uint32_t total_second=0;
	uint32_t elapsed_second = (uint32_t )(now_tick -last_tick)/1000;
	if(elapsed_second !=0)
	{
		//对比last_tick=HAL_GetTick(),,,保留不足1000ms的部分
		last_tick += elapsed_second * 1000U;
		total_second =(uint32_t )time_hour *3600+(uint32_t )time_minute*60+time_second +elapsed_second ;
		time_hour =total_second /3600;
		time_minute =total_second %3600/60;
		time_second =total_second %60;
		
		display_flag=1;
	
	
	}
	
	
	if(display_flag )
	{
		OLED_BeginUpdate();
		OLED_ShowNum(2, 1, time_hour , 2);
		OLED_ShowString(2,3,":");
		OLED_ShowNum(2, 4, time_minute , 2);
		OLED_ShowString(2,6,":");
		OLED_ShowNum(2, 7, time_second , 2);
		OLED_EndUpdate();
		
		//display_flag始终为1,加一行
		display_flag=0;
	}

}


