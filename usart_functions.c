#include "stm32f429xx.h"
#include "usart_functions.h"

void USART1_Init(uint32_t baudrate)
{
    // Enable clocks
    RCC->APB2ENR |= (1 << 4);     // USART1 EN
    RCC->AHB1ENR |= (1 << 0);     // GPIOA EN

    // Set PA9 and PA10 to Alternate Function mode
    GPIOA->MODER &= ~((3 << (2 * 9)) | (3 << (2 * 10))); // Clear mode
    GPIOA->MODER |= (2 << (2 * 9)) | (2 << (2 * 10));    // Set to AF

    // Set AF7 (USART1) for PA9 and PA10
    GPIOA->AFR[1] &= ~((0xF << (4 * 1)) | (0xF << (4 * 2))); // Clear
    GPIOA->AFR[1] |= (7 << (4 * 1)) | (7 << (4 * 2));        // AF7

    // Set baud rate assuming 90 MHz APB2 (usually default if system clock = 180 MHz)
    USART1->BRR = 90000000/baudrate;

    // Enable USART1 TX, RX, and UE
		USART1->CR1 = 0x00;
		USART1->CR2 =0x00;
		USART1->CR1 &= ~(1<<12);
    USART1->CR1 |= (1 << 2) | (1 << 3);  // RE, TE
    USART1->CR1 |= (1 << 13);           // UE
}


void USART1_SendChar(char c)
{
    while (!(USART1->SR & (1 << 7)));
    USART1->DR = c;
}

char USART1_ReceiveChar(void)
{
    while (!(USART1->SR & (1 << 5)));
    return (char)USART1->DR;
}

void USART1_SendString(const char *str)
{
    while (*str)
        USART1_SendChar(*str++);
}
