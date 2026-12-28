# ESP32 Discord Fullmute

[![License: CC BY-NC-SA 4.0](https://img.shields.io/badge/License-CC%20BY--NC--SA%204.0-darkblue.svg)](https://creativecommons.org/licenses/by-nc-sa/4.0/)

## The Idea
A simple, zero-extra-hardware Bluetooth mute button for Discord using an ESP32. I created this project because I didn't want to tab out of games or switch to the Discord app just to manually mute and deafen myself.

It uses the built-in `BOOT` button and onboard LED of a standard ESP32—no soldering, breadboard, or external switches required.

## Features

* **No extra hardware needed:** Uses the onboard `BOOT` button (`GPIO 0`) and built-in LED (`GPIO 2`).
* **Bluetooth HID Keyboard:** Connects wirelessly as `ESP32_MuteKey` and sends a customizable keybind (`Ctrl + Alt + M`).
* **Visual Status Feedback:** The onboard LED shows both the Bluetooth connection status and your current mute state.
* **Clean Debouncing:** Non-blocking button debouncing using `millis()` and Linux/Wayland-friendly key press timing.

## Prerequisites

* Any standard **ESP32 development board**
* Arduino IDE (with ESP32 board support installed)
* The **[ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard/releases)** library

## How to Use

1. **Download & Open:**
   Clone this repository or download the `esp32_discord_fullmute` folder and open `esp32_discord_fullmute.ino` in the Arduino IDE.
2. **Install the Library:**
   Make sure the `ESP32-BLE-Keyboard` library is installed in your Arduino IDE.
3. **Flash the ESP32:**
   Select your ESP32 board and port, then click **Upload**.
4. **Pair via Bluetooth:**
   Open the Bluetooth settings on your PC and connect to **`ESP32_MuteKey`**.
5. **Configure Discord:**
   * Open Discord and go to **User Settings → Keybinds**.
   * Click **Add a Keybind**.
   * Set the Action to **Toggle Deafen** (Fullmute).
   * Record **`Ctrl + Alt + M`** as the keybind.
6. **Mute away:**
   Press the **`BOOT`** button on your ESP32 to toggle fullmute anytime!

## LED Status Guide

| LED Behavior | Meaning |
| :--- | :--- |
| **Slow Blinking** (every 800 ms) | Waiting for Bluetooth connection |
| **Off** | Connected & Unmuted |
| **Solid On** | Connected & Fullmuted |

## Troubleshooting
![Vesktop error](Pictures/vesktop.png)
If your Vesktop/Discord says something similar, do this:  
1. Go to your OS settings and make a new Keyboard shortcut called **ESP32-Mute** with the keybining `Ctrl` + `Alt` + `M`
2. Let this shortcut run the Command `vesktop --run-shortcut toggleDeafen`. Now it should work. 
  
> *WORK SMARTER NOT HARDER*
>
> — Allan H. Mogensen

