//display.drawRect(x, y, width, height, WHITE);
//fillRect(x, y, width, height, color)

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT  64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int soundPin = A0;
int ambientVal =540 ;
int value = 0;
void setup() {
  Serial.begin(9600);
  pinMode(soundPin , INPUT);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.fillRect(54,0,20,64,WHITE);
  display.display();

}

void loop() {
  int soundVal = analogRead(soundPin);
  Serial.println(soundVal);
  if(soundVal < ambientVal){
    value = map(soundVal,450,ambientVal,0,32);
  }
  else if(soundVal > ambientVal){
    value = map(soundVal,ambientVal,600,32,64);
  }
  else{
    value = 32;
  }
  display.clearDisplay();
  display.fillRect(54,64-value,20,value,WHITE);
  display.display();

  delay(150);
}
