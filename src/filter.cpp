//
// Created by thorsundell on 3.12.2026.
//

#include "filter.h"

FIRfilter::FIRfilter(const std::vector<float>& taps, std::size_t decimation_count)
  : taps_(taps), decimation_count_(decimation_count) {}

std::span<std::complex<float>>& FIRfilter::Process(std::span<std::complex<float>>& in) {
  // take the leftover samples from the last buffer and put them into the current one.
  buf_.assign(buf_history_.begin(), buf_history_.end());
  // put the new incoming samples after the leftover ones from the last run.
  buf_.insert(buf_.end(), in.begin(), in.end());
  buf_out_.clear();
  auto start_idx = 0;
  std::complex<float> res;
  for (std::size_t n = 0; (start_idx + taps_.size()) <= buf_.size(); n++) {
    start_idx = n * decimation_count_;
    for (std::size_t m = 0; m < taps_.size(); m++) {
      res += buf_[start_idx + n] * taps_[n];
    }
    buf_out_.push_back(res);
  }
  for (size_t n = start_idx + taps_.size(); n < buf_.size(); n++) {
    buf_history_.push_back(buf_[n]);
  }
  std::span out = buf_out_;
  return out;
}

// function that returns the taps of a lowpass filter.
std::vector<float> FIRfilter::MakeLowPass(size_t num_taps, uint32_t cutoff_hz,
                                           uint32_t sample_rate) {
  auto N = static_cast<double>(num_taps);
  std::vector<float> taps(num_taps);
  auto f = static_cast<double>(cutoff_hz) / static_cast<double>(sample_rate);
  float taps_sum = 0;
  for (size_t k = 0; k < num_taps; k++) {
    auto m = static_cast<double>(k) - ((N - 1) / 2);
    auto ideal = 2 * f * Sinc(2 * f * m);
    auto window = 0.54 - 0.46 * std::cos(2 * std::numbers::pi * static_cast<double>(k) / (N - 1));
    taps[k] = static_cast<float>(ideal * window);
    taps_sum += taps[k];
  }
  // normalize the taps.
  for (size_t k = 0; k < num_taps; k++) {
    taps[k] /= taps_sum;
  }
  return taps;
}

double FIRfilter::Sinc(const double x) {
  if (x == 0.0) {
    return 1.0;
  }
  return std::sin(std::numbers::pi * x) / (std::numbers::pi * x);
}