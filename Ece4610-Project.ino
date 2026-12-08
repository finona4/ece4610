int motorPin = 9;
int pushBtnPin = 2;
int ledPin = 13;
int btnState = 0; //off
int counter = 0;
bool flexDetected = false;
int flexCounter = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(motorPin, OUTPUT);
  pinMode(pushBtnPin, INPUT);
  pinMode(ledPin, OUTPUT);
}
float a, b;
void loop() {
  // put your main code here, to run repeatedly:
  // buttonMotor();
  signalMotor();
}

void buttonMotor()
{
  btnState = digitalRead(pushBtnPin);
  if (btnState == LOW)
  {
    motorOn();
  }
  else
  {
    motorOff();
  }
}

void signalMotor()
{
  float x = analogRead(A0);
  float y = analogRead(A1);
  a = (x*5)/1023;
  b = (y*5)/1023;
  Serial.print(a);
  Serial.print(',');
  Serial.print(b);
  Serial.println();
  counter++;
  btnState = digitalRead(pushBtnPin);
  if (btnState == HIGH)
  {
    if (a >= 2.2 || a <= 2.15)
    {
      flexDetected = true;
      flexCounter++;
    }
    else if (a > 2.15 && a < 2.2)
    {
    //   if (counter > 0)
    //   {
    //     counter--;
    //   }
    }
    if (counter >= 3000)
    {
      // Serial.println(counter);
      if (flexDetected && flexCounter >= 10)
      {
        motorOn();
      }
      flexDetected = false;
      flexCounter = 0;
      counter = 0;
      // if (counter >= 1500)
      // {
      //   counter = 1500;
      // }
    }
    else
    {
      // Serial.println(counter);
      motorOff();
    }
  }
  else
  {
    // flexCounter = 0;
    // flexDetected = false;
    // counter = 0;
    motorOff();
  }
}

void motorOn()
{
  // Serial.println("Motor on");
  digitalWrite(ledPin, HIGH);
  digitalWrite(motorPin, HIGH);
  delay(5000);
}

void motorOff()
{
  // Serial.println("Motor off");
  digitalWrite(ledPin, LOW);
  digitalWrite(motorPin, LOW);
}

void motorOnThenOff()
{
  int onTime = 2500;
  int offTime = 1000;
  digitalWrite(motorPin, HIGH);
  digitalWrite(ledPin, HIGH);
  delay(onTime);
  digitalWrite(motorPin, LOW);
  digitalWrite(ledPin, LOW);
  delay(offTime);
}