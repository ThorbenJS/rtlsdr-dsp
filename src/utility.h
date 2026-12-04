//
// Created by thorsundell on 4.12.2026.
//

#ifndef DSP_UTILITY_H
#define DSP_UTILITY_H
#include <complex>
#include <vector>

class Utility {
  Utility() = default;

  std::vector<std::complex<double>> CreateSignal(double amplitude, double frequency);
};

#endif  // DSP_UTILITY_H
