#include <LiquidCrystal.h>
#include <IRremote.h>
#include <EEPROM.h>
#define ECHO 3
#define TRIG 2
#define RED 8
#define BUTTON 12
#define PHOTORESISTOR A0
#define GREEN A4
#define RS 10
#define E 11
#define DB4 4
#define DB5 5
#define DB6 6
#define DB7 7
#define IRPin 9
#define BUZZER A2
//Ultrasonic Sensor
unsigned long start = millis();
volatile unsigned long interruptStart;
volatile unsigned long interruptEnd;
volatile bool flag = false;
//Distance in cm
double distance = 400.00;
//Distance in inches
double distanceIn = 157.48;
double dist;
//RED LED
unsigned long LEDStart = millis();
unsigned long rate = 500;
byte LEDState = LOW;
//Locking
bool locked = false;
unsigned long buttonStart = millis();
byte buttonState;
//LCD
LiquidCrystal lcd(RS, E, DB4, DB5, DB6, DB7);
//Remote
unsigned long remoteStart = millis();
byte remoteState;

void triggerFunction(){
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
}
void echoInterrupt(){
  if(digitalRead(ECHO) == HIGH){
    interruptStart = micros();
  } else {
    interruptEnd = micros();
    flag = true;
  }
}
double getDistanceInCm(){
  double newDistance = (interruptEnd - interruptStart)/58.0;
  newDistance = (0.6 * distance) + (0.4 * newDistance);
  distance = newDistance;
  return newDistance;
}
double getDistanceInInches(){
  double newDistance = (interruptEnd - interruptStart)/148.0;
  newDistance = (0.6 * distanceIn) + (0.4 * newDistance);
  distanceIn = newDistance;
  return newDistance;
}
void LCDdisplay(double d){
  int limit = 25;
  String msg = "Dist = " + (String)d;
  if(remoteState == 0) {
    msg += " cm";
  } else {
    msg += " in";
    limit = 9.84;
  }
  for (int i = msg.length(); i < 16; i++){
    msg += " ";
  }
  lcd.setCursor(0,0);
  lcd.print(msg);
  if (locked){
    lcd.setCursor(0,1);
    lcd.print("Locked!!        ");
    digitalWrite(BUZZER, LOW);
  } else {
    if (d < limit){
      lcd.setCursor(0,1);
      lcd.print("Warning!!       ");
      digitalWrite(BUZZER, HIGH);
  }
    else {
      lcd.setCursor(0,1);
      lcd.print("                ");
      digitalWrite(BUZZER, LOW);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ECHO, INPUT);
  pinMode(TRIG, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(ECHO), echoInterrupt, CHANGE);
  pinMode(RED, OUTPUT);
  pinMode(BUTTON, INPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  IrReceiver.begin(IRPin);
  remoteState = EEPROM.read(170);
  lcd.begin(16,2);
  lcd.setCursor(0,0);
  lcd.print("Initializing...");
  delay(5000);
  lcd.clear();
}

void loop() {
  unsigned long now = millis();
  if (!locked){
    int reading = analogRead(PHOTORESISTOR);
    int brightness = 255 - (reading/4);
    analogWrite(GREEN, brightness);
    if(now - start > 60){
      start += 60;
      triggerFunction();
    }
    if (now - LEDStart > rate){
      LEDStart += rate;
      LEDState = (LEDState == HIGH) ? LOW : HIGH;
      digitalWrite(RED, LEDState);
    }
    if(flag){
      flag = false;
      if(IrReceiver.decode()){
        int command = IrReceiver.decodedIRData.command;
        if (command == 25) {
          remoteState = 1;
        }
        if (command == 24){
          remoteState = 0;
        }
        EEPROM.write(170, remoteState);
        IrReceiver.resume();
      }
      if(remoteState == 0){
        dist = getDistanceInCm();
        rate = dist * 4;
        if (dist < 10.0) locked = true;
      } else {
        dist = getDistanceInInches();
        rate = dist * 10.16;
        if (dist < 3.94) locked = true;
      }
    }
  } else {
    digitalWrite(RED, HIGH);
    analogWrite(GREEN, 255);
    if(now - buttonStart > 50){
      byte newState = digitalRead(BUTTON);
      if(newState != buttonState){
        buttonStart = now;
        buttonState = newState;
        if(buttonState == LOW){
          locked = false;
        }
      }
    }
  }
  LCDdisplay(dist);
}
