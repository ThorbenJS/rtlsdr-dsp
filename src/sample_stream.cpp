#include "src/sample_stream.h"

#include <iostream>
#include <vector>

SampleStream::SampleStream(Device& device)
  : device_(std::move(device)) {}

int SampleStream::Start() {
  device_.ResetBuffer();
 return device_.ReadAsync(SampleStream::OnSample,
 this, 0, 0);
}

int SampleStream::Stop() const { return device_.CancelAsync(); }

std::vector<uint8_t>& SampleStream::GetStream() { return sample_buffer_; }

void SampleStream::OnSample(unsigned char* buf, uint32_t len, void* ctx) {
  // Turn ctx back into "this".
  auto* self = static_cast<SampleStream*>(ctx);
  self->sample_buffer_.resize(len);
  self->sample_buffer_.assign(buf, buf + len);
  std::cout << self->sample_buffer_.size() << std::endl;
}