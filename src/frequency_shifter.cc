//
// Created by thorsundell on 1.12.2026.
//

#include "frequency_shifter.h"

#include <cstdint>

FrequencyShifter::FrequencyShifter(
  const double center_hz,
  const double source_hz,
  const uint32_t sample_rate)
  : center_hz_(center_hz), source_hz_(source_hz), sample_rate_(sample_rate) {  }


std::vector<std::complex<double>>& FrequencyShifter::Process(
  std::vector<std::complex<double>>& buf) const {
  const double freq_offset = source_hz_ - center_hz_;
  for (std::size_t n = 0; n < buf.size(); n++) {
    double theta = 2 * std::numbers::pi * freq_offset * static_cast<double>(n) / sample_rate_;
    buf[n] = buf[n] * std::polar(1.0, theta);
  }
  return buf;
}