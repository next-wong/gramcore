#include "timebase.h"

#include "ch32v10x.h"
#include "debug.h"

// TIM2: 72MHz / 7200 = 10kHz, counting to 10 generates a 1ms interrupt
#define GC_TIMEBASE_PRESCALER (7200u - 1u)
#define GC_TIMEBASE_PERIOD (10u - 1u)

static volatile uint32_t g_millis = 0;

void timebase_init(void) {
  Delay_Init();

  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

  TIM_TimeBaseInitTypeDef time_base;
  time_base.TIM_Prescaler = GC_TIMEBASE_PRESCALER;
  time_base.TIM_Period = GC_TIMEBASE_PERIOD;
  time_base.TIM_ClockDivision = TIM_CKD_DIV1;
  time_base.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseInit(TIM2, &time_base);

  TIM_ClearFlag(TIM2, TIM_FLAG_Update);
  TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

  NVIC_InitTypeDef nvic;
  nvic.NVIC_IRQChannel = TIM2_IRQn;
  nvic.NVIC_IRQChannelPreemptionPriority = 3;
  nvic.NVIC_IRQChannelSubPriority = 0;
  nvic.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&nvic);

  TIM_Cmd(TIM2, ENABLE);
}

uint32_t time_millis(void) {
  return g_millis;
}

void time_delay_us(uint32_t microseconds) {
  Delay_Us(microseconds);
}

void time_delay_ms(uint32_t milliseconds) {
  Delay_Ms(milliseconds);
}

void TIM2_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void TIM2_IRQHandler(void) {
  if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    ++g_millis;
  }
}
