// The board profile: what the hardware is, fixed when the firmware is built.
// Each PlatformIO environment can pass these as -D flags; a missing flag takes the ring's value.
#pragma once

#ifndef RING_W
#define RING_W 32             // columns
#endif
#ifndef RING_H
#define RING_H 8              // rows
#endif
#ifndef RING_FLAT
#define RING_FLAT 0           // 0: a panel rolled into a ring, seen from front and back. 1: a flat panel, seen from the front
#endif
#ifndef RING_DATA_PIN
#define RING_DATA_PIN 4       // the GPIO that drives the LEDs' data line
#endif
#ifndef RING_ORDER_GRB
#define RING_ORDER_GRB 1      // 1: the LEDs take green, red, blue. 0: red, green, blue
#endif
#ifndef RING_MA_MIN
#define RING_MA_MIN 500       // the current limit's range and default, in mA
#endif
#ifndef RING_MA_MAX
#define RING_MA_MAX 3000
#endif
#ifndef RING_MA_DEF
#define RING_MA_DEF 2000
#endif
#ifndef RING_BRIGHT_DEF
#define RING_BRIGHT_DEF 90    // default brightness, 5 to 255
#endif
#ifndef RING_LAYOUT_CORNER
#define RING_LAYOUT_CORNER 3  // where the LED chain starts: 0 top left, 1 top right, 2 bottom left, 3 bottom right
#endif
#ifndef RING_LAYOUT_ZIG
#define RING_LAYOUT_ZIG 1     // every other line runs backward
#endif
#ifndef RING_LAYOUT_ROWS
#define RING_LAYOUT_ROWS 0    // lines run across instead of up and down
#endif
#ifndef RING_LAYOUT_SHIFT
#define RING_LAYOUT_SHIFT 0   // moves the whole picture down this many rows; rows pushed past the bottom wrap to the top
#endif
