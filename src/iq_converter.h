//
// Created by thorsundell on 1.12.2026.
//

#ifndef DSP_IQCONVERTER_H
#define DSP_IQCONVERTER_H
#include <complex>
#include <cstdint>
#include <span>
#include <vector>

// Takes a buffer of I/Q samples (std::vector) and turns it into a vector of
// complex numbers of type float. And so a single I/Q sample pair then becomes a
// complex number with both components (I and Q) being floats between -1 and 1.
class IqConverter {
public:
  IqConverter() = default;

  std::span<std::complex<float>>& Process(const std::vector<uint8_t>& buf);

private:
  std::vector<std::complex<float>> buf_;
};

#endif  // DSP_IQCONVERTER_H
