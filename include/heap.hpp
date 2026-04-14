#ifndef LIBSTRUCTS_HEAP_HPP
#define LIBSTRUCTS_HEAP_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace libstructs {

/**
 * Binary min-heap in a vector. Comparator Compare(a,b) returns true if a is
 * higher priority than b (smaller for std::less -> min-heap root is smallest).
 */
template <typename T, typename Compare = std::less<T>>
class MinHeap {
  std::vector<T> a_;
  Compare cmp_;

  static std::size_t parent(std::size_t i) { return (i - 1) / 2; }
  static std::size_t left(std::size_t i) { return 2 * i + 1; }
  static std::size_t right(std::size_t i) { return 2 * i + 2; }

  bool higher(const T& x, const T& y) const { return cmp_(x, y); }

  void sift_up(std::size_t i) {
    while (i > 0) {
      std::size_t p = parent(i);
      if (!higher(a_[i], a_[p])) {
        break;
      }
      std::swap(a_[i], a_[p]);
      i = p;
    }
  }

  void sift_down(std::size_t i) {
    const std::size_t n = a_.size();
    for (;;) {
      std::size_t best = i;
      std::size_t l = left(i);
      std::size_t r = right(i);
      if (l < n && higher(a_[l], a_[best])) {
        best = l;
      }
      if (r < n && higher(a_[r], a_[best])) {
        best = r;
      }
      if (best == i) {
        break;
      }
      std::swap(a_[i], a_[best]);
      i = best;
    }
  }

 public:
  MinHeap() = default;
  explicit MinHeap(Compare c) : cmp_(std::move(c)) {}

  void push(const T& x) {
    a_.push_back(x);
    sift_up(a_.size() - 1);
  }

  void push(T&& x) {
    a_.push_back(std::move(x));
    sift_up(a_.size() - 1);
  }

  /** Build heap from arbitrary vector in O(n). */
  static MinHeap heapify(std::vector<T> v, Compare c = Compare{}) {
    MinHeap h(std::move(c));
    h.a_ = std::move(v);
    if (h.a_.empty()) {
      return h;
    }
    for (std::size_t i = h.a_.size() / 2; i-- > 0;) {
      h.sift_down(i);
    }
    return h;
  }

  const T& peek() const { return a_.front(); }

  T pop() {
    T out = std::move(a_.front());
    a_.front() = std::move(a_.back());
    a_.pop_back();
    if (!a_.empty()) {
      sift_down(0);
    }
    return out;
  }

  bool empty() const { return a_.empty(); }
  std::size_t size() const { return a_.size(); }

  /**
   * Decrease-key at index (0 = root). New value must be not worse than old per
   * heap order (for min-heap: new_val <= old).
   */
  void decrease_key(std::size_t index, T new_val) {
    a_[index] = std::move(new_val);
    sift_up(index);
  }
};

}  // namespace libstructs

#endif
