/*
 * SpeedMonitor Example
 * Real-time speed tracking with statistics
 */

#include <NEO_M8N_GPS.h>

NEO_M8N_GPS gps(16, 17);
float maxSpeed = 0;
float totalSpeed = 0;
int speedSamples = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("╔════════════════════════════════════╗");
  Serial.println("║       REAL-TIME SPEED MONITOR      ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  gps.begin();
  
  Serial.println("Waiting for GPS fix...");
  Serial.println("Speed updates will appear every second\n");
}

void loop() {
  gps.update();
  
  static unsigned long lastDisplay = 0;
  if (millis() - lastDisplay > 1000) {
    lastDisplay = millis();
    
    if (gps.hasFix()) {
      float currentSpeed = gps.getSpeedKmh();
      
      // Update statistics
      if (currentSpeed > maxSpeed) maxSpeed = currentSpeed;
      totalSpeed += currentSpeed;
      speedSamples++;
      float avgSpeed = totalSpeed / speedSamples;
      
      Serial.println("╔════════════════════════════════════╗");
      Serial.println("║        SPEED INFORMATION           ║");
      Serial.println("╠════════════════════════════════════╣");
      
      // Current speed in multiple units
      Serial.printf("║ Current:  %6.1f km/h            ║\n", currentSpeed);
      Serial.printf("║           %6.1f mph             ║\n", gps.getSpeedMph());
      Serial.printf("║           %6.1f knots           ║\n", gps.getSpeedKnots());
      
      Serial.println("╠════════════════════════════════════╣");
      
      // Statistics
      Serial.printf("║ Maximum:  %6.1f km/h            ║\n", maxSpeed);
      Serial.printf("║ Average:  %6.1f km/h            ║\n", avgSpeed);
      Serial.print("║ Samples:  ");
      Serial.print(speedSamples);
      Serial.println("                 ║");
      
      Serial.println("╠════════════════════════════════════╣");
      
      // Direction
      Serial.print("║ Heading:  ");
      float course = gps.getCourse();
      Serial.print(course, 1);
      Serial.print("° (");
      Serial.print(gps.getDirection());
      Serial.println(")         ║");
      
      // Speed category
      Serial.print("║ Category: ");
      if (currentSpeed < 1.0) Serial.print("Stopped      ");
      else if (currentSpeed < 5.0) Serial.print("Walking      ");
      else if (currentSpeed < 20.0) Serial.print("Cycling      ");
      else if (currentSpeed < 50.0) Serial.print("City driving ");
      else if (currentSpeed < 100.0) Serial.print("Highway      ");
      else Serial.print("Very fast    ");
      Serial.println("          ║");
      
      Serial.println("╚════════════════════════════════════╝\n");
      
    } else {
      Serial.print("⏳ Searching... Satellites: ");
      Serial.println(gps.getSatellites());
    }
  }
}
