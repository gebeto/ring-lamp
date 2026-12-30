# wifi-provisioning Specification

## Purpose

Defines how the lamp gets onto the user's Wi-Fi. It joins a saved network, opens its own setup network with a captive portal when it can't connect, takes new credentials, and makes itself reachable by name.

## Requirements

### Requirement: Join the saved network
At start-up, the lamp SHALL try to join the saved Wi-Fi network as a station. While it is offline, it SHALL try again every 60 seconds.

#### Scenario: Saved network in range
- **WHEN** the lamp starts with saved credentials for a network in range
- **THEN** it joins that network

### Requirement: Setup network
The lamp SHALL open its own access point, named `RingLamp` with the password `ringlamp`, in two cases: at start-up when no network name is known, and after 40 seconds without a connection. It SHALL keep trying the saved network while the access point is open.

#### Scenario: Home network gone
- **WHEN** the lamp has been offline for more than 40 seconds
- **THEN** the `RingLamp` network appears, and the ticker, if it is showing, shows `WI-FI: RingLamp`

#### Scenario: Fresh lamp
- **WHEN** the lamp starts with no saved network name
- **THEN** the `RingLamp` network appears at once, and the ticker shows `WI-FI: RingLamp`

### Requirement: Retries pause while setup is in use
While the setup network is open and at least one device is connected to it, the lamp SHALL NOT retry the saved network, because a retry disrupts the radio.

#### Scenario: User on the setup page
- **WHEN** a phone is connected to `RingLamp`
- **THEN** the lamp doesn't retry its saved network until the phone leaves

### Requirement: Captive portal
While the setup network is open, the lamp SHALL answer every DNS name with its own address. It SHALL redirect any unknown web path to its control page. When the setup network is closed, unknown paths SHALL return 404.

#### Scenario: Phone joins the setup network
- **WHEN** a phone joins `RingLamp` and opens any web address
- **THEN** it is sent to the lamp's control page

### Requirement: Close setup once online
When the lamp joins its network, it SHALL close the setup network and stop answering DNS.

#### Scenario: Connection made
- **WHEN** the lamp connects to the home network while `RingLamp` is open
- **THEN** the `RingLamp` network disappears

### Requirement: Reachable by name
Each time the lamp comes online, it SHALL announce itself over mDNS as `ringlamp.local`, offering HTTP on port 80. It SHALL also print the address on the serial console.

#### Scenario: Open by name
- **WHEN** the lamp is online and a device on the same network opens `http://ringlamp.local`
- **THEN** the control page loads

### Requirement: Network scan
On request, the lamp SHALL return a JSON array of the names of nearby Wi-Fi networks.

#### Scenario: Scan
- **WHEN** the page asks for a scan
- **THEN** it receives a list of network names, which it offers as suggestions

### Requirement: Saving new credentials
The lamp SHALL accept a network name and a password through a POST request. A request without a network name SHALL be refused with HTTP 400 `No network name`. Otherwise, the lamp SHALL save the credentials, reply with a message saying it is restarting, and restart about 0.8 s later.

#### Scenario: Credentials saved
- **WHEN** the user submits network `Home` with password `secret`
- **THEN** the lamp saves them, replies that it is restarting, and restarts

#### Scenario: Missing name
- **WHEN** the form is submitted with no network name
- **THEN** the lamp replies 400 `No network name` and saves nothing

### Requirement: Wi-Fi section on the page
The control page SHALL show its "Connect to your Wi-Fi" section only while the lamp reports that it is offline. If the lamp is offline in the first state the page receives, the page SHALL fill the network name suggestions from a scan, once.

#### Scenario: Online
- **WHEN** the lamp is online
- **THEN** the Wi-Fi section is hidden
