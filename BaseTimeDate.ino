#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <time.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

const char* ssid = "aalto open";
const char* password = "";

const char* ntpServer = "pool.ntp.org";

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid);
  Serial.print("Connecting...");
  while (WiFi.status() != WL_CONNECTED){
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  configTime(0, 0, ntpServer);
  setenv("TZ", "EET-2EEST,M3.5.0/3,M10.5.0/4", 1);
  tzset();

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();
}

void loop() {
  struct tm timeinfo;

    if (!getLocalTime(&timeinfo)){
    Serial.println("Time fail");
    return;
  }

  char timeStr[16];
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);

  char dateStr[20];
  strftime(dateStr, sizeof(dateStr), "%d.%m.%Y", &timeinfo);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(15, 20);
  display.print(timeStr);

  display.setTextSize(1);
  display.setCursor(30, 45);
  display.print(dateStr);

  display.display();

  delay(100);

}
