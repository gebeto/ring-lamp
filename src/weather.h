// Weather and the town's time zone, fetched in a background task so that the text never stops.
#pragma once
#include <Arduino.h>

namespace weather {
struct Snapshot {
  bool known = false;  // false when there is no reading, or it is more than 2 hours old
  float temperature = 0;
  int code = -1;
};

void begin();                      // from the saved town, then starts the task
void setCity(const String& city);  // forget the old place and look this town up
// The latest reading. Also copies a newly found place and UTC offset into the settings.
Snapshot read();
bool placeFailed();                // the last town looked up wasn't found, as of the last read()
}  // namespace weather
