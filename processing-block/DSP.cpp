#include <cmath>
#include <cstring>

#define FFT_SIZE 200
#define SAMPLE_RATE 200

float sum_bins(const float* spectrum, int start_bin, int end_bin) {
    float sum = 0.0f;
    if (start_bin < 0) start_bin = 0;
    if (end_bin >= FFT_SIZE / 2) end_bin = FFT_SIZE / 2 - 1;
    for (int i = start_bin; i <= end_bin; i++) {
        sum += spectrum[i];
    }
    return sum;
}

// Simple struct to define band ranges
struct Band {
    int start;
    int end;
};

extern "C" int run_custom_dsp(const float* spectral_data, size_t spectral_size, float* features, size_t features_size) {
    if (features_size < 8) return -1;

    const int SHAFT_1X_BIN = 24;
    const int SHAFT_2X_BIN = 48;
    const int SHAFT_3X_BIN = 72;

    Band bearing_bands[] = { {50, 60}, {70, 80}, {90, 110} };
    const int mounting_low_bin_start = 1;
    const int mounting_low_bin_end = 15;
    const int looseness_band_start = 10;
    const int looseness_band_end = 20;

    features[0] = sum_bins(spectral_data, SHAFT_1X_BIN - 1, SHAFT_1X_BIN + 1);
    features[1] = sum_bins(spectral_data, SHAFT_2X_BIN - 1, SHAFT_2X_BIN + 1);
    features[2] = sum_bins(spectral_data, SHAFT_3X_BIN - 1, SHAFT_3X_BIN + 1);

    float bearing_energy = 0.0f;
    for (auto band : bearing_bands) {
        bearing_energy += sum_bins(spectral_data, band.start, band.end);
    }
    features[3] = bearing_energy;

    features[4] = sum_bins(spectral_data, mounting_low_bin_start, mounting_low_bin_end);

    features[5] = sum_bins(spectral_data, looseness_band_start, looseness_band_end);

    float total_energy = 0.0f;
    float weighted_sum = 0.0f;
    for (int i = 0; i < (FFT_SIZE / 2); i++) {
        total_energy += spectral_data[i];
        weighted_sum += i * spectral_data[i];
    }
    features[6] = total_energy;
    features[7] = (total_energy > 0) ? (weighted_sum / total_energy) : 0.0f;

    return 0;
}
