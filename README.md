# 🎶 ESP32 Multi-Channel Audio-Visual Music Synthesizer

An embedded systems project built on the **Espressif ESP32** microcontroller that synthesizes multi-note musical melodies via a passive piezoelectric buzzer while driving a synchronized **5-channel LED light show**.

What started as a dual-LED emergency siren prototype evolved into a modular, deterministic audio-visual jukebox featuring real-time PWM frequency synthesis, BPM tempo mapping, and dynamic LED choreography (wave sweeps, center-outward lowrider pulses, and pitch-reactive equalizers).

---

## 🚀 Features
* **Multi-Song Jukebox Engine:** Built-in transcriptions for *Carol of the Bells*, *Despacito*, *GTA San Andreas Theme*, *Memory Reboot*, and *XXXTENTACION – SAD!*.
* **Deterministic Acoustic Synthesis:** Maps exact musical note frequencies (Hz), rests, and BPM-scaled note durations using hardware timers (`tone()` / `noTone()`).
* **Dynamic 5-LED Choreography:** Automatically switches visual modes per song—including linear wave sweeps, symmetrical center-outward pulses, and pitch-reactive VU equalizer bars.
* **Hardware-Safe Circuit Design:** Uses dedicated 3.3V GPIO channels with individual 220Ω–330Ω current-limiting resistors.

---

## 🛠️ Hardware Components
* **Microcontroller:** ESP32 Development Board (32-bit Dual-Core Xtensa LX6, 3.3V logic)
* **Audio Output:** 1x Passive Piezoelectric Buzzer
* **Visual Output:** 5x LEDs (Red / Green / Blue)
* **Protection:** 5x Current-Limiting Resistors (220Ω – 330Ω)
* **Prototyping:** Full-size Breadboard & Male-to-Female / Male-to-Male Jumper Wires

---

## 🔌 Pinout & Wiring Table

| Peripheral | ESP32 Label | GPIO Pin | Connection Notes |
| :--- | :--- | :--- | :--- |
| **Passive Buzzer (+)** | `D18` | `GPIO 18` | Negative leg connected to common `GND` |
| **LED 1 (Left)** | `RX2` | `GPIO 16` | Anode via 220Ω resistor; Cathode to `GND` |
| **LED 2** | `TX2` | `GPIO 17` | Anode via 220Ω resistor; Cathode to `GND` |
| **LED 3 (Center)** | `D19` | `GPIO 19` | Anode via 220Ω resistor; Cathode to `GND` |
| **LED 4** | `D22` | `GPIO 22` | Anode via 220Ω resistor; Cathode to `GND` |
| **LED 5 (Right)** | `D21` | `GPIO 21` | Anode via 220Ω resistor; Cathode to `GND` |

> **⚠️ Breadboard Wiring Note:** Many full-size breadboards feature physical splits along the top/bottom `-` (`GND`) power rails. Ensure jumper bridges are placed across rail gaps so all 5 LEDs share a continuous common ground with the ESP32 `GND` pin.

---

## 🧠 Engineering Challenges & Lessons Learned
1. **Split Power Rail Continuity:** When scaling from 2 LEDs to 5 LEDs, outer channels experienced open-circuit behavior due to segmented ground rails on the breadboard. Resolved via direct `3V3` rail continuity testing and jumper bridging.
2. **Acoustic Resonance vs. Duty Cycle:** Passive buzzers achieve peak Sound Pressure Level (SPL) near their resonant band (~2 kHz–2.7 kHz). Transposing melodies into higher octaves significantly improves acoustic clarity on 3.3V GPIO logic.
3. **Deterministic Array Bounds:** Replaced dynamic macro sizing with explicit constant array bounds to guarantee zero truncation across 100+ note sequences.

---

## 💻 How to Run
1. Install the **Arduino IDE** with the **ESP32 Board Manager** package (`esp32` by Espressif Systems).
2. Wire the ESP32 and breadboard according to the **Pinout Table** above.
3. Open `ESP32_Audio_Visual_Synthesizer.ino` in Arduino IDE.
4. Select your ESP32 board and COM port, then click **Upload**.

---

## 🔮 Future Scope & Maintainability
* **Wireless OTA Control:** Add an ESP32 **Wi-Fi Web Server** or **Bluetooth BLE** interface to switch songs and LED modes from a smartphone.
* **High-Fidelity Audio:** Upgrade from passive PWM buzzer output to an **I2S DAC + Class-D Amplifier (MAX98357A)** for polyphonic WAV/MP3 playback.
* **Custom PCB:** Migrate the breadboard layout to a compact 2-layer PCB for permanent deployment as a desk visualizer or accessible audio-visual alert device.
