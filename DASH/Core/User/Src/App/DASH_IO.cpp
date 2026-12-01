#include "App/DASH_IO.hpp"
#include "App/DASH_RTD.hpp"
#include "main.h"
#include "stm32u5xx_hal.h"
#include "stm32u5xx_hal_gpio.h"

static uint32_t end_buzzer_tick = 0;

static IO_States_t state = {.switch_coolant_pump = false,
                            .switch_radiator_fan = false,
                            .switch_accumulator_fans = false,
                            .switch_logging = false,
                            .button_rtd = false,
                            .button_2 = false,
                            .button_3 = false,
                            .button_4 = false,
                            .buzzer_enabled = false};

// MARK: Switches
void FEB_IO_Update_GPIO(void)
{
  state.button_3 = !HAL_GPIO_ReadPin(BUTTON1_GPIO_Port, BUTTON1_Pin);
  state.button_2 = !HAL_GPIO_ReadPin(BUTTON2_GPIO_Port, BUTTON2_Pin);
  state.button_rtd = !HAL_GPIO_ReadPin(BUTTON3_GPIO_Port, BUTTON3_Pin);
  state.button_4 = !HAL_GPIO_ReadPin(BUTTON4_GPIO_Port, BUTTON4_Pin);

  state.switch_coolant_pump = !HAL_GPIO_ReadPin(SWITCH1_A_GPIO_Port, SWITCH1_A_Pin);
  state.switch_radiator_fan = !HAL_GPIO_ReadPin(SWITCH2_A_GPIO_Port, SWITCH2_A_Pin);
  state.switch_accumulator_fans = !HAL_GPIO_ReadPin(SWITCH3_A_GPIO_Port, SWITCH3_A_Pin);
  state.switch_logging = !HAL_GPIO_ReadPin(SWITCH4_A_GPIO_Port, SWITCH4_A_Pin);

  FEB_IO_Update_Buzzer();
}

// MARK: Buzzer
void FEB_IO_Set_Buzzer(bool new_state)
{
  HAL_GPIO_WritePin(BUZZER_EN_GPIO_Port, BUZZER_EN_Pin, new_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
  state.buzzer_enabled = new_state;
}

void FEB_IO_Update_Buzzer(void)
{
  FEB_IO_Set_Buzzer(end_buzzer_tick > HAL_GetTick()); // end_buzzer_tick determines if and how long to play the buzzer
}

void FEB_IO_Play_Buzzer(uint32_t duration)
{
  end_buzzer_tick = HAL_GetTick() + duration;
}

IO_States_t FEB_IO_GetLastIOStates(void)
{
  return state;
}
