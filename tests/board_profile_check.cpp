#include "BoardConfig.h"
#include "EInkDisplay.h"

#include <cassert>
#include <string_view>

int main() {
#if defined(SIMULATOR_DEVICE_METALIO_EINK4_PLUS)
  static_assert(FREEINK_MCU_S31 && !FREEINK_MCU_C3 && !FREEINK_MCU_S3);
  static_assert(FREEINK_CAP_TOUCH && FREEINK_CAP_FRONTLIGHT && FREEINK_CAP_WARMLIGHT);
  static_assert(FREEINK_CAP_RTC && FREEINK_CAP_IMU);
  static_assert(BoardConfig::DEFAULT_DEVICE.uiScale == 1.5f);
  static_assert(EInkDisplay::DISPLAY_WIDTH == 1216 && EInkDisplay::DISPLAY_HEIGHT == 684);
  assert(std::string_view(BoardConfig::ACTIVE.name) == "metalio_eink4_plus");
  assert(BoardConfig::isMetalioEInk4Plus() && BoardConfig::hasTouch() &&
         BoardConfig::hasHomeKey() && BoardConfig::hasPwmFrontlight());
#elif defined(SIMULATOR_DEVICE_X3)
  static_assert(FREEINK_MCU_C3 && !FREEINK_MCU_S31 && !FREEINK_CAP_TOUCH);
  static_assert(BoardConfig::DEFAULT_DEVICE.uiScale == 1.0f);
  static_assert(EInkDisplay::DISPLAY_WIDTH == 792 && EInkDisplay::DISPLAY_HEIGHT == 528);
  assert(std::string_view(BoardConfig::ACTIVE.name) == "xteink_x3");
  assert(!BoardConfig::isMetalioEInk4Plus() && !BoardConfig::hasTouch());
#else
#error "This probe requires a specific simulator device"
#endif
}
