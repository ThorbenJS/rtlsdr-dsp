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
  uint32_t source_hz = 94'300'000;
  
  std::string version = "dsp 0.1";
};

std::optional<Options> ParseOptions(int argc, char** argv, int& exit_code);


#endif  // DSP_OPTIONS_H
