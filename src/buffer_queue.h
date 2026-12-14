//
// Created by thorsundell on 11.12.2026.
//

#ifndef DSP_BUFFERQUEUE_H
#define DSP_BUFFERQUEUE_H
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <mutex>
#include <span>
#include <vector>

// A queue for sample buffers that can be pushed to and popped from. Uses mutex/locks since multiple
// threads may use the same BufferQueue object.
class BufferQueue {
public:
  BufferQueue() = default;

  void Push(std::vector<uint8_t>& in);

  bool Pop(std::vector<uint8_t>& out);

  void Stop();

private:
  static constexpr size_t kMaxBuffers = 32;
  std::mutex mutex_;
  std::condition_variable ready_;
  std::deque<std::vector<uint8_t>> queue_;
  bool stopped_ = false;
};

#endif  // DSP_BUFFERQUEUE_H
