
#include "tremo_it.h"
#include "tremo_gpio.h"
#include "timer.h"

extern void RadioOnDioIrq(void);
extern void RtcOnIrq(void);

extern gpio_t *g_int_wind_gpiox;
extern uint8_t g_int_wind_pin;
extern gpio_t *g_int_rain_gpiox;
extern uint8_t g_int_rain_pin;

extern volatile uint32_t g_gpio_interrupt_flag;

/**
 * @brief  This function handles NMI exception.
 * @param  None
 * @retval None
 */
void NMI_Handler(void)
{
}

/**
 * @brief  This function handles Hard Fault exception.
 * @param  None
 * @retval None
 */
void HardFault_Handler(void)
{

    /* Go to infinite loop when Hard Fault exception occurs */
    while (1) { }
}

/**
 * @brief  This function handles Memory Manage exception.
 * @param  None
 * @retval None
 */
void MemManage_Handler(void)
{
    /* Go to infinite loop when Memory Manage exception occurs */
    while (1) { }
}

/**
 * @brief  This function handles Bus Fault exception.
 * @param  None
 * @retval None
 */
void BusFault_Handler(void)
{
    /* Go to infinite loop when Bus Fault exception occurs */
    while (1) { }
}

/**
 * @brief  This function handles Usage Fault exception.
 * @param  None
 * @retval None
 */
void UsageFault_Handler(void)
{
    /* Go to infinite loop when Usage Fault exception occurs */
    while (1) { }
}

/**
 * @brief  This function handles SVCall exception.
 * @param  None
 * @retval None
 */
void SVC_Handler(void)
{
}

/**
 * @brief  This function handles PendSVC exception.
 * @param  None
 * @retval None
 */
void PendSV_Handler(void)
{
}

/**
 * @brief  This function handles SysTick Handler.
 * @param  None
 * @retval None
 */
void SysTick_Handler(void)
{
}

/**
 * @brief  This function handles PWR Handler.
 * @param  None
 * @retval None
 */
void PWR_IRQHandler()
{
}

/******************************************************************************/
/*                 Tremo Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_cm4.S).                                               */
/******************************************************************************/

void LORA_IRQHandler()
{
    RadioOnDioIrq();
}

void RTC_IRQHandler(void)
{
    RtcOnIrq();
}
TimerTime_t past,now,elapsed;
extern uint32_t wind_speed,wind_burst,rain;
void GPIO_IRQHandler(void)
{
    if (gpio_get_interrupt_status(g_int_wind_gpiox, g_int_wind_pin) == SET) {
        gpio_clear_interrupt(g_int_wind_gpiox, g_int_wind_pin);
        now=TimerGetCurrentTime();
        elapsed= now-past;

        if(elapsed<wind_burst){
            wind_burst=elapsed;
        }
        if(wind_speed==0){
            wind_speed=elapsed;
        }
        else{
            wind_speed=wind_speed+elapsed;//Add elapsed to speed
            wind_speed=wind_speed>>1;//Divide by 2
        }
    }
    if (gpio_get_interrupt_status(g_int_rain_gpiox, g_int_rain_pin) == SET) {
        gpio_clear_interrupt(g_int_rain_gpiox, g_int_rain_pin);
        rain=rain+1;
    }
}
