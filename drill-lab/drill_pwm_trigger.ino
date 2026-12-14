/*
 * drill_pwm_trigger.ino — 20 kHz MOSFET PWM Drill Speed Controller
 * Features: Trigger ADC deadzone, Soft-Start Ramp, Shunt Over-Current Cutoff (OCP)
 * Hardware: Arduino Uno/Nano (Timer1 20kHz on D9) or ESP32 (LEDC 20kHz)
 * Driver: Use a dedicated low-side gate driver (TC4427 / IR4427) + Logic/Power N-MOSFET (IRLB3034)
 *         + Schottky freewheeling diode (MBR20100CT) across motor terminals!
 *
 * Interactive Calculator & Wiring Tool:
 *   EN: https://skylar-youn.github.io/drill-lab/?lang=en
 *   KO: https://skylar-youn.github.io/drill-lab/?lang=ko
 */
#include <Arduino.h>

const int PIN_TRIGGER_ADC = A0;   // Hall / Potentiometer trigger (0..1023)
const int PIN_SHUNT_ADC   = A1;   // Amplified shunt current sense (e.g. 50 mV/A -> 100A = 5V)
const int PIN_PWM_OUT     = 9;    // Timer1 OC1A 20 kHz PWM output

const int   ADC_DEADZONE      = 45;     // Prevent creep when trigger released
const int   PWM_TOP           = 800;    // 16 MHz / 800 = 20.0 kHz (inaudible, low switching loss)
const int   SOFT_START_STEP   = 12;     // Max PWM increment per 10 ms tick (~0.65s full ramp)
const float OCP_LIMIT_AMPS    = 45.0f;  // Hard current cutoff threshold (A)
const float SHUNT_V_PER_AMP   = 0.050f; // 50 mV/A after op-amp / ACS712-30A (66 mV/A)

int   currentPwm = 0;
bool  ocpLatched = false;

void setupTimer1_20kHz() {
  pinMode(PIN_PWM_OUT, OUTPUT);
  TCCR1A = _BV(COM1A1) | _BV(WGM11);              // Fast PWM, non-inverting on OC1A (D9)
  TCCR1B = _BV(WGM13)  | _BV(WGM12) | _BV(CS10);  // Prescaler = 1
  ICR1   = PWM_TOP;                               // 16 MHz / 800 = 20 kHz
  OCR1A  = 0;
}

float readMotorAmps() {
  int raw = analogRead(PIN_SHUNT_ADC);
  float volts = (raw / 1023.0f) * 5.0f;
  return volts / SHUNT_V_PER_AMP;
}

void setup() {
  setupTimer1_20kHz();
  Serial.begin(115200);
}

void loop() {
  int trig = analogRead(PIN_TRIGGER_ADC);
  float amps = readMotorAmps();

  // Trigger release clears latched OCP safely
  if (trig < ADC_DEADZONE) {
    ocpLatched = false;
    currentPwm = 0;
    OCR1A = 0;
    delay(10);
    return;
  }

  // Hardware protection: immediate cutoff on stall / over-current
  if (amps >= OCP_LIMIT_AMPS) {
    ocpLatched = true;
    currentPwm = 0;
    OCR1A = 0;
    Serial.print("OCP_TRIP A=");
    Serial.println(amps, 1);
    delay(20);
    return;
  }

  if (ocpLatched) {
    OCR1A = 0;
    delay(10);
    return;
  }

  int targetPwm = map(trig, ADC_DEADZONE, 1023, 0, PWM_TOP);
  targetPwm = constrain(targetPwm, 0, PWM_TOP);

  if (targetPwm > currentPwm + SOFT_START_STEP) {
    currentPwm += SOFT_START_STEP;
  } else {
    currentPwm = targetPwm;
  }

  OCR1A = currentPwm;
  delay(10);
}
