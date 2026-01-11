# Bad Apple ESP32 Streamer

A high-performance "Bad Apple" video streamer for ESP32 and ILI9341 displays. Achieves smooth 24 FPS monochrome playback over a 500kbps serial connection using optimized rendering and hardware scaling.

## 🚀 Features
- **24 FPS Fluid Playback**: Rock-solid frame rate even at low baud rates.
- **Hardware Scaling**: Renders a 96x72 stream at **192x144** on-screen (2x scaling).
- **Optimized Rendering**: Uses `TFT_eSPI` row-burst pushing for maximum efficiency.
- **Robust Sync**: Python-Arduino handshake ensures perfect start-up every time.

## 🛠️ Hardware Requirements
- **Microcontroller**: ESP32 (Tested on NodeMCU-32S)
- **Display**: ILI9341 320x240 LCD (SPI)
- **Wiring**:
  - `MOSI`: Pin 23
  - `SCLK`: Pin 18
  - `CS`: Pin 5
  - `DC`: Pin 2
  - `RST`: Pin 4
  - `VCC/LED`: 3.3V
  - `GND`: GND

## 📦 Software Setup

### 1. Arduino IDE
- Install the **TFT_eSPI** library.
- Configure `User_Setup.h` in the library folder (or use the provided `User_Setup.h` in this repo).

### 2. Python Environment
- Install `pyserial`:
  ```bash
  pip install pyserial
  ```

### 3. Video Processing (FFmpeg)
You need to convert the source video to a specific 1-bit raw format (or use the provided `badapple_96x72.raw`):
```bash
ffmpeg -i badapple.mp4 -vf "fps=24,scale=96:72,format=monow" -f rawvideo badapple_96x72.raw
```

## 🎮 How to Run

1.  **Flash**: Upload `badapple.ino` to your ESP32.
2.  **Prepare**: Ensure `badapple_96x72.raw` is in the same folder as the Python script.
3.  **Stream**: Run the streamer:
    ```bash
    python badapple.py
    ```

## ⚙️ Technical Details
- **Resolution**: 96x72 pixels (Input) -> 192x144 (Output).
- **Baud Rate**: 500,000 (Optimized for standard USB-Serial chips).
- **Bandwidth**: ~21 KB/s (42% utilization for high stability).

## 🔧 Troubleshooting
- **Handshake Failed**: Press the **Reset** button on the ESP32 after running the Python script.
- **Glitchy Video**: Lower the `FPS` in `badapple.py` or ensure your USB cable is high quality.
- **White Screen**: Check your `User_Setup.h` pin definitions for `TFT_eSPI`.
