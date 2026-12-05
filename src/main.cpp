#include <Arduino.h>
#include <Servo.h>
#include <LiquidCrystal.h>

// put function declarations here:
Servo myServo;
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
int difficulty1;
int difficulty2;
int servoPin = 5;
int servoangle1 = 60;
int servoangle2 = 90;
int hbuttonpin = 2;
int hbuttoncount = 0;
int hbuttonlastsate = HIGH;
int hbuttonstatenow;
unsigned long millisantes = 0;
int beforehbuttoncount = 0;
bool servomoving = false;
int servowait = random(difficulty1, difficulty2);
int time = 0;
int sbuttonpin = 4;
int sbuttoncount = 0;
int sbuttonlastsate = HIGH;
int sbuttonstatenow;
unsigned long millisantes2 = 0;
int beforesbuttoncount = 0;
unsigned long millisstart;

void gamestartup() {
  lcd.clear();
 lcd.setCursor(0, 0);
lcd.print("Fight the Servo!");
lcd.setCursor(1, 1);
lcd.print("Press to start");

while(digitalRead(hbuttonpin) == HIGH) {

}
lcd.clear();
delay(500);

while(digitalRead(hbuttonpin) == HIGH && digitalRead(sbuttonpin) == HIGH) {
lcd.setCursor(0, 0);
lcd.print("Difficulty:");
lcd.setCursor(0, 1);
lcd.print("H: Hard S: Easy");
}

  if(digitalRead(sbuttonpin) == LOW) {//if sbuttonpin is pressed, the difficulty will be set to easy, and after .5 seconds, the game will start
    lcd.clear();
    lcd.setCursor(0, 0);  
     lcd.print("Easy");

difficulty1 = 250;//change the actual range of speed of the servo, minimum speed of the servo
difficulty2 = 351;//change the actual range of speed of the servo, maximum speed of the servo
     servowait = random(difficulty1, difficulty2);//change the servowait to the selected difficulty
   }

if(digitalRead(hbuttonpin) == LOW) {//if hbuttonpin is pressed, the difficulty will be set to hard, and after .5 seconds, the game will start
  lcd.clear();
  lcd.setCursor(0, 0);
    lcd.print("Hard");

    difficulty1 = 100;//change the actual range of speed of the servo, minimum speed of the servo
difficulty2 = 251;//change the actual range of speed of the servo, maximum speed of the servo
     servowait = random(difficulty1, difficulty2);//change the servowait to the selected difficulty
   }

      delay(1000);//we wait .5 seconds to avoid false touches before the game starts, and to give the user time to see the difficulty they selected
     lcd.clear();//we clear the lcd to avoid previous text being displayed on the lcd
     
lcd.print("Fight the Servo!");
lcd.setCursor(1, 1);
lcd.print("Press to start");


while(digitalRead(hbuttonpin) == HIGH) {

}
lcd.clear();
delay(500);
Serial.println("Game started!");
 millisstart = millis();
 sbuttoncount = 0;
 sbuttonlastsate = HIGH;
 beforesbuttoncount = 0;
 hbuttonlastsate = HIGH;
 hbuttoncount = 0;
 beforehbuttoncount = 0;
 myServo.write(servoangle2);
 servomoving = false;
servowait = random(difficulty1,difficulty2);
time = 0;
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  myServo.attach(servoPin);
  pinMode(hbuttonpin, INPUT);
  pinMode(sbuttonpin, INPUT);
  myServo.write(servoangle2);
lcd.begin(16, 2);

gamestartup();
}

void hbuttoncount1() {
  if(hbuttonlastsate == HIGH && hbuttonstatenow == LOW) {
  hbuttoncount++;
  Serial.println(hbuttoncount);
}
}
void sbuttoncount1() {
  if(sbuttonlastsate == HIGH && sbuttonstatenow == LOW) {
  sbuttoncount++;
  Serial.println(sbuttoncount);
}
}

void loop() {
  // put your main code here, to run repeatedly:
  time = (millis() - millisstart )/1000;
  lcd.setCursor(0, 0);
  lcd.print("human:");
  lcd.print(hbuttoncount);
  lcd.setCursor(0, 1);
  lcd.print("servo:");
  lcd.print(sbuttoncount);
  lcd.setCursor(9,0);
  lcd.print("time:");
  lcd.print(time);


  hbuttonstatenow = digitalRead(hbuttonpin);
  hbuttoncount1();

  hbuttonlastsate = hbuttonstatenow;

  sbuttonstatenow = digitalRead(sbuttonpin);
  sbuttoncount1();

  sbuttonlastsate = sbuttonstatenow;
  
  if(time >= 30) {
     lcd.clear();
     delay(500);
    while(digitalRead(hbuttonpin) == HIGH) {
   
    lcd.setCursor(0, 0);
    lcd.print("Game Over!");
    lcd.setCursor(0, 1);
    if(hbuttoncount > sbuttoncount) {
      lcd.print("You win!");
    }
    if(hbuttoncount < sbuttoncount) {
      lcd.print("You lose!");
    }
    if(hbuttoncount == sbuttoncount) {
      lcd.print("Draw!");
    }
  }
  delay(1000);
    lcd.clear();
    gamestartup();
  }

  if(servomoving == false && millis() - millisantes >= servowait) {
    myServo.write(servoangle1);
   millisantes = millis();
   servomoving = true;
   servowait = random(difficulty1, difficulty2);
  }
if(servomoving == true && millis() - millisantes >= servowait) {
  myServo.write(servoangle2);
  servomoving = false;
  servowait = random(difficulty1, difficulty2);
  millisantes = millis();
}
}