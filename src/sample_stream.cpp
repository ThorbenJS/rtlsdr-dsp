
#include <span>
#include "src/sample_stream.h"
#include "buffer_queue.h"


SampleStream::SampleStream(Device& device)
  : device_(std::move(device)) {}

int SampleStream::Start() {
  device_.ResetBuffer();
 return device_.ReadAsync(SampleStream::OnSample,
 this, 0, 0);
}

int SampleStream::Stop() const { return device_.CancelAsync(); }

void SampleStream::OnSample(unsigned char* buf, uint32_t len, void* ctx) {
  // Turn ctx back into "this".
  auto* self = static_cast<SampleStream*>(ctx);
  std::span<const uint8_t> received(buf, len);
  std::vector<uint8_t> out(received.begin(), received.end());
  self->queue_.Push(out);


}