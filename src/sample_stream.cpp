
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
  // turn ctx back into "this".
  auto* self = static_cast<SampleStream*>(ctx);
  std::span<const uint8_t> received(buf, len);
  // yeah not the most optimal way, because it keeps allocating new vectors but works and is good
  // enough for now.
  std::vector out(received.begin(), received.end());
  self->queue_.Push(out);
}

BufferQueue& SampleStream::GetQueue() { return queue_; }