#include "i2c_functions.h"
#include <stdio.h>
#include "max30100.h"
#include "usart_functions.h"

// MAX30100 I2C address (7-bit address left-shifted)
#define MAX30100_I2C_WRITE  0xAE  // 0x57 << 1 (Write)
#define MAX30100_I2C_READ   0xAF  // 0x57 << 1 | 1 (Read)

// MAX30100 Register Addresses
#define MAX30100_INT_STATUS      0x00
#define MAX30100_MODE_CONFIG     0x06
#define MAX30100_SPO2_CONFIG     0x07
#define MAX30100_LED_CONFIG      0x09
#define MAX30100_FIFO_WR_PTR     0x02
#define MAX30100_FIFO_RD_PTR     0x04
#define MAX30100_OVR_FLOW_PTR		 0x03
#define MAX30100_FIFO_DATA       0x05

void MAX30100_Init() {
    I2C_Start();
    I2C_Address(MAX30100_I2C_WRITE);
    I2C_Write(MAX30100_MODE_CONFIG);   // Write to mode config
    I2C_Write(0x03);                   // Enable SpO2 mode (0x03 = HR + SpO2)
    I2C_Stop();

    Delay_ms(10);

    I2C_Start();
    I2C_Address(MAX30100_I2C_WRITE);
    I2C_Write(MAX30100_SPO2_CONFIG);   // Write to SpO2 config
    I2C_Write(0x47);                   // SPO2 settings: 100Hz sample rate, 1600us pulse width
		//I2C_Write(0x47); // 16-bit res, 100hz sample rate, pulse rate 1.6ms
    I2C_Stop();

    Delay_ms(10);
		

    I2C_Start();
    I2C_Address(MAX30100_I2C_WRITE);
    I2C_Write(MAX30100_LED_CONFIG);    // LED current settings
    I2C_Write(0x24);                   // IR = 25.4mA, RED = 25.4mA
    I2C_Stop();
}

void MAX30100_ReadFIFO(uint16_t *ir, uint16_t *red, uint8_t *fifo_data) {
    I2C_Start();                                      // Generate START
    I2C_Address(MAX30100_I2C_WRITE);                  // Send WRITE address
    I2C_Write(MAX30100_FIFO_DATA);                    // Write register pointer (0x05)

    I2C_Start();                                      // Repeated START
    I2C_Address(MAX30100_I2C_READ);                   // Send READ address
    I2C_Read(fifo_data, 4);             										// Read 4 bytes (IR & RED)
    // STOP is handled inside I2C_Read

    *ir  = ((uint16_t)fifo_data[0] << 8) | fifo_data[1];
    *red = ((uint16_t)fifo_data[2] << 8) | fifo_data[3];
}