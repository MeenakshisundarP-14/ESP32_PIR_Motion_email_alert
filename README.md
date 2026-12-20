# ESP32_PIR_Motion_email_alert

ESP32 and PIR (HC-SR501) motion detector with Google Apps Script email alerts and cooldown protection, simulated in Wokwi.

## Overview

This project detects motion using a PIR sensor wired to an ESP32 DevKit C v4 and sends an HTTPS `GET` request to a Google Apps Script Web app webhook to trigger an email notification. Rising-edge detection and a 30-second cooldown help prevent duplicate alerts from flooding the inbox.

- **Live Simulation:** [Open in Wokwi](https://wokwi.com/projects/483890964783783937)
- **Hardware / Simulator:** ESP32 DevKit C v4, PIR Motion Sensor (HC-SR501), red LED, 220 Ω resistor
- **Cloud Notification:** Google Apps Script Web app (`MailApp.sendEmail`)

## Features

- Wi-Fi connection and PIR warm-up calibration on boot
- Visual LED indicator mirroring sensor output (`GPIO 2`)
- HTTPS webhook trigger with redirect handling (`HTTPC_STRICT_FOLLOW_REDIRECTS`)
- Shared token verification on the Apps Script endpoint
- 30-second cooldown window to limit repeated email alerts
- Credential placeholders kept in public code and simulation links

## Wiring

| Component Pin | ESP32 Pin | Wire Color |
| :--- | :--- | :--- |
| PIR `VCC` | `5V` (`VIN` on 30-pin DevKit) | Red |
| PIR `GND` | `GND` | Black |
| PIR `OUT` | `GPIO 14` (`D14`) | Blue |
| LED Anode (via `220 Ω` resistor) | `GPIO 2` (`D2`) | Green |
| LED Cathode | `GND` | Black |

## Repository Structure

```text
ESP32_PIR_Motion_email_alert/
├── sketch.ino      # ESP32 firmware (safe placeholders only)
├── Code.gs         # Google Apps Script webhook (safe placeholders only)
├── diagram.json    # Wokwi circuit configuration
├── docs/           # Simulation and email alert screenshots
└── README.md
```

## Setup & Usage

1. **Google Apps Script:** Create a project at [script.google.com](https://script.google.com), paste `Code.gs`, and fill in your Gmail address (`RECIPIENT_EMAIL`) and a custom passphrase (`SECRET_TOKEN`).
2. **Deploy:** Select **Deploy → New deployment → Web app**, set **Execute as** to **Me** and **Who has access** to **Anyone**, authorize email permissions, and copy the `/exec` URL.
3. **ESP32 Firmware / Wokwi:** Load `diagram.json` and `sketch.ino` in Wokwi, temporarily insert your `/exec` URL and matching `SECRET_TOKEN`, and click **Start Simulation**.
4. **Trigger Test:** Once the Serial Monitor prints `System armed. Monitoring for motion...`, click the PIR sensor and choose **Simulate motion** to verify `HTTP Status: 200`, `Server Response: OK: Email alert sent`, and the received alert email.
   - *Physical hardware note:* When moving to real HC-SR501 hardware, remove `WIFI_CHANNEL` from `WiFi.begin(...)` and increase `WARMUP_MS` to roughly `30000`–`60000` ms.

## Screenshots

- **Wokwi Simulation & Serial Monitor:** `docs/wokwi-simulation.png`
- **Email Alert Received:** `docs/email-alert.png`

> Screenshots are cropped/blurred to hide personal email addresses and script identifiers.

## Security Note

Live Google Apps Script `/exec` URLs, secret tokens, and personal email addresses are excluded from this repository. Replace the placeholders locally when testing, and restore them before pushing updates or saving public simulation links.
