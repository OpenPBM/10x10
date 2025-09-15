#include <Wire.h>  // For I2C (hd44780_I2Cexp)
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;  // LCD auto-detects address (0x27)
const int startBtn = 12;  // D12 (Start button)
const int pauseBtn = 13;  // D13 (Pause button)
const int stopBtn = 4;    // D4 (Stop button)
const int toggleSwitch = A1;  // A1 (analog, for 3-position toggle)
const int relayPins[] = {5, 6};  // D5 (Primary), D6 (Expansion)
const int buzzer = 8;  // D8 (Buzzer)
const int ledActive = 9;  // D9
const int ledEnd = 11;    // D11
const int pwmPin = 6;     // D6 (PWM for drivers)
const int tempPin = A0;   // A0 (TMP36 sensor)
const int encoderA = 2;   // D2
const int encoderB = 3;   // D3 (Encoder B only)
int lastEncoderA = LOW;
int lastEncoderB = LOW;
long encoderPosition = 0;
const int modeSensePins[] = {7};  // D7 (Expansion mode sense)
int timerMin = 5;  // Default 5 min
int mode = 0;      // 0: Both, 1: Scalp only, 2: Body only
unsigned long startTime;
unsigned long pausedTime = 0;  // Track paused duration
bool running = false;
bool paused = false;
bool panelModes[2];  // true: Body, false: Scalp
int intensity = 50;  // Fixed 50% PWM (20-80 mW/cm²)

