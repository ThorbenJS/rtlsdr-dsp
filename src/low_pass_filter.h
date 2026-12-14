//
// Created by thorsundell on 3.12.2026.
//

#ifndef DSP_LOW_PASS_FILTER_H
#define DSP_LOW_PASS_FILTER_H
#include <complex>
#include <span>
#include <vector>

template <typename T>
class FIRfilter {
public:
  explicit FIRfilter(const std::vector<float>& taps, std::size_t decimation_count = 1);

  std::span<T>& Process(std::span<T>& in);

private:
  std::vector<float> taps_;
  std::size_t decimation_count_;
  std::vector<T> buf_history_;
  std::vector<T> buf_;
  std::vector<T> buf_out_;
};

#endif  // DSP_LOW_PASS_FILTER_H
