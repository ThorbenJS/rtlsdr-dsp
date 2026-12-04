//
// Created by thorsundell on 1.12.2026.
//

#include <complex>
#include "iq_converter.h"

std::vector<std::complex<float>>& IqConverter::Process(
  const std::vector<uint8_t>& buf) {
  for (std::size_t n = 0; n < buf.size(); n++) {
    auto i = static_cast<float>((buf[n * 2] - 127.5) / 127.5);
    auto q = static_cast<float>((buf[n * 2 + 1] - 127.5) / 127.5);
    buf_.emplace_back(i, q);
  }
  return buf_;
}