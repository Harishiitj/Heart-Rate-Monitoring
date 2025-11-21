#include "i2c_functions.h"
#include "usart_functions.h"
#include "RccConfig.h"
#include "i2c.h"
#include "stdio.h"
#include "max30100.h"
#include "utils.h"


// Buffer size = 100 samples per second
#define SAMPLE_COUNT 300

// Store IR and RED data for each sample
uint16_t ir_buffer[SAMPLE_COUNT];
uint16_t red_buffer[SAMPLE_COUNT];
uint8_t fifo_data[4];
float heart_rate = 0.00;

char uart_line[64];

int main ()
{
	SysClockConfig ();
	TIM6Config ();
	I2C_Config();
	USART1_Init(9600);

	uint8_t sensor_data[4];
	
	uint16_t ir, red;
  uint16_t index = 0;
	
	Display_SendString("Hello Running Program...\n\r");
	//MPU6050_Init ();
	//MAX30100_Init();
	//USART1_SendString("MAX30100 Initialized!\r\n");
	
	lcd_init();
	USART1_SendString("LCD_Initialized!\r\n");
	lcd_put_cur(0,0);
	lcd_send_string("hi");
	
	while (1)
	{
		//lcd_put_cur(0,0);
		//lcd_send_string("Hi");
		//Delay_ms(500);
		/*// Collect 300 samples over 1 second
		for (index = 0; index < SAMPLE_COUNT; index++)
		{
				MAX30100_ReadFIFO(&ir, &red, sensor_data);
				ir_buffer[index] = ir;
				red_buffer[index] = red;
				Delay_ms(10);  // 100Hz = 10ms interval
		}
		
		heart_rate = calculate_heart_rate(ir_buffer);
		sprintf(uart_line, "Heart Rate : %.2f\r\n",heart_rate);
		USART1_SendString(uart_line);
		Delay_ms(5);*/
		
		/*MPU6050_Read_Accel ();
		//MPU6050_Read_Gyro();
		sprintf(Ax_arr,"Ax : %.3f",Ax);
		sprintf(Ay_arr,"Ay : %.3f",Ay);
		sprintf(Az_arr,"Az : %.3f",Az);
		lcd_put_cur(0,0);
		lcd_send_string(Ax_arr);
		lcd_put_cur(1,0);
		lcd_send_string(Ay_arr);
		lcd_put_cur(2,0);
		lcd_send_string(Az_arr);
		//MPU6050_Read_Temp();
		Delay_ms (500);
		//sprintf(buffer,"%s %f %s %f %s %f \n\r","Ax : ",Ax," || Ay : ", Ay, " || Az : ",Az);
		//sprintf(buffer,"%s %f %s %f %s %f \n\r","Ax : ",Gx," || Ay : ", Gy, " || Az : ",Gz);
		//sprintf(buffer,"%s %f %s \n\r","Temperature : ",temperature,"  C");
    //Display_SendString(buffer);*/
	}
}

