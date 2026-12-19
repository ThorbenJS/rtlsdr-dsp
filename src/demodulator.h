//
// Created by thorsundell on 19.12.2026.
//

#ifndef DSP_DEMODULATOR_H
#define DSP_DEMODULATOR_H
#include <complex>
#include <span>
#include <vector>

class Demodulator {
public:
  Demodulator() = default;

  std::span<float>& Process(std::span<std::complex<float>>& in);

private:
  std::complex<float> previous_;
};

#endif  // DSP_DEMODULATOR_H
