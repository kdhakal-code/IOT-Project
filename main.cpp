#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int trigPin = 9;
const int echoPin = 10;

const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;

const int motorPin = 5;

const int buzzerFull = 6;
const int buzzerTilt = 7;

const int tiltPin = 8;

long duration;
int distance;

unsigned long lastBlink = 0;
bool ledState = false;

// -------------------- ULTRASONIC READ --------------------
int getDistance()
{
  int sum = 0;

  for (int i = 0; i < 5; i++)
  {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0)
      sum += 999;
    else
      sum += duration * 0.034 / 2;

    delay(10);
  }

  return sum / 5;
}

// -------------------- BLINK FUNCTION --------------------
void blinkLED(int ledPin)
{
  // Turn OFF all LEDs first
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);

  if (millis() - lastBlink >= 500)
  {
    ledState = !ledState;
    lastBlink = millis();
  }

  digitalWrite(ledPin, ledState);
}

// -------------------- SETUP --------------------
void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(motorPin, OUTPUT);

  pinMode(buzzerFull, OUTPUT);
  pinMode(buzzerTilt, OUTPUT);

  pinMode(tiltPin, INPUT_PULLUP);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Water System");
  delay(2000);
  lcd.clear();
}

// -------------------- LOOP --------------------
void loop()
{
  distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  noTone(buzzerFull);
  noTone(buzzerTilt);

  // -------------------- TILT ALERT --------------------
  if (digitalRead(tiltPin) == LOW)
  {
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);

    digitalWrite(motorPin, LOW);

    tone(buzzerTilt, 2000);

    lcd.setCursor(0, 0);
    lcd.print("!!! ALERT !!!  ");
    lcd.setCursor(0, 1);
    lcd.print("TILT DETECTED  ");

    delay(200);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm   ");

  // -------------------- FULL --------------------
  if (distance > 0 && distance <= 8)
  {
    blinkLED(redLED);

    digitalWrite(motorPin, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Tank FULL      ");

    tone(buzzerFull, 1000);
  }

  // -------------------- MEDIUM --------------------
  else if (distance > 8 && distance <= 100)
  {
    blinkLED(yellowLED);

    digitalWrite(motorPin, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Level MEDIUM   ");
  }

  // -------------------- LOW --------------------
  else if (distance > 100 && distance < 999)
  {
    blinkLED(greenLED);

    digitalWrite(motorPin, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("Level LOW      ");
  }

  // -------------------- ERROR --------------------
  else
  {
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);

    digitalWrite(motorPin, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Sensor Error   ");
  }
}
