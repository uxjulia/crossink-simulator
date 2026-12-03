#pragma once

// Only the display-facing surface needed by the native profile probe.
struct GfxRenderer {
  enum Orientation { Portrait, PortraitInverted, LandscapeClockwise, LandscapeCounterClockwise };
  Orientation orientation = Portrait;
  Orientation getOrientation() const { return orientation; }
};
