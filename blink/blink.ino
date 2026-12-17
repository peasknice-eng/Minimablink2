#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change 0x27 to 0x3F if your I2C LCD module uses that address
LiquidCrystal_I2C lcd(0x27, 16, 2);

String incomingLine = "";

void showMessage(String msg) {
  msg.trim();
  if (msg.length() == 0) return;

  lcd.clear();

  // First line: up to 16 characters
  String line1 = msg.substring(0, min((int)msg.length(), 16));
  lcd.setCursor(0, 0);
  lcd.print(line1);

  // Second line: next up to 16 characters
  if (msg.length() > 16) {
    String line2 = msg.substring(16, min((int)msg.length(), 32));
    lcd.setCursor(0, 1);
    lcd.print(line2);
  }
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  showMessage("AI LCD Ready");
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      showMessage(incomingLine);
      incomingLine = "";
    } else if (c != '\r') {
      incomingLine += c;
    }
  }
}
