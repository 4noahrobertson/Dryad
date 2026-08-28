#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RadioLib.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, RST_OLED);

// Pin 1 connects to the MQ-7 Analog Output (A0)
#define MQ7_PIN 1

// SX1262 Pin configuration for Heltec V3/V4
SX1262 radio = new Module(8, 14, 12, 13);

int packetNum = 0;

void setup() {
  Serial.begin(115200);

  // Configure MQ-7 pin as analog input
  pinMode(MQ7_PIN, INPUT);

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

  // Initialize SX1262 (915.0 MHz for US / 868.0 for EU)
  int state = radio.begin(915.0, 125.0, 9, 7, 0x12, 10, 8);

  display.setTextSize(1);
  display.setCursor(0, 0);
  if (state == RADIOLIB_ERR_NONE) {
    display.println("LoRa TX & MQ7 Ready!");
  } else {
    display.println("Radio Init Failed!");
  }
  display.display();
  delay(1000);
}

void loop() {
  // Read analog value from MQ-7 sensor (0 - 4095)
  int mq7Value = analogRead(MQ7_PIN);

  // Prepare transmit payload
  String payload = "MQ7:" + String(mq7Value) + "|Pkt:" + String(packetNum++);

  // Update Sender OLED
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("--- TX SENSOR ---");
  display.print("MQ-7 Value: ");
  display.println(mq7Value);
  display.print("Payload: ");
  display.println(payload);
  display.display();

  // Transmit payload over LoRa
  int state = radio.transmit(payload);

  if (state == RADIOLIB_ERR_NONE) {
    display.println("Status: Sent OK!");
  } else {
    display.print("TX Error: ");
    display.println(state);
  }
  display.display();

  delay(2000); // Send reading every 2 seconds
}