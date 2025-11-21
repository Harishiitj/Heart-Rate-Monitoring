#include "stm32f429xx.h"

void USART1_Init(uint32_t);
void USART1_SendChar(char);
char USART1_ReceiveChar(void);
void USART1_SendString(const char *str);
