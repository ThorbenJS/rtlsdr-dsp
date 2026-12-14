//
// Created by thorsundell on 3.12.2026.
//

#include "low_pass_filter.h"

template <typename T>
FIRfilter<T>::FIRfilter(const std::vector<float>& taps, std::size_t decimation_count)
  : taps_(taps), decimation_count_(decimation_count) {}

template <typename T>
std::span<T>& FIRfilter<T>::Process(std::span<T>& in) {
  buf_.assign(buf_history_.begin(), buf_history_.end());
  buf_.insert(buf_.end(), in.begin(), in.end());
  buf_out_.clear();
  auto start_idx = 0;
  T res;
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
  std::span<T>& out(buf_out_);
  return out;
}