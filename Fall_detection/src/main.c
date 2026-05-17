/**
 * Fall Detection Device — STM32 Nucleo F072RB
 * Phase 0: Blink test — confirms toolchain is working
 *
 * LED LD2 is on PA5 (onboard green LED on Nucleo F072RB)
 * Expected behaviour: LED blinks every 500ms
 */

#include "stm32f0xx_hal.h"

/* ── Forward declarations ─────────────────────────────────────────────── */
void SystemClock_Config(void);

/* ── Main ─────────────────────────────────────────────────────────────── */
int main(void)
{
    /* Init HAL — always first */
    HAL_Init();

    /* Configure system clock to 48 MHz */
    SystemClock_Config();

    /* Enable GPIOA clock */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* Configure PA5 as push-pull output (onboard LED LD2) */
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin   = GPIO_PIN_5;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* Blink loop */
    while (1)
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        HAL_Delay(500);   /* 500 ms on, 500 ms off */
    }
}

/* ── System clock config — 48 MHz using HSI + PLL ────────────────────── */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    /* Enable HSI and configure PLL to reach 48 MHz */
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState       = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState   = RCC_PLL_ON;
    osc.PLL.PLLSource  = RCC_PLLSOURCE_HSI;
    osc.PLL.PLLMUL     = RCC_PLL_MUL6;
    osc.PLL.PREDIV     = RCC_PREDIV_DIV1;
    HAL_RCC_OscConfig(&osc);

    /* Select PLL as system clock, set bus prescalers */
    clk.ClockType      = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                         RCC_CLOCKTYPE_PCLK1;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1);
}