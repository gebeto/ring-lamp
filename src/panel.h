// The LED panel: RMT output to the WS2812B pixels, the pixel layout, night dimming and the current limit.
#pragma once
#include "ring/canvas.h"

namespace panel {
void begin();  // sets up the data pin and shows a dark frame
// Shows a frame. allowDim: use the night brightness during the night hours.
void show(const ring::Canvas& canvas, bool allowDim);
}  // namespace panel
