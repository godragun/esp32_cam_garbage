# esp32_cam_garbage

This project uses an ESP32-CAM module to identify garbage and can be extended for smart waste management applications.

## Purpose

- Capture images using the ESP32-CAM
- (Optionally) Process images locally or send them to a server for garbage detection/classification

## What You Need to Download

1. **Arduino IDE**  
   Download and install from [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software).

2. **ESP32 Board Support for Arduino IDE**  
   - Open Arduino IDE
   - Go to `File > Preferences`
   - Add this URL to "Additional Boards Manager URLs":  
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools > Board > Boards Manager`
   - Search for `ESP32` and install the package by Espressif Systems

3. **ESP32-CAM Library (Optional, for camera functions)**  
   - In Arduino IDE, go to `Sketch > Include Library > Manage Libraries`
   - Search for and install "ESP32" libraries if needed

4. **(Optional) Any dependencies for server-side processing**  
   - For advanced features like image recognition, you may need to set up a server or use additional libraries (e.g., Python Flask, TensorFlow Lite, etc.)

## ESP32-CAM Pinout

Connect your ESP32-CAM as follows (default pinout for most ESP32-CAM modules):

| ESP32-CAM Pin | Function                |
|---------------|------------------------|
| 3V3           | 3.3V Power             |
| GND           | Ground                 |
| U0R (GPIO3)   | UART RX (programming)  |
| U0T (GPIO1)   | UART TX (programming)  |
| GPIO0         | Flash mode (GND to program) |
| 5V            | 5V Power (if needed)   |
| Other Pins    | Camera, LEDs, etc.     |

**Programming Mode:**  
To upload code, connect GPIO0 to GND and reset the board. Remove GPIO0 from GND after uploading to run the program.

## Typical Connections

- **FTDI Programmer** (for programming ESP32-CAM):
  - FTDI TX → U0R (GPIO3)
  - FTDI RX → U0T (GPIO1)
  - FTDI GND → GND
  - FTDI 5V → 5V (or 3.3V if your FTDI supports it)
  - GPIO0 → GND (for upload only)

- **Camera Module** (already attached on ESP32-CAM)

## How to Use

1. Wire your ESP32-CAM as described above.
2. Open Arduino IDE and select "AI Thinker ESP32-CAM" or your board under `Tools > Board`.
3. Load or write your program (for simple camera streaming, see the "CameraWebServer" example in Arduino IDE).
4. Set the Wi-Fi credentials in your code.
5. Put ESP32-CAM in programming mode (GPIO0 → GND), upload the code, then disconnect GPIO0 from GND and reset the board.
6. Open Serial Monitor to get the ESP32-CAM's IP address and access the camera stream in your browser.

## Example Use Case

- Monitor a garbage bin and send a notification/image when garbage is detected.
- Integrate with machine learning for object (garbage) classification.

---

**Note:**  
Always check your ESP32-CAM model's documentation for exact pinout and voltage requirements. Incorrect wiring can damage your board.
