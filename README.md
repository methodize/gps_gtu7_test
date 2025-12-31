# GT-U7 GPS Module Test - Arduino Nano 33 IoT

Test sketch for the GT-U7 GPS module using Arduino Nano 33 IoT. Displays real-time GPS location, altitude, speed, satellite count, and UTC time.

## Hardware Requirements

- **Arduino Nano 33 IoT** (SAMD21, 3.3V logic)
- **GT-U7 GPS Module** (NEO-6M based GPS module)
- **Breadboard and jumper wires**
- **USB cable** for Arduino programming and serial monitor

## GT-U7 GPS Module Overview

The GT-U7 is a compact GPS module based on the u-blox NEO-6M chip:
- **Chipset:** u-blox NEO-6M
- **Voltage:** 3.3V - 5V (built-in voltage regulator)
- **Output:** NMEA sentences via serial UART
- **Baud Rate:** 9600 (default)
- **Update Rate:** 1 Hz (default, configurable up to 5 Hz)
- **Channels:** 50
- **Sensitivity:** -161 dBm
- **Accuracy:** 2.5m CEP (Circular Error Probable)
- **Cold Start:** ~30 seconds (with clear sky view)
- **Warm Start:** ~28 seconds
- **Hot Start:** ~1 second
- **Antenna:** Built-in ceramic antenna (some modules have external antenna connector)

## Wiring Diagram

### Arduino Nano 33 IoT to GT-U7 GPS Module

```
GT-U7          Arduino Nano 33 IoT
-----          --------------------
VCC      <-->  3.3V (or 5V - module has regulator)
GND      <-->  GND
TX       <-->  D0 (RX - Serial1 receive)
RX       <-->  D1 (TX - Serial1 transmit) [optional]
```

**Important Notes:**
- **GT-U7 TX connects to Arduino D0 (RX)** - GPS transmits to Arduino
- **GT-U7 RX connection is optional** - Only needed if you plan to send configuration commands to the GPS
- **3.3V or 5V:** The GT-U7 has a built-in voltage regulator, so either voltage works. Using 3.3V is safer for the Nano 33 IoT's 3.3V logic pins.
- **Serial1 pins on Nano 33 IoT:** D0 (RX) and D1 (TX)

### Visual Connection Guide

```
         +-------------------+
         |    GT-U7 GPS      |
         |    Module         |
         +-------------------+
         | VCC GND TX  RX PPS|
         +--+---+---+---+----+
            |   |   |   |
           3.3V | TX  RX (optional)
            |  GND  |   |
            |   |   |   |
         +--+---+---+---+----+
         |  3V3 GND D0  D1   |
         |                   |
         | Arduino Nano 33   |
         |       IoT         |
         +-------------------+
```

## Software Requirements

### Arduino IDE Setup

1. **Install Arduino SAMD Boards:**
   - Open Arduino IDE
   - Go to: Tools > Board > Boards Manager
   - Search for "Arduino SAMD Boards"
   - Install version 1.8.14 or later

2. **Install TinyGPSPlus Library:**
   - Go to: Sketch > Include Library > Manage Libraries
   - Search for "TinyGPSPlus" by Mikal Hart
   - Click Install

### Arduino CLI Setup

```bash
# Install SAMD board support
arduino-cli core install arduino:samd

# Install TinyGPSPlus library
arduino-cli lib install TinyGPSPlus
```

## Installation

1. **Clone or download this repository**
2. **Connect the hardware** according to the wiring diagram above
3. **Open `gps_gtu7_test.ino` in Arduino IDE or upload via CLI**

### Compile and Upload (Arduino CLI)

```bash
# Connect Arduino Nano 33 IoT via USB

# Compile the sketch
arduino-cli compile --fqbn arduino:samd:nano_33_iot ~/Arduino/gps_gtu7_test

# Upload to board (adjust port if needed)
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:samd:nano_33_iot ~/Arduino/gps_gtu7_test

# Open serial monitor
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=115200
```

## Usage

1. **Upload the sketch** to your Arduino Nano 33 IoT
2. **Place the GPS module** near a window or outdoors with clear sky view
3. **Open Serial Monitor** at 115200 baud
4. **Wait for GPS fix** (30-60 seconds for initial cold start)

### Serial Monitor Output

The sketch displays:
- **Location:** Latitude and longitude with Google Maps link
- **Altitude:** In meters and feet
- **Speed:** In km/h and mph
- **Course:** Heading in degrees and cardinal direction (N, NE, E, etc.)
- **Satellites:** Number of satellites in view
- **HDOP:** Horizontal Dilution of Precision (accuracy indicator)
- **UTC Time:** Current date and time from GPS satellites

### Example Output

