
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define IR_SENSOR 9
#define LED 13

volatile unsigned long pulseCount = 0;

unsigned long previousMillis = 0;
const unsigned long interval = 1000;

// One reflective mark = one pulse per revolution
const int pulsesPerRevolution = 1;

void countPulse() {
  pulseCount++;
}

void setup() {
  pinMode(IR_SENSOR, INPUT_PULLUP);
  pinMode(LED, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("DIGITAL RPM");
  lcd.setCursor(0, 1);
  lcd.print("METER READY");

  Serial.begin(9600);

  // D9 does not support external interrupts on a Nano.
  // Use pin-change interrupt or move the sensor to D2.
  delay(2000);
  lcd.clear();
}

void loop() {
  // Poll sensor and count falling edges
  static int lastState = HIGH;
  int currentState = digitalRead(IR_SENSOR);

  if (lastState == HIGH && currentState == LOW) {
    pulseCount++;
    digitalWrite(LED, HIGH);
  } else if (currentState == HIGH) {
    digitalWrite(LED, LOW);
  }

  lastState = currentState;

  if (millis() - previousMillis >= interval) {
    previousMillis += interval;

    noInterrupts();
    unsigned long count = pulseCount;
    pulseCount = 0;
    interrupts();

    float rpm = (count * 60.0) / pulsesPerRevolution;

    lcd.setCursor(0, 0);
    lcd.print("MOTOR SPEED:   ");

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(rpm, 0);
    lcd.print(" RPM");

    Serial.print("RPM: ");
    Serial.println(rpm);
  }
}

