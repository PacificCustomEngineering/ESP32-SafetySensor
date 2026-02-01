#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define BUZZER_PIN 27

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastBeep = 0;
unsigned long beepInterval = 0;

String lastMessage = "";
float lastDistance = -1;

float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 99;

  float d = duration * 0.034 / 2;

  // Ultrasonic sensors lie when too close
  if (d <= 3.0) return 1.0;

  if (d > 10) d = 10;
  return d;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Parking Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Ready");
  delay(1500);
  lcd.clear();
}

void loop() {
  float distance = readDistanceCM();

  String message;
  bool continuousBeep = false;

  if (distance <= 3) {
    message = "STOP!";
    continuousBeep = true;
  }
  else if (distance <= 4) {
    message = "VERY CLOSE";
    beepInterval = 150;
  }
  else if (distance <= 6) {
    message = "CLOSE";
    beepInterval = 300;
  }
  else {
    message = "APPROACHING";
    beepInterval = 600;
  }

  // Update LCD only when needed
  if (message != lastMessage || abs(distance - lastDistance) > 0.2) {
    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    lcd.print(distance, 1);
    lcd.print(" cm   ");

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(message);

    lastMessage = message;
    lastDistance = distance;
  }

  // Buzzer logic
  if (continuousBeep) {
    digitalWrite(BUZZER_PIN, HIGH); // solid tone
  } else {
    unsigned long now = millis();
    if (now - lastBeep >= beepInterval) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(30);
      digitalWrite(BUZZER_PIN, LOW);
      lastBeep = now;
    }
  }

  delay(60);
}
