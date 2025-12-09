/*
 * BasicGPS Example
 * Based on your original satellite lock monitor code
 * 
 * Wiring:
 * GPS TX -> ESP32 GPIO 16
 * GPS RX -> ESP32 GPIO 17
 * GPS VCC -> 3.3V
 * GPS GND -> GND
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17); // RX, TX pins

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n==================================================");
  Serial.println("          GPS SATELLITE LOCK MONITOR");
  Serial.println("==================================================");
  Serial.println("Waiting for GPS signal...");
  Serial.println("Take module OUTSIDE with clear sky view");
  Serial.println("==================================================\n");
  
  gps.begin();
}

void printSeparator() {
  Serial.println("--------------------------------------------------");
}

void loop() {
  gps.update();
  
  // Update display every 1 second
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    
    Serial.print("\nTime: ");
    Serial.print(gps.getTimeString());
    
    Serial.print(" | Date: ");
    Serial.print(gps.getDateString());
    
    printSeparator();
    
    // ===== SATELLITE STATUS =====
    Serial.println("📡 SATELLITE STATUS:");
    Serial.print("  GPS Satellites in View: ");
    int sats = gps.getSatellites();
    Serial.println(sats);
    
    if (sats > 0) {
      Serial.print("  Satellites Being Tracked: ");
      Serial.println(sats);
    } else {
      Serial.println("  ❌ NO SATELLITES DETECTED");
      Serial.println("  → Move module OUTSIDE with clear sky");
    }
    
    // ===== SIGNAL QUALITY =====
    Serial.println("\n📶 SIGNAL QUALITY:");
    Serial.print("  HDOP: ");
    double hdop = gps.getHDOP();
    Serial.print(hdop, 1);
    if (hdop < 1.0) Serial.println(" (Excellent)");
    else if (hdop < 2.0) Serial.println(" (Good)");
    else if (hdop < 5.0) Serial.println(" (Moderate)");
    else if (hdop < 10.0) Serial.println(" (Fair)");
    else Serial.println(" (Poor)");
    
    // ===== LOCATION DATA =====
    Serial.println("\n📍 LOCATION:");
    if (gps.hasFix()) {
      Serial.println("  ✅ **GPS LOCK ACQUIRED!**");
      
      Serial.print("  Latitude:  ");
      Serial.println(gps.getLatitude(), 6);
      
      Serial.print("  Longitude: ");
      Serial.println(gps.getLongitude(), 6);
      
      Serial.print("  Altitude:  ");
      Serial.print(gps.getAltitude());
      Serial.println(" meters");
      
      Serial.print("  Speed:     ");
      Serial.print(gps.getSpeedKmh(), 1);
      Serial.println(" km/h");
      
      Serial.print("  Course:    ");
      Serial.print(gps.getCourse(), 1);
      Serial.println("°");
      
    } else {
      Serial.println("  ❌ **WAITING FOR GPS LOCK**");
      Serial.println("  → Ensure clear view of sky");
    }
    
    printSeparator();
    Serial.println("Next update in 1 second...\n");
  }
}
