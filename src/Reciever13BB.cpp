#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RadioLib.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, RST_OLED);

SX1262 radio = new Module(8, 14, 12, 13);

void setup() {
  Serial.begin(115200);

  pinMode(Vext, OUTPUT);
  digitalWrite(Vext, LOW);
  delay(100);

  pinMode(RST_OLED, OUTPUT);
  digitalWrite(RST_OLED, LOW);
  delay(20);
  digitalWrite(RST_OLED, HIGH);
  delay(20);

  Wire.begin(SDA_OLED, SCL_OLED);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Match transmitter frequency (915.0 MHz US / 868.0 MHz EU)
  int state = radio.begin(915.0, 125.0, 9, 7, 0x12, 10, 8);

  display.setTextSize(1);
  display.setCursor(0, 0);
  if (state == RADIOLIB_ERR_NONE) {
    display.println("LoRa RX Waiting...");
  } else {
    display.println("Init Failed!");
  }
  display.display();
}

void loop() {
  String str;
  // Receive blocking packet call
  int state = radio.receive(str);

  if (state == RADIOLIB_ERR_NONE) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("--- RECEIVER ---");
    display.print("Msg: ");
    display.println(str);
    
    // Print Signal Metrics
    display.print("RSSI: ");
    display.print(radio.getRSSI());
    display.println(" dBm");
    
    display.print("SNR: ");
    display.print(radio.getSNR());
    display.println(" dB");
    display.display();

    Serial.print("Received: ");
    Serial.println(str);
  }
}