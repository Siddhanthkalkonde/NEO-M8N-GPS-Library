/*
 * RawDataMonitor Example
 * Shows raw NMEA sentences for debugging
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║    RAW NMEA DATA MONITOR           ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  gps.begin();
  
  Serial.println("This example shows raw NMEA sentences");
  Serial.println("Useful for debugging communication issues");
  Serial.println("\nRaw data will appear below:\n");
  Serial.println("══════════════════════════════════════");
}

void loop() {
  gps.update();
  
  // Show raw data
  gps.printRawData();
  
  // Also show parsed status every 10 seconds
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 10000) {
    Serial.println("\n─── PARSED STATUS ───");
    Serial.print("Satellites: ");
    Serial.println(gps.getSatellites());
    Serial.print("Fix: ");
    Serial.println(gps.hasFix() ? "YES" : "NO");
    Serial.print("Chars processed: ");
    Serial.println(gps.getCharsProcessed());
    Serial.println("─────────────────────\n");
    lastStatus = millis();
  }
}
