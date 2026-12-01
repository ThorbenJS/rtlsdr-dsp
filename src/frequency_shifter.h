//
// Created by thorsundell on 1.12.2026.
//

#ifndef DSP_FREQUENCY_SHIFTER_H
#define DSP_FREQUENCY_SHIFTER_H
#include <complex>
#include <vector>

class FrequencyShifter {
public:
  FrequencyShifter(double center_hz, double source_hz);

  std::vector<std::complex<double>>& Process(std::vector<std::complex<double>>& buf);

private:
  double center_hz_;
  double source_hz_;
};

#endif  // DSP_FREQUENCY_SHIFTER_H
