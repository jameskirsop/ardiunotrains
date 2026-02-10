#include "WiFiS3.h"
#include <MQTT.h>
#include "Grove_I2C_Motor_Driver.h"
#include "Wire.h"

// default I2C address is 0x0f
#define I2C_ADDRESS 0x0f

uint32_t dontReuse;
uint16_t ticker;

int8_t tadRamp;
bool tadFlip;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  // Wire.setClock(400000);
  Motor.begin(I2C_ADDRESS);
}

void loop() {

  if (millis()!=dontReuse) {
    dontReuse = millis();
    ticker = millis()%1000;

    if (ticker%10==0) {
      if (!tadFlip && tadRamp<100) {
        tadRamp++;
      } else {
        tadFlip = true;
      }

      if (tadFlip && tadRamp>-100) {
        tadRamp--;
      } else {
        tadFlip = false;
      }
    }
    // Serial.print("Tad thing: ") && Serial.println(tadRamp);
    Motor.speed(MOTOR1,tadRamp);
  }
}
