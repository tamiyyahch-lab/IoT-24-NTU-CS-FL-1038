# ESP32-Static-IP-Homework

**Course:** Embedded IoT Systems

**Instructor:** Dr. Nasir Mahmood

**Assignment:** Homework-3 - ESP32 Wi-Fi Connection Using Static IP Address

## Objective

The goal of this project is to connect an ESP32 to Wi-Fi using a **Static IP address**.

Normally, a router gives an IP address to the ESP32 automatically (this is called DHCP).
In this project, we set the IP address ourselves. Then we check it on the Serial Monitor.

## Hardware / Simulation Setup

- Board: ESP32 DevKit (simulated in Wokwi)
- Tools: VS Code, PlatformIO, Wokwi extension
- No extra parts are needed. Only the ESP32 is used.
- The ESP32 is used in Station (STA) mode. This means it connects to a Wi-Fi network.

## Wi-Fi Configuration

| Setting  | Value                 |
|----------|-----------------------|
| SSID     | `Wokwi-GUEST`         |
| Password | (empty, open network) |

`Wokwi-GUEST` is the free Wi-Fi network that Wokwi gives for simulation.

## Static IP Parameters

| Parameter     | Value           | Meaning                               |
|---------------|-----------------|---------------------------------------|
| IP Address    | `10.10.0.200`   | The address we give to the ESP32      |
| Gateway       | `10.10.0.2`     | The router address                    |
| Subnet Mask   | `255.255.255.0` | Shows the size of the network         |
| Primary DNS   | `8.8.8.8`       | Changes website names into IP address |
| Secondary DNS | `8.8.4.4`       | Backup DNS (optional)                 |

These values match the Wokwi simulated network. A home router can use different values.

## Project Files

- `src/main.cpp` - the ESP32 program
- `platformio.ini` - PlatformIO settings
- `diagram.json` - Wokwi circuit file
- `wokwi.toml` - tells Wokwi where the firmware is

## How the Program Works

1. Start the Serial Monitor at 115200 speed.
2. Set the ESP32 to Station mode with `WiFi.mode(WIFI_STA)`.
3. Set the static IP with `WiFi.config()`. This is done **before** `WiFi.begin()`.
4. Connect to Wi-Fi with `WiFi.begin(ssid, password)`.
5. Wait and check `WiFi.status()` until it is `WL_CONNECTED` (maximum 20 seconds).
6. Print the IP address, gateway, subnet mask and DNS on the Serial Monitor.

## How to Run

1. Open this project folder in VS Code. PlatformIO must be installed.
2. Click **Build** (the tick icon at the bottom).
3. Open `diagram.json`.
4. Click the green **Start Simulation** button.
5. Look at the output in the Serial Monitor.

## Expected Output

```
Connecting to WiFi...
WiFi Connected Successfully!
Network Configuration:
IP Address: 10.10.0.200
Gateway: 10.10.0.2
Subnet Mask: 255.255.255.0
Primary DNS: 8.8.8.8
Secondary DNS: 8.8.4.4
```

The IP address in the output is the same as the one we set. So the static IP works.