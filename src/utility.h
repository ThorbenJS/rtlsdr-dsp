//
// Created by thorsundell on 4.12.2026.
//

#ifndef DSP_UTILITY_H
#define DSP_UTILITY_H
#include <complex>
#include <vector>

class SignalGenerator {
public:
  SignalGenerator(float freq_hz, float sample_rate_hz);

  std::vector<std::complex<float>>& GenerateSamples(std::vector<std::complex<float>>& buf) const;

private:
  float freq_hz_;
  float sample_rate_;
};


#endif  // DSP_UTILITY_H
