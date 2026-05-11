// libraries -->
#include <Servo.h>
#include "U8glib.h"
#include <Arduino.h>
#include <math.h>

// object declaration -->
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);
Servo myservo;

// variables -->
int servoPin = 11;
int trigPin = 9;
int echoPin = 10;
float duration, distance;
float array[5];
int  final_x;
int  final_y;
int pos = 0;
float total = 0;
float x;
float y;
float filterdistance = 0.0;
int maxDistance = 100;

void setup() {
  //pins -->
  myservo.attach(servoPin);
  Serial.begin(9600);
  pinMode(7, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
// writes out everything whilst moving the servo left <--
  for (pos = 0; pos <= 180; pos += 1) {
  // gets distance
  float newvalue = getDistance();

  // circular buffer array
  for (int i = 4; i > 0; i--) {
  array[i] = array[i - 1];
}
array[0] = newvalue;

// calculates the average distance to smoothen the data
for (int i = 0; i < 5; i++) {
  total += array[i];
}
 filterdistance = total / 5.0;
total = 0;

    // moves servo 1 dgree
    myservo.write(pos);


    // takes the points given from xyFinder and then use the coordinates of the center bottom of the screen to display the objects position correctly 
    xyFinder(pos, filterdistance, x, y);
     final_x = 64 - x * (64.0 / 100);
    final_y = 63 - y * (63.0 / 100);
    drawPoint(final_x, final_y, filterdistance);

  // determines when the light should be turned on and off. 
    if (filterdistance < 100) {
    digitalWrite(7, HIGH);
    delay(100);
    digitalWrite(7, LOW);
    }
    // prints out filter and non filterd data 
    Serial.print(filterdistance);
    Serial.print(",");
    Serial.println(getDistance());
  }

// Writes out everything whilst moving  servo to the right -->
  for (pos = 180; pos >= 0; pos -= 1) {
 float newvalue = getDistance();

 // circular buffer array
for (int i = 4; i > 0; i--) {
  array[i] = array[i - 1];
}
array[0] = newvalue;

// calculates the average distance to smoothen the data. Filter
for (int i = 0; i < 5; i++) {
  total += array[i];
}
 filterdistance = total / 5.0;
total = 0;

  // moves servo 1 degree
  myservo.write(pos);

  // takes the points given from xyFinder and then use the coordinates of the center bottom of the screen to display the objects position correctly 
    xyFinder(pos, filterdistance, x, y);
    final_x = 64 - x * (64.0 / maxDistance);
     final_y = 63 - y * (63.0 / maxDistance);
    drawPoint(final_x, final_y, filterdistance);

    // determines when the light should be turned on and off.
    if (filterdistance < maxDistance) {
      digitalWrite(7, HIGH);
      delay(100);
      digitalWrite(7, LOW);
    }
    // shows filterd and none filterd
     Serial.print(filterdistance);
      Serial.print(",");
    Serial.println(getDistance());
  }

}

// Functions -->

// Draws a point on oled screen with the calcualted points froom XYfinder. Also displays the distance to the object.
void drawPoint(int x, int y, int dist) {

  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_6x10);
    u8g.drawDisc(x, y, 2);
    u8g.setPrintPos(10, 20);
    u8g.print(dist);

  } while (u8g.nextPage());
}

// Enables the ultrasound sensor by shooting and then calculate the distance with the time between shooting and receiving.
float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = (duration * .0343) / 2;
  return distance;
}

// Calculates the position of the object to be used on the oled display.
void xyFinder(float vinkelGrad, float dist, float &x, float &y) {
  float vinkelRad = vinkelGrad * PI / 180.0;
  x = dist * cos(vinkelRad);
  y = dist * sin(vinkelRad);
}










