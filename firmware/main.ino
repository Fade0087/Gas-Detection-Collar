#include <Servo.h>

#define gasPin A0
#define resetBtnPin 2
#define buzzerPin 8
#define redLedPin 9
#define greenLedPin 10
#define numSamples 10
#define alarmOffset 90
#define clearOffset 70

enum SystemState {
  stateWarmup,
  stateSafe,
  stateAlarm
};

SystemState currentState = stateWarmup;
Servo valveControl;

unsigned long startTime = 0;
unsigned long lastPrintTime = 0;
int baselineAdc = 0;
int readings[numSamples];
int readIndex = 0;
long runningTotal = 0;

int getSmoothedAdc() {
  int rawValue = analogRead(gasPin);
  runningTotal -= readings[readIndex];
  readings[readIndex] = rawValue;
  runningTotal += readings[readIndex];
  readIndex = (readIndex + 1) % numSamples;
  return runningTotal / numSamples;
}

bool checkSerialReset() {
  while (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'R' || cmd == 'r') {
      return true;
    }
  }
  return false;
}

void engageEmergencyShutoff() {
  valveControl.write(90);
  digitalWrite(greenLedPin, LOW);
  Serial.println(F("Valve closed"));
}

void restoreNormalOperation() {
  valveControl.write(0);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(redLedPin, LOW);
  digitalWrite(greenLedPin, HIGH);
  Serial.println(F("Valve open"));
}

void printTelemetry(int rawAdc, int avgAdc, unsigned long currentMillis) {
  if (currentMillis - lastPrintTime >= 500UL) {
    lastPrintTime = currentMillis;

    switch (currentState) {
      case stateWarmup: Serial.print(F("WARMUP")); break;
      case stateSafe:   Serial.print(F("SAFE")); break;
      case stateAlarm:  Serial.print(F("ALARM")); break;
    }

    Serial.print(F(" | raw: "));
    Serial.print(rawAdc);
    if (currentState != stateWarmup) {
      Serial.print(F(" | avg: "));
      Serial.print(avgAdc);
      Serial.print(F(" | base: "));
      Serial.print(baselineAdc);
      Serial.print(F(" | trip: "));
      Serial.print(baselineAdc + alarmOffset);
    }
    Serial.println();
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(resetBtnPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(redLedPin, LOW);
  digitalWrite(greenLedPin, LOW);

  valveControl.attach(6);
  valveControl.write(0);

  startTime = millis();
  Serial.println(F("Warming up sensor (20s)..."));
}

void loop() {
  unsigned long currentMillis = millis();
  int rawAdc = analogRead(gasPin);
  int displayAvg = (currentState == stateWarmup) ? rawAdc : 0;

  switch (currentState) {

    case stateWarmup: {
      bool blinkState = (currentMillis / 300UL) % 2;
      digitalWrite(greenLedPin, blinkState);
      digitalWrite(redLedPin, !blinkState);

      if (currentMillis - startTime >= 20000UL) {
        Serial.println(F("Calibrating baseline..."));
        long sum = 0;
        for (int i = 0; i < 25; i++) {
          sum += analogRead(gasPin);
          delay(40);
        }
        baselineAdc = sum / 25;

        runningTotal = 0;
        for (int i = 0; i < numSamples; i++) {
          readings[i] = baselineAdc;
          runningTotal += baselineAdc;
        }

        Serial.print(F("Ready - baseline: "));
        Serial.print(baselineAdc);
        Serial.print(F(", trip: "));
        Serial.println(baselineAdc + alarmOffset);

        restoreNormalOperation();
        currentState = stateSafe;
      }
      break;
    }

    case stateSafe: {
      int avgAdc = getSmoothedAdc();
      displayAvg = avgAdc;

      if (avgAdc >= (baselineAdc + alarmOffset)) {
        Serial.println(F("Gas high! Press button or send 'r' to reset."));
        engageEmergencyShutoff();
        currentState = stateAlarm;
      }
      break;
    }

    case stateAlarm: {
      int avgAdc = getSmoothedAdc();
      displayAvg = avgAdc;
      bool pulseState = (currentMillis / 150UL) % 2;
      digitalWrite(redLedPin, pulseState);
      digitalWrite(buzzerPin, pulseState);

      bool isGasCleared = (avgAdc <= (baselineAdc + clearOffset));
      bool isResetTriggered = (digitalRead(resetBtnPin) == LOW) || checkSerialReset();

      if (isGasCleared && isResetTriggered) {
        Serial.println(F("Gas cleared, resetting..."));
        restoreNormalOperation();
        currentState = stateSafe;
      }
      break;
    }
  }

  printTelemetry(rawAdc, displayAvg, currentMillis);
  delay(50);
}