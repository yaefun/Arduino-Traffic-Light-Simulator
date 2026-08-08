#include <LiquidCrystal.h>

// ============================================================
// LCD
// ============================================================

LiquidCrystal lcd(
  12, 11, 5, 4, 3, 2
);

// ============================================================
// TRAFFIC LIGHT PINS
// ============================================================

// Car traffic light
#define AUTO_RED       9
#define AUTO_YELLOW    8
#define AUTO_GREEN     7

// Pedestrian traffic light
#define PED_RED        6
#define PED_GREEN      10

// ============================================================
// CONTROL PINS
// ============================================================

#define MODE_BUTTON     13

// Potentiometers
#define MODE_POT        A0
#define RED_POT         A1
#define YELLOW_POT      A2
#define GREEN_POT       A3

// ============================================================
// SETTINGS
// ============================================================

int redTime = 10;
int yellowTime = 3;
int greenTime = 10;

bool settingsMode = false;

bool lastButtonState = HIGH;

// ============================================================
// TRAFFIC STATES
// ============================================================

enum TrafficState
{
  STATE_GREEN,
  STATE_YELLOW,
  STATE_RED
};

TrafficState currentState = STATE_GREEN;

unsigned long stateStartTime = 0;

// ============================================================
// SETUP
// ============================================================

void setup()
{
  pinMode(AUTO_RED, OUTPUT);
  pinMode(AUTO_YELLOW, OUTPUT);
  pinMode(AUTO_GREEN, OUTPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(MODE_BUTTON, INPUT_PULLUP);

  lcd.begin(16, 2);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Traffic System");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  delay(1500);

  stateStartTime = millis();

  setTrafficLights();

  lcd.clear();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
  checkButton();

  updateSettings();

  if (settingsMode)
  {
    showSettings();
  }
  else
  {
    runTrafficLight();
  }

  delay(50);
}

// ============================================================
// BUTTON
// ============================================================

void checkButton()
{
  bool buttonState = digitalRead(MODE_BUTTON);

  if (lastButtonState == HIGH &&
      buttonState == LOW)
  {
    settingsMode = !settingsMode;

    lcd.clear();

    delay(200);
  }

  lastButtonState = buttonState;
}

// ============================================================
// SETTINGS
// ============================================================

void updateSettings()
{
  int redValue =
    analogRead(RED_POT);

  int yellowValue =
    analogRead(YELLOW_POT);

  int greenValue =
    analogRead(GREEN_POT);

  redTime =
    map(redValue, 0, 1023, 3, 30);

  yellowTime =
    map(yellowValue, 0, 1023, 1, 10);

  greenTime =
    map(greenValue, 0, 1023, 3, 30);
}

// ============================================================
// SETTINGS DISPLAY
// ============================================================

void showSettings()
{
  lcd.setCursor(0, 0);

  lcd.print("R:");
  lcd.print(redTime);
  lcd.print(" Y:");
  lcd.print(yellowTime);
  lcd.print(" G:");
  lcd.print(greenTime);

  lcd.setCursor(0, 1);
  lcd.print("SETTINGS MODE   ");
}

// ============================================================
// TRAFFIC LIGHT LOGIC
// ============================================================

void runTrafficLight()
{
  unsigned long currentTime =
    millis();

  unsigned long elapsed =
    currentTime - stateStartTime;

  int currentDuration = 0;

  switch (currentState)
  {
    case STATE_GREEN:
      currentDuration =
        greenTime * 1000UL;
      break;

    case STATE_YELLOW:
      currentDuration =
        yellowTime * 1000UL;
      break;

    case STATE_RED:
      currentDuration =
        redTime * 1000UL;
      break;
  }

  if (elapsed >= currentDuration)
  {
    switchState();

    stateStartTime =
      millis();

    elapsed = 0;
  }

  int remaining =
    (currentDuration - elapsed) / 1000;

  if (remaining < 0)
    remaining = 0;

  showTrafficStatus(remaining);
}

// ============================================================
// CHANGE STATE
// ============================================================

void switchState()
{
  switch (currentState)
  {
    case STATE_GREEN:
      currentState = STATE_YELLOW;
      break;

    case STATE_YELLOW:
      currentState = STATE_RED;
      break;

    case STATE_RED:
      currentState = STATE_GREEN;
      break;
  }

  setTrafficLights();
}

// ============================================================
// SET LED STATES
// ============================================================

void setTrafficLights()
{
  digitalWrite(AUTO_RED, LOW);
  digitalWrite(AUTO_YELLOW, LOW);
  digitalWrite(AUTO_GREEN, LOW);

  digitalWrite(PED_RED, LOW);
  digitalWrite(PED_GREEN, LOW);

  switch (currentState)
  {
    case STATE_GREEN:

      digitalWrite(AUTO_GREEN, HIGH);

      digitalWrite(PED_RED, HIGH);

      break;

    case STATE_YELLOW:

      digitalWrite(AUTO_YELLOW, HIGH);

      digitalWrite(PED_RED, HIGH);

      break;

    case STATE_RED:

      digitalWrite(AUTO_RED, HIGH);

      digitalWrite(PED_GREEN, HIGH);

      break;
  }
}

// ============================================================
// LCD STATUS
// ============================================================

void showTrafficStatus(
  int remaining
)
{
  lcd.setCursor(0, 0);

  switch (currentState)
  {
    case STATE_GREEN:
      lcd.print("Green           ");
      break;

    case STATE_YELLOW:
      lcd.print("Yellow          ");
      break;

    case STATE_RED:
      lcd.print("Red             ");
      break;
  }

  lcd.setCursor(0, 1);

  lcd.print("Time: ");

  if (remaining < 10)
    lcd.print(" ");

  lcd.print(remaining);

  lcd.print(" sec       ");
}
