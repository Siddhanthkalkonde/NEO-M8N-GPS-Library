#include "NEO_M8N_GPS.h"

NEO_M8N_GPS::NEO_M8N_GPS(int rxPin, int txPin, int baud) 
  : _serial(2), _rxPin(rxPin), _txPin(txPin), _baud(baud) {
  _lastFixTime = 0;
  _searchStartTime = 0;
  _hasFix = false;
}

void NEO_M8N_GPS::begin() {
  Serial.begin(115200);
  delay(1000);
  _serial.begin(_baud, SERIAL_8N1, _rxPin, _txPin);
  _searchStartTime = millis();
}

void NEO_M8N_GPS::update() {
  while (_serial.available() > 0) {
    _gps.encode(_serial.read());
  }
  
  if (hasFix() && !_hasFix) {
    _hasFix = true;
    _lastFixTime = millis();
  } else if (!hasFix() && _hasFix) {
    _hasFix = false;
  }
}

void NEO_M8N_GPS::autoLock(int timeoutSeconds) {
  Serial.println("\n==================================================");
  Serial.println("          GPS SATELLITE LOCK MONITOR");
  Serial.println("==================================================");
  Serial.println("Waiting for GPS signal...");
  Serial.println("Take module OUTSIDE with clear sky view");
  Serial.println("==================================================\n");
  
  unsigned long startTime = millis();
  unsigned long timeout = timeoutSeconds * 1000;
  
  while (millis() - startTime < timeout) {
    update();
    
    // Display progress every 5 seconds
    static unsigned long lastDisplay = 0;
    if (millis() - lastDisplay >= 5000) {
      lastDisplay = millis();
      
      Serial.print("\nTime Searching: ");
      Serial.print((millis() - startTime) / 1000);
      Serial.println(" seconds");
      
      printSatelliteProgress();
      _printSeparator();
      
      // If we get a fix, break early
      if (hasFix()) {
        Serial.println("\n✅ **GPS LOCK ACQUIRED!**");
        Serial.print("Time to lock: ");
        Serial.print((millis() - startTime) / 1000);
        Serial.println(" seconds");
        return;
      }
    }
    
    delay(100);
  }
  
  if (!hasFix()) {
    Serial.println("\n❌ Failed to acquire GPS lock");
    Serial.println("Check: Sky view, antenna, wiring");
  }
}

bool NEO_M8N_GPS::isConnected() {
  return _serial.available() > 0;
}

bool NEO_M8N_GPS::hasFix() {
  return _gps.location.isValid() && _gps.satellites.value() >= 4;
}

bool NEO_M8N_GPS::hasValidLocation() {
  return _gps.location.isValid();
}

bool NEO_M8N_GPS::hasValidTime() {
  return _gps.time.isValid();
}

bool NEO_M8N_GPS::hasValidDate() {
  return _gps.date.isValid();
}

double NEO_M8N_GPS::getLatitude() {
  return _gps.location.lat();
}

double NEO_M8N_GPS::getLongitude() {
  return _gps.location.lng();
}

double NEO_M8N_GPS::getAltitude() {
  return _gps.altitude.isValid() ? _gps.altitude.meters() : 0.0;
}

int NEO_M8N_GPS::getHour() {
  return _gps.time.isValid() ? _gps.time.hour() : 0;
}

int NEO_M8N_GPS::getMinute() {
  return _gps.time.isValid() ? _gps.time.minute() : 0;
}

int NEO_M8N_GPS::getSecond() {
  return _gps.time.isValid() ? _gps.time.second() : 0;
}

int NEO_M8N_GPS::getDay() {
  return _gps.date.isValid() ? _gps.date.day() : 0;
}

int NEO_M8N_GPS::getMonth() {
  return _gps.date.isValid() ? _gps.date.month() : 0;
}

int NEO_M8N_GPS::getYear() {
  return _gps.date.isValid() ? _gps.date.year() : 0;
}

int NEO_M8N_GPS::getSatellites() {
  return _gps.satellites.value();
}

