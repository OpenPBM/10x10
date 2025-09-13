#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Encoder.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // LCD address
const int startBtn = 12;  // D12 (Start button)
const int pauseBtn = 13;  // D13 (Pause button)
const int stopBtn = 4;    // D4 (Stop button)
const int toggleSwitch = A1;  // A1 (3-pos toggle)
const int relayPin = 5;   // D5 (Primary relay)
const int buzzer = 8;     // D8 (Buzzer)
const int ledActive = 9;  // D9
const int ledEnd = 11;    // D11
const int pwmPin = 6;     // D6 (PWM for primary drivers)
const int tempPin = A0;   // A0 (TMP36 sensor)
const int encoderA = 2;   // D2
const int encoderB = 3;   // D3
Encoder encoder(encoderA, encoderB);
const int PCA9555_BASE_ADDR = 0x20;  // I2C addresses 0x20-0x2E for expansions
const int MAX_PANELS = 15;  // Max expansions
int timerMin = 5;  // Default 5 min
int mode = 0;      // 0: Both, 1: Scalp only, 2: Body only
unsigned long startTime;
unsigned long pausedTime = 0;
bool running = false;
bool paused = false;
bool panelModes[MAX_PANELS + 1];  // Primary + expansions (true: Body, false: Scalp)
int intensity = 50;  // Fixed 50% PWM
int connectedPanels = 1;  // Primary always connected

void setup() {
  Wire.begin();  // I2C master on A4/SDA, A5/SCL
  lcd.init(); lcd.backlight();
  pinMode(startBtn, INPUT_PULLUP);
  pinMode(pauseBtn, INPUT_PULLUP);
  pinMode(stopBtn, INPUT_PULLUP);
  pinMode(toggleSwitch, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(ledActive, OUTPUT);
  pinMode(ledEnd, OUTPUT);
  pinMode(pwmPin, OUTPUT);
  pinMode(relayPin, OUTPUT); digitalWrite(relayPin, HIGH);  // Off
  pinMode(tempPin, INPUT);
  analogReadResolution(12);  // 12-bit ADC
  scanPanels();  // Detect expansions
  updateDisplay();
}

void loop() {
  // Read encoder (5, 10, 15, 20 min)
  long encoderVal = encoder.read() / 4 % 4;
  if (encoderVal == 0) timerMin = 5;
  else if (encoderVal == 1) timerMin = 10;
  else if (encoderVal == 2) timerMin = 15;
  else timerMin = 20;

  // Read primary toggle (A1)
  int toggleVal = analogRead(toggleSwitch);  // 0–4095
  if (toggleVal < 1365) mode = 0;  // Both
  else if (toggleVal < 2730) mode = 1;  // Scalp only
  else mode = 2;  // Body only

  // Read expansion modes via I2C (parallel bus)
  readExpansionModes();

  // Button handling
  if (!running && !paused && digitalRead(startBtn) == LOW) {
    startSession();
    delay(200);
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

  // Update display and check temp/time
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

void scanPanels() {
  connectedPanels = 1;  // Primary
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) connectedPanels++;
  }
  lcd.clear(); lcd.print("Panels: "); lcd.print(connectedPanels); lcd.print(" | Mode: "); 
  if (mode == 0) lcd.print("Both"); else if (mode == 1) lcd.print("Scalp"); else lcd.print("Body");
  delay(2000);
  updateDisplay();
}

void readExpansionModes() {
  panelModes[0] = (mode == 0 || mode == 2);  // Primary: Both/Body = true (Body), Scalp = false
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    Wire.write(0x00);  // Read input register (GPIO0 for toggle)
    if (Wire.endTransmission() == 0) {
      Wire.requestFrom(addr, 1);
      if (Wire.available()) {
        panelModes[i + 1] = (Wire.read() & 0x01);  // GPIO0: 1 = Body (HIGH), 0 = Scalp (LOW)
      }
    }
  }
}

float readTemp() {
  int reading = analogRead(tempPin);  // 12-bit ADC
  float voltage = reading * 5.0 / 4095.0;  // 5V reference
  float tempC = (voltage - 0.5) * 100.0;  // TMP36: 10mV/°C
  return tempC;
}

void updateDisplay() {
  lcd.clear(); lcd.print("Time: "); lcd.print(timerMin); lcd.print(" min");
  lcd.setCursor(0, 1); lcd.print("Panels: "); lcd.print(connectedPanels); lcd.print(" | Mode: ");
  if (mode == 0) lcd.print("Both"); else if (mode == 1) lcd.print("Scalp"); else lcd.print("Body");
}

void startSession() {
  running = true; paused = false;
  startTime = millis();
  digitalWrite(ledActive, HIGH);
  digitalWrite(ledEnd, LOW);
  analogWrite(pwmPin, map(intensity, 20, 80, 51, 204));  // Primary PWM
  digitalWrite(relayPin, LOW);  // Primary relay on
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    Wire.write(0x01);  // Output register
    byte relayState = (mode == 0 || (mode == 1 && !panelModes[i + 1]) || (mode == 2 && panelModes[i + 1])) ? 0x02 : 0x00;  // GPIO1 on/off
    Wire.write(relayState);  // Set relay (GPIO1)
    Wire.endTransmission();
  }
  lcd.clear(); lcd.print("Session started");
}

void pauseSession() {
  running = false; paused = true;
  pausedTime = millis() - startTime;
  digitalWrite(ledActive, LOW);
  analogWrite(pwmPin, 0);  // Primary PWM off
  digitalWrite(relayPin, HIGH);  // Primary relay off
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    Wire.write(0x01); Wire.write(0x00);  // Relay off (GPIO1 = 0)
    Wire.endTransmission();
  }
  lcd.clear(); lcd.print("Session paused");
}

void resumeSession() {
  running = true; paused = false;
  startTime = millis() - pausedTime;
  digitalWrite(ledActive, HIGH);
  analogWrite(pwmPin, map(intensity, 20, 80, 51, 204));
  digitalWrite(relayPin, LOW);
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    Wire.write(0x01);
    byte relayState = (mode == 0 || (mode == 1 && !panelModes[i + 1]) || (mode == 2 && panelModes[i + 1])) ? 0x02 : 0x00;
    Wire.write(relayState);
    Wire.endTransmission();
  }
  lcd.clear(); lcd.print("Session resumed");
}

void stopSession() {
  running = false; paused = false;
  pausedTime = 0;
  digitalWrite(ledActive, LOW);
  digitalWrite(ledEnd, HIGH);
  tone(buzzer, 1000, 2000);
  digitalWrite(relayPin, HIGH);
  analogWrite(pwmPin, 0);
  for (int i = 0; i < MAX_PANELS; i++) {
    int addr = PCA9555_BASE_ADDR + i;
    Wire.beginTransmission(addr);
    Wire.write(0x01); Wire.write(0x00);  // Relay off
    Wire.endTransmission();
  }
  lcd.clear(); lcd.print("Session stopped");
  delay(3000); updateDisplay();
  digitalWrite(ledEnd, LOW);
}