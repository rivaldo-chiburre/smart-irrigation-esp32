/*
  Smart Irrigation System - ESP32
  --------------------------------
  Reads a capacitive soil moisture sensor and switches a water pump
  (through a relay) on when the soil is dry and off when it is wet enough.

  Safety features:
    - Hysteresis: separate start/stop thresholds so the pump does not chatter.
    - Maximum run time: the pump is always stopped after MAX_RUN_MS.
    - Minimum rest time: the pump cannot restart until MIN_REST_MS has passed.
    - Sensor fault detection: the pump is forced off if readings are impossible
      (for example a disconnected sensor).

  Board:  ESP32 DevKit (Arduino core for ESP32)
  Sensor: Capacitive soil moisture sensor v1.2 (analog output)
  Output: 1-channel relay module driving a small 5V/12V pump
*/

// ---------- Pin configuration ----------
const int SOIL_PIN  = 34;   // ADC1 pin (input only). Avoid ADC2 pins if using WiFi.
const int RELAY_PIN = 26;   // Relay control input
const int LED_PIN   = 2;    // Onboard LED: on while the pump is running

// Most relay modules are "active LOW" (LOW = relay on). Change if yours is not.
const bool RELAY_ACTIVE_LOW = true;

// ---------- Sensor calibration (see README: "Calibrating the sensor") ----------
// Raw ADC values (0-4095). A capacitive sensor reads HIGH in dry air, LOW in water.
const int DRY_RAW = 3000;   // sensor in open air
const int WET_RAW = 1300;   // sensor in a glass of water (up to the line)

// ---------- Watering rules ----------
const int START_BELOW_PCT = 30;   // start watering when moisture drops below this
const int STOP_ABOVE_PCT  = 60;   // stop watering when moisture rises above this

const unsigned long SAMPLE_INTERVAL_MS = 2000UL;        // how often to read the sensor
const unsigned long MAX_RUN_MS         = 30UL * 1000UL; // longest single watering
const unsigned long MIN_REST_MS        = 10UL * 60UL * 1000UL; // wait between waterings

// ---------- State ----------
bool pumpOn = false;
bool hasWatered = false;            // false until the first watering has happened
unsigned long pumpStartedAt = 0;
unsigned long pumpStoppedAt = 0;
unsigned long lastSampleAt  = 0;

// ---------- Helpers ----------
void setPump(bool on) {
  pumpOn = on;
  bool level = RELAY_ACTIVE_LOW ? !on : on;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  if (on) {
    pumpStartedAt = millis();
  } else {
    pumpStoppedAt = millis();
    hasWatered = true;
  }
}

// Average several readings to smooth out ADC noise.
int readSoilRaw() {
  long sum = 0;
  const int samples = 10;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(SOIL_PIN);
    delay(5);
  }
  return (int)(sum / samples);
}

// Convert a raw reading to 0-100 % moisture (0 = dry, 100 = wet).
int rawToPercent(int raw) {
  long pct = map(raw, DRY_RAW, WET_RAW, 0, 100);
  return (int)constrain(pct, 0, 100);
}

bool sensorLooksBroken(int raw) {
  // Readings at the extreme ends of the ADC range usually mean a wiring fault.
  return raw < 100 || raw > 4000;
}

// ---------- Arduino entry points ----------
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);   // 0-4095

  setPump(false);             // always start with the pump off
  hasWatered = false;         // the call above counts as a stop, not a watering

  Serial.println("Smart Irrigation System started");
  Serial.println("time_s,raw,moisture_pct,pump");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleAt < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleAt = now;

  int raw = readSoilRaw();

  // Fail safe: never run the pump on bad data.
  if (sensorLooksBroken(raw)) {
    if (pumpOn) setPump(false);
    Serial.print("ERROR: sensor reading out of range (raw=");
    Serial.print(raw);
    Serial.println("). Pump disabled. Check wiring.");
    return;
  }

  int moisture = rawToPercent(raw);

  if (pumpOn) {
    bool wetEnough = moisture >= STOP_ABOVE_PCT;
    bool timedOut  = (now - pumpStartedAt) >= MAX_RUN_MS;
    if (wetEnough || timedOut) {
      setPump(false);
      Serial.println(wetEnough ? "Pump OFF: soil wet enough"
                               : "Pump OFF: max run time reached");
    }
  } else {
    bool dry = moisture < START_BELOW_PCT;
    bool rested = !hasWatered || (now - pumpStoppedAt) >= MIN_REST_MS;
    if (dry && rested) {
      setPump(true);
      Serial.println("Pump ON: soil is dry");
    }
  }

  // CSV log line (easy to paste into Excel for a chart)
  Serial.print(now / 1000);
  Serial.print(",");
  Serial.print(raw);
  Serial.print(",");
  Serial.print(moisture);
  Serial.print(",");
  Serial.println(pumpOn ? "ON" : "OFF");
}
