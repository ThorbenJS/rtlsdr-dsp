//
// Created by thorsundell on 1.12.2026.
//

#ifndef DSP_FREQUENCY_SHIFTER_H
#define DSP_FREQUENCY_SHIFTER_H
#include <complex>
#include <cstdint>
#include <span>


// Shifts values of the samples in the buffer given as input to create the effect of frequency
// shift in a signal. Overwrites the memory of the input buffer with the new modified values.
class FrequencyShifter {
public:
  FrequencyShifter(uint32_t center_hz,
    uint32_t source_hz,
    uint32_t sample_rate);

  void Process(std::span<std::complex<float>>& in) const;

private:
  uint32_t center_hz_;
  uint32_t source_hz_;
  uint32_t sample_rate_hz_;
};

#endif  // DSP_FREQUENCY_SHIFTER_H
