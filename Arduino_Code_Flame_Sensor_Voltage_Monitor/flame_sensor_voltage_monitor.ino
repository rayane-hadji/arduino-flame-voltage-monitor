#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int Led_R = 4;
const int Led_G = 3;
const int Led_B = 2;
const int Flame_Pin = A0;
float variable = 0;
float V;

void setup() {
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);

  
  pinMode(Led_R, OUTPUT);
  pinMode(Led_G, OUTPUT);
  pinMode(Led_B, OUTPUT);
}

void loop() {
  variable = analogRead(Flame_Pin);
  
  V = (variable * 5.0) / 1023.0; 

  Serial.print("variable input = ");
  Serial.println(variable);
  Serial.print("la tension = ");
  Serial.println(V, 2);

  lcd.clear(); 
  lcd.setCursor(0, 0);
  lcd.print("la tension = ");
  lcd.print(V, 2); 

  if (V > 3.5) {
    digitalWrite(Led_B, HIGH);
    digitalWrite(Led_R, LOW);
    digitalWrite(Led_G, LOW);
    lcd.setCursor(0, 1);
    lcd.print("V > 3.3V ");
  } 
  else if (V >= 1.5) {
    digitalWrite(Led_B, LOW);
    digitalWrite(Led_R, LOW);
    digitalWrite(Led_G, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("1.8V<=V<=3.3V");
  } 
  else {
    digitalWrite(Led_B, LOW);
    digitalWrite(Led_R, HIGH);
    digitalWrite(Led_G, LOW);
    lcd.setCursor(0, 1);
    lcd.print("V < 1.8V ");
  }

  delay(500); 
}
