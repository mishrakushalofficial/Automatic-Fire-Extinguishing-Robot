#include <Servo.h>
#include "Definitions.h"

Servo s1;
int extinguishCount = 0;

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  s1.attach(3);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  // Start with motors off
  stopCar();
  Serial.begin(9600);
  Serial.println("Fire Extinguishing Robot Started");
} 
void loop() {
  stopCar();
  analogWrite(PUMP_PIN, 0);
  Serial.println("Starting servo sweep for fire detection");

  // Sweep from 0 to 180 degrees
  for (int i = 0; i <= 180; i++) {
    s1.write(i);
    delay(5);
    sensor_value = digitalRead(SENSOR_PIN);
    if (i >= LEFT_START && i <= LEFT_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected on left, turning right");
        turnRight();
      }
    } else if (i >= CENTER_START && i <= CENTER_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected in center, moving forward");
        forward();
      }
    } else if (i >= RIGHT_START && i <= RIGHT_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected on right, turning left");
        turnLeft();
      }
    }
  }

  // Sweep from 180 to 0 degrees
  for (int i = 180; i >= 0; i--) {
    s1.write(i);
    delay(5);
    sensor_value = digitalRead(SENSOR_PIN);  // Fixed: update sensor value here
    if (i >= LEFT_START && i <= LEFT_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected on left, turning right");
        turnRight();
      }
    } else if (i >= CENTER_START && i <= CENTER_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected in center, moving forward");
        forward();
      }
    } else if (i >= RIGHT_START && i <= RIGHT_END) {
      if (sensor_value == 0) {
        Serial.println("Fire detected on right, turning left");
        turnLeft();
      }
    }
  }
}
// Function to move the car forward
void forward() {
  Serial.println("Moving forward towards fire");
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(400);
  stopCar();
  delay(1000);
  servo_sweep();
  stopCar();
} 
// Function to move the car backward 
void backward() { 
analogWrite(ENA, MOTOR_SPEED); 
analogWrite(ENB, MOTOR_SPEED); 
digitalWrite(IN1, LOW); 
digitalWrite(IN2, HIGH); 
digitalWrite(IN3, HIGH); 
digitalWrite(IN4, LOW); 
} 
// Function to turn left
void turnLeft() {
  Serial.println("Turning left towards fire");
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(750);
  stopCar();
  delay(2000);
  servo_sweep();
  stopCar();
} 
// Function to turn right
void turnRight() {
  Serial.println("Turning right towards fire");
  analogWrite(ENA, 255);
  analogWrite(ENB, 150);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(750);
  stopCar();
  delay(1000);
  servo_sweep();
  stopCar();
} 
// Function to stop the car 
void stopCar() { 
digitalWrite(IN1, LOW); 
digitalWrite(IN2, LOW); 
digitalWrite(IN3, LOW); 
digitalWrite(IN4, LOW); 
analogWrite(PUMP_PIN,0); 
} 
void servo_sweep() {
  extinguishCount++;
  Serial.print("Extinguishing fire, attempt: ");
  Serial.println(extinguishCount);
  if (extinguishCount > MAX_EXTINGUISH) {
    Serial.println("Maximum extinguish attempts reached. Stopping for safety.");
    stopCar();
    while (true) {
      // Halt the program
    }
  }
  analogWrite(PUMP_PIN, 150);
  for (int i = 60; i <= 120; i++) {
    s1.write(i);
    delay(20);
  }
  for (int i = 120; i >= 60; i--) {
    s1.write(i);
    delay(20);
  }
  analogWrite(PUMP_PIN, 0);
  Serial.println("Extinguishing complete");
} 
