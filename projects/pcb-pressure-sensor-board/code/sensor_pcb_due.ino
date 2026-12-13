/*
  Pressure (kPa) + temperature - Insenso sensor board + Arduino Due
  -----------------------------------------------------------------
  Pressure sensor: Insenso IPD40/41/42 (piezoresistive Wheatstone bridge)
    Pad 1 = -Vout, Pad 2 = +Vsupply, Pad 3 = +Vout, Pad 4/5 = -Vsupply
    Full scale output (FSO): typ. 100 mV at 5 V supply -> ~66 mV at 3.3 V

  Reading: diff = A0 - A1 (mV)
  One-point calibration: diff at 103.0 kPa (room pressure)
  Conversion:  P[kPa] = P_REF + SIGN * (diff - DIFF_REF) / S
               S [mV/kPa] = FSO_5V * (VREF / 5) / RANGE_kPa

  Serial Monitor command:
    'c' -> takes the current reading as P_REF (103 kPa), i.e. new offset

  NTC on A2, calibrated: 3.244 V = 23.0 degC (room temperature).

  IDE: "Arduino Due (Programming Port)", Serial Monitor at 115200 baud.
*/

// ---------------- Pins ----------------
const int PIN_A0  = A0;    // +Vout of the bridge
const int PIN_A1  = A1;    // -Vout of the bridge
const int PIN_NTC = A2;    // NTC voltage divider

// ---------------- ADC ----------------
const float VREF    = 3.3;
const int   ADC_MAX = 4095;
const int   N_SAMPLES = 256;    // averaging: the pressure signal is very small

// ---------------- Pressure ----------------
const float RANGE_kPa  = 100.0;  // sensor range (1 bar = 100 kPa)
const float FSO_5V_mV  = 100.0;  // typical full scale output @5V (datasheet)
const float P_REF_kPa  = 103.0;  // reference pressure (room)
float       DIFF_REF_mV = -445.59; // reading (A0-A1) at P_REF; can be reset with 'c'
const float SIGN       = 1.0;    // -1.0 if the reading falls when pressure rises

float S_mV_per_kPa;              // calculated in setup()

// ---------------- Temperature (NTC) ----------------
const bool  NTC_LOW   = true;    // true: NTC between node and GND
const float NTC_R25   = 1000.0;  // ohm at 25 degC
const float NTC_BETA  = 3450.0;  // K (TDK B57621-C102-J62)
const float T25_K     = 298.15;
const float V_CAL     = 3.244;   // V at A2 at T_CAL_C
const float T_CAL_C   = 23.0;    // room temperature
float R_SERIES;

const unsigned long PERIOD = 500;   // ms between outputs

// ---------------- Functions ----------------
float readAverage(int pin, int n) {
  analogRead(pin);                       // discarded reading (settles the multiplexer)
  uint32_t sum = 0;
  for (int i = 0; i < n; i++) sum += analogRead(pin);
  return (float)sum / n;
}

float readVolt(int pin) {
  return readAverage(pin, N_SAMPLES) * VREF / ADC_MAX;
}

float readDiff_mV() {
  return (readVolt(PIN_A0) - readVolt(PIN_A1)) * 1000.0;
}

float rNTCatTemp(float tC) {             // Beta equation: R(T)
  float tK = tC + 273.15;
  return NTC_R25 * exp(NTC_BETA * (1.0 / tK - 1.0 / T25_K));
}

float readTemperatureC() {
  float c = readAverage(PIN_NTC, N_SAMPLES);
  if (c <= 0.5 || c >= ADC_MAX - 0.5) return NAN;
  float v = c * VREF / ADC_MAX;
  float r = NTC_LOW ? R_SERIES * v / (VREF - v)
                    : R_SERIES * (VREF - v) / v;
  float invT = 1.0 / T25_K + log(r / NTC_R25) / NTC_BETA;
  return 1.0 / invT - 273.15;
}

void recalibrate() {
  float sum = 0;
  for (int i = 0; i < 20; i++) sum += readDiff_mV();
  DIFF_REF_mV = sum / 20;
  Serial.print(F("# Recalibrated: "));
  Serial.print(DIFF_REF_mV, 2);
  Serial.print(F(" mV = "));
  Serial.print(P_REF_kPa, 1);
  Serial.println(F(" kPa"));
}

// ---------------- Program ----------------
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  S_mV_per_kPa = FSO_5V_mV * (VREF / 5.0) / RANGE_kPa;

  float rCal = rNTCatTemp(T_CAL_C);
  R_SERIES = NTC_LOW ? rCal * (VREF - V_CAL) / V_CAL
                     : rCal * V_CAL / (VREF - V_CAL);

  Serial.println(F("# Insenso IPD4x + NTC | Arduino Due"));
  Serial.println(F("# Send 'c' to take the current reading as 103 kPa"));
  Serial.println(F("A0-A1_mV\tP_kPa\tTemp_C"));
}

void loop() {
  static unsigned long t0 = 0;

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'c' || c == 'C') recalibrate();
  }

  if (millis() - t0 < PERIOD) return;
  t0 = millis();

  float diff = readDiff_mV();
  float p = P_REF_kPa + SIGN * (diff - DIFF_REF_mV) / S_mV_per_kPa;
  float t = readTemperatureC();

  Serial.print(diff, 2);  Serial.print('\t');
  Serial.print(p, 2);     Serial.print('\t');
  Serial.println(t, 2);
}
