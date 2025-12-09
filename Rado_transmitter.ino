
/**
  @author  Salman Hossain, salmanhossain11222626@gmail.com

  @brief The following code shows an example on how to use the radio frequency transmitter module with 2 button to manage frequency and a lcd display to show current channel
  See diagram for more info
  @section  HISTORY
  
  V1.0.0.1 initial version
  
    Copyright (c) 2025 salman.com.bd  All right reserved.
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
// Include the fmtx header files which has functions to init, changeChannel etc
#include <FMTX.h>

int incrementPin = 3;
int incrementPinValue = HIGH;
int decrementPin = 7;
int decrementPinValue = HIGH;

int highRange = 108;
int lowRange = 88;
float currentChannel = 90;

String Title = "Radio Box";
String FM = "MHz";
String clrScreen = "    ";

// For an I2C LCD (e.g., with MCP23008 chip)
LiquidCrystal_I2C lcd1(0x27, 16, 2);
void setup() {
  Serial.begin(9600);
  Wire.begin();
  // Serial.println("Started Ardiuno-----"); ---for testing purpose only
  pinMode(incrementPin, INPUT_PULLUP);
  pinMode(decrementPin, INPUT_PULLUP);
  // deviceAddressCheck(1); ---for testing purpose only

  // Initialize LCD
  lcd1.init();  
  lcd1.backlight();
  lcd1.print(Title);
  lcd1.setCursor(0, 1);
  lcd1.print(currentChannel);
  lcd1.setCursor(6, 1);
  lcd1.print(FM);
  fmtx_init(currentChannel, USA);
}

void loop() {

  incrementButtonHandler();
  decrementButtonHandler();
}
void incrementButtonHandler() {
  int sensorValue = digitalRead(incrementPin);
  if (sensorValue == LOW)
    incrementPinValue = LOW;
  if (sensorValue == HIGH && incrementPinValue == LOW) {
    if (currentChannel < highRange)
      currentChannel++;
    incrementPinValue = HIGH;
    lcdWriteChannel();
    delay(10);
    fmtx_set_freq(currentChannel);
  }
}
void decrementButtonHandler() {
  int sensorValue = digitalRead(decrementPin);
  if (sensorValue == LOW)
    decrementPinValue = LOW;
  if (sensorValue == HIGH && decrementPinValue == LOW) {
    if (currentChannel > lowRange)
      currentChannel--;
    decrementPinValue = HIGH;
    lcdWriteChannel();
    delay(10);
    fmtx_set_freq(currentChannel);
  }
}
void lcdWriteChannel() {
  lcd1.setCursor(0, 1);
  lcd1.print(clrScreen);
  delay(100);
  lcd1.setCursor(0, 1);
  lcd1.print(currentChannel);
}

void deviceAddressCheck(int times) {

  Serial.print("SetUP: ");
  Serial.println(times);
  while (!Serial)
    ;
  Serial.println("Scanning...");
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found device at 0x");
      Serial.println(address, HEX);
    }
  }
}
