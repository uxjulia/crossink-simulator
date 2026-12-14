#include "HalFrontlight.h"

#include <BoardConfig.h>

#include <algorithm>
#include <iostream>

HalFrontlight &HalFrontlight::getInstance() {
  static HalFrontlight instance;
  return instance;
}

void HalFrontlight::begin(uint8_t brightness, uint8_t warmth, bool on) {
  if (!present())
    return;
  lastBrightness = std::min<uint8_t>(brightness, 100);
  lastWarmth = std::min<uint8_t>(warmth, 100);
  lit = on;
  std::cerr << "[SIM] " << (BoardConfig::isMetalioEInk4Plus() ? "Metalio E-Ink 4 Plus" : "X4 Pro")
            << " frontlight: " << (lit ? "on" : "off")
            << ", brightness=" << static_cast<unsigned>(lastBrightness)
            << "%, warmth=" << static_cast<unsigned>(lastWarmth) << "%"
            << std::endl;
}

bool HalFrontlight::present() const { return BoardConfig::hasPwmFrontlight(); }

bool HalFrontlight::hasColorTemperature() const {
  return BoardConfig::hasPwmFrontlight();
}

void HalFrontlight::setBrightness(uint8_t percent) {
  lastBrightness = std::min<uint8_t>(percent, 100);
}

void HalFrontlight::setWarmth(uint8_t warmPercent) {
  lastWarmth = std::min<uint8_t>(warmPercent, 100);
}

void HalFrontlight::setOn(bool on) { lit = present() && on; }

uint8_t HalFrontlight::brightness() const { return lastBrightness; }

uint8_t HalFrontlight::warmth() const { return lastWarmth; }

bool HalFrontlight::isOn() const { return lit; }
