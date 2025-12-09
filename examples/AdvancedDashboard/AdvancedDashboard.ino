/*
 * AdvancedDashboard Example
 * Complete GPS information display
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════════════════════╗");
  Serial.println("║             ADVANCED GPS DASHBOARD                ║");
  Serial.println("╚════════════════════════════════════════════════════╝\n");
  
  gps.begin();
  
  Serial.println("System initialized.");
  Serial.println("Run diagnostic check...\n");
  
  gps.runDiagnostic();
  
  Serial.println("Dashboard starting...\n");
}

void loop() {
  gps.update();
  
  // Different display modes based on fix status
  static unsigned long lastDisplay = 0;
  if (millis() - lastDisplay > 2000) {
    lastDisplay = millis();
    
    if (gps.hasFix()) {
      // When we have fix, show detailed status
      gps.printDetailedStatus();
    } else {
      // When searching, show progress
      Serial.print("\n🔍 SEARCHING FOR SATELLITES (");
      Serial.print(gps.getTimeSearching() / 1000);
      Serial.println(" seconds)");
      
      gps.printSatelliteProgress();
      
      // Show signal bars
      int bars = gps.getSignalBars();
      Serial.print("Signal: [");
      for (int i = 0; i < 5; i++) {
        if (i < bars) Serial.print("█");
        else Serial.print("░");
      }
      Serial.print("] ");
      Serial.print(gps.getSignalQuality());
      Serial.println("\n");
    }
  }
  
  // Every 30 seconds, print all data
  static unsigned long lastFullData = 0;
  if (millis() - lastFullData > 30000) {
    lastFullData = millis();
    gps.printAllData();
  }
}
