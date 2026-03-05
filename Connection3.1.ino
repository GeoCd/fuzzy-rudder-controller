#include <LiquidCrystal.h>
#include <Stepper.h>

//Input Data
int data1, data2, data3,datarw1,datarw2;
int Confirmation1,Confirmation2;
//Output Data Array
char c[7];
//Motor Data
int Step=0;
int Vel=0;
int Angle_CurrentVal=0;
int Angle_LastVal=0;

//LCD Ports
const int rs = 13, en = 12, d4 = 7, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

//Motor Ports
int speed = 10;
Stepper myStepper(2048, 8, 10,9, 11);

void setup() {
  //Setup Functions
  pinMode(5,OUTPUT);
  pinMode(6,OUTPUT);
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  //Serial Config
  Serial.begin(9600);
  delay(2000);
  //LCD Config
  lcd.begin(16, 2);
  lcd.blink();
  //Motor Config
  myStepper.setSpeed(speed);
  
  //Startup Messages
  lcd.setCursor(0, 0);
  lcd.print("Setting");
  delay(500);
  lcd.setCursor(0, 1);
  lcd.print("Connection...");
  
  //MATLAB Startup Serial Confirmation
  Serial.println("1");
  delay(1000);

  lcd.clear();
}

void loop() {
  
  //Data Gathering Messages
  lcd.setCursor(0, 0);
  lcd.print("Obtaining Ship");
  lcd.setCursor(0, 1);
  lcd.print("Data...");
   
  //Data Gathering
  datarw1 = analogRead(A4);
  data1= map(datarw1, 0, 1023, 0, 1000);
  Vel=map(datarw1,0,1023,100,255);
  datarw2 = analogRead(A5);
  data2= map(datarw2, 0, 1023, -10, 10);
  Angle_CurrentVal=map(datarw2,0,1023,-128,128);

  //Motor Movement
  analogWrite(5,Vel);
  analogWrite(6,Vel);

  //Stepper Motor Movement
  Step=Angle_CurrentVal-Angle_LastVal;
  Angle_LastVal=Angle_CurrentVal;
  myStepper.step(Step);
    
  //Condition for Communication
  Confirmation1=digitalRead(A0);
  Serial.println(Confirmation1);
  delay(500); 
  Confirmation2=digitalRead(A1);   
  Serial.println(Confirmation2);
  
  for(int x=Confirmation2;0<x;x--){
     
  //ARDUINO Data Gathering Serial Confirmation
  while(Serial.read() <= 0);

  //LCD Cleaning
  lcd.clear();

  //Data Serial Transmit
  Serial.print(data1);
  Serial.print(" ");
  Serial.print(data2);

  //Output Gathering Messages
  lcd.setCursor(0, 0);
  lcd.print("Analizing");
  lcd.setCursor(0, 1);
  lcd.print("Data...");

  //ARDUINO Communication Confirmation
  while (Serial.read() <= 0);
  delay(500);
  
  //ARDUINO Output Serial Confirmation
  while (Serial.read() <= 0);
  delay(500);

  //Gathering Output 
  for(int x=0;x<7;x++){
  c[x] = Serial.read();
  }
  float Output = atof(c);
  
  //analogWrite(6, Output);

  if (0<Output && Output<=4){
    if(0<Output && Output<=2.5){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lvl Low");
      lcd.setCursor(0, 1);
      lcd.print("Position: ");
      lcd.print(Output);      
    }else if(2.5<Output && Output<=4){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lvl LowMed");
      lcd.setCursor(0, 1);
      lcd.print("Position: ");
      lcd.print(Output);
    }
  }else if(4<Output && Output<=8){
    if(4<Output && Output<=5){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lvl LowMed");
      lcd.setCursor(0, 1);
      lcd.print("Position: ");
      lcd.print(Output);      
    }else if(5<Output && Output<=7){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lvl Medium");
      lcd.setCursor(0, 1);
      lcd.print("Position: ");
      lcd.print(Output);
    }else if(7<Output && Output<=8){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lvl MedHigh");
      lcd.setCursor(0, 1);
      lcd.print("Position: ");
      lcd.print(Output);
    }    
  }else if(8<Output && Output<=10){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("CAUTION Lvl High");
    lcd.setCursor(0, 1);
    lcd.print("Position: ");
    lcd.print(Output);      
  }  
  delay(3000);

  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("                ");
  
  Confirmation2=digitalRead(A1);   
  Serial.println(Confirmation2);

  //ARDUINO Ending-Repeat Confirmation
  while(Serial.read() <= 0);
  
  }
}
