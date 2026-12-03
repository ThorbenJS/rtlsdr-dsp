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
  FrequencyShifter(
    double center_hz,
    double source_hz,
    uint32_t sample_rate);

  std::vector<std::complex<double>>& Process(std::vector<std::complex<double>>& buf) const;

private:
  double center_hz_;
  double source_hz_;
  uint32_t sample_rate_hz_;
};

#endif  // DSP_FREQUENCY_SHIFTER_H