int NEO_M8N_GPS::getSatellitesInView() {
  return getSatellites();  // Simplified version
}

double NEO_M8N_GPS::getHDOP() {
  return _gps.hdop.isValid() ? _gps.hdop.hdop() : 99.99;
}

String NEO_M8N_GPS::getSignalQuality() {
  double hdop = getHDOP();
  if (hdop < 1.0) return "Excellent";
  else if (hdop < 2.0) return "Good";
  else if (hdop < 5.0) return "Moderate";
  else if (hdop < 10.0) return "Fair";
  else return "Poor";
}

int NEO_M8N_GPS::getSignalBars() {
  double hdop = getHDOP();
  if (hdop < 1.0) return 5;
  else if (hdop < 2.0) return 4;
  else if (hdop < 5.0) return 3;
  else if (hdop < 10.0) return 2;
  else if (hdop < 20.0) return 1;
  else return 0;
}

double NEO_M8N_GPS::getSpeedKmh() {
  return _gps.speed.isValid() ? _gps.speed.kmph() : 0.0;
}

double NEO_M8N_GPS::getSpeedMph() {
  return getSpeedKmh() * 0.621371;
}

double NEO_M8N_GPS::getSpeedKnots() {
  return getSpeedKmh() * 0.539957;
}

double NEO_M8N_GPS::getCourse() {
  return _gps.course.isValid() ? _gps.course.deg() : 0.0;
}

String NEO_M8N_GPS::getDirection() {
  return _degreesToDirection(getCourse());
}

unsigned long NEO_M8N_GPS::getTimeSinceFix() {
  return _hasFix ? millis() - _lastFixTime : 0;
}

String NEO_M8N_GPS::getMapsURL() {
  if (!hasFix()) return "No GPS Fix";
  return "https://maps.google.com/?q=" + 
         String(getLatitude(), 6) + "," + 
         String(getLongitude(), 6);
}

String NEO_M8N_GPS::getDateTimeString() {
  if (!hasValidDate() || !hasValidTime()) return "No Fix";
  
  char buffer[30];
  sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
          getYear(), getMonth(), getDay(),
          getHour(), getMinute(), getSecond());
  return String(buffer);
}

String NEO_M8N_GPS::getTimeString() {
  if (!hasValidTime()) return "--:--:--";
  
  char buffer[12];
  sprintf(buffer, "%02d:%02d:%02d", 
          getHour(), getMinute(), getSecond());
  return String(buffer);
}

String NEO_M8N_GPS::getDateString() {
  if (!hasValidDate()) return "--/--/----";
  
  char buffer[12];
  sprintf(buffer, "%02d/%02d/%04d", 
          getDay(), getMonth(), getYear());
  return String(buffer);
}

void NEO_M8N_GPS::printStatus() {
  Serial.println("\n╔════════════════════════════════════╗");
  Serial.println("║         GPS STATUS                 ║");
  Serial.println("╠════════════════════════════════════╣");
  
  Serial.print("║ Fix: ");
  Serial.print(hasFix() ? "✅ VALID   " : "❌ INVALID ");
  Serial.print(" | Sats: ");
  Serial.print(getSatellites());
  Serial.print(" | HDOP: ");
  Serial.print(getHDOP(), 1);
  Serial.println("    ║");
  
  if (hasFix()) {
    Serial.println("╠════════════════════════════════════╣");
    Serial.print("║ Time: ");
    Serial.print(getTimeString());
    Serial.println(" UTC           ║");
    
    Serial.print("║ Date: ");
    Serial.print(getDateString());
    Serial.println("               ║");
    
    Serial.println("╠════════════════════════════════════╣");
    Serial.print("║ Lat:   ");
    Serial.print(getLatitude(), 6);
    Serial.println("°      ║");
    Serial.print("║ Lon:   ");
    Serial.print(getLongitude(), 6);
    Serial.println("°      ║");
    Serial.print("║ Alt:   ");
    Serial.print(getAltitude(), 1);
    Serial.println(" m               ║");
    Serial.print("║ Speed: ");
    Serial.print(getSpeedKmh(), 1);
    Serial.println(" km/h            ║");
    Serial.print("║ Course:");
    Serial.print(getCourse(), 1);
    Serial.println("°              ║");
  } else {
    Serial.println("╠════════════════════════════════════╣");
    Serial.println("║ Searching for satellites...        ║");
  }
  Serial.println("╚════════════════════════════════════╝\n");
}

