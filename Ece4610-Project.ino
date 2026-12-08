int motorPin = 9;
int pushBtnPin = 2;
int ledPin = 13;
int btnState = 0; //off
int counter = 0;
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

  btnState = digitalRead(pushBtnPin);
  if (btnState == HIGH)
  {
    if (a >= 1.5)
    {
      counter++;
    }
    else
    {
      if (counter > 0)
      {
        counter--;
      }
    }
    if (counter >= 1000)
    {
      // Serial.println(counter);
      motorOn();
      if (counter >= 1500)
      {
        counter = 1500;
      }
    }
    else
    {
      // Serial.println(counter);
      motorOff();
    }
  }
  else
  {
    motorOff();
    counter = 0;
  }
}

void motorOn()
{
  // Serial.println("Motor on");
  digitalWrite(ledPin, HIGH);
  digitalWrite(motorPin, HIGH);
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