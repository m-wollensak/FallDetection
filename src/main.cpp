#include <stdint.h>
#include <Arduino.h>
#include <Wire.h>
#include "BMI270_driver.h"

void setup(void)
{
    uint8_t chipID_answer;
    Wire1.begin();
    Serial.begin(115200);
    while (!Serial);

    chipID_answer = readReg(BMI270_CHIP_ID);
    Serial.println(chipID_answer,HEX);

    bool check = 0;
    check = BMI270_INIT();
    if (check == 1)
    {
        Serial.println("INIT OK");
    }
    else
    {
        Serial.println("INIT FAILED");
    }


}


void loop() {}