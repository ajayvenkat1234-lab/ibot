#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT  64
const int adder = 8;
int prev_x = 56;
int prev_y = 24;
int max_x = 120;
int min_x = 0;
int max_y = 56;
int min_y = 0;
bool moved = false;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int rightPin = 2;
int leftPin = 3;
int bottomPin = 5;
int topPin = 4;

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.fillRect(56,24,adder,adder,WHITE);
  display.display();

  pinMode(rightPin, INPUT_PULLUP);
  pinMode(leftPin, INPUT_PULLUP);
  pinMode(bottomPin, INPUT_PULLUP);
  pinMode(topPin, INPUT_PULLUP);
}

void loop() {
  int rightVal = digitalRead(rightPin);
  int leftVal = digitalRead(leftPin);
  int bottomVal = digitalRead(bottomPin);
  int topVal = digitalRead(topPin);

  if (rightVal == LOW){
    if (prev_x <max_x){
      prev_x = prev_x + adder ;
    }
    else{
      prev_x = 0 ;
    }
    moved = true;
    
  }
  else if (leftVal == LOW){
    if (prev_x > min_x){
      prev_x = prev_x - adder ;
    }
    else{
      prev_x = 120 ;
    }
    moved = true;
  }
  else if (bottomVal == LOW){
    if (prev_y < max_y){
      prev_y = prev_y + adder ;
    }
    else{
      prev_y = 0 ;
    }
    moved = true;
  }
  else if (topVal == LOW){
    if (prev_y > min_y){
      prev_y = prev_y - adder ;
    }
    else{
      prev_y = 56 ;
    }
    moved = true;
  }
  if (moved == true){
    display.clearDisplay();
    display.fillRect(prev_x, prev_y, adder, adder, WHITE);
    display.display();
    moved = false;
    delay(200);
  }
  

}
