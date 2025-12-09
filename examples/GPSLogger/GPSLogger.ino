/*
 * GPSLogger Example
 * CSV format data logging
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║           GPS DATA LOGGER          ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  gps.begin();
  
  // CSV header
  Serial.println("timestamp_ms,latitude,longitude,altitude_m,speed_kmh,course_deg,satellites,hdop,fix_status");
  
  Serial.println("\nLogging started. Data in CSV format:");
  Serial.println("-------------------------------------\n");
}

void loop() {
  gps.update();
  
  // Log data every 3 seconds when we have fix
  static unsigned long lastLog = 0;
  if (millis() - lastLog > 3000 && gps.hasFix()) {
    lastLog = millis();
    
    // CSV format: timestamp,lat,lon,alt,speed,course,sats,hdop,fix
    Serial.print(millis());
    Serial.print(",");
    Serial.print(gps.getLatitude(), 8);
    Serial.print(",");
    Serial.print(gps.getLongitude(), 8);
    Serial.print(",");
    Serial.print(gps.getAltitude(), 2);
    Serial.print(",");
    Serial.print(gps.getSpeedKmh(), 2);
    Serial.print(",");
    Serial.print(gps.getCourse(), 2);
    Serial.print(",");
    Serial.print(gps.getSatellites());
    Serial.print(",");
    Serial.print(gps.getHDOP(), 2);
    Serial.print(",1");  // fix_status = 1 (has fix)
    Serial.println();
    
  } else if (millis() - lastLog > 10000) {
    // Log "no fix" status every 10 seconds
    lastLog = millis();
    Serial.print(millis());
    Serial.print(",0,0,0,0,0,");
    Serial.print(gps.getSatellites());
    Serial.print(",");
    Serial.print(gps.getHDOP(), 2);
    Serial.print(",0");  // fix_status = 0 (no fix)
    Serial.println();
  }
}
