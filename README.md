# Smart Irrigation System (ESP32)

A small embedded system that waters a plant automatically. An ESP32 reads a
capacitive soil moisture sensor and switches a pump through a relay when the
soil is dry. Built as an electrical engineering (computer systems) project at
the Vaal University of Technology.

## How it works

```
 Soil moisture sensor --(analog)--> ESP32 --(digital)--> Relay --> Water pump
                                      |
                                      +--> Serial Monitor (CSV log) and status LED
```

1. Every 2 seconds the ESP32 reads the sensor 10 times and averages the result
   to reduce ADC noise.
2. The raw value (0-4095) is converted to a moisture percentage using two
   calibration points (dry air and water).
3. The pump turns **on** when moisture drops below **30 %** and **off** when it
   rises above **60 %**. Using two thresholds (hysteresis) stops the relay from
   switching rapidly around a single value.

### Safety rules built into the code

| Rule | Why |
| --- | --- |
| Maximum run time of 30 s per watering | A stuck sensor can never flood the plant |
| Minimum 10 min rest between waterings | Gives water time to soak in before re-measuring |
| Pump forced off if the reading is out of range | A disconnected or shorted sensor is treated as a fault |
| Pump is off at start-up | Predictable behaviour after a power cut or reset |

## Hardware

| Part | Notes |
| --- | --- |
| ESP32 DevKit board | Any common 30/38-pin dev board |
| Capacitive soil moisture sensor v1.2 | Prefer capacitive over resistive types, which corrode |
| 1-channel relay module (5 V) | Check whether it is active LOW or active HIGH |
| Small water pump | 5 V or 12 V, within the relay's rating |
| Separate pump power supply | Do not power the pump from the ESP32's pins |
| Flyback diode (e.g. 1N4007) across the pump | Protects against voltage spikes from the motor |
| Jumper wires, breadboard, tubing, container | |

See [docs/wiring.md](docs/wiring.md) for the connections.

## Software

- Arduino IDE 2.x with the **esp32 by Espressif Systems** board package
- Board: *ESP32 Dev Module*
- Baud rate: 115200

### Upload steps

1. Open `firmware/smart_irrigation/smart_irrigation.ino` in the Arduino IDE.
2. Select your board and COM port.
3. Click **Upload** (hold the BOOT button if it fails to connect).
4. Open the Serial Monitor at 115200 baud to see readings.

## Calibrating the sensor

Every sensor reads slightly differently, so calibrate yours before relying on it:

1. Temporarily set `DRY_RAW` and `WET_RAW` to anything and upload.
2. Hold the sensor **in open air** and note the `raw` value in the Serial
   Monitor. Put that in `DRY_RAW`.
3. Put the sensor in a glass of water **up to the marked line only** (never past
   it, the electronics are not waterproof). Note the `raw` value and put it in
   `WET_RAW`.
4. Re-upload. Test in real soil and adjust `START_BELOW_PCT` and
   `STOP_ABOVE_PCT` for your plant.

## Logging data

The Serial Monitor prints CSV lines (`time_s,raw,moisture_pct,pump`). Copy them
into Excel to chart moisture over time and see when watering happened.

## Project status and honest notes

- The firmware is written for the ESP32 Arduino core and follows standard
  Arduino/ESP32 APIs. Values such as pin numbers and calibration constants must
  be checked against **your** wiring and sensor.
- Possible future improvements: WiFi dashboard (ESP32 already supports it),
  MQTT reporting, a water-level sensor for the tank, deep sleep for battery use,
  and a DHT22 sensor to skip watering in cool or humid conditions.

## Repository layout

```
smart-irrigation-esp32/
├── firmware/smart_irrigation/smart_irrigation.ino   main program
├── docs/wiring.md                                    connections and safety notes
├── README.md
├── LICENSE
└── .gitignore
```

## Author

Rivaldo Nkosinathi Chiburre, Electrical Engineering (Computer Systems), Vaal
University of Technology.
[LinkedIn](https://www.linkedin.com/in/nkosinathi-rivaldo-60841a286)

## License

MIT, see [LICENSE](LICENSE).
