#include "stm32f429xx.h"
#include "i2c_functions.h"
#include "usart_functions.h"
#include "max30100.h"
#include "RccConfig.h"
#include "utils.h"
#include "lcd.h"


// Buffer size = 100 samples per second
#define SAMPLE_COUNT 300

// Store IR and RED data for each sample
uint16_t ir_buffer[SAMPLE_COUNT];
uint16_t red_buffer[SAMPLE_COUNT];
uint8_t fifo_data[4];
float heart_rate = 0.00;

char uart_line[64];


int main(){
	SysClockConfig();
	I2C_Config();
	TIM6Config();
	USART1_Init(9600);
	MAX30100_Init();
	USART1_SendString("MAX30100 Initialized!\r\n");
	
	//lcd_init();
	uint8_t sensor_data[4];
	
	uint16_t ir, red;
  uint16_t index = 0;

	while (1)
	{
			// Collect 300 samples over 1 second
			for (index = 0; index < SAMPLE_COUNT; index++)
			{
					MAX30100_ReadFIFO(&ir, &red, sensor_data);
					ir_buffer[index] = ir;
					red_buffer[index] = red;
					Delay_ms(10);
			}
			
			heart_rate = calculate_heart_rate(ir_buffer);
			sprintf(uart_line, "Heart Rate : %.2fbpm\r\n",heart_rate);
			USART1_SendString(uart_line);
			
			//lcd_put_cur(1,0);
			//lcd_send_string(uart_line);
			Delay_ms(5);
	}
}
