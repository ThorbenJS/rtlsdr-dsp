//
// Created by thorsundell on 19.12.2026.
//

#include "demodulator.h"

std::span<float>& Demodulator::Process(std::span<std::complex<float>>& in) {
  auto last = in[in.size()];
  for (size_t n = 0; n < in.size(); n++) {
    float audio = std::arg(in[n] * std::conj(previous_));
    previous_ = in[n];
    in[n] = audio;
  }
  previous_ = last;
}
