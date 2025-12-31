/*
 * GT-U7 GPS Module Test for Arduino Nano 33 IoT
 *
 * This sketch reads GPS data from a GT-U7 GPS module and displays
 * location, altitude, speed, satellite count, and time information.
 *
 * Hardware Connections:
 * - GT-U7 VCC  -> Arduino 3.3V
 * - GT-U7 GND  -> Arduino GND
 * - GT-U7 TX   -> Arduino D0 (Serial1 RX)
 * - GT-U7 RX   -> Arduino D1 (Serial1 TX) [optional, only if sending config commands]
 *
 * Required Library:
 * - TinyGPSPlus by Mikal Hart (install via Arduino Library Manager)
 *
 * Serial Monitor: 115200 baud
 */

#include <TinyGPSPlus.h>

// Create TinyGPSPlus object
TinyGPSPlus gps;

// GPS module serial connection (Hardware Serial1)
// On Nano 33 IoT: D0=RX, D1=TX
#define GPS_SERIAL Serial1
#define GPS_BAUD 9600

// Update interval
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 1000; // Update every 1 second

void setup() {
  // Initialize USB serial for debugging
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for USB serial to connect (needed for native USB boards)
  }
  delay(1000);

  // Initialize GPS serial
  GPS_SERIAL.begin(GPS_BAUD);

  Serial.println("GT-U7 GPS Module Test");
  Serial.println("====================");
  Serial.println();
  Serial.println("Waiting for GPS data...");
  Serial.println("(This may take 30-60 seconds outdoors for initial fix)");
  Serial.println();
}

void loop() {
  // Read GPS data
  while (GPS_SERIAL.available() > 0) {
    char c = GPS_SERIAL.read();
    gps.encode(c);

    // Echo raw NMEA sentences for debugging (optional - comment out if too verbose)
    // Serial.write(c);
  }

  // Display GPS info at regular intervals
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();
    displayGPSInfo();
  }

  // Check if we're receiving data
  if (millis() > 5000 && gps.charsProcessed() < 10) {
    Serial.println("No GPS data received - check wiring!");
    Serial.println("GT-U7 TX should connect to Arduino D0 (RX)");
    Serial.println();
    delay(5000);
  }
}

void displayGPSInfo() {
  // Clear screen (ANSI escape code)
  Serial.print("\033[2J\033[H");

  Serial.println("GT-U7 GPS Module Test");
  Serial.println("=====================");
  Serial.println();

  // Location
  Serial.print("Location: ");
  if (gps.location.isValid()) {
    Serial.print("Lat: ");
    Serial.print(gps.location.lat(), 6);
    Serial.print("  Lon: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("          ");
    Serial.print("https://maps.google.com/?q=");
    Serial.print(gps.location.lat(), 6);
    Serial.print(",");
    Serial.println(gps.location.lng(), 6);
  } else {
    Serial.println("No Fix");
  }

  // Altitude
  Serial.print("Altitude: ");
  if (gps.altitude.isValid()) {
    Serial.print(gps.altitude.meters(), 1);
    Serial.print(" m (");
    Serial.print(gps.altitude.feet(), 1);
    Serial.println(" ft)");
  } else {
    Serial.println("No Fix");
  }

  // Speed
  Serial.print("Speed:    ");
  if (gps.speed.isValid()) {
    Serial.print(gps.speed.kmph(), 1);
    Serial.print(" km/h (");
    Serial.print(gps.speed.mph(), 1);
    Serial.println(" mph)");
  } else {
    Serial.println("No Fix");
  }

  // Course/Heading
  Serial.print("Course:   ");
  if (gps.course.isValid()) {
    Serial.print(gps.course.deg(), 1);
    Serial.print(" deg (");
    Serial.print(getCardinalDirection(gps.course.deg()));
    Serial.println(")");
  } else {
    Serial.println("No Fix");
  }

  // Satellites
  Serial.print("Sats:     ");
  if (gps.satellites.isValid()) {
    Serial.print(gps.satellites.value());
    Serial.println(" in view");
  } else {
    Serial.println("Unknown");
  }

  // HDOP (Horizontal Dilution of Precision - accuracy indicator)
  Serial.print("HDOP:     ");
  if (gps.hdop.isValid()) {
    Serial.print(gps.hdop.value() / 100.0, 2);
    Serial.print(" (");
    if (gps.hdop.value() < 200) Serial.print("Excellent");
    else if (gps.hdop.value() < 500) Serial.print("Good");
    else if (gps.hdop.value() < 1000) Serial.print("Moderate");
    else if (gps.hdop.value() < 2000) Serial.print("Fair");
    else Serial.print("Poor");
    Serial.println(")");
  } else {
    Serial.println("Unknown");
  }

  // Date & Time (UTC)
  Serial.print("UTC Time: ");
  if (gps.date.isValid() && gps.time.isValid()) {
    char dateStr[32];
    sprintf(dateStr, "%04d-%02d-%02d %02d:%02d:%02d",
            gps.date.year(),
            gps.date.month(),
            gps.date.day(),
            gps.time.hour(),
            gps.time.minute(),
            gps.time.second());
    Serial.println(dateStr);
  } else {
    Serial.println("No Fix");
  }

  Serial.println();
  Serial.print("Chars processed: ");
  Serial.print(gps.charsProcessed());
  Serial.print("  Sentences with fix: ");
  Serial.print(gps.sentencesWithFix());
  Serial.print("  Failed checksum: ");
  Serial.println(gps.failedChecksum());

  Serial.println();
  Serial.println("Note: GPS requires clear view of sky. Initial fix may take 30-60 seconds.");
}

// Convert degrees to cardinal direction
const char* getCardinalDirection(float degrees) {
  const char* directions[] = {"N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE",
                              "S", "SSW", "SW", "WSW", "W", "WNW", "NW", "NNW"};
  int index = (int)((degrees + 11.25) / 22.5) % 16;
  return directions[index];
}
