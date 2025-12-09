/*
 * NEO_M8N_GPS.h - Complete GPS Library for NEO-M8N modules
 * Based on TinyGPSPlus with enhanced features
 * Version: 2.0.0
 */

#ifndef NEO_M8N_GPS_h
#define NEO_M8N_GPS_h

#include "Arduino.h"
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

class NEO_M8N_GPS {
  public:
    // Constructor
    NEO_M8N_GPS(int rxPin = 16, int txPin = 17, int baud = 9600);
    
    // Core functions
    void begin();
    void update();
    void autoLock(int timeoutSeconds = 120);
    
    // Status checking
    bool isConnected();
    bool hasFix();
    bool hasValidLocation();
    bool hasValidTime();
    bool hasValidDate();
    
    // Location data
    double getLatitude();
    double getLongitude();
    double getAltitude();
    
    // Time data
    int getHour();
    int getMinute();
    int getSecond();
    
    // Date data
    int getDay();
    int getMonth();
    int getYear();
    
    // Satellite data
    int getSatellites();
    int getSatellitesInView();
    double getHDOP();
    
    // Signal quality
    String getSignalQuality();
    int getSignalBars();  // Returns 0-5 bars
    
    // Speed and course
    double getSpeedKmh();
    double getSpeedMph();
    double getSpeedKnots();
    double getCourse();
    String getDirection();  // Returns N, NE, E, etc.
    
    // Time since fix
    unsigned long getTimeSinceFix();
    
    // Utilities
    String getMapsURL();
    String getDateTimeString();
    String getTimeString();
    String getDateString();
    
    // Display functions
    void printStatus();
    void printDetailedStatus();
    void printSatelliteProgress();
    void printRawData();
    void printAllData();
    
    // Diagnostic
    void runDiagnostic();
    unsigned long getCharsProcessed();
    unsigned long getFailedChecksums();
    unsigned long getTimeSearching();
    
    // Direct access to TinyGPSPlus
    TinyGPSPlus* getGPS();
    
  private:
    TinyGPSPlus _gps;
    HardwareSerial _serial;
    int _rxPin, _txPin, _baud;
    unsigned long _lastFixTime;
    unsigned long _searchStartTime;
    bool _hasFix;
    
    void _printSeparator();
    String _degreesToDirection(double degrees);
    void _displaySatelliteProgress();
};

#endif
