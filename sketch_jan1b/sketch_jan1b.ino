#include <WiFi.h>
#include <time.h>
#include <Preferences.h>

Preferences preferences;

/*
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp32-date-time-ntp-client-server-arduino/
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*/


// Variables for saved Wi-Fi credentials
String ssid;
String password;

// NTP server and Adelaide time zone
const char* ntpServer = "pool.ntp.org";
const char* timeZone = "ACST-9:30ACDT,M10.1.0,M4.1.0/3";

void setup() {
  Serial.begin(115200);

  // Retrieve Wi-Fi credentials from flash memory
  preferences.begin("credentials", true);

  ssid = preferences.getString("ssid", "");
  password = preferences.getString("password", "");

  preferences.end();

  // Check if credentials are available
  if (ssid == "" || password == "") {
    Serial.println("No saved WiFi credentials found");
    return;
  }

  Serial.println("WiFi credentials retrieved successfully");

  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), password.c_str());

  // Wait for Wi-Fi connection
  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

    if (millis() - startTime >= 20000) {
      Serial.println("\nWiFi connection failed");
      return;
    }
  }

  Serial.println("");
  Serial.println("WiFi connected.");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Initialise NTP and configure Adelaide time zone
  configTzTime(timeZone, ntpServer);

  // Check if time synchronisation was successful
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo, 15000)) {
    Serial.println("NTP synchronisation failed");
    return;
  }

  Serial.println("NTP synchronisation successful");
  Serial.println();

  printLocalTime();

  // Disconnect Wi-Fi as it is no longer needed
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

void loop() {
  delay(1000);
  printLocalTime();
}

void printLocalTime() {
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }

  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");

  Serial.print("Day of week: ");
  Serial.println(&timeinfo, "%A");

  Serial.print("Month: ");
  Serial.println(&timeinfo, "%B");

  Serial.print("Day of Month: ");
  Serial.println(&timeinfo, "%d");

  Serial.print("Year: ");
  Serial.println(&timeinfo, "%Y");

  Serial.print("Hour: ");
  Serial.println(&timeinfo, "%H");

  Serial.print("Hour (12 hour format): ");
  Serial.println(&timeinfo, "%I");

  Serial.print("Minute: ");
  Serial.println(&timeinfo, "%M");

  Serial.print("Second: ");
  Serial.println(&timeinfo, "%S");

  Serial.println("Time variables");

  char timeHour[3];
  strftime(timeHour, 3, "%H", &timeinfo);
  Serial.println(timeHour);

  char timeWeekDay[10];
  strftime(timeWeekDay, 10, "%A", &timeinfo);
  Serial.println(timeWeekDay);

  Serial.println();
}