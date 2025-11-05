#include <ModbusRtu.h>

const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;

const int BTN1 = 3;
const int BTN2 = 4;

const int water_pin1 = A0;
const int water_pin2 = A1;

Modbus slave(1, Serial);
uint16_t au16data[2];

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_BUILTIN, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(BTN1, INPUT);
  pinMode(BTN2, INPUT);

  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);

  Serial.begin(9600);
  slave.begin(9600);

}

void loop() {

  //digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)

  au16data[0] = analogRead(water_pin1);
  au16data[1] = analogRead(water_pin2);
  slave.poll(au16data, 2);

  if(digitalRead(BTN1)==0) {
    digitalWrite(IN1,HIGH);
    digitalWrite(IN2,LOW);
    digitalWrite(IN3,LOW);
    digitalWrite(IN4,LOW);
    delay(500);
  } else if(digitalRead(BTN2)==0) {
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,LOW);
    digitalWrite(IN3,HIGH);
    digitalWrite(IN4,LOW);
    delay(500);
  } else {
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,LOW);
    digitalWrite(IN3,LOW);
    digitalWrite(IN4,LOW);
    delay(500);
  }

  //digitalWrite(LED_BUILTIN, LOW);
}
