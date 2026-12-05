#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3Z23VlZFo"
#define BLYNK_TEMPLATE_NAME "IV DRIP MONITORING"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "HX711.h"

/* ---------------- WIFI & BLYNK ---------------- */
char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";
/* ---------------- PIN DEFINITIONS ---------------- */
#define HX_DT       4
#define HX_SCK      5
#define IR_PIN      18
#define BUZZER      19
#define PANIC_BTN   21
#define GREEN_LED   22
#define RED_LED     23

/* ---------------- HX711 ---------------- */
HX711 scale;
float calibration_factor = 300.0;
float weight = 0;

/* ---------------- LOW IV SETTINGS ---------------- */
#define LOW_IV_ON   150.0
#define LOW_IV_OFF  170.0   // Hysteresis to prevent flicker

/* ---------------- FLOW SETTINGS ---------------- */
#define FLOW_TIMEOUT 10000   // 10 seconds no drop = alert

/* ---------------- FLAGS ---------------- */
bool lowIVAlert = false;
bool flowAlert = false;
bool panicAlert = false;

/* ---------------- IR INTERRUPT VARIABLES ---------------- */
volatile unsigned long lastDropTime = 0;
volatile unsigned long lastInterruptTime = 0;
volatile int dropCount = 0;

/* ---------------- SERIAL TIMER ---------------- */
unsigned long lastPrint = 0;

/* ---------------- INTERRUPT FUNCTION ---------------- */
void IRAM_ATTR detectDrop() {

  // Debounce inside interrupt (50ms protection)
  if (millis() - lastInterruptTime > 50) {
    dropCount++;
    lastDropTime = millis();
    lastInterruptTime = millis();
  }
}

/* ---------------- ALARM CONTROL ---------------- */
void alarmON() {
  digitalWrite(BUZZER, HIGH);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
}

void alarmOFF() {
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
}

/* ---------------- SETUP ---------------- */
void setup() {

  Serial.begin(115200);
  delay(3000);

  Serial.println("=================================");
  Serial.println(" IV DRIP MONITORING SYSTEM START ");
  Serial.println("=================================");

  pinMode(IR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(IR_PIN), detectDrop, FALLING);

  pinMode(BUZZER, OUTPUT);
  pinMode(PANIC_BTN, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  alarmOFF();

  /* HX711 INIT */
  scale.begin(HX_DT, HX_SCK);
  scale.set_scale(calibration_factor);
  scale.tare();
  Serial.println("HX711 Ready & Tared");

  /* BLYNK INIT */
  Blynk.begin(auth, ssid, pass);
  Serial.println("Connected to Blynk");

  lastDropTime = millis();
}

/* ---------------- LOOP ---------------- */
void loop() {

  Blynk.run();

  /* -------- PRINT EVERY 1 SECOND -------- */
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    Serial.println("---------------------------------");

    Serial.print("Drop Count: ");
    Serial.println(dropCount);
  }

  /* -------- WEIGHT MEASUREMENT (FAST) -------- */
  weight = scale.get_units(5);   // Reduced from 15 to 5 for speed
  if (weight < 0) weight = 0;

  Serial.print("Weight (g): ");
  Serial.println(weight);

  Blynk.virtualWrite(V0, weight);
  Blynk.virtualWrite(V1, dropCount);

  /* -------- LOW IV ALERT -------- */
  if (weight < LOW_IV_ON) {
    if (!lowIVAlert) {
      Serial.println("LOW IV LEVEL ALERT");
      Blynk.logEvent("iv_alert", "IV bottle almost empty");
    }
    lowIVAlert = true;
  }

  if (weight > LOW_IV_OFF) {
    lowIVAlert = false;
  }

  /* -------- FLOW STOP ALERT -------- */
  if (millis() - lastDropTime > FLOW_TIMEOUT) {
    if (!flowAlert) {
      Serial.println("IV FLOW STOPPED");
      Blynk.logEvent("flow_alert", "IV flow stopped");
    }
    flowAlert = true;
  } else {
    flowAlert = false;
  }

  /* -------- PANIC BUTTON -------- */
  if (digitalRead(PANIC_BTN) == LOW) {
    if (!panicAlert) {
      Serial.println("PANIC BUTTON PRESSED");
      Blynk.logEvent("panic", "Emergency! Patient needs help");
    }
    panicAlert = true;
  } else {
    panicAlert = false;
  }

  /* -------- FINAL ALARM DECISION -------- */
  if (lowIVAlert || flowAlert || panicAlert) {
    alarmON();
  } else {
    alarmOFF();
  }

  /* -------- DEBUG FLAGS -------- */
  Serial.print("Flags → LowIV=");
  Serial.print(lowIVAlert);
  Serial.print(" Flow=");
  Serial.print(flowAlert);
  Serial.print(" Panic=");
  Serial.println(panicAlert);
}