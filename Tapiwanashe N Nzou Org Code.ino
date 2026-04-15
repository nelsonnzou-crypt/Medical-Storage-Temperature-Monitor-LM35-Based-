// LM35 with op-amp scaling (0–100 °C → 0–5V)
// LED on pin 11, Buzzer on pin 12, Sensor on A0
// Seven-segment common anode display on pins 2–8

const int sensorPin = A0;   // Conditioned LM35 signal
const int sensorPin2 = A1;
const int ledPin    = 11;   // LED (moved to avoid conflict)
const int buzzerPin = 12;   // Buzzer (moved to avoid conflict)


// Segment pins (a–g)
const int segPins[7] = {2, 3, 4, 5, 6, 7, 8};

// Digit patterns for common-anode (LOW = ON, HIGH = OFF)
const byte digitPatterns[10][7] = {
  {0,0,0,0,0,0,1}, // 0
  {1,0,0,1,1,1,1}, // 1
  {0,0,1,0,0,1,0}, // 2
  {0,0,0,0,1,1,0}, // 3
  {1,0,0,1,1,0,0}, // 4
  {0,1,0,0,1,0,0}, // 5
  {0,1,0,0,0,0,0}, // 6
  {0,0,0,1,1,1,1}, // 7
  {0,0,0,0,0,0,0}, // 8
  {0,0,0,0,1,0,0}  // 9
};

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
    digitalWrite(segPins[i], HIGH); // all segments OFF initially
  }
  
  Serial.begin(9600);
}

void displayDigit(int digit) {
  if (digit < 0 || digit > 9) return;
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], digitPatterns[digit][i]);
  }
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  
  // Convert ADC reading to voltage (0–5 V)
  float voltage = sensorValue * (5.0 / 1023.0);
  
  // Map voltage back to temperature (0–100 °C)
  // Since op-amp has gain of 5: 1V from LM35 (100°C) becomes 5V
  // Therefore: temperature = (voltage / 5) * 100 = voltage * 20
  float temperature = voltage * 20.0;
  
  Serial.print("ADC: ");
  Serial.print(sensorValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 2);
  Serial.print(" V | Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" °C");
  
  // Display integer voltage on 7-seg (0-5V will show 0-5)
  int voltageInt = (int)voltage;
  displayDigit(voltageInt);
  
  // Trigger LED & buzzer if temperature exceeds 45.1 °C
  if (temperature > 45.1) {
    digitalWrite(ledPin, HIGH);    // LED ON
    digitalWrite(buzzerPin, HIGH); // Buzzer ON
  } else {
    digitalWrite(ledPin, LOW);     // LED OFF
    digitalWrite(buzzerPin, LOW);  // Buzzer OFF
  }
  
  delay(500);
}