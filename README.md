# Radio Transmitter

A small Arduino-based FM radio transmitter project. This repository contains the transmitter sketch and a simple driver for the FMTX module so you can broadcast low-power FM audio to nearby FM receivers.

**Quick summary:**
- **Hardware:** Arduino (Uno/Nano/compatible) and an FMTX transmitter module (e.g., TEA5767/ similar simple FM transmitter module).
- **Software:** `Rado_transmitter.ino` (main sketch) and driver files in `driver/` (`FMTX.cpp`, `FMTX.h`).
- **License:** MIT — free to use, modify, and distribute (see License section).

**Note:** Check and follow your local regulations before transmitting on FM frequencies. Low-power test use may be permitted in some jurisdictions; higher-power transmissions can be illegal.

**Contents**
- `Rado_transmitter.ino` — main Arduino sketch (broadcasts audio or test tone depending on wiring and hardware setup).
- `driver/FMTX.cpp` — driver implementation for the FMTX transmitter module.
- `driver/FMTX.h` — header file for the driver.

**Hardware required**
- Arduino Uno / Nano / compatible microcontroller board.
- FMTX FM transmitter module (check module variant and pinout).
- Audio source (e.g., microphone, line-in from phone/MP3 player) or generate tones from Arduino.
- Wires, breadboard, antenna (simple wire) as required.

**Typical wiring (example)**
1. Power the FMTX module from the Arduino's `5V` (or `3.3V` if the module requires it) and `GND`.
2. Connect I2C/SPI/serial pins as required by your specific FMTX module and driver — check `driver/FMTX.h` for expected pins.
3. Connect audio input (if supported) to the module's audio input pin or route audio to the Arduino analog pin if the sketch supports modulation via software.
4. Attach a short antenna (a 17–75 cm insulated wire works for testing) to the module's antenna output.

Because modules vary, inspect the module's documentation and the driver source to confirm exact pin mappings.

**Software / Upload instructions**
1. Install the Arduino IDE (or use Arduino CLI).
2. Open `Rado_transmitter.ino` in the IDE.
3. Select the correct board and COM port.
4. Verify and upload the sketch.

If using Arduino CLI, an example command sequence (PowerShell) is:

```powershell
arduino-cli compile --fqbn arduino:avr:uno Rado_transmitter
arduino-cli upload -p COM3 --fqbn arduino:avr:uno Rado_transmitter
```

Replace `--fqbn` and `COM3` with your board and port. For more advanced builds, add libraries or adjust board type accordingly.

**How to use**
- Power the Arduino and the FMTX module.
- Tune a nearby FM receiver to the frequency configured in the sketch/driver.
- Play audio from the connected source or use the Arduino to generate tones.

**Driver notes**
- The `driver/FMTX.*` files implement basic control and tuning for the FMTX module used here. If you replace the hardware with a different module, update or replace the driver accordingly.

**Troubleshooting**
- No output: check power, wiring, and antenna connection.
- Weak signal: try a longer antenna, check audio levels, or confirm module power requirements.
- Unexpected frequency: verify the frequency set in the sketch and any calibration constants in the driver.

**License (MIT)**
Copyright (c) 2025 ocircleo

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
