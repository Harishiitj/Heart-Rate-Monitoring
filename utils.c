
#include "utils.h"

#define SAMPLE_RATE_HZ 50
#define SAMPLE_COUNT   300

void smooth_signal(uint16_t *input, float *output, int size, int window) {
    for (int i = 0; i < size; i++) {
        float sum = 0;
        int count = 0;
        for (int j = -window; j <= window; j++) {
            int idx = i + j;
            if (idx >= 0 && idx < size) {
                sum += input[idx];
                count++;
            }
        }
        output[i] = sum / count;
    }
}


int detect_peaks(float *data, int size, int *peak_indices, int min_interval, float threshold) {
    int peak_count = 0;
    for (int i = 1; i < size - 1; i++) {
        if (data[i] > threshold &&
            data[i] > data[i - 1] &&
            data[i] > data[i + 1] &&
            (peak_count == 0 || (i - peak_indices[peak_count - 1]) >= min_interval)) {
            peak_indices[peak_count++] = i;
        }
    }
    return peak_count;
}


// Simple peak detection-based heart rate estimation
float calculate_heart_rate(uint16_t *ir_buffer) {
    float smooth[SAMPLE_COUNT];
    int peaks[20]; // Store max 20 peaks
    int peak_count;

    smooth_signal(ir_buffer, smooth, SAMPLE_COUNT, 3); // Window size = 2
    peak_count = detect_peaks(smooth, SAMPLE_COUNT, peaks, SAMPLE_RATE_HZ / 2, 10000); // 500ms min interval

    if (peak_count < 2)
        return 0; // Not enough data

    float total_interval = 0;
    for (int i = 1; i < peak_count; i++) {
        total_interval += (peaks[i] - peaks[i - 1]) * (1.0 / SAMPLE_RATE_HZ);
    }

    float avg_period = total_interval / (peak_count - 1);
    float heart_rate = 60.0 / avg_period;

    return heart_rate;
}

