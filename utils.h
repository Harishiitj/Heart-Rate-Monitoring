#include "stm32f429xx.h"

void smooth_signal(uint16_t *input, float *output, int size, int window);
int detect_peaks(float *data, int size, int *peak_indices, int min_interval, float threshold);
float calculate_heart_rate(uint16_t *ir_buffer);
	
