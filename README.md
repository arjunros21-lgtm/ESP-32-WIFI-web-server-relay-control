# ESP32 Wi-Fi Web-Server Relay Control

Switch a relay ON and OFF from any browser on your local Wi-Fi. The ESP32 hosts the web page itself, so no cloud service or mobile app is needed.

## Features
- Single-button web page that shows the relay state
- Relay is set OFF at startup by the firmware
- Selectable active-HIGH or active-LOW relay logic

## Block diagram

```mermaid
flowchart LR
    U["Phone / PC browser"] <-->|HTTP over Wi-Fi| R["Wi-Fi router"]
    R <-->|2.4 GHz| E["ESP32 web server"]
    E -->|GPIO 23| M["Relay module, channel 1"]
    M -->|COM / NO contacts| L["Load"]
    P["5 V DC supply"] -->|VIN, GND| E
    P -->|VCC, GND| M
    S["Load supply"] --> M
```

## Components
| Item | Quantity |
|---|---|
| ESP32 DevKit (WROOM-32) | 1 |
| 5 V relay module (8-channel board, channel 1 used) | 1 |
| Regulated 5 V DC supply, 2 A | 1 |
| Jumper wires | As needed |
| USB data cable | 1 |

## Wiring
| From | To |
|---|---|
| Supply +5 V | ESP32 VIN and relay VCC |
| Supply GND | ESP32 GND and relay GND |
| ESP32 GPIO 23 | Relay IN1 |

Disconnect the external +5 V from VIN while the board is powered by USB.

## Getting started
1. Install **esp32 by Espressif Systems** from the Arduino IDE Boards Manager.
2. Open `esp32_relay_web.ino`.
3. Set `ssid` and `password` to your Wi-Fi details.
4. Select **ESP32 Dev Module** and your port, then upload.
5. Open Serial Monitor at 115200 baud, press **EN**, and browse to the IP address shown.

If the relay works in reverse, set `ACTIVE_HIGH` to `false`.

## How it works
| Route | Method | Action |
|---|---|---|
| `/` | GET | Shows the relay state and button |
| `/on` | POST | Turns the relay on, then redirects to `/` |
| `/off` | POST | Turns the relay off, then redirects to `/` |

## Troubleshooting
| Problem | Check |
|---|---|
| `HTTP_POST` was not declared | `#include <WebServer.h>` is present and an ESP32 board is selected |
| Stuck at "Connecting..." in Serial Monitor | Wi-Fi name, password and 2.4 GHz network |
| Page does not open | Browser device is on the same network |

## Safety and limitations
- **Mains voltage can kill.** Test with a low-voltage load. Have a qualified electrician handle 230 V wiring.
- The web page has no password or encryption. Do not expose it to the internet.
- The firmware does not reconnect Wi-Fi explicitly or remember the relay state after a restart.

## Future improvements
- Control all 8 channels
- Add login protection
- Save relay state across restarts
