# Anarch - M5Stack Cardputer ADV Port
![](media/logo_big.png)

A port of **Anarch** (an open-source Doom-like FPS by [drummyfish](https://gitlab.com/drummyfish/anarch)) adapted and enhanced for the **M5Stack Cardputer ADV**. Based on the fork of Anarch-Cardputer by [TheBricktop](https://github.com/TheBricktop/Anarch-Cardputer). All credits are listed below.


---

## Screenshots
![](media/m5adv00.png)
![](media/m5adv01.png)
![](media/m5adv02.png)
![](media/m5adv03.png)
![](media/m5adv04.png)

---


## Changelog (Cardputer ADV Enhancements)

- **Cardputer ADV Keyboard Support (`TCA8418`):** Adapted input handling for the Cardputer ADV keyboard matrix and fixed simultaneous multi-key presses.
- **60 FPS Cap Unlock** + **Performance Optimization (`-O3`):** Raising the FPS limit from 30 to 60 + Enabled the `-O3` compiler optimization flag, boosting in-game framerate by ~20% (from 33 up to 41 FPS) with a ~16% increase in binary size.
- **Audio & Chiptune Music (`ES8311`):** Implemented real-time 8-bit sound effects and built-in chiptune music playback via `M5Cardputer.Speaker` (works on both the built-in speaker and the 3.5 mm headphone jack).
- **Gyroscope Aiming (`BMI270`):** Added optional gyroscope camera control (`gyro 0 / 1` toggle in `Options`) for horizontal turning and vertical free-look (`look 2`).
- **Scrollable & Circular Menus:** Added a 4-item scrolling window and infinite wrap-around navigation so long menus never clip off the `240×135` display.
- **Dedicated Pause Key (`ESC`):** Rebound the pause menu trigger from `S + /` to the standalone `` ` / ~ `` (`ESC`) key.
- **Dedicated Jump Key (`L`):** Rebound jump from `/` to `L` so switching weapons with `/ + A/D` no longer triggers accidental jumps.
- **Toggleable Map (`;`):** Changed map viewing from hold-to-view to a single-press toggle (press `;`, `.`, or `ESC` again to close the map without triggering the pause menu).
- **Revamped Menu Layout (`Options` & `About`):** Added `About` and `Options` submenus, moving all settings into `Options` for a cleaner, compact main and pause menu.
- **Persistent Volume Control (`0–9`):** Added an in-game master volume setting (`Options -> volume`) adjustable with `A` / `D` and saved in EEPROM across reboots.
- **FPS Counter (`fps 0 / 1`):** Added an optional real-time FPS overlay in the top-right corner toggled via `Options`.
- **Improved Story Text Readability:** Scaled up the font size by x1.5 in the intro and outro screens.
---

## Controls

### In-Game

| Key | Action |
| :--- | :--- |
| **`E` / `S`** | Move Forward / Backward |
| **`A` / `D`** | Turn Left / Right |
| **`.` + `A` / `D`** | Strafe Left / Right |
| **`.` + `E` / `S`** | Look Up / Down (when `look 1` or `2` is enabled) |
| **`,`** | Fire |
| **`L`** | Jump |
| **`/` + `A` / `D`** | Switch Weapon (Previous / Next) |
| **`;`** | Toggle Level Map (`;`, `.`, or `ESC` to close) |
| **`` ` `` / `~` (`ESC`)** | Open Pause Menu |
| **Gyroscope** | Tilt/turn device to aim (when `gyro 1` is enabled) |

### Menus & Level Summary

| Key | Action |
| :--- | :--- |
| **`E` / `S`** | Navigate Menu Up / Down |
| **`A` / `D`** | Change Level (`play`) or Adjust Volume (`0–9`) |
| **`,`** | Select / Toggle Option |
| **`.`** or **`` ` `` / `~` (`ESC`)** | Back / Close Submenu |
| **`A`** *(Level Complete screen)* | Continue Without Saving |
| **`D`** *(Level Complete screen)* | Save Progress & Continue to Next Level |

---

## Build Instructions (PlatformIO / pioarduino)

### 1. Build & Flash via USB-C
1. Open the project folder in **VS Code** or **VSCodium** with the **PlatformIO** (or **pioarduino**) extension installed.
2. Build the firmware (`Ctrl + Alt + B`) or upload it directly to your Cardputer ADV via USB-C (`Ctrl + Alt + U`).

### 2. Binary for M5Launcher (App Only)
After building, the standalone application binary is located at:
```text
.pio/build/m5stack-cardputer-adv/firmware.bin
```
Copy this file to your SD card to launch the game via **M5Launcher** (flashed at offset `0x10000`).

### 3. Merged Binary for M5Burner (Full Flash Image)
To generate a single merged `.bin` image (including bootloader and partition table) for flashing from address `0x0` via **M5Burner** or **esptool**, run the following command in the **PlatformIO Terminal**:

```bash
pio pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 merge_bin -o Anarch_ADV_v1.01d-f_m5burner.bin --flash_mode dio --flash_size 8MB 0x0 .pio\build\m5stack-cardputer-adv\bootloader.bin 0x8000 .pio\build\m5stack-cardputer-adv\partitions.bin 0x10000 .pio\build\m5stack-cardputer-adv\firmware.bin
```

*(PowerShell alternative if `pio` is not in your system `PATH`):*
```powershell
& "\$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 merge_bin -o Anarch_ADV_v1.01d-f_m5burner.bin --flash_mode dio --flash_size 8MB 0x0 .pio\build\m5stack-cardputer-adv\bootloader.bin 0x8000 .pio\build\m5stack-cardputer-adv\partitions.bin 0x10000 .pio\build\m5stack-cardputer-adv\firmware.bin
```

---

## Credits & License

- **Original Game:** [Anarch](https://gitlab.com/drummyfish/anarch) by Miloslav Číž (drummyfish) - Public Domain (`CC0 1.0`).
- **ESP8266 / ESPboy Port:** [ESPboy-edu/ESPboy_Anarch](https://github.com/ESPboy-edu/ESPboy_Anarch).
- **Original Cardputer Port:** [TheBricktop/Anarch-Cardputer](https://github.com/TheBricktop/Anarch-Cardputer).
- **License:** Distributed under the **Contextual Copyleft AI (CCAI) License v1.0** (see `LICENSE` for details).

**Project Lineage:** **Anarch** -> **Anarch ESP8266 / ESPboy Port** -> **Anarch Cardputer Port** -> **Anarch Cardputer ADV Port** (we are here).
