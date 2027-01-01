#pragma once
#include <stdint.h>
#include <stddef.h>



uint8_t readReg(uint8_t reg);
uint8_t writeReg(uint8_t reg,uint8_t val );
bool BMI270_INIT();

extern const uint8_t bmi270_config_file[];
constexpr uint16_t BMI270_CONFIG_SIZE = 8192;
uint8_t writeBurst(uint8_t reg,const uint8_t* data,size_t len );

// 1. Bus / Check / Reset
constexpr uint8_t BMI270_I2C_SLAVE_ADDR  = 0x68; // SDO = GND (Wire1 on Nano 33 BLE Sense Rev2)
constexpr uint8_t BMI270_CHIP_ID         = 0x00; // R,  expect 0x24
constexpr uint8_t BMI270_CMD             = 0x7E; // W,  0xB6 = softreset (wait >= 2ms)
constexpr uint8_t  BMI270_SOFTRESET      = 0xB6;

// 2. Config Load (8 kB array, mandatory after POR/reset)
constexpr uint8_t BMI270_PWR_CONF        = 0x7C; // RW, write 0x00 (disable adv_power_save, wait >= 450us)
constexpr uint8_t BMI270_DIS_ADV_PS = 0b00000000; // disable adv_power_save mask, register PWR_CONF

constexpr uint8_t BMI270_INIT_CTRL       = 0x59; // RW, 0x00 = start load, 0x01 = finish load
constexpr uint8_t BMI270_START_LOAD      = 0b00000000; // start load, register INIT_CTRL
constexpr uint8_t BMI270_FINISH_LOAD     = 0b00000001; // finish load, register INIT_CTRL


constexpr uint8_t BMI270_INIT_ADDR_0     = 0x5B; // RW, chunk offset_bytes/2, bits 3..0
constexpr uint8_t BMI270_INIT_ADDR_1     = 0x5C; // RW, chunk offset_bytes/2, bits 11..4
constexpr uint8_t BMI270_INIT_DATA       = 0x5E; // RW, 8 kB burst write target
constexpr uint8_t BMI270_INTERNAL_STATUS = 0x21; // R, wait >= 20ms; bits 3...0: message (0x01 = init_ok)



// 3. Sensor Config (50 Hz, ±16g, ±2000 dps)
constexpr uint8_t BMI270_PWR_CTRL        = 0x7D; // RW
constexpr uint8_t BMI270_ACCEN_GYREN     = 0b00000110; // acc_en | gyr_en


constexpr uint8_t BMI270_ACC_CONF        = 0x40; // RW 
constexpr uint8_t BMI270_HPFILT_NORMBWP_50HZ = 0b10100111; // HP filter=1, norm bwp, ODR 50Hz


constexpr uint8_t BMI270_ACC_RANGE       = 0x41; // RW
constexpr uint8_t BMI270_16g       = 0b00000011; // +-16g


constexpr uint8_t BMI270_GYR_CONF        = 0x42; // RW
constexpr uint8_t BMI270_HPFILT_HPNOISE_NORMBWP_50Hz = 0b11100111; // HP filter=1, HP noise=1, norm bwp=0x02, ODR 50Hz=0x07
// GYR_RANGE 0x43 reset value is 0x00 (±2000 dps)


// 4. Data Read (burst read 12B from 0x0C)
constexpr uint8_t BMI270_STATUS          = 0x03; // R,  bit 7: drdy_acc, bit 6: drdy_gyr
constexpr uint8_t BMI270_DATA_8          = 0x0C; // R,  start of 12B block ACC(X,Y,Z) + GYR(X,Y,Z)
