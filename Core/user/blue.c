#include "blue.h"
#include "usart.h"
#include "led_pwm.h"
#include "voice.h"

static uint8_t dataRcvd = 0;
//存银行一个字符ascll值
static uint8_t step = 0;
static uint8_t warm_temp = 0;
static volatile uint8_t blue_state = 0xFF;
//蓝牙接收到的复合状态,初始取极大
//为什么用volatile?

//蓝牙初始化
void Blue_Init(void)
{
    HAL_UART_Receive_IT(&huart1, &dataRcvd, 1);
}


//串口接收完成中断回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        if(dataRcvd == '#')
        {
            step = 1;
        }
        else if(dataRcvd >= '0' && dataRcvd <= '5')
        {

            if(step == 1)
            {
                warm_temp = dataRcvd - '0';

                step = 2;
            }

            else if(step == 2)
            {
                blue_state = warm_temp * 10U+ (dataRcvd - '0');

                step = 0;
            }
        }
        else
        {
            step = 0;
        }

        //重新开启串口接收中断
        HAL_UART_Receive_IT(&huart1, &dataRcvd, 1);

    }
	else if(huart->Instance == USART3)
    {
        Voice_Receive();
    }
}


//串口接收错误处理
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        step = 0;

        if(huart->RxState == HAL_UART_STATE_READY)
        {
            HAL_UART_Receive_IT(&huart1, &dataRcvd, 1);
        }
		
    }
	 else if(huart->Instance == USART3)
    {
        if(huart->RxState == HAL_UART_STATE_READY)
        {
            Voice_Init();
        }
	}
}

void Blue_Control(void)
{
    uint8_t warm;
    uint8_t cold;
    uint8_t state;

    //没有收到新指令
    if(blue_state == 0xFF)
    {
        return;
    }
    state = blue_state;
    blue_state = 0xFF;
    warm = state / 10U;
    cold = state % 10U;

	
	
    if(warm == 0U)
    {
        LED_TurnOff_k1();
    }
    else
    {
        LED_TurnOn_k1();

        LED_Bright_k1(warm * 200U);
    }

    //控制冷光
    if(cold == 0U)
    {
        LED_TurnOff_k2();
    }
    else
    {
        LED_TurnOn_k2();
        LED_Bright_k2(cold * 200U);
    }
}