void NEO_M8N_GPS::printDetailedStatus() {
  Serial.println("\n==================================================");
  Serial.println("             DETAILED GPS STATUS");
  _printSeparator();
  
  // Time and Date
  Serial.print("Time: ");
  Serial.print(getTimeString());
  
  Serial.print(" | Date: ");
  Serial.print(getDateString());
  
  _printSeparator();
  
  // ===== SATELLITE STATUS =====
  Serial.println("📡 SATELLITE STATUS:");
  Serial.print("  GPS Satellites in View: ");
  Serial.println(getSatellites());
  
  if (getSatellites() > 0) {
    Serial.print("  Signal Quality: ");
    Serial.println(getSignalQuality());
    
    Serial.print("  HDOP: ");
    Serial.print(getHDOP(), 1);
    Serial.print(" (");
    Serial.print(getSignalQuality());
    Serial.println(")");
  } else {
    Serial.println("  ❌ NO SATELLITES DETECTED");
    Serial.println("  → Move module OUTSIDE with clear sky");
  }
  
  // ===== LOCATION DATA =====
  Serial.println("\n📍 LOCATION:");
  if (hasFix()) {
    Serial.println("  ✅ **GPS LOCK ACQUIRED!**");
    
    Serial.print("  Latitude:  ");
    Serial.println(getLatitude(), 6);
    
    Serial.print("  Longitude: ");
    Serial.println(getLongitude(), 6);
    
    Serial.print("  Altitude:  ");
    Serial.print(getAltitude(), 1);
    Serial.println(" meters");
    
    Serial.print("  Speed:     ");
    Serial.print(getSpeedKmh(), 1);
    Serial.println(" km/h");
    
    Serial.print("  Course:    ");
    Serial.print(getCourse(), 1);
    Serial.println("° (");
    Serial.print(getDirection());
    Serial.println(")");
    
    // Time since fix
    unsigned long seconds = getTimeSinceFix() / 1000;
    Serial.print("  Lock time: ");
    Serial.print(seconds);
    Serial.println(" seconds");
    
    Serial.println("\n🗺️  Google Maps:");
    Serial.println("  " + getMapsURL());
  } else {
    Serial.println("  ❌ **WAITING FOR GPS LOCK**");
    Serial.println("  → Ensure clear view of sky");
    Serial.print("  → Time searching: ");
    Serial.print(getTimeSearching() / 1000);
    Serial.println(" seconds");
  }
  
  _printSeparator();
  Serial.println("==================================================\n");
}

void NEO_M8N_GPS::printSatelliteProgress() {
  int sats = getSatellites();
  float progress = 0;
  
  if (hasFix()) {
    progress = 100.0;
  } else if (sats >= 4) {
    progress = 75.0;
  } else if (sats >= 2) {
    progress = 50.0;
  } else if (sats >= 1) {
    progress = 25.0;
  }
  
  int bars = (int)(progress / 5);
  
  Serial.print("\n[");
  for (int i = 0; i < 20; i++) {
    if (i < bars) Serial.print("█");
    else Serial.print("░");
  }
  Serial.print("] ");
  Serial.print(progress, 0);
  Serial.println("%");
  
  Serial.print("Satellites: ");
  Serial.print(sats);
  Serial.print("/12 | HDOP: ");
  Serial.println(getHDOP(), 1);
}

void NEO_M8N_GPS::printRawData() {
  Serial.println("\n=== RAW NMEA DATA ===");
  int count = 0;
  while (_serial.available() && count < 1000) {
    char c = _serial.read();
    if (c == '$') Serial.println();
    Serial.write(c);
    count++;
  }
  if (count == 0) {
    Serial.println("No data available");
  }
  Serial.println("\n=====================\n");
}

