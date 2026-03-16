#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
boolean open = false;
boolean key = false;
boolean smell = false;
boolean length = false;
boolean blue = false;
boolean aut = false;
LiquidCrystal_I2C lcd(0x27, 16, 2); 

String pad;
const byte numRows = 4;
const byte numCols = 4;
char keypressed;

char keymap[numRows][numCols] =
{
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[numRows] = {4,5,6,7};
byte colPins[numCols] = {8,9,10,11};
Keypad myKeypad = Keypad(makeKeymap(keymap), rowPins, colPins, numRows, numCols); 
int thermistor=A0;
int vo;
float r1=10000;
float logr2,r2,T,Tc,Tf;
float c1=1.009249522e-03,c2=2.378405444e-04,c3=2.019202697e-07;
const int gas=A1;
const int trig=A2;
const int echo=A3;
const int in1=2;
const int in2=3;
const int in3=12;
const int in4=13;

void setup() {
  
  Serial.begin(9600);
  pinMode(gas,INPUT);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Made by the Boss");
  lcd.setCursor(2,1);
  lcd.print("Sampreeth CH");
  delay(5000);
  lcd.clear();
  // put your setup code here, to run once:

}

void loop() {
  
  readKeypad();
  lcd.clear();
  if(open==false)
  {
    password();
  }
  if(open==true)
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Enter choice:");
    if(keypressed=='1')
    { 
      key=true;
      smell=false;
      length=false;
      blue=false;
      aut=false;
    }
    if(key==true)
    {
      lcd.clear();
      temperature();
    }
    
    if(keypressed=='2')
    {
      smell=true;
      key=false;
      length=false;
      blue=false;
      aut=false;
    }
    if(smell==true)
    {
      lcd.clear();
      smoke();
    }

    if(keypressed=='3')
    {
      length=true;
      key=false;
      smell=false;
      blue=false;
      aut=false;
    }
    if(length==true)
    {
      lcd.clear();
      read();
    }
    if(keypressed=='4')
    {
      blue=true;
      key=false;
      smell=false;
      length=false;
      aut=false;
    }
    if(blue==true)
    {
      lcd.clear();
      bluetooth();
    }

    if(keypressed=='5')
    {
      aut=true;
      blue=false;
      key=false;
      smell=false;
      length=false;
    }
    if(aut==true)
    {
      lcd.clear();
      obstacle();
    }
    if(aut==false)
    {
      stop();
    }

    if(keypressed=='0')
    {
      key=false;
      smell=false;
      length=false;
      blue=false;
      aut=false;
    }
  }
  if(keypressed=='*')
  {
    lcd.clear();
    open=false;
    key=false;
    smell=false;
    length=false;
    blue=false;
    aut=false;
  }
  
}

void readKeypad() {
  keypressed = myKeypad.getKey(); 
}


void password()
{
  if (keypressed != '#') {
    String konv = String(keypressed);
    pad += konv;
  }
  lcd.setCursor(0,0);
  lcd.print("Password:");
  if (keypressed == '#') {
    if (pad == "14DB") {
      
      lcd.setCursor(0, 1);
      lcd.print("Access Granted");
      delay(5000);
      lcd.clear();
      open=true;
    } else {
      
      lcd.setCursor(0, 1);
      lcd.print("Access Denied");
      delay(5000);
    }
  } if (keypressed == '*') {
    pad = "";
    lcd.clear();
  }
  lcd.setCursor(9, 0);
  lcd.print(pad);
  delay(100);
  lcd.clear();
}

void temperature()
{
  vo=analogRead(thermistor);
  r2=r1*(1023.0/(float)vo-1.0);
  logr2=log(r2);
  T=(1.0/(c1+c2*logr2+c3*logr2*logr2*logr2));
  Tc=T-273.15;
  Tf=(Tc*9.0)/5.0+32.0;
  lcd.setCursor(0,0);
  lcd.print("Temperature=");
  lcd.setCursor(0,1);
  lcd.print(Tf);
  lcd.print("F ; ");
  lcd.print(Tc);
  lcd.print("C");
  delay(500);
  lcd.clear();
}

void smoke()
{
  int smoke=analogRead(gas);
  lcd.setCursor(0,0);
  lcd.print("Smoke Level=");
  lcd.setCursor(12,0);
  lcd.print(smoke);
  lcd.setCursor(0,1);
  lcd.print("Measured in PPM");
  delay(500);
}

void read()
{ int distance;
  long int duration,inches, cm,foot,m;
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  duration = pulseIn(echo,HIGH);
  distance=duration*0.034/2;
  inches = duration / 74 / 2;
  cm = duration / 29 / 2;
  m=cm/100;
  foot=inches/12;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Distance=");
  lcd.setCursor(0,1);
  lcd.print(foot);
  lcd.print("ft,");
  lcd.print(inches);
  lcd.print("in,");
  lcd.print(m);
  lcd.print("m,");
  lcd.print(cm);
  lcd.print("cm");
  delay(500);
}

void bluetooth()
{
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Smart Controlled");
  lcd.setCursor(1,1);
  lcd.print("Bluetooth Car");
  if(Serial.available())
  {
    char command=Serial.read();
    switch(command)
    {
      case 'F':
       forward();
       break;
      case 'B':
       backward();
       break;
      case 'L':
       left();
       break;
      case 'R':
       right();
       break;
      case 'S':
       stop();
       break;
      default:
       break;   
    }
  }
}

void obstacle()
{
  lcd.clear();
  lcd.setCursor(1,0);
  lcd.print("Smart Obstacle");
  lcd.setCursor(2,1);
  lcd.print("Avoiding Car");
  int dist=rd();
  forward();
  if(dist<20)
  {
    stop();
    delay(500);
    backward();
    delay(500);
    right();
    delay(1000);
  }
  else
  {
    int dist=rd();
    forward();
  }
}

int rd()
{ int distance;
  long int duration;
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  duration = pulseIn(echo,HIGH);
  distance=duration*0.034/2;
  return distance;
}

void forward()
{
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);
}
void backward()
{
  digitalWrite(in1,LOW);
  digitalWrite(in2,HIGH);
  digitalWrite(in3,LOW);
  digitalWrite(in4,HIGH);
}
void left()
{
  digitalWrite(in1,LOW);
  digitalWrite(in2,HIGH);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);
}
void right()
{
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,HIGH);
}
void stop()
{
  digitalWrite(in1,LOW);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,LOW);
}
