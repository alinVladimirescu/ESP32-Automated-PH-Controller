#define SensorPin A0
#define AcidPumpPin 6      
#define BasePumpPin 7      

#define Offset 0.00       
#define samplingInterval 20
#define printInterval 800
#define ArrayLength 40
float acidVoltage = 0.365;    
float neutralVoltage = 1.699; 

int isDosing = 0;

float TargetPH = 10.0;        
float Deadband = 0.1;        
unsigned long DoseTime = 500;    
unsigned long MixWaitTime = 60000;

int pHArray[ArrayLength];
int pHArrayIndex = 0;
unsigned long samplingTime = 0;
unsigned long printTime = 0;
unsigned long lastDoseTime = 0; 
float pHValue, voltage;

void setup(void) {
  pinMode(AcidPumpPin, OUTPUT);
  pinMode(BasePumpPin, OUTPUT);
  digitalWrite(AcidPumpPin, LOW); 
  digitalWrite(BasePumpPin, LOW);

  Serial.begin(9600);
  Serial.println("PH CONTROL SYSTEM STARTED");
  Serial.print("Target: "); Serial.println(TargetPH);
}

void loop(void) {
  
  if (millis() - samplingTime > samplingInterval) {
    pHArray[pHArrayIndex++] = analogRead(SensorPin);
    if (pHArrayIndex == ArrayLength) pHArrayIndex = 0;
    
    voltage = averageArray(pHArray, ArrayLength) * 3.3 / 4095;
    pHValue = voltageToPH(voltage) + Offset;
    samplingTime = millis();
  }

  
  if (millis() - printTime > printInterval) {
    Serial.print("Voltage: "); Serial.print(voltage, 3);
    Serial.print(" | pH: "); Serial.print(pHValue, 2);
    
    if(millis() - lastDoseTime < MixWaitTime) {
      Serial.print(" | Status: MIXING (Wait ");
      Serial.print((MixWaitTime - (millis() - lastDoseTime))/1000);
      Serial.println("s)");
    } else {
      Serial.println(" | Status: CHECKING");
    }
    
    printTime = millis();
  }

  if (millis() - lastDoseTime > MixWaitTime) {
    
    //pH is TOO HIGH (Needs Acid) --
    if (pHValue > (TargetPH + Deadband)) {
      Serial.println(">>> ACTION: Dosing ACID");
      
      digitalWrite(AcidPumpPin, HIGH); 
      delay(DoseTime);                 
      digitalWrite(AcidPumpPin, LOW);  
      
      lastDoseTime = millis();         
    }
    
    // pH is TOO LOW (Needs Base) --
    else if (pHValue < (TargetPH - Deadband)) {
      Serial.println(">>> ACTION: Dosing BASE");
      
      digitalWrite(BasePumpPin, HIGH); // Pump ON
      delay(DoseTime);
      digitalWrite(BasePumpPin, LOW);  // Pump OFF
      
      lastDoseTime = millis();
    }

  }
}

double averageArray(int* arr, int number) {
  if (number <= 0) return 0;
  if (number < 5) {
    long amount = 0;
    for (int i = 0; i < number; i++) amount += arr[i];
    return (double)amount / number;
  }
  int min, max;
  long amount = 0;
  if (arr[0] < arr[1]) { min = arr[0]; max = arr[1]; }
  else { min = arr[1]; max = arr[0]; }
  for (int i = 2; i < number; i++) {
    if (arr[i] < min) { amount += min; min = arr[i]; }
    else if (arr[i] > max) { amount += max; max = arr[i]; }
    else amount += arr[i];
  }
  return (double)amount / (number - 2);
}

float voltageToPH(float voltage) {
  float slope = (7.0 - 4.0) / (neutralVoltage - acidVoltage);
  return 7.0 + slope * (voltage - neutralVoltage);
}