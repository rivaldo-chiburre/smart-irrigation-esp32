# Wiring

## Connections

| From | To | Notes |
| --- | --- | --- |
| Soil sensor VCC | ESP32 3V3 | Use 3.3 V so the analog output stays within the ESP32's ADC range |
| Soil sensor GND | ESP32 GND | |
| Soil sensor AOUT | ESP32 GPIO 34 | ADC1 pin, input only |
| Relay VCC | ESP32 VIN (5 V) | Match your relay module's voltage |
| Relay GND | ESP32 GND | Common ground |
| Relay IN | ESP32 GPIO 26 | Control signal |
| Pump supply (+) | Relay COM | Separate power supply |
| Relay NO | Pump (+) | Normally Open: pump runs only when the relay is energised |
| Pump (-) | Pump supply (-) | |
| Flyback diode | Across pump terminals | Stripe (cathode) towards the pump's positive side |

The onboard LED (GPIO 2) lights while the pump runs; no extra wiring is needed.

## Diagram (text)

```
            +-------------------+
 Sensor ----| GPIO34     GPIO26 |---- Relay IN
 (3V3,GND)  |       ESP32       |
            | 3V3  GND   VIN    |
            +-------------------+

 Pump supply (+) ---- Relay COM
                      Relay NO ---- Pump (+)
 Pump supply (-) ------------------ Pump (-)
```

## Safety notes

- Keep all mains electricity away from this project. Use a low-voltage
  (5 V or 12 V DC) pump only.
- Keep the ESP32, relay and wiring dry. Mount them above the water container.
- Do not power a pump from an ESP32 GPIO pin. The relay isolates the pump
  circuit from the microcontroller.
- Test the relay and pump with the sensor disconnected first: the firmware
  should refuse to run the pump and print an error.
