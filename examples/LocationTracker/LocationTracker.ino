/*
 * LocationTracker Example
 * High-precision location tracking
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);
float lastLat = 0, lastLon = 0;
unsigned long locationCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║      HIGH-PRECISION TRACKER        ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  gps.begin();
  
  Serial.println("Waiting for GPS fix...");
  Serial.println("Location updates will show 8 decimal places\n");
}

void loop() {
  gps.update();
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    lastPrint = millis();
    
    if (gps.hasFix()) {
      float currentLat = gps.getLatitude();
      float currentLon = gps.getLongitude();
      
      Serial.println("╔════════════════════════════════════╗");
      Serial.println("║        LOCATION UPDATE             ║");
      Serial.println("╠════════════════════════════════════╣");
      
      // High precision coordinates (8 decimal places = ~1cm accuracy)
      Serial.print("║ Latitude:  ");
      Serial.print(currentLat, 8);
      Serial.println("° ║");
      
      Serial.print("║ Longitude: ");
      Serial.print(currentLon, 8);
      Serial.println("° ║");
      
      // Calculate distance moved if we have previous location
      if (lastLat != 0 && lastLon != 0) {
        // Simple distance calculation (approximate)
        float latDiff = (currentLat - lastLat) * 111319.9;
        float lonDiff = (currentLon - lastLon) * 111319.9 * cos(radians((currentLat + lastLat) / 2));
        float distance = sqrt(latDiff * latDiff + lonDiff * lonDiff);
        
        Serial.println("╠════════════════════════════════════╣");
        Serial.print("║ Distance moved: ");
        Serial.print(distance, 2);
        Serial.println(" m           ║");
      }
      
      lastLat = currentLat;
      lastLon = currentLon;
      locationCount++;
      
      Serial.println("╠════════════════════════════════════╣");
      Serial.print("║ Updates received: ");
      Serial.print(locationCount);
      Serial.println("           ║");
      
      Serial.println("╠════════════════════════════════════╣");
      Serial.println("║ Google Maps:                       ║");
      Serial.println("║ " + gps.getMapsURL());
      
      Serial.println("╚════════════════════════════════════╝\n");
    } else {
      Serial.print("Waiting for fix... Satellites: ");
      Serial.println(gps.getSatellites());
    }
  }
}
