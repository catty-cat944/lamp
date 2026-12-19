#include "voice.h"
#include "usart.h"
#include "led_pwm.h"

//串口接收数据
static uint8_t voice_data = 0;

//保存语音指令
static volatile uint8_t voice_state = 0;


//语音初始化
void Voice_Init(void)
{
    HAL_UART_Receive_IT(&huart3, &voice_data, 1);
}


//语音接收完成
void Voice_Receive(void)
{
    voice_state = voice_data;

    //重新开启接收中断
    HAL_UART_Receive_IT(&huart3, &voice_data, 1);
}


//语音控制灯光
void Voice_Control(void)
{
    uint8_t state;
    uint16_t ccr;
    //uint32_t primask;

    //没有收到语音指令
    if(voice_state == 0)
    {
        return;
    }


    state = voice_state;
    voice_state = 0;


    switch(state)
{
    // 0x01：打开台灯
    // 0x03：切换到暖光
    case 0x01:
        LED_TurnOn_k1();
        LED_TurnOff_k2();
        break;

    case 0x03:
        LED_TurnOn_k1();
        LED_TurnOff_k2();
        break;

    // 0x02：关闭台灯
    case 0x02:
        LED_TurnOff_k1();
        LED_TurnOff_k2();
        break;

    // 0x04：切换到冷光
    case 0x04:
        LED_TurnOff_k1();
        LED_TurnOn_k2();
        break;

    // 0x05：亮度一档
    case 0x05:
        ccr = (state - 4U) * 200U;
        if(LED_GetState_k1() == LED_ON_k1)
        {
            LED_Bright_k1(ccr);
        }
        if(LED_GetState_k2() == LED_ON_k2)
        {
            LED_Bright_k2(ccr);
        }

        break;

    // 0x06：亮度二档
    case 0x06:
        ccr = (state - 4U) * 200U;
        if(LED_GetState_k1() == LED_ON_k1)
        {
            LED_Bright_k1(ccr);
        }


        if(LED_GetState_k2() == LED_ON_k2)
        {
            LED_Bright_k2(ccr);
        }
        break;

    case 0x07:
        ccr = (state - 4U) * 200U;
        if(LED_GetState_k1() == LED_ON_k1)
        {
            LED_Bright_k1(ccr);
        }

        if(LED_GetState_k2() == LED_ON_k2)
        {
            LED_Bright_k2(ccr);
        }

        break;

    // 0x08：亮度四档
    case 0x08:
        ccr = (state - 4U) * 200U;

        if(LED_GetState_k1() == LED_ON_k1)
        {
            LED_Bright_k1(ccr);
        }

        if(LED_GetState_k2() == LED_ON_k2)
        {
            LED_Bright_k2(ccr);
        }

        break; 

    // 0x09：亮度五档
    case 0x09:
        ccr = (state - 4U) * 200U;
        if(LED_GetState_k1() == LED_ON_k1)
        {
            LED_Bright_k1(ccr);
        }

        if(LED_GetState_k2() == LED_ON_k2)
        {
            LED_Bright_k2(ccr);
        }

        break;

    default:
        break;
}
}