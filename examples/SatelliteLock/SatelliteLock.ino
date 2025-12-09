/*
 * SatelliteLock Example
 * Automatic satellite acquisition with progress tracking
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║  AUTOMATIC SATELLITE LOCK          ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  gps.begin();
  
  // Run automatic lock sequence (2 minute timeout)
  gps.autoLock(120);
  
  Serial.println("\n✅ Lock sequence complete!");
  Serial.println("Now running continuous monitoring...\n");
}

void loop() {
  gps.update();
  
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 3000) {
    gps.printSatelliteProgress();
    lastStatus = millis();
  }
  
  // If we lose fix, try to reacquire
  if (!gps.hasFix() && millis() > 30000) {
    static bool triedReacquire = false;
    if (!triedReacquire) {
      triedReacquire = true;
      Serial.println("\n⚠️  Lost GPS fix! Attempting to reacquire...");
      gps.autoLock(60);
    }
  } else {
    triedReacquire = false;
  }
}
