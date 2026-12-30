# ticker Specification

## Purpose

Defines the ticker view: one scrolling line that combines a setup hint, the local time, the date, the current weather and a message set by the user.

## Requirements

### Requirement: When the ticker is shown
The ticker SHALL be the view shown after start-up only when the setup network is open at start-up. It SHALL also be shown when the user selects it, and when a timer is stopped or finishes after being started from the ticker.

#### Scenario: Start-up
- **WHEN** the lamp powers on with a saved Wi-Fi network
- **THEN** it shows the campfire, not the ticker

#### Scenario: Start-up without a saved network
- **WHEN** the lamp powers on with no saved Wi-Fi network
- **THEN** it shows the ticker, with the setup hint `WI-FI: RingLamp`

#### Scenario: Selecting the ticker
- **WHEN** the campfire is showing and a client requests `/api/ticker`
- **THEN** the ticker is shown

### Requirement: Ticker contents and order
The ticker SHALL show these items in order, each only when its condition is met:
1. The setup hint `WI-FI: RingLamp`, while the setup network is open.
2. The local time as `HH:MM`, when the clock is set.
3. The date as `DDD D MMM` (for example `MON 3 FEB`), when the clock is set.
4. The weather, when a current reading is known.
5. The user's message, when one is set.

#### Scenario: Normal ticker
- **WHEN** the clock is set, the weather is known, a message is set and the lamp is on the home network
- **THEN** the ticker shows the time, the date, the weather and the message, in that order

#### Scenario: Clock not set and lamp online
- **WHEN** the clock is not set and the setup network is closed
- **THEN** the ticker shows `HELLO` in warm white in place of the time and date

#### Scenario: Clock not set and setup network open
- **WHEN** the clock is not set and the setup network is open
- **THEN** the ticker shows the setup hint and does not show `HELLO`

### Requirement: Ticker colors and spacing
The setup hint SHALL be teal (#00c8a0), the time warm white (#ffc890), the date teal (#00b4a0) and the message orange (#ff5a28). The setup hint and the time SHALL each be followed by 6 blank columns. The weather and the message SHALL each be preceded by 6 blank columns. The line SHALL end with 5 blank columns. Where a following item is missing, these gaps add up.

#### Scenario: Time and date colors
- **WHEN** the ticker shows the time and the date
- **THEN** the time is warm white, and the date, 6 columns after it, is teal

#### Scenario: Setup hint before the clock is set
- **WHEN** the setup network is open, the clock is not set and the weather is known
- **THEN** 12 blank columns separate the setup hint from the weather

### Requirement: Weather item format
The weather item SHALL show the temperature rounded to a whole number, followed by `°C` or `°F` depending on the unit setting, a space, and an uppercase word for the conditions. The item's color SHALL depend on the conditions: clear is amber, rain and drizzle are blue, snow is pale blue, storm is purple, and anything else is grey.

#### Scenario: Rainy day in Celsius
- **WHEN** the temperature is 7.6 °C, the weather code is 63 and the unit is Celsius
- **THEN** the item reads `8°C RAIN` in blue

#### Scenario: Fahrenheit
- **WHEN** the temperature is 20 °C and the unit is Fahrenheit
- **THEN** the item shows `68°F`

### Requirement: Weather words
Weather codes SHALL map to words as follows: 0–1 CLEAR; 2–3 CLOUDY; 45 and 48 FOG; 51–57 DRIZZLE; 61–67 and 80–82 RAIN; 71–77, 85 and 86 SNOW; 95–99 STORM. Any other code SHALL show the temperature followed by an empty word.

#### Scenario: Unknown code
- **WHEN** the weather code is 10
- **THEN** no condition word is shown after the temperature

### Requirement: Ticker refresh and motion
The ticker's contents SHALL be rebuilt at least once a second. The ticker SHALL scroll at the configured text speed, with sub-column fading between steps.

#### Scenario: Minute changes
- **WHEN** the local minute changes while the ticker is showing
- **THEN** the new time appears within about a second

### Requirement: Place lookup failure in the state text
While the ticker is showing and the last town lookup found no place, the state description SHALL read `Showing the ticker. That town wasn't found.` This message SHALL NOT appear in any other view.

#### Scenario: Town not found
- **WHEN** the user sets a town that the geocoding service doesn't find, and the ticker is showing
- **THEN** the page's status line reports that the town wasn't found
