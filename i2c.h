#include "stdint.h"

// -----------------------------------------------------------------------------------------------------
// Driver Functions to Configure and Interact with MPU 6050 using the I2C drivers made before
// -----------------------------------------------------------------------------------------------------
void MPU6050_Read_Temp(void);
void MPU_Write (uint8_t Address, uint8_t Reg, uint8_t Data);
void MPU_Read (uint8_t Address, uint8_t Reg, uint8_t *buffer, uint8_t size);
void MPU6050_Init (void);
void MPU6050_Read_Gyro(void);
void MPU6050_Read_Accel(void);
// -----------------------------------------------------------------------------------------------------





// -----------------------------------------------------------------------------------------------------
// Driver Functions to Configure and Interact with I2C External Display LCD using the I2C drivers 
// -----------------------------------------------------------------------------------------------------
void DISPLAY_WRITE_COMMAND(uint8_t Address, uint8_t cmd);
void DISPLAY_WRITE_COMMAND_INIT(uint8_t Address, uint8_t cmd);
void DISPLAY_WRITE_DATA(uint8_t Address, uint8_t data);
void lcd_init(void);
void lcd_send_string (char *str);
void lcd_clear (void);
void lcd_put_cur(int row, int col);
// -----------------------------------------------------------------------------------------------------


/*void LCD_EnablePulse(uint8_t data);
void LCD_Write4Bits(uint8_t data, uint8_t rs);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t column);
void LCD_WriteString(const char *str);
void LCD_Test(void);*/
