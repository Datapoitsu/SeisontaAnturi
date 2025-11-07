#include <Wire.h>
#include <SparkFun_MMA8452Q.h>
MMA8452Q accel;

int data[2];
unsigned long myTime;
bool sitting = false;
int continiousSitting;

int maxSitTime = 60 * 10;

int ledPin = 4;
int speakerPin = 5;

void setup() {
  Serial.begin(9600);
  Serial.println("Test");
  accel.init();

  //Pin modes.
  pinMode(ledPin, OUTPUT);
  pinMode(speakerPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin,sitting);
  if (continiousSitting >= maxSitTime)
  {
    tone(speakerPin,500);
  }
  else
  {
    noTone(speakerPin);
  }
  if(accel.available())
  {
    accel.read();
    //printCalculatedAccels();
    printOrientation();
    Serial.println();
    printDuration();
    myTime = millis();
    delay(500); 
  }
  else
  {
    Serial.println("Accel not available");
  }
}

void printDuration()
{
  Serial.print("You have stand for ");
  Serial.print(data[0]);
  Serial.println(" seconds");
  Serial.print("You have sat for ");
  Serial.print(data[1]);
  Serial.println(" seconds");
  Serial.print("Program run time: ");
  Serial.print(myTime / 1000);
  Serial.println(" seconds.");
}

void printAccels()
{
  Serial.print(accel.x, 3);
  Serial.print("\t");
  Serial.print(accel.y, 3);
  Serial.print("\t");
  Serial.print(accel.z, 3);
  Serial.print("\t");
}

void printCalculatedAccels()
{
  Serial.print(accel.cx, 3);
  Serial.print("\t");
  Serial.print(accel.cy, 3);
  Serial.print("\t");
  Serial.print(accel.cz, 3);
  Serial.print("\t");
}

void printOrientation()
{
  byte pl = accel.readPL();
  switch(pl)
  {
    case PORTRAIT_D:
      Serial.print("Down");
      data[0] += 1;
      sitting = false;
      continiousSitting = 0;
      break;
    case PORTRAIT_U:
    case LANDSCAPE_R:
    case LANDSCAPE_L:
    case LOCKOUT:
      Serial.print("Forward");
      data[1] += 1;
      if(sitting == true)
      {
        continiousSitting++;
      }
      sitting = true;
      break;
  }
}