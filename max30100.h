#include "stm32f429xx.h"

void MAX30100_Init(void);
void MAX30100_ReadFIFO(uint16_t *, uint16_t *, uint8_t *);
void ParseAndPrintHR(uint8_t *);