void NEO_M8N_GPS::printAllData() {
  Serial.println("\n📊 ALL GPS DATA");
  Serial.println("=================\n");
  
  Serial.println("Status:");
  Serial.print("  Fix: ");
  Serial.println(hasFix() ? "Yes" : "No");
  Serial.print("  Satellites: ");
  Serial.println(getSatellites());
  Serial.print("  HDOP: ");
  Serial.println(getHDOP(), 2);
  
  if (hasFix()) {
    Serial.println("\nLocation:");
    Serial.print("  Latitude:  ");
    Serial.println(getLatitude(), 8);
    Serial.print("  Longitude: ");
    Serial.println(getLongitude(), 8);
    Serial.print("  Altitude:  ");
    Serial.print(getAltitude(), 2);
    Serial.println(" m");
    
    Serial.println("\nMotion:");
    Serial.print("  Speed:     ");
    Serial.print(getSpeedKmh(), 2);
    Serial.print(" km/h (");
    Serial.print(getSpeedMph(), 2);
    Serial.println(" mph)");
    Serial.print("  Course:    ");
    Serial.print(getCourse(), 2);
    Serial.print("° (");
    Serial.print(getDirection());
    Serial.println(")");
    
    Serial.println("\nTime:");
    Serial.print("  UTC Time:  ");
    Serial.println(getTimeString());
    Serial.print("  Date:      ");
    Serial.println(getDateString());
  }
  
  Serial.println();
}

void NEO_M8N_GPS::runDiagnostic() {
  Serial.println("\n⚡ RUNNING GPS DIAGNOSTIC");
  Serial.println("========================\n");
  
  Serial.println("1. Hardware Check:");
  Serial.print("   Serial connected: ");
  Serial.println(isConnected() ? "✅ Yes" : "❌ No");
  Serial.print("   Data available: ");
  Serial.println(_serial.available());
  
  Serial.println("\n2. GPS Status:");
  Serial.print("   Fix acquired: ");
  Serial.println(hasFix() ? "✅ Yes" : "❌ No");
  Serial.print("   Satellites: ");
  Serial.println(getSatellites());
  Serial.print("   HDOP: ");
  Serial.println(getHDOP(), 2);
  Serial.print("   Signal quality: ");
  Serial.println(getSignalQuality());
  
  Serial.println("\n3. Data Parsing:");
  Serial.print("   Characters processed: ");
  Serial.println(getCharsProcessed());
  Serial.print("   Checksum errors: ");
  Serial.println(getFailedChecksums());
  
  if (hasFix()) {
    Serial.println("\n4. Location Data:");
    Serial.print("   Latitude:  ");
    Serial.println(getLatitude(), 6);
    Serial.print("   Longitude: ");
    Serial.println(getLongitude(), 6);
    Serial.print("   Time:      ");
    Serial.println(getDateTimeString());
  } else {
    Serial.println("\n⚠️  NO GPS FIX DETECTED");
    Serial.println("   → Move outdoors with clear sky view");
  }
  
  Serial.println("\n✅ DIAGNOSTIC COMPLETE\n");
}

unsigned long NEO_M8N_GPS::getCharsProcessed() {
  return _gps.charsProcessed();
}

unsigned long NEO_M8N_GPS::getFailedChecksums() {
  return _gps.failedChecksum();
}

unsigned long NEO_M8N_GPS::getTimeSearching() {
  return millis() - _searchStartTime;
}

TinyGPSPlus* NEO_M8N_GPS::getGPS() {
  return &_gps;
}

// Private helper functions
void NEO_M8N_GPS::_printSeparator() {
  Serial.println("--------------------------------------------------");
}

String NEO_M8N_GPS::_degreesToDirection(double degrees) {
  const char* directions[] = {"N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE", 
                              "S", "SSW", "SW", "WSW", "W", "WNW", "NW", "NNW"};
  int index = (int)((degrees + 11.25) / 22.5) % 16;
  return String(directions[index]);
}
