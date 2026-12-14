//
// Created by thorsundell on 1.12.2026.
//

#include "iq_converter.h"

#include <complex>

std::span<std::complex<float>>& IqConverter::Process(
  const std::vector<uint8_t>& buf) {
  buf_.resize(buf.size() / 2);
  for (std::size_t n = 0; n < buf_.size(); n++) {
    auto i = static_cast<float>((buf[n * 2] - 127.5) / 127.5);
    auto q = static_cast<float>((buf[n * 2 + 1] - 127.5) / 127.5);
    std::complex converted(i, q);
    buf_[n] = converted;
  }
  std::span out(buf_);
  return out;
}