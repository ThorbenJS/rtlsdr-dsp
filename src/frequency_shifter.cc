//
// Created by thorsundell on 1.12.2026.
//

#include "frequency_shifter.h"

FrequencyShifter::FrequencyShifter(const double center_hz, const double source_hz)
  : center_hz_(center_hz), source_hz_(source_hz) {  }

std::vector<std::complex<double>>& FrequencyShifter::Process(
    std::vector<std::complex<double>>& buf) {

}