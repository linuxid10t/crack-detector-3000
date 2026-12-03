# Crack Detector 3000

ESP32 crack detector running on the "Cheap Yellow Display" (CYD, ESP32-2432S028R,
single-USB variant: ILI9341 2.8" TFT + XPT2046 resistive touch).

## Windows setup

1. **USB driver** – plug in the CYD and open Device Manager → *Ports (COM & LPT)*.
   If you see `USB-SERIAL CH340 (COMx)` you're done; otherwise install WCH's
   `CH341SER.EXE` driver (needs admin).
2. **VS Code** (the *User Installer* doesn't need admin).
3. **PlatformIO IDE** extension for VS Code. The first build downloads the ESP32
   toolchain and libraries automatically.
4. **Git for Windows**, then clone this repo to a short path outside OneDrive,
   e.g. `C:\dev\crack-detector-3000`.

## Build & flash

Open the folder in VS Code, then use the PlatformIO toolbar at the bottom:
✓ (Build), → (Upload), 🔌 (Serial Monitor, 115200 baud).

From a terminal:

```
pio run -e cyd -t upload
pio device monitor
```

Tips:
- Close the serial monitor before uploading, or the COM port will be busy.
- If upload stalls at `Connecting...`, hold the **BOOT** button until it starts writing.
- Use a USB *data* cable — charge-only cables are the #1 cause of "no COM port".

## Bring-up test

The current firmware is a hardware check: title bar on screen, RGB LED green when
ready, and touching the screen draws dots and prints coordinates (on screen and
serial). If the image is mirrored/garbled, your board may use an ST7789 panel —
change `ILI9341_2_DRIVER` in `platformio.ini`.

## CYD pin notes

| Function        | GPIO                              |
|-----------------|-----------------------------------|
| TFT (HSPI)      | SCLK 14, MOSI 13, MISO 12, CS 15, DC 2, BL 21 |
| Touch (VSPI)    | CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36 |
| RGB LED (act. low) | R 4, G 16, B 17                |
| LDR             | 34                                |
| Speaker         | 26                                |
| **Free for sensors** | CN1: 22, 27 · P3: 35 (input only), 22 (21 = backlight) |

GPIO 22/27 on CN1 are the natural choice for an I²C sensor (SDA/SCL).
