#include <SoftwareSerial.h>
#include <TinyGPS++.h>

TinyGPSPlus gps;
SoftwareSerial gpsSerial(10, 11);

const int pwmPin = 9;
int normalThrottle = 255;
int limitedThrottle = 128;

struct Zone {
  double latitude;
  double longitude;
  int radius;  // metres
};

Zone accidentZones[] = {
  {13.0827, 80.2707, 500},  // Example location 1 in Chennai
  {13.0674, 80.2376, 300},  // Example location 2 in Chennai
  {13.0475, 80.2195, 200}   // Example location 3 in Chennai
};

const int zoneCount = sizeof(accidentZones) / sizeof(accidentZones[0]);

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);
  pinMode(pwmPin, OUTPUT);
  Serial.println("Automatic Speed Limiter Initialized");
}

void loop() {
  // Update GPS data
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isUpdated()) {
    double currentLat = gps.location.lat();
    double currentLon = gps.location.lng();

    bool inAccidentZone = false;
    for (int i = 0; i < zoneCount; i++) {
      if (isInZone(currentLat, currentLon, accidentZones[i])) {
        inAccidentZone = true;
        break;
      }
    }

    if (inAccidentZone) {
      analogWrite(pwmPin, limitedThrottle);  // Limit speed
      Serial.println("In Accident Zone: Speed Limited");
    } else {
      analogWrite(pwmPin, normalThrottle);  // Full speed
      Serial.println("Safe Zone: Full Speed Allowed");
    }

    // Print GPS coordinates for debugging
    Serial.print("Latitude: ");
    Serial.println(currentLat, 6);
    Serial.print("Longitude: ");
    Serial.println(currentLon, 6);
  }
}

// Check whether the current location is inside a zone
bool isInZone(double lat, double lon, Zone zone) {
  double distance = calculateDistance(lat, lon, zone.latitude, zone.longitude);
  return distance <= zone.radius;
}

// Distance between two GPS coordinates (Haversine formula), in metres
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
  const double R = 6371000;  // Radius of Earth in metres
  double dLat = radians(lat2 - lat1);
  double dLon = radians(lon2 - lon1);

  lat1 = radians(lat1);
  lat2 = radians(lat2);

  double a = sin(dLat / 2) * sin(dLat / 2) +
             cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));

  return R * c;
}
