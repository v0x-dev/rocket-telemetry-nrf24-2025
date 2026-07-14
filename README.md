# Rocket Telemetry nRF24 2024

An Arduino-based telemetry link for educational rocket prototypes. A flight unit samples inertial and barometric sensors, sends the data over nRF24L01, and a ground unit displays or records the received packets.

<p align="center">
  <img src="images/V-0-0.jpg" alt="Early nRF24 telemetry hardware prototype" width="40%">
  <img src="images/V-1-wiring.PNG" alt="V1 telemetry wiring diagram" width="52%">
</p>

<p align="center">
  <a href="README-RU.md">Русская версия</a> ·
  <a href="V-3.0-beta/TX-transmitter/TX-transmitter.ino">V3 transmitter</a> ·
  <a href="V-3.0-beta/RX-receiver-without-SD/RX-receiver-without-SD.ino">V3 receiver</a> ·
  <a href="V-3.0-beta/RX-receiver-with-SD/RX-receiver-with-SD.ino">V3 SD logger</a>
</p>

## At a glance

| Area | Implementation |
| --- | --- |
| Controllers | Arduino Nano / compatible ATmega328P boards |
| Radio | nRF24L01, 2.4 GHz |
| Flight data | Acceleration, angular velocity, temperature, pressure and barometric altitude |
| Ground output | Serial Monitor |
| Logging | microSD in the V3 beta ground-side logger |
| Firmware history | V1.0, V2.0 and V3.0 beta |

With amplified nRF24 modules and suitable antennas, the hardware was intended for links approaching 1 km. Actual range depends on antennas, power, interference, orientation and line of sight.

## Architecture

```text
Flight sensors -> TX controller -> nRF24 radio link -> RX controller -> Serial output
                                                               \-> V3 serial SD logger
```

- **V1.0:** ADXL345 + BMP280 telemetry and a basic ground receiver.
- **V2.0:** adds MPU6050 data and expanded packet diagnostics.
- **V3.0 beta:** preserves the flight transmitter, a radio receiver that forwards packets over serial, and a separate microSD logger.

## Version index

| Version | Flight transmitter | Ground receiver | Logger |
| --- | --- | --- | --- |
| V1.0 | [TX](V-1.0/TX-transmitter/TX-transmitter.ino) | [RX](V-1.0/RX-receiver/RX-receiver.ino) | — |
| V2.0 | [TX](V-2.0/TX-transmitter/TX-transmitter.ino) | [RX](V-2.0/RX-receiver/RX-receiver.ino) | — |
| V3.0 beta | [TX](V-3.0-beta/TX-transmitter/TX-transmitter.ino) | [RX without SD](V-3.0-beta/RX-receiver-without-SD/RX-receiver-without-SD.ino) | [Serial SD logger](V-3.0-beta/RX-receiver-with-SD/RX-receiver-with-SD.ino) |

The archived V2 files were reorganized so the transmitting and receiving sketches now sit in correctly named folders. No firmware logic was changed. V3 remains a development snapshot; confirm packet structures and bench-test the complete TX/RX pair before relying on recorded data.

## Hardware and libraries

Depending on the version, the system uses:

- ADXL345 and/or MPU6050
- BMP280
- nRF24L01 or nRF24L01+PA/LNA
- Optional microSD module on the ground side
- `RF24`, `Adafruit_BMP280`, `basicMPU6050`, `SD`, `SPI`, `Wire` and `SoftwareSerial`

## Wiring summary

```text
I²C sensors  SDA -> A4    SCL -> A5
nRF24L01     CE  -> D9    CSN -> D10
              MOSI -> D11  MISO -> D12  SCK -> D13
```

See the complete [V1 wiring diagram](images/V-1-wiring.PNG) before connecting the hardware. Use a stable 3.3 V supply for the radio module and verify the pin assignments in the selected sketch.

## Repository map

| Path | Contents |
| --- | --- |
| [`V-1.0`](V-1.0) | Basic transmitter and receiver |
| [`V-2.0`](V-2.0) | Expanded telemetry revision |
| [`V-3.0-beta`](V-3.0-beta) | Receiver forwarding and SD logging experiment |
| [`images`](images) | Hardware photographs and wiring diagram |

## Author and usage

Developed and maintained by **Vladimir Chapliy**. Contact: `v.chapliy.dev@gmail.com`.

The source is published for portfolio and educational review. No open-source license is granted; contact the author before reusing substantial parts of the project, and provide attribution when permission is given.
