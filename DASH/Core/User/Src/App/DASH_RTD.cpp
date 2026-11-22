#include "DASH_RTD.hpp"
#include "DASH_IO.hpp"
#include "feb_can.hpp"

namespace fc = feb::can;
namespace fm = feb::can::msg;

static bool rtd = false;

static bool rtd_timer_armed = false;
static uint32_t rtd_trying_to_toggle_start_tick = 0;
static bool rtd_toggle_complete = false;

#define RTD_BRAKE_THRESHOLD 1000
#define RTD_SAFETY_DURATION 2000
#define BUZZER_DURATION_RTD_ENTER 2000
#define BUZZER_DURATION_RTD_EXIT 500

void FEB_State_Update_RTD(void)
{
  // MARK: Start buzzer code
  static BMS_State_t previous_bms_state = BMS_STATE_BOOT;
  BMS_State_t bms_state = static_cast<BMS_State_t>(fc::rx<fm::BmsState>.v().bms_state);
  if (previous_bms_state == BMS_STATE_ENERGIZED && bms_state == BMS_STATE_DRIVE)
  {
    FEB_IO_Play_Buzzer(BUZZER_DURATION_RTD_ENTER);
  }
  else if (previous_bms_state == BMS_STATE_DRIVE && bms_state == BMS_STATE_ENERGIZED)
  {
    FEB_IO_Play_Buzzer(BUZZER_DURATION_RTD_EXIT);
  }
  previous_bms_state = bms_state;

  // MARK: Signal enter rtd code
  IO_States_t states = FEB_IO_GetLastIOStates();

  if (bms_state != BMS_STATE_ENERGIZED && bms_state != BMS_STATE_DRIVE)
  {
    rtd = false;
    rtd_timer_armed = false;
    rtd_toggle_complete = false;
    return;
  }

  if (fc::rx<fm::Brake>.fresh() && fc::rx<fm::BmsState>.fresh() &&
      (fc::rx<fm::Brake>.v().brake_position > RTD_BRAKE_THRESHOLD) && states.button_rtd)
  {
    if (!rtd_timer_armed)
    {
      rtd_timer_armed = true;
      rtd_trying_to_toggle_start_tick = HAL_GetTick();
    }
  }
  else
  {
    rtd_timer_armed = false;
  }

  if (rtd_timer_armed && (HAL_GetTick() - rtd_trying_to_toggle_start_tick >= RTD_SAFETY_DURATION))
  {
    if (!rtd_toggle_complete)
    {
      rtd = !rtd;
      FEB_IO_Play_Buzzer(rtd ? BUZZER_DURATION_RTD_ENTER : BUZZER_DURATION_RTD_EXIT);
      rtd_toggle_complete = true;
    }
  }
  else
  {
    rtd_toggle_complete = false;
  }
}

bool FEB_State_GetLastRTD(void)
{
  return rtd;
}