void setup() {
  int status = lcd.begin(16, 2);  // Initialize LCD with 16 columns, 2 rows
  if (status) {
    lcd.print("LCD init error");
    while(1);  // Halt if LCD fails
  }
  pinMode(startBtn, INPUT_PULLUP);
  pinMode(pauseBtn, INPUT_PULLUP);
  pinMode(stopBtn, INPUT_PULLUP);
  pinMode(toggleSwitch, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(ledActive, OUTPUT);
  pinMode(ledEnd, OUTPUT);
  pinMode(pwmPin, OUTPUT);
  pinMode(tempPin, INPUT);
  pinMode(encoderA, INPUT_PULLUP);
  pinMode(encoderB, INPUT_PULLUP);
  for (int i = 0; i < 2; i++) {
    pinMode(relayPins[i], OUTPUT); digitalWrite(relayPins[i], HIGH);  // Relays off
  }
  pinMode(modeSensePins[0], INPUT_PULLUP);
  analogReadResolution(12);  // UNO R4 Minima: 12-bit ADC
  lastEncoderA = digitalRead(encoderA);
  lastEncoderB = digitalRead(encoderB);
  updateDisplay();
}

void loop() {
  // Manual encoder polling (5, 10, 15, 20 min)
  int currentA = digitalRead(encoderA);
  int currentB = digitalRead(encoderB);
  if (currentA != lastEncoderA) {
    if (currentA == HIGH && currentB == LOW) encoderPosition++;
    else if (currentA == HIGH && currentB == HIGH) encoderPosition--;
    lastEncoderA = currentA;
  }
  if (currentB != lastEncoderB) {
    if (currentB == HIGH && currentA == LOW) encoderPosition--;
    else if (currentB == HIGH && currentA == HIGH) encoderPosition++;
    lastEncoderB = currentB;
  }
  timerMin = 5 + ((encoderPosition / 4 % 4) * 5);  // Cycle 5/10/15/20

  // Read toggle switch (analog, A1)
  int toggleVal = analogRead(toggleSwitch);  // 12-bit: 0–4095
  if (toggleVal < 1365) mode = 0;  // Both (0-1/3 of 4095)
  else if (toggleVal < 2730) mode = 1;  // Scalp only (1/3-2/3)
  else mode = 2;  // Body only (2/3-1)

  // Read expansion panel's mode switch
  panelModes[1] = digitalRead(modeSensePins[0]) == HIGH;  // HIGH: Body, LOW: Scalp
  panelModes[0] = true;  // Primary fixed as body

  // Button handling
  if (!running && !paused && digitalRead(startBtn) == LOW) {
    startSession();
    delay(200);  // Debounce
  } else if (running && digitalRead(pauseBtn) == LOW) {
    pauseSession();
    delay(200);
  } else if (paused && digitalRead(startBtn) == LOW) {
    resumeSession();
    delay(200);
  } else if ((running || paused) && digitalRead(stopBtn) == LOW) {
    stopSession();
    delay(200);
  }

  // Update display and check temperature/time during running state
  if (running) {
    unsigned long elapsed = (millis() - startTime) / 60000;
    float temp = readTemp();
    if (temp > 60 || elapsed >= timerMin) {
      stopSession();
    } else {
      lcd.setCursor(0, 1); lcd.print("Time left: "); lcd.print(timerMin - elapsed); lcd.print(" min");
    }
  } else if (paused) {
    lcd.setCursor(0, 1); lcd.print("Paused: "); lcd.print(timerMin - (pausedTime / 60000)); lcd.print(" min");
  } else {
    updateDisplay();
  }
  delay(100);
}

float readTemp() {
  int reading = analogRead(tempPin);  // 12-bit ADC (0–4095)
  float voltage = reading * 5.0 / 4095.0;  // 5V reference
  float tempC = (voltage - 0.5) * 100.0;  // TMP36: 10mV/°C, 500mV at 0°C
  return tempC;
}

void updateDisplay() {
  lcd.clear(); lcd.print("Time: "); lcd.print(timerMin); lcd.print(" min");
  lcd.setCursor(0, 1);
  if (mode == 0) lcd.print("Mode: Both");
  else if (mode == 1) lcd.print("Mode: Scalp Only");
  else lcd.print("Mode: Body Only");
}

void startSession() {
  running = true; paused = false;
  startTime = millis();
  digitalWrite(ledActive, HIGH);
  digitalWrite(ledEnd, LOW);
  analogWrite(pwmPin, map(intensity, 20, 80, 51, 204));  // PWM
  for (int i = 0; i < 2; i++) {
    if (mode == 0) {  // Both
      digitalWrite(relayPins[i], LOW);
    } else if (mode == 1 && !panelModes[i]) {  // Scalp only
      digitalWrite(relayPins[i], LOW);
    } else if (mode == 2 && panelModes[i]) {  // Body only
      digitalWrite(relayPins[i], LOW);
    }
  }
  lcd.clear(); lcd.print("Session started");
}

void pauseSession() {
  running = false; paused = true;
  pausedTime = millis() - startTime;  // Save elapsed time
  digitalWrite(ledActive, LOW);
  analogWrite(pwmPin, 0);  // LEDs off
  for (int i = 0; i < 2; i++) digitalWrite(relayPins[i], HIGH);  // Relays off
  lcd.clear(); lcd.print("Session paused");
}

void resumeSession() {
  running = true; paused = false;
  startTime = millis() - pausedTime;  // Resume
  digitalWrite(ledActive, HIGH);
  analogWrite(pwmPin, map(intensity, 20, 80, 51, 204));
  for (int i = 0; i < 2; i++) {
    if (mode == 0) {
      digitalWrite(relayPins[i], LOW);
    } else if (mode == 1 && !panelModes[i]) {
      digitalWrite(relayPins[i], LOW);
    } else if (mode == 2 && panelModes[i]) {
      digitalWrite(relayPins[i], LOW);
    }
  }
  lcd.clear(); lcd.print("Session resumed");
}

void stopSession() {
  running = false; paused = false;
  pausedTime = 0;
  digitalWrite(ledActive, LOW);
  digitalWrite(ledEnd, HIGH);
  tone(buzzer, 1000, 2000);  // Buzzer alert
  for (int i = 0; i < 2; i++) digitalWrite(relayPins[i], HIGH);  // Relays off
  analogWrite(pwmPin, 0);  // PWM off
  lcd.clear(); lcd.print("Session stopped");
  delay(3000); updateDisplay();
  digitalWrite(ledEnd, LOW);
}