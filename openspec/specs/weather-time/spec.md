# weather-time Specification

## Purpose

Defines how the lamp knows the local time and the current weather. It gets UTC from NTP, finds the town's coordinates, fetches current conditions and gets the time zone offset from a weather service, and falls back to the phone's time zone until a town is known.

## Requirements

### Requirement: Network time
The lamp SHALL get UTC time from NTP (`pool.ntp.org`, `time.google.com`). It SHALL treat the clock as unset until the time is after November 2023 (Unix time 1700000000). While the clock is unset, nothing that depends on the time SHALL be shown or applied.

#### Scenario: Before sync
- **WHEN** the lamp has just started and NTP has not answered
- **THEN** the ticker shows no time or date, and night dimming does not apply

### Requirement: Local time offset
Local time SHALL be UTC plus a saved offset in seconds. Once a town is placed, the offset SHALL come from the latest weather reading. It SHALL be applied and saved the next time the ticker is drawn. Until then, each time the page polls the lamp it SHALL send the browser's time zone offset in minutes, and the lamp SHALL clamp it to −720 to +840 minutes and save it.

#### Scenario: Phone time zone before a town is set
- **WHEN** no town is placed and the page is opened on a phone set to UTC+2
- **THEN** the lamp shows local time at UTC+2

#### Scenario: Town overrides the phone
- **WHEN** a town is placed and a phone in another time zone opens the page
- **THEN** the lamp keeps the offset from the weather service

### Requirement: Town lookup
When a new town name is saved (trimmed, at most 120 characters), the lamp SHALL clear its place and its weather and look the town up with the Open-Meteo geocoding service, using the first result. If the lookup finds a place, the weather SHALL be fetched right away, and the coordinates SHALL be saved the next time the ticker is drawn. If it finds nothing, the lamp SHALL record that the town wasn't found. An empty town SHALL clear the place and the weather without a lookup.

#### Scenario: Town found
- **WHEN** the user saves the town `Lviv`
- **THEN** the lamp saves Lviv's coordinates and shows its weather soon after

#### Scenario: Town not found
- **WHEN** the user saves the town `Xyzzyqq`
- **THEN** no place is saved, and the town is reported as not found

### Requirement: Town lookup retries
If the geocoding service can't be reached, the lamp SHALL try the lookup again after about 15 seconds. At start-up, a saved town without saved coordinates SHALL be looked up again.

#### Scenario: Offline during lookup
- **WHEN** the geocoding request fails because of the network
- **THEN** the lamp tries again about 15 seconds later

#### Scenario: Reboot before the lookup finished
- **WHEN** the lamp restarts with a town saved but no coordinates
- **THEN** it looks the town up again once it is online

### Requirement: Weather fetch
Once a place is known and the lamp is online, the lamp SHALL fetch the current temperature, the weather code and the UTC offset from the Open-Meteo forecast service. It SHALL fetch right away after a place is found, then every 15 minutes. A failed fetch SHALL be ignored until the next 15-minute fetch.

#### Scenario: Refresh
- **WHEN** 15 minutes have passed since the last fetch
- **THEN** the lamp fetches the weather again

### Requirement: Stale weather hidden
A weather reading older than 2 hours SHALL NOT be shown.

#### Scenario: Weather service down
- **WHEN** every fetch has failed for more than 2 hours
- **THEN** the ticker leaves out the weather item

### Requirement: Display never waits on the network
Lookups and fetches SHALL run apart from drawing, so the display keeps animating while a request is in progress. Each request SHALL time out after 8 seconds.

#### Scenario: Slow service
- **WHEN** the weather service takes several seconds to answer
- **THEN** the ticker keeps scrolling smoothly

### Requirement: Unverified TLS for weather
Requests to the weather and geocoding services SHALL use HTTPS without checking the certificate, because only public data is fetched.

#### Scenario: HTTPS request
- **WHEN** the lamp fetches the weather
- **THEN** it connects over HTTPS and does not validate the server certificate
