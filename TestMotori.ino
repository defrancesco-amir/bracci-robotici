#include <Servo.h>
Servo asseVerticale; // pin A1
Servo right; //pin A0
Servo left; //pin 6
Servo claw;

void setup()
{
Serial.begin(9600);
delay(1000);
}

void loop()
{
asseVerticale.attach(A1); // Change pin to adjust one by one
right.attach(A0); // motore lato destro
left.attach(6); // motore lato sinistro
claw.attach(9);


for(int pos = 0;pos<180; pos++)
{
claw.write(pos);
delay(5); // delay 5ms(used to adjust the servo speed)
}


for(int pos = 0;pos<180; pos++)
{
asseVerticale.write(pos);
delay(5); // delay 5ms(used to adjust the servo speed)
}

for(int pos = 0;pos<180; pos++)
{
right.write(pos);
delay(5); // delay 5ms(used to adjust the servo speed)
}

for(int pos = -90;pos<360; pos++)
{
left.write(pos);
delay(5); // delay 5ms(used to adjust the servo speed)
}


//Ritorno al punto di partenza
delay(1000);
asseVerticale.write(0); //Angle
right.write(0); //Angle
left.write(0); //Angle

delay(1000);
}