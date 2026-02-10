#include <LiquidCrystal.h>
LiquidCrystal mylcd(7, 6, 5, 4, 3, 2);

int buzzerPin = 8;
int ldrPin = A0;
int laserPin = 10;

void setup() {
  pinMode(buzzerPin,OUTPUT);
  mylcd.begin(16,2);
  Serial.begin(9600);
}

void loop() {
  int ldrVal = analogRead(ldrPin);
  Serial.println(ldrVal);
  if (ldrVal>500){
    tone(buzzerPin , 500);
    mylcd.clear();
    mylcd.setCursor(0,0);
    mylcd.print("Interference");
    mylcd.setCursor(0,1);
    mylcd.print("Detected");
  }
  else{
    noTone(buzzerPin);
    mylcd.clear();
    mylcd.setCursor(0,0);
    mylcd.print("No Interference");
    mylcd.setCursor(0,1);
    mylcd.print("Detected");
  }
  delay(50);
}
