#ifndef LIBSTRUCTS_BLOOM_FILTER_HPP
#define LIBSTRUCTS_BLOOM_FILTER_HPP

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace libstructs {

/**
 * Bloom filter: optimal bit count and hash iteration count from expected
 * element count and target false-positive rate (0 < p < 1).
 */
class BloomFilter {
  std::size_t bits_{0};
  std::size_t num_hashes_{0};
  std::vector<std::uint64_t> words_;

  static constexpr int kWordBits = 64;

  static std::size_t word_count(std::size_t bits) {
    return (bits + kWordBits - 1) / kWordBits;
  }

  void set_bit(std::size_t i) {
    const std::size_t w = i / kWordBits;
    const int off = static_cast<int>(i % kWordBits);
    words_[w] |= (std::uint64_t{1} << off);
  }

  bool test_bit(std::size_t i) const {
    const std::size_t w = i / kWordBits;
    const int off = static_cast<int>(i % kWordBits);
    return (words_[w] >> off) & 1;
  }

  template <typename T>
  static std::size_t h1(const T& x) {
    return std::hash<T>{}(x);
  }

  template <typename T>
  static std::size_t h2(const T& x) {
    std::size_t a = h1(x);
    a ^= a >> 33;
    a *= 0xff51afd7ed558ccdULL;
    a ^= a >> 33;
    return a;
  }

 public:
  BloomFilter(std::size_t expected_elements, double false_positive_rate) {
    if (expected_elements == 0 || false_positive_rate <= 0.0 || false_positive_rate >= 1.0) {
      bits_ = 8;
      num_hashes_ = 2;
      words_.assign(word_count(bits_), 0);
      return;
    }
    double ln2 = std::log(2.0);
    double m = -static_cast<double>(expected_elements) * std::log(false_positive_rate) / (ln2 * ln2);
    bits_ = static_cast<std::size_t>(std::ceil(m));
    if (bits_ < 8) {
      bits_ = 8;
    }
    double k = (static_cast<double>(bits_) / static_cast<double>(expected_elements)) * ln2;
    num_hashes_ = static_cast<std::size_t>(std::round(k));
    if (num_hashes_ < 1) {
      num_hashes_ = 1;
    }
    words_.assign(word_count(bits_), 0);
  }

  template <typename T>
  void insert(const T& x) {
    std::size_t a = h1(x);
    std::size_t b = h2(x);
    if (b == 0) {
      b = 0x9e3779b97f4a7c15ULL;
    }
    for (std::size_t i = 0; i < num_hashes_; ++i) {
      std::size_t idx = (a + i * b) % bits_;
      set_bit(idx);
    }
  }

  template <typename T>
  bool maybe_contains(const T& x) const {
    std::size_t a = h1(x);
    std::size_t b = h2(x);
    if (b == 0) {
      b = 0x9e3779b97f4a7c15ULL;
    }
    for (std::size_t i = 0; i < num_hashes_; ++i) {
      std::size_t idx = (a + i * b) % bits_;
      if (!test_bit(idx)) {
        return false;
      }
    }
    return true;
  }
};

}  // namespace libstructs

#endif
