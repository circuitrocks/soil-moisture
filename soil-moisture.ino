/*
 * Soil Moisture Sensor Demo
 * --------------------------
 * Reads the analog output of a resistive soil moisture sensor and reports
 * both the raw ADC reading and a mapped 0-100% moisture estimate. Also
 * reads the on-board digital comparator output.
 *
 * No external library required.
 *
 * Target board: Arduino Uno (or any 5V/3.3V Arduino)
 * Wiring (typical soil moisture module — 4 pins):
 *   Sensor VCC -> Arduino 5V (or 3.3V)
 *   Sensor GND -> Arduino GND
 *   Sensor AO  -> Arduino A0    (analog reading — the useful one)
 *   Sensor DO  -> Arduino D2    (digital trip, set by on-board pot)
 *
 * !! CAVEAT — resistive soil moisture probes CORRODE over time when
 *    continuously powered. For real deployments, add a MOSFET to power
 *    the sensor only during a reading (e.g. once per hour). This sketch
 *    powers the sensor continuously for demo purposes.
 *
 *    For long-term use, buy a CAPACITIVE soil moisture sensor instead —
 *    Circuitrocks sells them too, and they don't corrode.
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

const uint8_t AO_PIN = A0;
const uint8_t DO_PIN = 2;

// Calibrate these two for YOUR sensor + soil (see README).
// DRY_VALUE   = raw ADC when the probe is in bone-dry soil or air
// WET_VALUE   = raw ADC when the probe is fully submerged in water
// The specific numbers vary between modules and boards.
const int DRY_VALUE = 900;
const int WET_VALUE = 350;

void setup() {
  Serial.begin(9600);
  pinMode(DO_PIN, INPUT);
  Serial.println(F("Soil moisture sensor"));
  Serial.println(F("raw\tmoisture_%\tdo_trip"));
}

void loop() {
  int raw = analogRead(AO_PIN);
  bool trip = (digitalRead(DO_PIN) == LOW);   // most modules pull LOW when wet

  // Map raw ADC to 0-100%. Note the ADC value is INVERTED for resistive
  // probes: dry soil has high resistance -> higher ADC value.
  int moisture = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  moisture = constrain(moisture, 0, 100);

  Serial.print(raw);
  Serial.print('\t');
  Serial.print(moisture);
  Serial.print(F("%\t\t"));
  Serial.println(trip ? "WET" : "dry");

  delay(1000);
}
