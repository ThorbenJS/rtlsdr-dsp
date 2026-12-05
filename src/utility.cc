//
// Created by thorsundell on 4.12.2026.
//

#include "utility.h"

SignalGenerator::SignalGenerator(float freq_hz, float sample_rate_hz)
  : freq_hz_(freq_hz), sample_rate_(sample_rate_hz) {  }

std::vector<std::complex<float>>& SignalGenerator::GenerateSamples(
    std::vector<std::complex<float>>& buf) const {
  for (std::size_t n = 0; n < buf.size(); n++) {
    float theta = 2.0f * std::numbers::pi * freq_hz_ *  static_cast<float>(n) / sample_rate_;
    auto sample = std::polar(1.0f, theta);
    buf[n] = sample;
  }
  return buf;
}