#include <LiquidCrystal.h>
LiquidCrystal lcd(7,6,5,4,9,8);

const int trigPin=2;
const int echoPin=3;
const int greenLED=10;
const int yellowLED=11;
const int redLED=12;

long duration;
float distance;

void setup() {
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);

  pinMode(greenLED,OUTPUT);
  pinMode(yellowLED,OUTPUT);
  pinMode(redLED,OUTPUT);

  lcd.begin(16,2);

  lcd.print("SMART ROAD");
  lcd.setCursor(0,1);
  lcd.print("MONITOR");
  delay(2000);

  lcd.clear();
}

void loop() {
  digitalWrite(trigPin,LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin,HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin,LOW);

  duration=pulseIn(echoPin,HIGH);
  distance=duration*0.034/2;
  
  lcd.setCursor(0,0);
  lcd.print("D:");
  lcd.print(distance,1);
  lcd.print("cm  ");

  if(distance<=10){
    digitalWrite(greenLED,HIGH);
    digitalWrite(yellowLED,LOW);
    digitalWrite(redLED,LOW);

    lcd.setCursor(0,1);
    lcd.print("Road OK  ");

  }
  else if(distance<=20){
    digitalWrite(greenLED,LOW);
    digitalWrite(redLED,LOW);

    digitalWrite(yellowLED,HIGH);
    delay(300);
    digitalWrite(yellowLED,LOW);
    delay(300);

    lcd.setCursor(0,1);
    lcd.print("Uneven Road  ");
    
  }
  else{
    digitalWrite(greenLED,LOW);
    digitalWrite(redLED,LOW);

    digitalWrite(redLED,HIGH);
    delay(300);
    digitalWrite(redLED,LOW);
    delay(300);

    lcd.setCursor(0,1);
    lcd.print("DANGER");
  }
}
