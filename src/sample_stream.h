#ifndef DSP_SRC_SAMPLE_STREAM_H_
#define DSP_SRC_SAMPLE_STREAM_H_

#include <vector>

#include "device.h"

class SampleStream {
public:
  explicit SampleStream(Device& device);
  // Calling .Start() blocks the thread it's called in so it's a good idea to make it have a
  // thread of its own.
  int Start();

  [[nodiscard]] int Stop() const;

    std::vector<uint8_t>& GetStream();

private:
  Device device_;
 std::vector<uint8_t> sample_buffer_;

  static void OnSample(unsigned char *buf, uint32_t len, void *ctx);
};

#endif  // DSP_SRC_SAMPLE_STREAM_H_
