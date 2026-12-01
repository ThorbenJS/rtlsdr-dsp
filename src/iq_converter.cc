//
// Created by thorsundell on 1.12.2026.
//

#include <complex>

#include "iq_converter.h"

std::vector<std::complex<double>>& iq_converter::Process(
  const std::vector<uint8_t>& buf) {

  for (std::size_t n = 0; n < buf.size(); n++) {
    double i = (buf[n * 2] - 127.5) / 127.5;
    double q = (buf[n * 2 + 1] - 127.5) / 127.5;
    buf_complex_.emplace_back(i, q);
  }
  return buf_complex_;
}