```
GT-U7 GPS Module Test
=====================

Location: Lat: 37.422408  Lon: -122.085609
          https://maps.google.com/?q=37.422408,-122.085609
Altitude: 15.2 m (49.9 ft)
Speed:    0.0 km/h (0.0 mph)
Course:   245.3 deg (WSW)
Sats:     8 in view
HDOP:     1.25 (Excellent)
UTC Time: 2025-12-31 18:45:23

Chars processed: 2845  Sentences with fix: 15  Failed checksum: 0

Note: GPS requires clear view of sky. Initial fix may take 30-60 seconds.
```

## Understanding GPS Fix Time

- **Cold Start (30-60s):** First power-on or after moving >300km
- **Warm Start (~28s):** Powered off for a few hours
- **Hot Start (1s):** Recently powered off, same location

**Tips for faster GPS fix:**
- Position the module near a window or outdoors
- Ensure clear view of the sky (buildings/trees block signals)
- Be patient during cold start (can take up to 2 minutes)
- Backup battery (if module has one) enables warm/hot starts

## Troubleshooting

### No GPS Data Received

**Symptom:** Serial monitor shows "No GPS data received - check wiring!"

**Solutions:**
1. Verify GT-U7 TX connects to Arduino D0 (RX on Serial1)
2. Check power connections (VCC and GND)
3. Ensure GPS module LED is blinking (indicates it's powered and searching)
4. Try swapping TX/RX if accidentally reversed

### GPS Data But No Fix

**Symptom:** Shows "No Fix" for location, altitude, speed

**Solutions:**
1. Move GPS module outdoors or near window with sky view
2. Wait longer (cold start can take 60+ seconds)
3. Check for obstructions (buildings, trees, metal roof)
4. Ensure GPS module antenna is facing up toward sky
5. Check "Sats" count - need at least 4 satellites for 3D fix

### Incorrect/Jumpy Location

**Symptom:** Location jumps around or shows wrong position

**Solutions:**
1. Check HDOP value - should be < 2.0 for good accuracy
2. Wait for more satellites to be acquired (8+ is ideal)
3. Ensure stable power supply to GPS module
4. Move away from sources of RF interference

### Failed Checksum Errors

**Symptom:** "Failed checksum" count increases

**Solutions:**
1. Check wiring connections (loose connections cause data corruption)
2. Add short wires or shielded cables
3. Move away from sources of electrical noise
4. Usually harmless if occasional (< 5% of sentences)

## Configuration Options

### In the Sketch

You can modify these constants in `gps_gtu7_test.ino`:

```cpp
#define GPS_BAUD 9600              // GPS module baud rate (default 9600)
const unsigned long UPDATE_INTERVAL = 1000;  // Update interval in ms (1000 = 1 second)
```

### Raw NMEA Output

Uncomment this line in `loop()` to see raw NMEA sentences:

```cpp
Serial.write(c);  // Echo raw NMEA sentences
```

## Understanding NMEA Sentences

The GT-U7 outputs NMEA-0183 sentences:

- **$GPGGA** - Global Positioning System Fix Data (time, position, fix quality)
- **$GPGSA** - GPS DOP and active satellites
- **$GPGSV** - GPS Satellites in view
- **$GPRMC** - Recommended Minimum Navigation Information
- **$GPVTG** - Track made good and ground speed

TinyGPSPlus library automatically parses these sentences.

## Future Enhancements

- **Data Logging:** Save GPS tracks to SD card
- **WiFi Upload:** Send location data to cloud service (Nano 33 IoT has WiFi)
- **Geofencing:** Alert when entering/leaving specific areas
- **Speed/Distance Tracking:** Calculate trip statistics
- **Time Sync:** Use GPS time to set Arduino RTC
- **Power Management:** Sleep mode when not actively tracking

## Technical Specifications

### Arduino Nano 33 IoT
- **Microcontroller:** SAMD21 Cortex-M0+ 32bit low power ARM MCU
- **Operating Voltage:** 3.3V
- **Digital I/O Pins:** 14
- **PWM Pins:** 11
- **UART:** 1x hardware serial (Serial1)
- **WiFi:** u-blox NINA-W102 (802.11 b/g/n)
- **Bluetooth:** Bluetooth 4.2

### GT-U7 GPS Module
- **Chipset:** u-blox NEO-6M
- **Position Accuracy:** 2.5m CEP
- **Velocity Accuracy:** 0.1 m/s
- **Time Accuracy:** 30ns (with GPS signal)
- **Default Protocol:** NMEA-0183
- **Max Update Rate:** 5 Hz (configurable)
- **Operating Temp:** -40°C to +85°C

## Resources

- [TinyGPSPlus Library Documentation](http://arduiniana.org/libraries/tinygpsplus/)
- [u-blox NEO-6M Datasheet](https://www.u-blox.com/en/product/neo-6-series)
- [NMEA Sentence Reference](http://www.gpsinformation.org/dale/nmea.htm)
- [Arduino Nano 33 IoT](https://docs.arduino.cc/hardware/nano-33-iot)

## License

This project is released under the MIT License. Feel free to use and modify for your projects!

## Author

Created for testing GT-U7 GPS module with Arduino Nano 33 IoT.
