# Secure Laboratory Access Control System

An RFID-based laboratory access control prototype. A person taps a card, an Arduino reads it, a web application decides whether the card is allowed in, and the Arduino opens or refuses the door. Every attempt is logged.

The hardware is **simulated** with [Wokwi](https://wokwi.com), so the whole system runs on one computer.

> **Status:** RFID access control, user registration, access log and the Arduino-to-web-app link are implemented. Facial recognition as a second factor is **planned, not implemented yet** (see [Roadmap](#roadmap)).

## Features

- Register authorised people with their RFID card UID
- Decide access from the card: granted, or denied (unknown card or blocked person)
- Record every attempt (time, card, person, result, reason) in an access log
- Arduino feedback: green LED + high beep + servo opens the lock for 3 seconds, or red LED flashes 3 times + low beeps while the lock stays closed
- Fail-safe design: if the computer does not answer in time, the Arduino denies access
- A "simulate a card scan" page, to test the decision logic without hardware

## How it works

```
 Card ──► RC522 reader ──► Arduino Uno (C++)
                              │  prints  UID:01020304
                              ▼
                       Serial bridge (C#)
                              │  POST /Access/Check?uid=01020304
                              ▼
                  ASP.NET Core MVC web app ◄──► MongoDB
                              │  {"granted": true, ...}
                              ▼
                       Serial bridge (C#)
                              │  sends  GRANTED  or  DENIED
                              ▼
                       Arduino Uno ──► LEDs, buzzer, servo (lock)
```

1. The reader detects a card and the Arduino reads its UID (unique identifier) over SPI.
2. The Arduino sends `UID:<hex>` as one line on the serial port.
3. The serial bridge forwards the UID to the web app (`POST /Access/Check`).
4. The web app looks the card up in MongoDB, decides, and saves a log entry.
5. The bridge sends `GRANTED` or `DENIED` back to the Arduino.
6. The Arduino opens the lock only after an explicit `GRANTED`. Anything else, including no answer, means denied.

## Technology

| Part | Technology |
|---|---|
| Web application | ASP.NET Core MVC (.NET 10), Razor views, Bootstrap |
| Database | MongoDB (`MongoDB.Driver`) |
| Firmware | Arduino C++ built with PlatformIO (MFRC522 and Servo libraries) |
| Simulation | Wokwi for VS Code (Arduino Uno, MFRC522, LEDs, buzzer, servo) |
| Serial bridge | C# console app using a TCP connection to Wokwi's serial port (RFC 2217) |

## Repository structure

```
secure-lab-access-system/
├── arduino/
│   ├── 01-blink/             LED blink (first circuit)
│   ├── 02-buzzer-servo/      LEDs, buzzer and servo feedback
│   ├── 03-rfid-reader/       Reading card UIDs, known-card check
│   ├── 04-access-logic/      Card decides granted or denied on the Arduino
│   ├── 05-serial-protocol/   Arduino asks the computer for the decision
│   └── 06-wokwi-local/       PlatformIO project simulated in VS Code (final firmware)
├── tools/
│   └── SerialBridge/         C# program linking Wokwi's serial port to the web app
└── web/
    └── LabAccess/            ASP.NET Core MVC application
```

Folders 01 to 05 are the learning steps and run in the online Wokwi editor. Folder 06 is the version used for the full system.

## Circuit (simulated)

| Part | Arduino pin |
|---|---|
| RC522 SDA (select) | 10 |
| RC522 RST | 9 |
| RC522 MOSI / MISO / SCK | 11 / 12 / 13 |
| RC522 3.3V and GND | 3.3V and GND |
| Green LED (through 220 Ω) | 8 |
| Red LED (through 220 Ω) | 7 |
| Buzzer | 6 |
| Servo signal | 5 |

## Web application pages

| Address | Purpose |
|---|---|
| `/People` | List registered people |
| `/People/Create` | Register a person with a card UID |
| `/Access/Scan` | Simulate a card scan from the browser |
| `/Access/Logs` | The 50 most recent access attempts |
| `POST /Access/Check?uid=...` | Decision endpoint used by the serial bridge, returns JSON |

## Data model

- **Person**: `FullName`, `CardUid` (stored without spaces, uppercase, e.g. `01020304`), `IsActive`
- **AccessLog**: `CardUid`, `PersonName`, `Granted`, `Reason`, `Timestamp`

## Getting started

### Requirements

- .NET SDK 10
- MongoDB Community Server running on `localhost:27017`
- Visual Studio Code with the **C# Dev Kit**, **PlatformIO IDE** and **Wokwi Simulator** extensions
- A free Wokwi license (press `Ctrl+Shift+P`, run *Wokwi: Request a new License*)

### Run the full system

1. **Web app**
   ```bash
   cd web/LabAccess
   dotnet run
   ```
   It listens on `http://localhost:5292`. Open `/People` and register a person with the card UID `01 02 03 04` (the blue card in the simulator).

2. **Firmware and simulator**
   - Open `arduino/06-wokwi-local` in VS Code.
   - Build with the PlatformIO ✓ button.
   - Start the simulation (`Ctrl+Shift+P`, *Wokwi: Start Simulator*) and keep its tab visible.

3. **Serial bridge**
   ```bash
   cd tools/SerialBridge
   dotnet run
   ```

4. In the simulator click the RFID reader and tap a card.

### Expected results

| Action | Result |
|---|---|
| Tap the registered (blue) card | Bridge prints `Sent: GRANTED`, green LED, high beep, servo opens 3 s then closes |
| Tap any other card | Bridge prints `Sent: DENIED`, red LED flashes 3 times, low beeps, servo stays closed |
| Open `/Access/Logs` | Both attempts are listed with person, result and reason |
| Stop the bridge or web app, tap a card | Arduino denies after the timeout |

## Security notes and limitations

- It is a simulated prototype: real wiring, power, reading range and electrical noise are not covered.
- An RFID UID alone is weak authentication, because UIDs can be copied. This is the reason a second factor (face recognition) is planned.
- The administration pages have no login yet.
- Traffic between the bridge and the web app is plain HTTP on `localhost`.
- There is no page yet to block or edit a person (the `IsActive` field exists in the model).
- No automated tests yet.

## Roadmap

- [ ] Facial recognition as a second factor (webcam, in the browser)
- [ ] Administrator login and roles
- [ ] Page to block, edit and delete people
- [ ] Port the firmware to real hardware (3.3 V logic, relay or electric strike, external power)
- [ ] Charts and reports on the access log
- [ ] Automated tests

## Author

Project for the laboratory access control course.
