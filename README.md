# Soil Moisture Sensor — resistive analog + digital output

Sample sketch for the **[Soil Moisture Sensor (Analog + Digital)](https://circuit.rocks/products/soil-moisture-sensor-analog-and-digital)**, sold by [Circuitrocks](https://circuit.rocks/).

Reads a resistive soil moisture probe over its analog output, maps the reading to 0–100% moisture, and also reports the digital trip output. **No external library required.**

## What you need

- 1x soil moisture sensor module (comparator board + probe)
- 1x Arduino Uno (or compatible)
- Jumper wires
- Something moist to test on (potting soil, a wet sponge, or a glass of water)

## Wiring

| Sensor pin | Arduino Uno pin |
|------------|-----------------|
| VCC        | 5V (or 3.3V)    |
| GND        | GND             |
| AO         | A0              |
| DO         | D2              |

The probe (two prongs) plugs into the module. Insert the probe into the soil or your test medium.

## How it works

The two prongs measure the electrical resistance of whatever's between them. Water conducts, so:

- **Dry soil / air**: high resistance → high ADC reading (near 1023 on Uno).
- **Wet soil**: lower resistance → lower ADC reading.
- **Fully submerged**: lowest ADC reading (~350 with default calibration).

The on-board comparator + pot lets you set a threshold — the DO pin trips LOW when moisture exceeds it. AO is the analog reading, useful for continuous logging.

## Calibration

The default `DRY_VALUE = 900` and `WET_VALUE = 350` are rough starting points. **Calibrate for your sensor + soil**:

1. Flash and open Serial Monitor. Baud rate **9600**.
2. Hold the probe in **air (or bone-dry soil)** — note the `raw` value. Set `DRY_VALUE` to that.
3. Submerge the probe in **water** (or fully saturated soil) — note the `raw` value. Set `WET_VALUE` to that.
4. Re-flash. The 0–100% mapping is now accurate for your setup.

## Important — probe corrosion

**Resistive probes corrode over time when powered continuously.** The current flowing between the prongs slowly electrolyzes the metal. Within weeks to months of continuous operation, readings drift.

Two fixes:

1. **Power the sensor only during reads.** Add a MOSFET (or use a digital pin to source VCC) and turn it on for 100 ms, take a reading, turn it off. Read once per hour = ~99% duty cycle savings + no corrosion.
2. **Use a capacitive sensor instead.** Capacitive probes have no exposed metal contacting the soil. Circuitrocks sells them — search "capacitive soil moisture" on the store.

For a quick demo or a plant-watering-reminder gadget, the resistive sensor as-wired is fine for weeks. For real deployments, use one of the above.

## What the values mean

- **raw** — 0–1023 (10-bit ADC). Higher = drier.
- **moisture_%** — 0 (dry) to 100 (saturated), mapped from your calibration.
- **do_trip** — `WET` when the on-board comparator trips (adjust the pot for the trip point you want), `dry` otherwise.

## Datasheet

[Soil moisture sensor pinout & wiring (circuit.rocks)](https://circuit.rocks/products/soil-moisture-sensor-analog-and-digital)

## Troubleshooting

- **Reading always 1023 (max dry)** — probe not making contact, or module power is dead.
- **Reading always ~350 even in dry soil** — probe shorted, or calibration values swapped.
- **DO never trips** — the on-board pot is a tiny screw pot. Turn it (slowly) until the DO LED lights.
- **Readings drift by hundreds over hours** — corrosion (see above). Reduce duty cycle or switch to capacitive.
- **Different soil types read very differently at the same moisture level** — resistive probes measure conductivity, which depends on soil salt/mineral content. If you swap soil types, re-calibrate.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
