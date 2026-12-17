//
// Created by thorsundell on 15.12.2026.
//

#include "options.h"



std::optional<Options> ParseOptions(int argc, char** argv, int& exit_code) {
  CLI::App app{"software defined radio / dsp"};
  app.set_version_flag("-v,--version", "dsp 0.1");

  Options options;
  float source_mhz = 94.3;
  app.add_option("-f,--frequency", source_mhz, "Source frequency in MHz.")
      ->check(CLI::Range(24.0, 1766.0))
      ->capture_default_str();
  app.add_option("-s,--sample-rate", options.sample_rate_, "Sample rate in Hz.")
      ->check(CLI::IsMember({960'000, 1'440'000, 1'920'000, 2'400'000}));

  try {
    app.parse(argc, argv);
  } catch (const CLI::ParseError& e) {
    exit_code = app.exit(e);
    return std::nullopt;
  }
  options.source_hz_ = source_mhz * 1e6;
  return options;
}
