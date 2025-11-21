// Including the Driver file which is written using bare metal programming for this assignment
// -----------------------------------------------------------------------------------------------------
#include "stdio.h"
#include "RccConfig.h"
#include "i2c_functions.h"
#include "lcd.h"
// -----------------------------------------------------------------------------------------------------


// -------------------------------------------------------------------------------------------------------------------
// Defining function Send a Command Code to Configure LCD using I2C Drivers made from scratch
// -------------------------------------------------------------------------------------------------------------------
void DISPLAY_WRITE_COMMAND(uint8_t Address, uint8_t cmd)
{	
	I2C_Start();                                                                  // Send the Start Codnition
	I2C_Address (Address);																												// Send the Address
	char data_u, data_l;
	uint8_t data_t[4];																														// Maaking the 32-bit command structure
	data_u = (cmd&0xf0);																													// Extracting upper 4-bits of cmd
	data_l = ((cmd<<4)&0xf0);																											// Extracting lower 4-bits of cmd
	data_t[0] = data_u|0x0C;  																										// en=1, rs=0
	data_t[1] = data_u|0x08;  																										// en=0, rs=0
	data_t[2] = data_l|0x0C;  																										// en=1, rs=0
	data_t[3] = data_l|0x08;  																										// en=0, rs=0
	I2C_WriteMulti((uint8_t *) data_t,4);																					// Writing the cmd to LCD using I2C
	I2C_Stop ();																																	// Genrating Stop Codnition
}
// -------------------------------------------------------------------------------------------------------------------





// -------------------------------------------------------------------------------------------------------------------
// Defining function Send a Character Data to Configure LCD using I2C Drivers made from scratch
// -------------------------------------------------------------------------------------------------------------------
void DISPLAY_WRITE_DATA(uint8_t Address, uint8_t data)
{	
	I2C_Start();                                                                  // Send the Start Codnition
	I2C_Address (Address);																												// Send the Address
	char data_u, data_l;
	uint8_t data_t[4];																														// Maaking the 32-bit data structure
	data_u = (data&0xf0);																													// Extracting upper 4-bits of data
	data_l = ((data<<4)&0xf0);																										// Extracting lower 4-bits of data
	data_t[0] = data_u|0x0D;  																										// en=1, rs=1
	data_t[1] = data_u|0x09;  																										// en=0, rs=1
	data_t[2] = data_l|0x0D;  																										// en=1, rs=1
	data_t[3] = data_l|0x09;  																										// en=0, rs=1
	I2C_WriteMulti((uint8_t *) data_t,4);																					// Writing the cmd to LCD using I2C
	I2C_Stop ();																																	// Genrating Stop Codnition
}
// -------------------------------------------------------------------------------------------------------------------




// -------------------------------------------------------------------------------------------------------------------
// Defining function to initialize the LCD using I2C Drivers made from scratch
// -------------------------------------------------------------------------------------------------------------------
void lcd_init(void)
{
	Delay_ms(50);  
	DISPLAY_WRITE_COMMAND (0x4E,0x30);												// Reset Condition 
	Delay_ms(5);  
	DISPLAY_WRITE_COMMAND (0x4E,0x30);												// Reset Condition 
	Delay_ms(1);  
	DISPLAY_WRITE_COMMAND (0x4E,0x30);												// Reset Condition 
	Delay_ms(10);
	DISPLAY_WRITE_COMMAND (0x4E,0x20); 												// Select 4 - bit mode (P4 - P7)
	Delay_ms(10);
	DISPLAY_WRITE_COMMAND (0x4E,0x28); 												// Set DL=0 (4 bit mode), N=1(2 line) F = 0 (5x8 chars)
	Delay_ms(1);
	DISPLAY_WRITE_COMMAND (0x4E,0x08);                        // Display ON/OFF control --> D=0,C=0,B=0 ---> OFF
	Delay_ms(1);
	DISPLAY_WRITE_COMMAND (0x4E,0x01);  											// clear display
	Delay_ms(1);
	Delay_ms(1);
	DISPLAY_WRITE_COMMAND (0x4E,0x06); 												// Entry mode set --> I/D=1 (increment cursor) & S=0 (no shift)
	Delay_ms(1);
	DISPLAY_WRITE_COMMAND (0x4E,0x0C); 												// Display on/off control --> D = 1, C and B = 0. 
}
// -------------------------------------------------------------------------------------------------------------------



// -------------------------------------------------------------------------------------------------------------------
// Defining function send a string to the LCD using I2C Drivers made from scratch
// -------------------------------------------------------------------------------------------------------------------
void lcd_send_string (char *str)
{
	while (*str) DISPLAY_WRITE_DATA (0x4E,*str++);
}
// -------------------------------------------------------------------------------------------------------------------




// -------------------------------------------------------------------------------------------------------------------
// Defining function to clear the LCD Screen
// -------------------------------------------------------------------------------------------------------------------
void lcd_clear (void)
{
	DISPLAY_WRITE_COMMAND (0x4E,0x80);
	for (int i=0; i<80; i++)
	{
		DISPLAY_WRITE_DATA (0x4E,' ');
	}
}
// -------------------------------------------------------------------------------------------------------------------



// -------------------------------------------------------------------------------------------------------------------
// Defining function to put the curson at a specific location on the screen
// -------------------------------------------------------------------------------------------------------------------
void lcd_put_cur(int row, int col)
{
    switch (row)
    {
        case 0:
            col |= 0x80;
            break;
        case 1:
            col |= 0xC0;
            break;
        case 2:
        	col |= 0xD4;
        	break;
    }
    DISPLAY_WRITE_COMMAND (0x4E,col);
}
// -------------------------------------------------------------------------------------------------------------------
