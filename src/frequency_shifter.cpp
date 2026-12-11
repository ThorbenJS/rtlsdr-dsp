//
// Created by thorsundell on 1.12.2026.
//

#include "frequency_shifter.h"

FrequencyShifter::FrequencyShifter(
  const float center_hz,
  const float source_hz,
  const uint32_t sample_rate_hz)
  : center_hz_(center_hz), source_hz_(source_hz), sample_rate_hz_(sample_rate_hz) {  }


std::vector<std::complex<float>>& FrequencyShifter::Process(
  std::vector<std::complex<float>>& buf) const {
  const float freq_offset = source_hz_ - center_hz_;
  for (std::size_t n = 0; n < buf.size(); n++) {
    // Theta is the angle by which the original sample is rotated towards 0Hz.
    float theta = 2.0f * std::numbers::pi * freq_offset * static_cast<float>(n) / sample_rate_hz_;
    // Then the theta is transformed into something corresponding to a sample value and multiplied
    // with the original sample thus creating a frequency shifted new sample.
    buf[n] = buf[n] * std::polar(1.0f, theta);
  }
  return buf;
}