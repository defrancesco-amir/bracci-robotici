#include <Servo.h> // add the servo libraries

Servo myservo1; // create servo object to control a servo
Servo myservo2;
Servo myservo3;
Servo myservo4;

int pos1 = 80, pos2 = 60, pos3 = 130, pos4 = 0; // initial value

const int right_X = A2; // define the right X pin to A2
const int right_Y = A5; // define the right Y pin to A5
const int right_key = 7; // define the right key pin to 7(that is Z value)

const int left_X = A3; //define the left X pin to A3
const int left_Y = A4; // define the left Y pin to A4
const int left_key = 8; // define the left key pin to 8(that is Z value)

int x1, y1, z1; // define the variable, used to save the joystick value.
int x2, y2, z2;

int s1, s2, s3, s4;

int jiyi1[20]; // define 4 arrays, separately used to save the angle of four servos
int jiyi2[20];
int jiyi3[20];
int jiyi4[20];

int i = 0; // for loop
int j = 0; // save the last value of i

void setup()
{
  // boot posture
  myservo1.write(pos1); // turn servo 1 to 90 degrees
  delay(1000);
  myservo2.write(pos2); // turn servo 2 to 90 degrees
  myservo3.write(pos3); // turn servo 3 to 120 degrees
  myservo4.write(pos4); // turn servo 4 to 35 degrees
  delay(1500);

  pinMode(right_key, INPUT); // set the right/left key to INPUT
  pinMode(left_key, INPUT);

  Serial.begin(9600); // set the baud rate to 9600
}

void loop()
{
  myservo1.attach(A1); // set the control pin of servo 1 to A1
  myservo2.attach(A0); // set the control pin of servo 2 to A0
  myservo3.attach(6);  // set the control pin of servo 3 to D6
  myservo4.attach(9);  // set the control pin of servo 4 to D9

  x1 = analogRead(right_X); // read the right X value
  y1 = analogRead(right_Y); // read the right Y value
  z1 = digitalRead(right_key); // read the right Z value

  x2 = analogRead(left_X); // read the left X value
  y2 = analogRead(left_Y); // read the left Y value
  z2 = digitalRead(left_key); // read the left Z value

  delay(5);

  if (z1 == 1) // if the joystick right key is pressed
  {
    delay(10);

    if (z1 == 1)
    {
      s1 = myservo1.read();
      delay(100);
      Serial.println(s1);

      s2 = myservo2.read();
      delay(100);
      Serial.println(s2);

      s3 = myservo3.read();
      delay(100);
      Serial.println(s3);

      s4 = myservo4.read();
      delay(100);
      Serial.println(s4);

      jiyi1[i] = s1;
      jiyi2[i] = s2;
      jiyi3[i] = s3;
      jiyi4[i] = s4;

      i++;
      j = i;

      delay(100);
      Serial.println(i);
    }
  }

  if (z2 == 1)
  {
    delay(10);

    if (z2 == 1)
    {
      pos1 = myservo1.read();
      pos2 = myservo2.read();
      pos3 = myservo3.read();
      pos4 = myservo4.read();

      while (z2 == 1)
      {
        for (int k = 1; k < j; k++)
        {
          if (pos1 < jiyi1[k])
          {
            while (pos1 < jiyi1[k])
            {
              myservo1.write(pos1);
              delay(5);
              pos1++;
              Serial.println(pos1);
            }
          }
          else
          {
            while (pos1 > jiyi1[k])
            {
              myservo1.write(pos1);
              delay(5);
              pos1--;
              Serial.println(pos1);
            }
          }

          if (pos2 < jiyi2[k])
          {
            while (pos2 < jiyi2[k])
            {
              myservo2.write(pos2);
              delay(5);
              pos2++;
            }
          }
          else
          {
            while (pos2 > jiyi2[k])
            {
              myservo2.write(pos2);
              delay(5);
              pos2--;
            }
          }

          if (pos3 < jiyi3[k])
          {
            while (pos3 < jiyi3[k])
            {
              myservo3.write(pos3);
              delay(5);
              pos3++;
              Serial.println(pos1);
            }
          }
          else
          {
            while (pos3 > jiyi3[k])
            {
              myservo3.write(pos3);
              delay(5);
              pos3--;
              Serial.println(pos1);
            }
          }

          if (pos4 < jiyi4[k])
          {
            while (pos4 < jiyi4[k])
            {
              myservo4.write(pos4);
              delay(5);
              pos4++;
              Serial.println(pos1);
            }
          }
          else
          {
            while (pos4 > jiyi4[k])
            {
              myservo4.write(pos4);
              delay(5);
              pos4--;
              Serial.println(pos1);
            }
          }
        }

        z1 = digitalRead(right_key);

        if (z1 == 1)
        {
          delay(10);

          if (z1 == 1)
          {
            pos1 = jiyi1[(j - 1)];
            pos2 = jiyi2[(j - 1)];
            pos3 = jiyi3[(j - 1)];
            pos4 = jiyi4[(j - 1)];

            i = 0;
            z2 = 0;

            break;
          }
        }
      }
    }
  }

  // claw
  zhuazi();

  // turn
  zhuandong();

  // upper arm
  xiaobi();

  // lower arm
  dabi();
}

// claw
void zhuazi()
{
  if (x2 < 50)
  {
    pos4 = pos4 - 2;
    myservo4.write(pos4);
    delay(5);

    if (pos4 < 2)
    {
      pos4 = 2;
    }
  }

  if (x2 > 1000)
  {
    pos4 = pos4 + 8;
    myservo4.write(pos4);
    delay(5);

    if (pos4 > 90)
    {
      pos4 = 90;
    }
  }
}

// turn
void zhuandong()
{
  if (x1 < 50)
  {
    pos1 = pos1 - 1;
    myservo1.write(pos1);
    delay(5);

    if (pos1 < 1)
    {
      pos1 = 1;
    }
  }

  if (x1 > 1000)
  {
    pos1 = pos1 + 1;
    myservo1.write(pos1);
    delay(5);

    if (pos1 > 180)
    {
      pos1 = 180;
    }
  }
}

// upper arm
void xiaobi()
{
  if (y1 > 1000)
  {
    pos2 = pos2 - 1;
    myservo2.write(pos2);
    delay(5);

    if (pos2 < 0)
    {
      pos2 = 0;
    }
  }

  if (y1 < 50)
  {
    pos2 = pos2 + 1;
    myservo2.write(pos2);
    delay(5);

    if (pos2 > 180)
    {
      pos2 = 180;
    }
  }
}

// lower arm
void dabi()
{
  if (y2 > 1000)
  {
    pos3 = pos3 - 1;
    myservo3.write(pos3);
    delay(5);

    if (pos3 < 35)
    {
      pos3 = 35;
    }
  }

  if (y2 < 50)
  {
    pos3 = pos3 + 1;
    myservo3.write(pos3);
    delay(5);

    if (pos3 > 180)
    {
      pos3 = 180;
    }
  }
}