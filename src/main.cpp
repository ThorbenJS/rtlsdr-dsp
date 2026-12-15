// Streams samples from the RTL-SDR and prints signal power.

#include <thread>

#include "device.h"
#include "options.h"
#include "sample_stream.h"
#include "buffer_queue.h"

int main(int argc, char** argv) {
  // First parse program input.
  int exit_code = 0;
  auto options = ParseOptions(argc, argv, exit_code);
  if (!options) {
    return exit_code;
  }
  // After the parsing succeeds, set up the device.
  Device dongle(0);
  dongle.Open();
  std::cout << "Current device:\n" << dongle.GetProduct() << '\n' * 3;
  SampleStream stream(dongle);

  // The dongle streaming sample USB data happens on its own thread.
  std::thread thread_stream([&] { stream.Start(); });

  // The DSP chain needs a thread too.
  std::thread thread_dsp([&] {
    BufferQueue buffer_queue;
    buffer_queue.Pop()

  })



}
