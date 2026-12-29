// The local time, using the UTC offset in the settings.
#pragma once
#include <time.h>

bool localTime(struct tm* t);  // false until the clock is set
