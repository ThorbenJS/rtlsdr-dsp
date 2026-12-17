#ifndef DSP_SRC_SAMPLE_STREAM_H_
#define DSP_SRC_SAMPLE_STREAM_H_

#include <vector>
#include "device.h"
#include "buffer_queue.h"

class SampleStream {
public:
  explicit SampleStream(Device& device);
  // calling .Start() blocks the thread it's called in so it's a good idea to make it have a
  // thread of its own.
  int Start();

  BufferQueue& GetQueue();

  [[nodiscard]] int Stop() const;

private:
  Device device_;
  std::vector<uint8_t> sample_buffer_;
  BufferQueue queue_;

  static void OnSample(unsigned char *buf, uint32_t len, void *ctx);
};

#endif  // DSP_SRC_SAMPLE_STREAM_H_
