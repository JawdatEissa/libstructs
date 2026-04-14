#ifndef LIBSTRUCTS_RING_BUFFER_HPP
#define LIBSTRUCTS_RING_BUFFER_HPP

#include <array>
#include <atomic>
#include <cstddef>
#include <new>
#include <optional>
#include <utility>

namespace libstructs {

/** Fixed-size ring buffer (single-threaded or externally synchronized). */
template <typename T, std::size_t N>
class RingBuffer {
  static_assert(N > 0, "capacity must be positive");
  std::array<std::aligned_storage_t<sizeof(T), alignof(T)>, N> storage_{};
  std::size_t head_{0};
  std::size_t tail_{0};
  std::size_t size_{0};

  T* slot(std::size_t i) { return reinterpret_cast<T*>(&storage_[i]); }
  const T* slot(std::size_t i) const { return reinterpret_cast<const T*>(&storage_[i]); }

 public:
  RingBuffer() = default;
  RingBuffer(const RingBuffer&) = delete;
  RingBuffer& operator=(const RingBuffer&) = delete;

  ~RingBuffer() {
    while (size_ > 0) {
      static_cast<void>(pop());
    }
  }

  bool push(const T& v) {
    if (size_ >= N) {
      return false;
    }
    new (slot(tail_)) T(v);
    tail_ = (tail_ + 1) % N;
    ++size_;
    return true;
  }

  bool push(T&& v) {
    if (size_ >= N) {
      return false;
    }
    new (slot(tail_)) T(std::move(v));
    tail_ = (tail_ + 1) % N;
    ++size_;
    return true;
  }

  std::optional<T> pop() {
    if (size_ == 0) {
      return std::nullopt;
    }
    T* p = slot(head_);
    T out(std::move(*p));
    p->~T();
    head_ = (head_ + 1) % N;
    --size_;
    return out;
  }

  std::optional<T> peek() const {
    if (size_ == 0) {
      return std::nullopt;
    }
    return *slot(head_);
  }
};

/**
 * Single-producer single-consumer lock-free ring buffer.
 * Holds at most Capacity - 1 elements (one slot reserved). Indices in [0, Capacity).
 */
template <typename T, std::size_t Capacity>
class SPSCRingBuffer {
  static_assert(Capacity >= 2, "Capacity at least 2");

  std::array<std::aligned_storage_t<sizeof(T), alignof(T)>, Capacity> storage_{};
  alignas(64) std::atomic<std::size_t> head_{0};
  alignas(64) std::atomic<std::size_t> tail_{0};

  T* at(std::size_t i) { return reinterpret_cast<T*>(&storage_[i]); }
  const T* at(std::size_t i) const { return reinterpret_cast<const T*>(&storage_[i]); }

 public:
  SPSCRingBuffer() = default;
  SPSCRingBuffer(const SPSCRingBuffer&) = delete;
  SPSCRingBuffer& operator=(const SPSCRingBuffer&) = delete;

  ~SPSCRingBuffer() {
    std::size_t h = head_.load(std::memory_order_relaxed);
    std::size_t t = tail_.load(std::memory_order_relaxed);
    while (h != t) {
      at(h)->~T();
      h = (h + 1) % Capacity;
    }
  }

  /** Producer only: returns false if full. */
  bool push(const T& v) {
    std::size_t t = tail_.load(std::memory_order_relaxed);
    std::size_t h = head_.load(std::memory_order_acquire);
    std::size_t next = (t + 1) % Capacity;
    if (next == h) {
      return false;
    }
    new (at(t)) T(v);
    tail_.store(next, std::memory_order_release);
    return true;
  }

  /** Consumer only. */
  std::optional<T> pop() {
    std::size_t h = head_.load(std::memory_order_relaxed);
    std::size_t t = tail_.load(std::memory_order_acquire);
    if (h == t) {
      return std::nullopt;
    }
    T* p = at(h);
    T out(std::move(*p));
    p->~T();
    head_.store((h + 1) % Capacity, std::memory_order_release);
    return out;
  }

  std::optional<T> peek() const {
    std::size_t h = head_.load(std::memory_order_acquire);
    std::size_t t = tail_.load(std::memory_order_acquire);
    if (h == t) {
      return std::nullopt;
    }
    return *at(h);
  }
};

}  // namespace libstructs

#endif
