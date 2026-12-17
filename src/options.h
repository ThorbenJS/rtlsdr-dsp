//
// Created by thorsundell on 14.12.2026.
//

#ifndef DSP_OPTIONS_H
#define DSP_OPTIONS_H
#include <cstdint>
#include <optional>
#include <string>

#include "CLI11.hpp"



struct Options {
  static constexpr size_t kAudioRateHz = 48'000;
  uint32_t source_hz_ = 94'300'000;
  std::string version_ = "dsp 0.1";
  uint32_t sample_rate_ = 2'400'000;
};

std::optional<Options> ParseOptions(int argc, char** argv, int& exit_code);


#endif  // DSP_OPTIONS_H
