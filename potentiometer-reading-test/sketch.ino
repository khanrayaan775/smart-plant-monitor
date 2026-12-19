void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  pinMode(4, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  delay(500); // this speeds up the simulation
  int pinval =analogRead(4);
  double percent = map(pinval, 0, 4095, 0, 100);

  if(percent<30){Serial.println("Plant needs water");} else {Serial.println("We're good");}
}
