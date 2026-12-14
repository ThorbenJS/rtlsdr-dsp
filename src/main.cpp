// Streams samples from the RTL-SDR and prints signal power.
#include <rtl-sdr.h>

#include <iostream>
#include <thread>
#include "device.h"
#include "frequency_shifter.h"
#include "iq_converter.h"
#include "sample_stream.h"
#include "CLI11.hpp"


namespace std {
class thread;
}
int main(int argc, char** argv) {
  auto dongle = Device(0);
  std::cout << dongle.GetManufacturer() << "\n" << dongle.GetProduct() << "\n"
  << dongle.GetSerial() << "\n";
  dongle.Open();
  if (dongle.SetCenterFreq(94'300'000)) {
    throw std::logic_error("Setting center frequency failed");
  }
  if (dongle.SetSampleRate(2'400'000)) {
    throw std::logic_error("Setting sample rate failed");
  }
  std::cout << "Testing sample streaming" << "\n";
  auto stream = SampleStream(dongle);
  auto iq_converter = IqConverter();
  auto freq_shifter = FrequencyShifter(static_cast<float>(dongle.GetCenterFreq()),
                              94'300'000,
                                      dongle.GetSampleRate());
  // Creating thread for running the sample streaming separate from other program functions.
  std::jthread stream_thread([&stream] { stream.Start(); });
}
