#include <math.h>

#define THERMISTOR1_PIN A5
#define THERMISTOR2_PIN A6
#define SOIL_CAP_PIN    A7
#define LDR_PIN         A4
#define SOIL_RES_PIN    A3

// ---------- THERMISTOR CONSTANTS ----------
#define SERIES_RESISTOR     10000
#define NOMINAL_RESISTANCE  10000
#define NOMINAL_TEMPERATURE 25
#define B_COEFFICIENT       3950


float readThermistor(int pin) {
  int adc = analogRead(pin);
  if (adc <= 0) return NAN;

  float resistance = SERIES_RESISTOR * (1023.0 / adc - 1.0);

  float temp;
  temp = resistance / NOMINAL_RESISTANCE;
  temp = log(temp);
  temp /= B_COEFFICIENT;
  temp += 1.0 / (NOMINAL_TEMPERATURE + 273.15);
  temp = 1.0 / temp;
  temp -= 273.15;

  return temp;
}

int mapNormal(int value, int minVal, int maxVal) {
  value = constrain(value, minVal, maxVal);
  return map(value, minVal, maxVal, 0, 100);
}

int mapInverted(int value, int minVal, int maxVal) {
  value = constrain(value, minVal, maxVal);
  return map(value, minVal, maxVal, 100, 0);
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  
  float temp1 = readThermistor(THERMISTOR1_PIN);
  float temp2 = readThermistor(THERMISTOR2_PIN);

  
  int soilCapRaw = analogRead(SOIL_CAP_PIN);
  int soilResRaw = analogRead(SOIL_RES_PIN);

  int soilCapPercent = mapNormal(soilCapRaw, 300, 700);     // capacitive → normal
  int soilResPercent = mapInverted(soilResRaw, 300, 800);  // resistive → inverted

  
  int ldrRaw = analogRead(LDR_PIN);
  int ldrPercent = mapInverted(ldrRaw, 0, 1023);

 
  Serial.print("{");
  Serial.print("\"temp1\":"); Serial.print(temp1, 2); Serial.print(",");
  Serial.print("\"temp2\":"); Serial.print(temp2, 2); Serial.print(",");
  Serial.print("\"soil_cap\":"); Serial.print(soilCapPercent); Serial.print(",");
  Serial.print("\"soil_res\":"); Serial.print(soilResPercent); Serial.print(",");
  Serial.print("\"ldr\":"); Serial.print(ldrPercent); Serial.print(",");
  Serial.print("\"we\":"); Serial.print(1.5);
  Serial.println("}");

  delay(500);
}
