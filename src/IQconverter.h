//
// Created by thorsundell on 1.12.2026.
//

#ifndef DSP_IQCONVERTER_H
#define DSP_IQCONVERTER_H
#include "sample_stream.h"

class IQconverter {
public:
  IQconverter() = default;

  std::vector<std::complex<float>> Process(const std::vector<uint8_t>& sample_buffer);
};

#endif  // DSP_IQCONVERTER_H
