#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display (SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

unsigned long last_water = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  pinMode(4, INPUT);
  last_water = millis(); 
  if (!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){Serial.println("OLED not found"); while (true);}
}

void water(){

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,10);
  display.println("watering...");
  display.display();
  delay(1000);
  display.clearDisplay();
  display.display();
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long  current_time = millis();
  unsigned long  time_since_last_water{current_time - last_water};
  bool time_elapsed{};
  if((time_since_last_water) >= 10000){time_elapsed = 1;}
  delay(500); // this speeds up the simulation
  int pinval =analogRead(4);
  double percent = map(pinval, 0, 4095, 0, 100);

  if(percent<30 && time_elapsed){Serial.println("Plant needs water");
  water();
  last_water = current_time;
  } else {Serial.println("We're good");}
  
  }
