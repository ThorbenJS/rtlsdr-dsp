//
// Created by thorsundell on 1.12.2026.
//

#ifndef DSP_FREQUENCY_SHIFTER_H
#define DSP_FREQUENCY_SHIFTER_H
#include <complex>
#include <cstdint>
#include <vector>


class FrequencyShifter {
public:
  FrequencyShifter(float center_hz,
    float source_hz,
    uint32_t sample_rate);

  std::vector<std::complex<float>>& Process(std::vector<std::complex<float>>& buf) const;

private:
  float center_hz_;
  float source_hz_;
  uint32_t sample_rate_hz_;
};

#endif  // DSP_FREQUENCY_SHIFTER_H
