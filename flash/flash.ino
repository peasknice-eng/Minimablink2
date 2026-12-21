#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change 0x27 to 0x3F if your I2C LCD module uses that address
LiquidCrystal_I2C lcd(0x27, 16, 2);

String incomingLine = "";
String currentMsg = "";

bool shouldScroll = false;
int scrollOffset = 0;
unsigned long lastScrollMs = 0;
const unsigned long SCROLL_INTERVAL_MS = 350;
const unsigned long SCROLL_PAUSE_MS = 1200;
bool atStartPause = false;

void printStaticMessage(const String& msg) {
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

void renderScrolledMessage() {
  String padded = currentMsg + "    "; // Gap before wrap-around
  int len = padded.length();

  String line1 = "";
  String line2 = "";
  for (int i = 0; i < 16; i++) {
    line1 += padded.charAt((scrollOffset + i) % len);
    line2 += padded.charAt((scrollOffset + 16 + i) % len);
  }

  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void showMessage(String msg) {
  msg.trim();
  if (msg.length() == 0) return;

  currentMsg = msg;
  scrollOffset = 0;
  lastScrollMs = millis();

  if (currentMsg.length() <= 32) {
    shouldScroll = false;
    atStartPause = false;
    printStaticMessage(currentMsg);
  } else {
    shouldScroll = true;
    atStartPause = true;
    renderScrolledMessage();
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

  if (shouldScroll) {
    unsigned long now = millis();
    unsigned long waitTime = atStartPause ? SCROLL_PAUSE_MS : SCROLL_INTERVAL_MS;
    if (now - lastScrollMs >= waitTime) {
      lastScrollMs = now;
      atStartPause = false;

      String padded = currentMsg + "    ";
      scrollOffset = (scrollOffset + 1) % padded.length();
      if (scrollOffset == 0) {
        atStartPause = true;
      }
      renderScrolledMessage();
    }
  }
}
