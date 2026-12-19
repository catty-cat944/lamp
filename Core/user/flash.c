#include "flash.h"
#include "spi.h"
#include "led_pwm.h"


#define CS_LOW()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define CS_HIGH() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)

//`0x06` 写使能
//`0x9F` 读 ID
//`0x03` 读数据
//`0x02` 页写（一页 ≤256 字节）
//`0x20` 扇区擦除（4KB）
//`0x05` 读状态（查 BUSY）

//记录上一次LED状态
static uint8_t lastState = 0;


//等待Flash空闲
static uint8_t Flash_WaitBusy(void)
{
    uint8_t cmd = 0x05;
	//读状态寄存器
	
    uint8_t status = 0;
    uint32_t start = HAL_GetTick();

    do
    {
        CS_LOW();

        if(HAL_SPI_Transmit(&hspi1, &cmd, 1, 100U) != HAL_OK ||HAL_SPI_Receive(&hspi1, &status, 1, 100U) != HAL_OK)
        {
            CS_HIGH();
            return 0;
        }

        CS_HIGH();

        if(HAL_GetTick() - start >= 1000U)
        {
            return 0;
        }

    }while(status & 0x01U);

    return 1;
}


//写使能
static uint8_t Flash_WriteEnable(void)
{
    uint8_t cmd = 0x06;
    HAL_StatusTypeDef ret;

    CS_LOW();

    ret = HAL_SPI_Transmit(&hspi1, &cmd, 1, 100U);

    CS_HIGH();

    return ret == HAL_OK;
}


//读取LED状态
static uint8_t LoadLEDState(void)
{
    uint8_t readDataCmd[] = {0x03, 0x00, 0x00, 0x00};

    uint8_t ledState = 0xFF;

    if(Flash_WaitBusy()!=1)
    {
        return 0xFF;
    }

    CS_LOW();

    if(HAL_SPI_Transmit(&hspi1, readDataCmd, 4, 100U) != HAL_OK ||HAL_SPI_Receive(&hspi1, &ledState, 1, 100U) != HAL_OK)
    {
        ledState = 0xFF;
    }

    CS_HIGH();

    return ledState;
}


//保存LED状态
static uint8_t SaveLEDState(uint8_t ledState)
{
    uint8_t sectorErase[] = {0x20, 0x00, 0x00, 0x00};

    uint8_t pageProgCmd[] = {0x02, 0x00, 0x00, 0x00, ledState};

    HAL_StatusTypeDef ret;

    //等待空闲
    if(Flash_WaitBusy()!=1)
    {
        return 0;
    }

    //写使能
    if(Flash_WriteEnable()!=1)
    {
        return 0;
    }

    //扇区擦除
    CS_LOW();

    ret = HAL_SPI_Transmit(&hspi1, sectorErase, 4, 100U);

    CS_HIGH();

    if(ret != HAL_OK || !Flash_WaitBusy())
    {
        return 0;
    }

    //再次写使能
    if(!Flash_WriteEnable())
    {
        return 0;
    }

    //页编程
    CS_LOW();

    ret = HAL_SPI_Transmit(&hspi1, pageProgCmd, 5, 100U);

    CS_HIGH();

    if(ret != HAL_OK)
    {
        return 0;
    }

    return Flash_WaitBusy();
}


void Flash_Init(void)
{
    uint8_t ledState;
    uint8_t warm;
    uint8_t cold;

    CS_HIGH();
	HAL_Delay(10);

    ledState = LoadLEDState();

    //拆分暖光和冷光档位
    warm = ledState / 10U;
    cold = ledState % 10U;

    //首次使用Flash，默认关闭
    if(warm > 5U || cold > 5U)
    {
        warm = 0;
        cold = 0;
        ledState = 0;
    }


    if(warm != 0U)
    {
        LED_TurnOn_k1();
        LED_Bright_k1(warm * 200U);
    }
    else
    {
        LED_TurnOff_k1();
    }
    if(cold != 0U)
    {
        LED_TurnOn_k2();
        LED_Bright_k2(cold * 200U);
    }
    else
    {
        LED_TurnOff_k2();
    }

    lastState = ledState;
}


//检测LED状态是否发生变化
void Flash_Save(void)
{
    uint8_t warm = 0;
    uint8_t cold = 0;
    uint8_t ledState;

    static uint32_t last_tick = 0;

    //获取暖光档位
    if(LED_GetState_k1() == LED_ON_k1)
    {
        warm = get_ccr_k1() / 200U;
    }

    //获取冷光档位
    if(LED_GetState_k2() == LED_ON_k2)
    {
        cold = get_ccr_k2() / 200U;
    }

    ledState = warm * 10U + cold;
    if(ledState == lastState)
    {
        return;
    }
    if(HAL_GetTick() - last_tick < 200U)
    {
        return;
    }
    last_tick = HAL_GetTick();
    //状态发生变化，保存
    if(SaveLEDState(ledState))
    {
        lastState = ledState;
    }
}