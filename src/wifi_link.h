// Joining the home network, or opening the lamp's own setup network with a captive page, plus mDNS.
#pragma once

namespace wifi {
void begin();        // starts joining the saved network (or opens the setup network), and sets up NTP
void keep();         // call every loop: reconnects, opens or closes the setup network, answers DNS
bool setupActive();  // the lamp's own setup network is open
bool online();       // joined to the home network
}  // namespace wifi
