#include "GfxRenderer.h"
#include "HalDisplay.h"
#include "SimulatorInput.h"

#include <cassert>
#include <cmath>
#include <vector>

GfxRenderer renderer;

int main() {
  HalDisplay panel;
  constexpr size_t size = 103968;
  static_assert(HalDisplay::BUFFER_SIZE == size);
  const size_t offset = 600 * HalDisplay::DISPLAY_WIDTH_BYTES;
  auto* pixels = panel.getFrameBuffer();

  // Exercise real HalDisplay methods with both source and destination offsets
  // past the old 16-bit boundary, not just a synthetic arithmetic check.
  std::vector<uint8_t> bitmap(size, 0xff);
  bitmap[offset] = 0x35;
  panel.clearScreen(0xff);
  panel.drawImage(bitmap.data(), 0, 0, panel.DISPLAY_WIDTH, panel.DISPLAY_HEIGHT);
  assert(pixels[offset] == 0x35);
  assert(pixels[offset & 0xffff] == 0xff);
  panel.clearScreen(0xff);
  panel.drawImageTransparent(bitmap.data(), 0, 0, panel.DISPLAY_WIDTH, panel.DISPLAY_HEIGHT);
  assert(pixels[offset] == 0x35);
  assert(pixels[offset & 0xffff] == 0xff);

  // Top-left visible SDL pixel maps to the matching physical corner in each
  // orientation, keeping the wide bezel on the same physical panel edge.
  auto checkCorner = [](GfxRenderer::Orientation o, int expectedX, int expectedY) {
    renderer.orientation = o;
    float nx = 0, ny = 0;
    simulatorWindowPointToPanelNormalized(0, 0, nx, ny);
    assert(std::lround(nx * (HalDisplay::DISPLAY_WIDTH - 1)) == expectedX);
    assert(std::lround(ny * (HalDisplay::DISPLAY_HEIGHT - 1)) == expectedY);
  };
  checkCorner(GfxRenderer::Portrait, 2, 681);
  checkCorner(GfxRenderer::PortraitInverted, 1203, 2);
  checkCorner(GfxRenderer::LandscapeClockwise, 1203, 681);
  checkCorner(GfxRenderer::LandscapeCounterClockwise, 2, 2);
}
