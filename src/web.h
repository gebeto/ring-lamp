// The web page and its HTTP API.
#pragma once

namespace web {
void begin();   // registers the routes, including one for each mode that has one, and starts the server
void handle();  // call every loop
}  // namespace web
