#include <stdint.h>
#include <Arduino.h>
#include <Wire.h>
#include "BMI270_driver.h"

uint8_t readReg(uint8_t reg)
{
    uint8_t val = 0;

    Wire1.beginTransmission(BMI270_I2C_SLAVE_ADDR);
    Wire1.write(reg);
    Wire1.endTransmission(false);
    Wire1.requestFrom(BMI270_I2C_SLAVE_ADDR,1);
    if (Wire1.available()>= 1) 
    {
    val = Wire1.read();
    }
    return val;


}


uint8_t writeReg(uint8_t reg,uint8_t val )
{

    Wire1.beginTransmission(BMI270_I2C_SLAVE_ADDR);
    Wire1.write(reg);
    Wire1.write(val);
    return Wire1.endTransmission();
}


uint8_t writeBurst(uint8_t reg,const uint8_t* data,size_t len )
{

    Wire1.beginTransmission(BMI270_I2C_SLAVE_ADDR);
    Wire1.write(reg);
    Wire1.write(data,len);
    return Wire1.endTransmission();
}






bool BMI270_INIT()
{

    uint8_t chipID_answer;
    chipID_answer = readReg(BMI270_CHIP_ID);
    if (chipID_answer != 0x24) return false;

    uint8_t check = 0;
    check = writeReg(BMI270_CMD,BMI270_SOFTRESET);
    if (check != 0) return false;
    delay(3);

    check = writeReg(BMI270_PWR_CONF,BMI270_DIS_ADV_PS);
    if (check != 0) return false;
    delayMicroseconds(500);

    check = writeReg(BMI270_INIT_CTRL,BMI270_START_LOAD);
    if (check != 0) return false;


    constexpr uint8_t chunk = 32;

    for (uint16_t index=0; index < BMI270_CONFIG_SIZE; index += chunk)
    {
        uint16_t offset = index/2;

        check = writeReg(BMI270_INIT_ADDR_0, offset & 0x0F);
        if (check != 0) return false;    
        check = writeReg(BMI270_INIT_ADDR_1, offset >> 4);
        if (check != 0) return false; 

        check = writeBurst(BMI270_INIT_DATA,&bmi270_config_file[index],chunk);  
        if (check != 0) return false;  
    }

    check = writeReg(BMI270_INIT_CTRL,BMI270_FINISH_LOAD);
    if (check != 0) return false;

    delay(25);

    uint8_t status = readReg(BMI270_INTERNAL_STATUS);
    if ((status & 0x0F) != 1) return false;
    

    return true;

}


bool readBurst(uint8_t reg, uint8_t* data, size_t len)
{
    Wire1.beginTransmission(BMI270_I2C_SLAVE_ADDR);
    Wire1.write(reg);
    if (Wire1.endTransmission(false) != 0) return false;

    if (Wire1.requestFrom(BMI270_I2C_SLAVE_ADDR, len) != len) return false;
    for (size_t i = 0; i < len; i++)
    {
        data[i] = Wire1.read();
    }
    return true;
}


bool BMI270_START_ACC()
{
    if (writeReg(BMI270_ACC_CONF, BMI270_HPFILT_NORMBWP_50HZ) != 0) return false;
    if (writeReg(BMI270_ACC_RANGE, BMI270_16g) != 0) return false;
    if (writeReg(BMI270_INT1_IO_CTRL, BMI270_INT1_OUT_HIGH) != 0) return false;
    if (writeReg(BMI270_INT_MAP_DATA, BMI270_DRDY_INT1) != 0) return false;
    if (writeReg(BMI270_PWR_CTRL, BMI270_ACCEN) != 0) return false;
    delay(2);

    // read back, a wrong range would give wrong g values without any error
    if (readReg(BMI270_ACC_CONF) != BMI270_HPFILT_NORMBWP_50HZ) return false;
    if (readReg(BMI270_ACC_RANGE) != BMI270_16g) return false;
    return readReg(BMI270_PWR_CTRL) == BMI270_ACCEN;
}


bool BMI270_READ_ACC(AccSample& sample)
{
    // one burst, so that all bytes belong to the same sample
    uint8_t d[6];
    if (!readBurst(BMI270_DATA_8, d, sizeof(d))) return false;

    sample.x = (int16_t)(d[0] | (d[1] << 8));
    sample.y = (int16_t)(d[2] | (d[3] << 8));
    sample.z = (int16_t)(d[4] | (d[5] << 8));
    return true;
}
