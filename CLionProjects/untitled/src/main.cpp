#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

// Safe ESP32 GPIOs with internal pull-up resistors
#define BTN_UP_PIN    25
#define BTN_DOWN_PIN  26
#define BTN_STOP_PIN  33
#define BTN_CLEAR_PIN 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int counter = 0;
bool lastUpState = HIGH;
bool lastDownState = HIGH;
bool lastStopState = HIGH;
bool lastClearState = HIGH;

bool startOn = false;
unsigned long lastTickTime = 0;

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 8);
  display.print(counter);
  display.print("s");

  // Optional status indicator on the right side of the OLED
  display.setTextSize(1);
  display.setCursor(80, 12);
  display.print(startOn ? "RUN" : "PAUSE");

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(300);

  // Configure wires/buttons: HIGH when unpressed, LOW when touched to GND
  pinMode(BTN_UP_PIN, INPUT_PULLUP);
  pinMode(BTN_DOWN_PIN, INPUT_PULLUP);
  pinMode(BTN_STOP_PIN, INPUT_PULLUP);
  pinMode(BTN_CLEAR_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed at 0x3C");
    while (true) {
      delay(1000);
    }
  }

  display.setTextColor(SSD1306_WHITE);
  updateDisplay();
}

void loop() {
  bool currentUpState = digitalRead(BTN_UP_PIN);
  bool currentDownState = digitalRead(BTN_DOWN_PIN);
  bool currentStopState = digitalRead(BTN_STOP_PIN);
  bool currentClearState = digitalRead(BTN_CLEAR_PIN);

  if (lastUpState == HIGH && currentUpState == LOW) {
    if (!startOn) {
      counter++;
      updateDisplay();
      Serial.println("Counter: " + String(counter));
    }
    delay(50);
  }

  if (lastDownState == HIGH && currentDownState == LOW) {
    if (counter > 0 && !startOn) {
      counter--;
      updateDisplay();
      Serial.println("Counter: " + String(counter));
    }
    delay(50);
  }

  if (lastStopState == HIGH && currentStopState == LOW) {
    if (!startOn && counter > 0) {
      startOn = true;
      lastTickTime = millis();
      Serial.println("Timer Started");
    } else {
      startOn = false;
      Serial.println("Timer Stopped");
    }
    updateDisplay();
    delay(50);
  }

  if (lastClearState == HIGH && currentClearState == LOW) {
    counter = 0;
    startOn = false;
    Serial.println("Counter Cleared");
    updateDisplay();
    delay(50);
  }
  if (startOn) {
    if (millis() - lastTickTime >= 1000) {
      lastTickTime += 1000;
      if (counter > 0) {
        counter--;
      }
      if (counter == 0) {
        startOn = false;
      }
      updateDisplay();
    }
  }

  lastUpState = currentUpState;
  lastDownState = currentDownState;
  lastStopState = currentStopState;
  lastClearState = currentClearState;
}
