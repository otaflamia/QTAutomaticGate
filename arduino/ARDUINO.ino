#include <Servo.h>

Servo myservo;

const int trigPin = 3;
const int echoPin = 4;
const int ledGreen = 5;
const int ledRed = 6;

const int DIST_THRESHOLD = 15;
const unsigned long OPEN_MS = 4000UL;

long durationUs;
int distanceCm;

bool systemActive = false;
bool manualOpen   = false;
bool tempOpen     = false;
unsigned long openUntil = 0UL;

void setup() {
  myservo.attach(9);
  pinMode(ledGreen, OUTPUT);
  pinMode(ledRed, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);

  systemActive = false;
  manualOpen = false;
  tempOpen = false;
  openGate();
  Serial.println("SYSTEM_INACTIVE");
}

void loop() {

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "ACTIVATE") {
      systemActive = true;
      manualOpen = false;
      tempOpen = false;
      closeGate();
      Serial.println("SYSTEM_ACTIVE");
    }
     else if (cmd == "OPEN_MANUAL") {
      systemActive = false;
      manualOpen = true;
      tempOpen = false;
      openGate();
      Serial.println("GATE_OPEN_MANUAL");

    }
  }

  if (manualOpen) {
    openGate();
    delay(50);
    return;
  }

  if (!systemActive) {
    openGate();
    delay(50);
    return;
  }

  distanceCm = readDistanceCm();

  if (distanceCm > 0 && distanceCm <= DIST_THRESHOLD) {
    openGate();
    tempOpen = true;
    openUntil = millis() + OPEN_MS;

    Serial.print("distance:");
    Serial.println(distanceCm);

  } else {
    if (tempOpen) {
      if (millis() < openUntil) {
        openGate();
      } 
      else {
        tempOpen = false;
        closeGate();

        Serial.println("CYCLE_RESET");
      }
    } 
    else {
      closeGate();
    }
  }

  delay(50);
}

int readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long t = pulseIn(echoPin, HIGH, 30000UL);
  if (t == 0) return 0;

  return (int)((0.034 * t) / 2.0 + 0.5);
}

void openGate() {
  myservo.write(90);
  digitalWrite(ledGreen, HIGH);
  digitalWrite(ledRed, LOW);
}

void closeGate() {
  myservo.write(0);
  digitalWrite(ledGreen, LOW);
  digitalWrite(ledRed, HIGH);
}

