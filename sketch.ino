
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 26
#define OLED_SCL 27

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// Button pins
#define NUM_BTN 18
#define ADD_BTN 19
#define SUB_BTN 21
#define MUL_BTN 22
#define DIV_BTN 23

// LED pin
#define LED_PIN 25

// Button timing
#define DEBOUNCE 50
#define LONG_PRESS 1000

int selectedNumber = 0;
float firstNumber = 0;
float secondNumber = 0;
float result = 0;

char operation = '\0';

int state = 0;
// 0 = First number
// 1 = Waiting for operation
// 2 = Second number

bool calculationDone = false;

unsigned long lastPressTime = 0;
unsigned long pressStartTime = 0;

bool numberButtonHandled = false;

// Display function
void showMessage(String line1, String line2) {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 5);
  display.println(line1);

  display.setTextSize(2);
  display.setCursor(0, 25);
  display.println(line2);

  display.display();
}

// LED blink function
void blinkLED(int count) {

  if (count < 0) count = -count;

  if (count > 20) count = 100;

  for (int i = 0; i < count; i++) {

    digitalWrite(LED_PIN, HIGH);
    delay(250);

    digitalWrite(LED_PIN, LOW);
    delay(250);
  }
}

// Reset calculator
void resetCalculator() {

  selectedNumber = 0;
  firstNumber = 0;
  secondNumber = 0;
  result = 0;

  operation = '\0';

  state = 0;
  calculationDone = false;

  showMessage("ESP32 CALCULATOR", "0");
}

// Calculate result
void calculate() {

  if (operation == '+') {
    result = firstNumber + secondNumber;
  }

  else if (operation == '-') {
    result = firstNumber - secondNumber;
  }

  else if (operation == '*') {
    result = firstNumber * secondNumber;
  }

  else if (operation == '/') {

    if (secondNumber == 0) {

      showMessage("ERROR", "Divide by 0");

      delay(2000);
      resetCalculator();
      return;
    }

    result = firstNumber / secondNumber;
  }

  calculationDone = true;

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("CALCULATION RESULT");

  display.setTextSize(2);
  display.setCursor(0, 25);

  display.print(result, 2);

  display.display();

  int blinkCount = (int)round(abs(result));

  blinkLED(blinkCount);

  delay(2000);

  resetCalculator();
}

// Confirm number
void confirmNumber() {

  if (state == 0) {

    firstNumber = selectedNumber;

    state = 1;

    showMessage("FIRST NUMBER", String(firstNumber));

    delay(700);

    showMessage("SELECT OPERATION", "+  -  *  /");
  }

  else if (state == 2) {

    secondNumber = selectedNumber;

    calculate();
  }

  selectedNumber = 0;
}

// Setup
void setup() {

  Serial.begin(115200);

  pinMode(NUM_BTN, INPUT_PULLUP);
  pinMode(ADD_BTN, INPUT_PULLUP);
  pinMode(SUB_BTN, INPUT_PULLUP);
  pinMode(MUL_BTN, INPUT_PULLUP);
  pinMode(DIV_BTN, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    0x3C
  )) {

    Serial.println("OLED not found!");
    while (true);
  }

  display.clearDisplay();
  display.display();

  resetCalculator();
}

// Main loop
void loop() {

  // Number button
  if (digitalRead(NUM_BTN) == LOW) {

    if (!numberButtonHandled &&
        millis() - lastPressTime > DEBOUNCE) {

      pressStartTime = millis();

      numberButtonHandled = true;
    }
  }

  else {

    if (numberButtonHandled) {

      unsigned long pressDuration =
        millis() - pressStartTime;

      if (pressDuration >= LONG_PRESS) {

        confirmNumber();
      }

      else {

        if (state == 0 || state == 2) {

          selectedNumber =
            (selectedNumber + 1) % 10;

          showMessage(
            "SELECT NUMBER",
            String(selectedNumber)
          );
        }
      }

      lastPressTime = millis();
      numberButtonHandled = false;
    }
  }

  // Operation buttons
  if (state == 1) {

    if (digitalRead(ADD_BTN) == LOW) {
      operation = '+';
    }

    else if (digitalRead(SUB_BTN) == LOW) {
      operation = '-';
    }

    else if (digitalRead(MUL_BTN) == LOW) {
      operation = '*';
    }

    else if (digitalRead(DIV_BTN) == LOW) {
      operation = '/';
    }

    if (operation != '\0') {

      state = 2;

      selectedNumber = 0;

      showMessage(
        "OPERATION SELECTED",
        String(operation)
      );

      delay(500);

      showMessage("SECOND NUMBER", "0");

      while (
        digitalRead(ADD_BTN) == LOW ||
        digitalRead(SUB_BTN) == LOW ||
        digitalRead(MUL_BTN) == LOW ||
        digitalRead(DIV_BTN) == LOW
      ) {
        delay(10);
      }
    }
  }

  delay(10);
}
