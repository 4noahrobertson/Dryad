#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RadioLib.h>

// OLED Setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, RST_OLED);

// Heltec V3/V4 SX1262 Radio Pin Definitions
SX1262 radio = new Module(8, 14, 12, 13); // CS: 8, DIO1: 14, RST: 12, BUSY: 13

int counter = 0;

void setup() {
  Serial.begin(115200);

  // Power on Vext rail
  pinMode(Vext, OUTPUT);
  digitalWrite(Vext, LOW);
  delay(100);

  // Reset OLED display
  pinMode(RST_OLED, OUTPUT);
  digitalWrite(RST_OLED, LOW);
  delay(20);
  digitalWrite(RST_OLED, HIGH);
  delay(20);

  Wire.begin(SDA_OLED, SCL_OLED);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Initialize LoRa Radio (915.0 MHz for US, change to 868.0 for EU)
  Serial.print(F("[SX1262] Initializing ... "));
  int state = radio.begin(915.0, 125.0, 9, 7, 0x12, 10, 8);

  display.setTextSize(1);
  display.setCursor(0, 0);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println(F("success!"));
    display.println("LoRa TX Ready");
  } else {
    Serial.print(F("failed, code "));
    Serial.println(state);
    display.println("LoRa Init Failed!");
  }
  display.display();
}

void loop() {
  String message = "13 blue banners!!! #" + String(counter++);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("--- TRANSMITTER ---");
  display.print("Sending: ");
  display.println(message);
  display.display();

  // Transmit packet
  int state = radio.transmit(message);

  if (state == RADIOLIB_ERR_NONE) {
    display.println("Status: Sent OK!");
  } else {
    display.print("Error: ");
    display.println(state);
  }
  display.display();

  delay(3000);
}