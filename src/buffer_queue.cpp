//
// Created by thorsundell on 11.12.2026.
//

#include "buffer_queue.h"

void BufferQueue::Push(std::vector<uint8_t>& buffer) {
  std::scoped_lock lock(mutex_);
  if (queue_.size() >= kMaxBuffers) {
    queue_.pop_front();
    queue_.push_back(buffer);
  }
  ready_.notify_one();
}

bool BufferQueue::Pop(std::vector<uint8_t>& out) {
  std::unique_lock lock(mutex_);
  // Continue if there are buffer waiting or if the queue has been stopped.
  ready_.wait(lock, [this] { return !queue_.empty() || stopped_; });
  if (queue_.empty()) {
    return false;
  }
  out = std::move(queue_.front());
  queue_.pop_front();
  return true;
}

void BufferQueue::Stop() {
 {
   std::scoped_lock lock(mutex_);
   stopped_ = true;
 }
  ready_.notify_one();
}