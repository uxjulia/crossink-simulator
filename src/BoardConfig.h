#pragma once

#include <Arduino.h>

#define FREEINK_LOG_TRANSPORT_SERIAL 0
#define FREEINK_LOG_TRANSPORT_USB_CDC_WRITE 1
#define FREEINK_LOG_TRANSPORT_ROM_PRINTF 2
// Keep this compatibility shim's feature contract in step with FreeInk's
// BoardConfig defaults.  The simulator implements the user-visible X4 Pro
// hardware through host backends (filesystem, clock, touch, and frontlight),
// so the firmware must see the same capabilities it sees on the reader.
#if defined(SIMULATOR_DEVICE_STICKY)
#define FREEINK_LOG_TRANSPORT FREEINK_LOG_TRANSPORT_ROM_PRINTF
#else
#define FREEINK_LOG_TRANSPORT FREEINK_LOG_TRANSPORT_SERIAL
#endif
#define FREEINK_SERIAL_HAS_TX_TIMEOUT 1

#if defined(SIMULATOR_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#elif defined(SIMULATOR_DEVICE_STICKY)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 1
#elif defined(SIMULATOR_DEVICE_X4_PRO)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 1
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#elif defined(SIMULATOR_DEVICE_X4_CLASSIC)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 1
#define FREEINK_DEVICE_STICKY 0
#elif defined(SIMULATOR_DEVICE_X3)
#define FREEINK_DEVICE_X4 0
#define FREEINK_DEVICE_X3 1
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#else
#define FREEINK_DEVICE_X4 1
#define FREEINK_DEVICE_X3 0
#define FREEINK_DEVICE_X4PRO 0
#define FREEINK_DEVICE_X4CLASSIC 0
#define FREEINK_DEVICE_STICKY 0
#endif

#if (defined(SIMULATOR_DEVICE_X3) + defined(SIMULATOR_DEVICE_X4_PRO) + \
     defined(SIMULATOR_DEVICE_X4_CLASSIC) + defined(SIMULATOR_DEVICE_STICKY) + \
     defined(SIMULATOR_DEVICE_METALIO_EINK4_PLUS)) > 1
#error "Select at most one simulated device"
#endif
#if defined(SIMULATOR_DEVICE_METALIO_EINK4_PLUS) && \
    (defined(SIMULATOR_DISPLAY_UC8179) || defined(SIMULATOR_DISPLAY_UC8279))
#error "Metalio E-Ink 4 Plus uses EPDiy"
#endif
#ifdef SIMULATOR_DEVICE_METALIO_EINK4_PLUS
#define FREEINK_DEVICE_METALIO_EINK4_PLUS 1
#else
#define FREEINK_DEVICE_METALIO_EINK4_PLUS 0
#endif
#define FREEINK_MCU_S31 (FREEINK_DEVICE_METALIO_EINK4_PLUS)

// Keep the simulator's BoardConfig contract aligned with the FreeInk SDK.
// Firmware uses these family flags for compile-time resource choices, while
// the simulator selects a single device profile above.
#define FREEINK_MCU_C3 (FREEINK_DEVICE_X3 || FREEINK_DEVICE_X4)
#define FREEINK_MCU_S3 \
  (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_STICKY)
#define FREEINK_MCU_ESP32 0

