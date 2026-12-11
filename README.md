# 🖱️ AJAZZ AJ139 PRO Battery Widget

A lightweight Windows system tray application written in **C** to monitor the battery percentage of the **AJAZZ AJ139 PRO wireless mouse**.

This application communicates directly with the mouse through the Windows HID (Human Interface Device) interface, allowing users to check their mouse battery level directly from the Windows system tray without opening additional software.

Designed to be simple, lightweight, and efficient, with minimal resource consumption.

## ✨ Features

- **AJAZZ AJ139 PRO Support** – Specifically designed to communicate with the AJ139 PRO.
- **Battery Monitoring** – Retrieves the mouse battery percentage through HID communication.
- **System Tray Integration** – Displays the current battery percentage directly in the Windows system tray.
- **Automatic Refresh** – Updates battery information every 60 seconds.
- **Color Indicators**
  - 🟢 Green: Battery above 20%.
  - 🔴 Red: Battery at or below 20%.
  - ⚫ Gray: Battery information unavailable.
- **Device Selection** – Right-click the tray icon to select an available battery-reporting device.
- **Lightweight Performance** – Built using native C and Windows APIs.
- **Additional Device Support** – Can detect other devices that expose battery information through Windows device properties.

## 📸 Preview

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/2f04b6b3-56db-40da-9897-a472e7fe759b" />

<img width="226" height="118" alt="image" src="https://github.com/user-attachments/assets/c7510ceb-2ad2-4103-be20-79c1520bf420" />


## 🛠️ Built With

- C Programming Language
- Windows API (Win32)
- Windows HID API
- SetupAPI
- Windows Shell Notify Icon API
- GDI (Graphics Device Interface)

## 📋 Compatibility

| Component | Support |
|---|---|
| Operating System | Windows 10 / Windows 11 |
| Mouse | AJAZZ AJ139 PRO |
| Connection | Wireless USB Dongle / Wired USB |
| Architecture | Windows x64 |

### Device Identification

The application identifies the AJAZZ AJ139 PRO using its USB Vendor ID (VID) and Product ID (PID).

| Connection | Vendor ID | Product ID |
|---|---|---|
| Wireless Dongle | `25A7` | `FA7C` |
| Wired USB | `25A7` | `FA7B` |

## 🚀 Installation & Usage

1. Download the latest executable from the repository.
2. Connect your AJAZZ AJ139 PRO mouse to your computer.
3. Run `Ajazz AJ139 Pro Mouse Widget Battery.exe`.
4. The application will appear in the Windows system tray.
5. Check the battery percentage displayed on the tray icon.

### System Tray Controls

- **Left-click:** Refresh battery information and display available devices.
- **Right-click:** Open the device selection menu and application controls.
- **Select a device:** Switch between available battery-reporting devices.
- **Exit:** Close the application.

Battery information is automatically refreshed every 60 seconds.

## 📂 Project Structure

```text
AJAZZ-AJ139-PRO-Battery-Widget/
│
├── mousebattery.c
├── dongle.h
├── Ajazz AJ139 Pro Mouse Widget Battery.exe
├── LICENSE
└── README.md
```

## 🔧 Building from Source

You can compile the application yourself using Microsoft Visual C (MSVC).

### Requirements

- Windows 10 / Windows 11
- Microsoft Visual Studio or Visual Studio Build Tools
- MSVC C Compiler
- Windows SDK

### Required Libraries

- `setupapi.lib`
- `hid.lib`
- `shell32.lib`
- `user32.lib`
- `gdi32.lib`

### Compilation

Open the Developer Command Prompt for Visual Studio, navigate to the project directory, and execute:

```bash
cl /O2 mousebattery.c /link setupapi.lib hid.lib shell32.lib user32.lib gdi32.lib
```

Make sure `mousebattery.c` and `dongle.h` are located in the same directory before compiling.

## ⚠️ Notes & Limitations

- Battery readings depend on the mouse responding correctly to HID requests.
- Battery information may be unavailable if the device does not respond.
- Generic Bluetooth devices are supported only when Windows exposes their battery percentage through device properties.
- Battery updates are performed every 60 seconds, not continuously.
- This application is an independent community-made utility and is not affiliated with, sponsored by, or endorsed by AJAZZ.

## 🤝 Open Source & Contributions

**This project is open-source. Everyone is welcome to explore, replicate, modify, and improve it.**

The complete source code is publicly available in this repository.

You are free to:

- Use the application for personal or commercial purposes.
- Replicate the application and its functionality.
- Access, study, and learn from the source code.
- Modify and customize the code.
- Fork the repository and create your own version.
- Redistribute the original or modified source code.
- Build upon this project for other compatible devices.

### Contributions

Contributions, suggestions, bug reports, and improvements are always welcome!

If you have ideas to improve the application or want to expand device compatibility, feel free to fork the repository and submit a pull request.

**Feel free to experiment, modify, and build something better!**

## 📜 License

This project is intended to be distributed under the **MIT License**.

You are permitted to use, copy, modify, merge, publish, distribute, sublicense, and sell copies of the software, provided that the original copyright notice and license text are included.

See the [LICENSE](LICENSE) file for the complete license terms.

---

## 💙 Acknowledgements

Made for AJAZZ AJ139 PRO users who want a simple and lightweight way to monitor their mouse battery without unnecessary software.

**Built with C. Made for the community.** 🖱️
