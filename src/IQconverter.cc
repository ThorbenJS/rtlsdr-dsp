//
// Created by thorsundell on 1.12.2026.
//

#include "IQconverter.h"

std::vector<std::complex<float>> IQconverter::Process(
    const std::vector<uint8_t>& sample_buffer) {

    std::vector<std::complex<float>> sample_buffer_complex;
    for (const auto& sample : sample_buffer) {
      float converted = (sample - 127.5) / 127.5;
      sample_buffer_complex.push_back(converted);
    }
    return sample_buffer_complex;
  }
}