#define FREEINK_CAP_TOUCH (FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_CAP_FRONTLIGHT (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_CAP_WARMLIGHT (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_METALIO_EINK4_PLUS)
// USB Drive in these simulator environments is backed by the host
// filesystem rather than a physical USB-MSC controller.
#define FREEINK_CAP_USB_MSC (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_BATTERY_I2C_GAUGE \
  (FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO || \
   FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_CAP_RTC \
  (FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4PRO || \
   FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_CAP_TEMP_HUMIDITY (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_IMU (FREEINK_DEVICE_X3 || FREEINK_DEVICE_STICKY || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_METALIO_EINK4_PLUS)
#define FREEINK_CAP_COLOR 0
#define FREEINK_CAP_AUDIO 0
#define FREEINK_CAP_MIC (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_BUZZER (FREEINK_DEVICE_STICKY)
#define FREEINK_CAP_LED 0
#define FREEINK_SD_SDMMC (FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_METALIO_EINK4_PLUS)

namespace BoardConfig {

enum class Board {
  XteinkX4,
  XteinkX3,
  XteinkX4Pro,
  XteinkX4Classic,
  Sticky,
  MetalioEInk4Plus,
};

struct BoardProfile {
  Board board;
  const char *name;
  float uiScale = 1.0f;
};

inline constexpr BoardProfile XTEINK_X4 = {Board::XteinkX4, "xteink_x4"};
inline constexpr BoardProfile XTEINK_X3 = {Board::XteinkX3, "xteink_x3"};
inline constexpr BoardProfile XTEINK_X4_PRO = {Board::XteinkX4Pro,
                                               "xteink_x4_pro"};
inline constexpr BoardProfile XTEINK_X4_CLASSIC = {Board::XteinkX4Classic,
                                                   "xteink_x4_classic"};
inline constexpr BoardProfile STICKY = {Board::Sticky, "sticky"};

inline constexpr BoardProfile METALIO_EINK4_PLUS = {
    Board::MetalioEInk4Plus, "metalio_eink4_plus", 1.5f};

#if defined(SIMULATOR_DEVICE_METALIO_EINK4_PLUS)
inline constexpr BoardProfile DEFAULT_DEVICE = METALIO_EINK4_PLUS;
#elif defined(SIMULATOR_DEVICE_STICKY)
inline constexpr BoardProfile DEFAULT_DEVICE = STICKY;
#elif defined(SIMULATOR_DEVICE_X4_PRO)
inline constexpr BoardProfile DEFAULT_DEVICE = XTEINK_X4_PRO;
#elif defined(SIMULATOR_DEVICE_X4_CLASSIC)
inline constexpr BoardProfile DEFAULT_DEVICE = XTEINK_X4_CLASSIC;
#elif defined(SIMULATOR_DEVICE_X3)
inline constexpr BoardProfile DEFAULT_DEVICE = XTEINK_X3;
#else
inline constexpr BoardProfile DEFAULT_DEVICE = XTEINK_X4;
#endif

inline BoardProfile ACTIVE = DEFAULT_DEVICE;

inline bool selectDevice(Board board) {
  switch (board) {
  case Board::XteinkX4:
    ACTIVE = XTEINK_X4;
    return true;
  case Board::XteinkX3:
    ACTIVE = XTEINK_X3;
    return true;
  case Board::XteinkX4Pro:
    ACTIVE = XTEINK_X4_PRO;
    return true;
  case Board::XteinkX4Classic:
    ACTIVE = XTEINK_X4_CLASSIC;
    return true;
  case Board::MetalioEInk4Plus:
    ACTIVE = METALIO_EINK4_PLUS;
    return true;
  case Board::Sticky:
    ACTIVE = STICKY;
    return true;
  }
  return false;
}

inline bool isX4Pro() { return ACTIVE.board == Board::XteinkX4Pro; }
inline bool isX4Classic() { return ACTIVE.board == Board::XteinkX4Classic; }
inline bool isSticky() { return ACTIVE.board == Board::Sticky; }
inline bool isMetalioEInk4Plus() { return ACTIVE.board == Board::MetalioEInk4Plus; }
inline bool hasTouch() { return isX4Pro() || isSticky() || isMetalioEInk4Plus(); }
inline bool hasHomeKey() { return isX4Pro() || isMetalioEInk4Plus(); }
inline bool hasPwmFrontlight() { return isX4Pro() || isMetalioEInk4Plus(); }

inline auto &serialTransport() {
  static HWCDC transport;
  return transport;
}

inline void holdPowerRails() {}

} // namespace BoardConfig
