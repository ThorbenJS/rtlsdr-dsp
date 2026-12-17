// Streams samples from the RTL-SDR and prints signal power.

#include <thread>

#include "buffer_queue.h"
#include "device.h"
#include "iq_converter.h"
#include "options.h"
#include "sample_stream.h"
#include "frequency_shifter.h"
#include "filter.h"


int main(int argc, char** argv) {
  // first parse program input.
  int exit_code = 0;
  auto options = ParseOptions(argc, argv, exit_code);
  if (!options) {
    return exit_code;
  }

  // after the parsing succeeds, set up the device.
  Device dongle{0};
  dongle.Open();
  std::cout << "Current device:\n" << dongle.GetProduct() << '\n' * 3;

  // get the options.
  auto center_hz = dongle.GetCenterFreq();
  auto source_hz = options->source_hz_;
  auto sample_rate = dongle.GetSampleRate();
  auto decimation_count = sample_rate / (sample_rate / options->kAudioRateHz);

  // init DSP chain.
  SampleStream stream{dongle};
  IqConverter iq_converter{};
  FrequencyShifter frequency_shifter{center_hz, source_hz, sample_rate};


  std::jthread thread_stream([&] { stream.Start(); });

  std::jthread thread_dsp([&] {
    // pop the newest raw sample buffer into a vector.
    std::vector<uint8_t> raw;
    while (stream.GetQueue().Pop(raw)) {
      auto converted = iq_converter.Process(raw);
      frequency_shifter.Process(converted); // doesn't return anything just overwrites.
      auto filtered_and_decimated = NULL;
    }

  })



}
