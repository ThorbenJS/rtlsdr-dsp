//
// Created by thorsundell on 3.12.2026.
//

#ifndef DSP_LOW_PASS_FILTER_H
#define DSP_LOW_PASS_FILTER_H
#include <complex>
#include <cstdint>
#include <span>
#include <vector>

class FIRfilter {
public:
  explicit FIRfilter(const std::vector<float>& taps, std::size_t decimation_count = 1);

  std::span<std::complex<float>>& Process(std::span<std::complex<float>>& in);

  static std::vector<float> MakeLowPass(size_t num_taps, uint32_t cutoff_hz, uint32_t sample_rate);

  static double Sinc(double x);

private:
  std::vector<float> taps_;
  std::size_t decimation_count_;
  std::vector<std::complex<float>> buf_history_;
  std::vector<std::complex<float>> buf_;
  std::vector<std::complex<float>> buf_out_;
};

#endif  // DSP_LOW_PASS_FILTER_H
