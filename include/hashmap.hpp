#ifndef LIBSTRUCTS_HASHMAP_HPP
#define LIBSTRUCTS_HASHMAP_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace libstructs {

/**
 * Open-addressing hash map with Robin Hood hashing.
 * Erasure uses backward shift to remove tombstones and preserve Robin Hood order.
 * Rehashes when load factor exceeds 0.75.
 */
template <typename K, typename V, typename Hash = std::hash<K>,
          typename KeyEqual = std::equal_to<K>>
class HashMap {
 public:
  using key_type = K;
  using mapped_type = V;
  using value_type = std::pair<const K, V>;
  using size_type = std::size_t;
  using hasher = Hash;
  using key_equal = KeyEqual;

 private:
  struct Cell {
    std::optional<std::pair<K, V>> entry;
    size_type dib{0};
  };

  static constexpr double kMaxLoad = 0.75;

  std::vector<Cell> cells_;
  size_type size_{0};
  Hash hash_;
  KeyEqual eq_;

  static size_type round_up_pow2(size_type n) {
    size_type c = 8;
    while (c < n) {
      if (c > std::numeric_limits<size_type>::max() / 2) {
        return std::numeric_limits<size_type>::max();
      }
      c *= 2;
    }
    return c;
  }

  size_type mask() const { return cells_.size() - 1; }

  size_type slot_index(const K& key) const {
    return static_cast<size_type>(hash_(key)) & mask();
  }

  void rehash(size_type new_cap) {
    new_cap = std::max(new_cap, size_type{8});
    if ((new_cap & (new_cap - 1)) != 0) {
      new_cap = round_up_pow2(new_cap);
    }
    std::vector<Cell> old;
    old.swap(cells_);
    cells_.assign(new_cap, Cell{});
    size_ = 0;
    for (auto& c : old) {
      if (c.entry) {
        unchecked_emplace(std::move(c.entry->first), std::move(c.entry->second));
      }
    }
  }

  void grow_if_needed() {
    if (cells_.empty()) {
      cells_.assign(8, Cell{});
    }
    const double load = static_cast<double>(size_) / static_cast<double>(cells_.size());
    if (load >= kMaxLoad) {
      rehash(cells_.size() * 2);
    }
  }

  template <typename K2, typename V2>
  V* unchecked_emplace(K2&& key, V2&& val) {
    const size_type cap = cells_.size();
    size_type i = static_cast<size_type>(hash_(key)) & (cap - 1);
    size_type dist = 0;
    std::pair<K, V> cur(std::forward<K2>(key), std::forward<V2>(val));

    while (true) {
      Cell& slot = cells_[i];
      if (!slot.entry) {
        slot.entry = std::move(cur);
        slot.dib = dist;
        ++size_;
        return &slot.entry->second;
      }
      if (eq_(slot.entry->first, cur.first)) {
        slot.entry->second = std::move(cur.second);
        return &slot.entry->second;
      }
      if (dist > slot.dib) {
        std::swap(cur, *slot.entry);
        std::swap(dist, slot.dib);
      }
      i = (i + 1) & (cap - 1);
      ++dist;
    }
  }

  void backward_shift(size_type hole) {
    const size_type cap = cells_.size();
    size_type i = hole;
    for (;;) {
      size_type j = (i + 1) & (cap - 1);
      Cell& nxt = cells_[j];
      if (!nxt.entry || nxt.dib == 0) {
        break;
      }
      cells_[i].entry = std::move(nxt.entry);
      cells_[i].dib = nxt.dib - 1;
      nxt.entry.reset();
      nxt.dib = 0;
      i = j;
    }
  }

 public:
  class iterator {
   public:
    using iterator_category = std::forward_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = std::pair<K, V>;
    using pointer = value_type*;
    using reference = value_type&;

    iterator() = default;

    reference operator*() const { return *it_->entry; }

    pointer operator->() const { return &*it_->entry; }

    iterator& operator++() {
      ++it_;
      skip();
      return *this;
    }

    iterator operator++(int) {
      iterator t = *this;
      ++*this;
      return t;
    }

    friend bool operator==(const iterator& a, const iterator& b) { return a.it_ == b.it_; }

    friend bool operator!=(const iterator& a, const iterator& b) { return !(a == b); }

   private:
    friend class HashMap;
    using VecIt = typename std::vector<Cell>::iterator;
    VecIt it_{};
    VecIt end_{};

    void skip() {
      while (it_ != end_ && !it_->entry) {
        ++it_;
      }
    }

    iterator(VecIt it, VecIt end) : it_(it), end_(end) { skip(); }
  };

  class const_iterator {
   public:
    using iterator_category = std::forward_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = std::pair<K, V>;
    using pointer = const std::pair<K, V>*;
    using reference = const std::pair<K, V>&;

    const_iterator() = default;

    reference operator*() const { return *it_->entry; }

    pointer operator->() const { return &*it_->entry; }

    const_iterator& operator++() {
      ++it_;
      skip();
      return *this;
    }

    const_iterator operator++(int) {
      const_iterator t = *this;
      ++*this;
      return t;
    }

    friend bool operator==(const const_iterator& a, const const_iterator& b) {
      return a.it_ == b.it_;
    }

    friend bool operator!=(const const_iterator& a, const const_iterator& b) { return !(a == b); }

   private:
    friend class HashMap;
    using VecIt = typename std::vector<Cell>::const_iterator;
    VecIt it_{};
    VecIt end_{};

    void skip() {
      while (it_ != end_ && !it_->entry) {
        ++it_;
      }
    }

    const_iterator(VecIt it, VecIt end) : it_(it), end_(end) { skip(); }
  };

  HashMap() = default;

  explicit HashMap(size_type /*bucket_count*/, const Hash& hf = Hash(), const KeyEqual& eq = KeyEqual())
      : hash_(hf), eq_(eq) {
    cells_.assign(8, Cell{});
  }

  HashMap(std::initializer_list<value_type> init, const Hash& hf = Hash(), const KeyEqual& eq = KeyEqual())
      : hash_(hf), eq_(eq) {
    for (const auto& p : init) {
      insert(p.first, p.second);
    }
  }

  HashMap(const HashMap&) = default;
  HashMap& operator=(const HashMap&) = default;
  HashMap(HashMap&&) noexcept = default;
  HashMap& operator=(HashMap&&) noexcept = default;
  ~HashMap() = default;

  iterator begin() {
    return iterator(cells_.begin(), cells_.end());
  }

  iterator end() { return iterator(cells_.end(), cells_.end()); }

  const_iterator begin() const {
    return const_iterator(cells_.begin(), cells_.end());
  }

  const_iterator end() const {
    return const_iterator(cells_.end(), cells_.end());
  }
  const_iterator cbegin() const { return begin(); }
  const_iterator cend() const { return end(); }

  void clear() {
    for (auto& c : cells_) {
      c.entry.reset();
      c.dib = 0;
    }
    size_ = 0;
  }

  size_type size() const { return size_; }
  bool empty() const { return size_ == 0; }

  void insert(const K& key, const V& val) {
    grow_if_needed();
    static_cast<void>(unchecked_emplace(key, val));
  }

  void insert(K&& key, V&& val) {
    grow_if_needed();
    static_cast<void>(unchecked_emplace(std::move(key), std::move(val)));
  }

  std::optional<V> get(const K& key) const {
    const Cell* c = find_cell(key);
    if (!c || !c->entry) {
      return std::nullopt;
    }
    return c->entry->second;
  }

  bool contains(const K& key) const { return find_cell(key) != nullptr; }

  bool remove(const K& key) {
    if (cells_.empty()) {
      return false;
    }
    size_type i = slot_index(key);
    size_type dist = 0;
    const size_type cap = cells_.size();
    while (true) {
      Cell& slot = cells_[i];
      if (!slot.entry) {
        return false;
      }
      if (slot.dib < dist) {
        return false;
      }
      if (eq_(slot.entry->first, key)) {
        slot.entry.reset();
        slot.dib = 0;
        --size_;
        backward_shift(i);
        return true;
      }
      i = (i + 1) & (cap - 1);
      ++dist;
    }
  }

 private:
  const Cell* find_cell(const K& key) const {
    return const_cast<HashMap*>(this)->find_cell_mutable(key);
  }

  Cell* find_cell_mutable(const K& key) {
    if (cells_.empty()) {
      return nullptr;
    }
    size_type i = slot_index(key);
    size_type dist = 0;
    const size_type cap = cells_.size();
    while (true) {
      Cell& slot = cells_[i];
      if (!slot.entry) {
        return nullptr;
      }
      if (slot.dib < dist) {
        return nullptr;
      }
      if (eq_(slot.entry->first, key)) {
        return &slot;
      }
      i = (i + 1) & (cap - 1);
      ++dist;
    }
  }

 public:
  V& operator[](const K& key) {
    grow_if_needed();
    if (Cell* c = find_cell_mutable(key)) {
      return c->entry->second;
    }
    return *unchecked_emplace(key, V{});
  }

  V& operator[](K&& key) {
    grow_if_needed();
    if (Cell* c = find_cell_mutable(key)) {
      return c->entry->second;
    }
    return *unchecked_emplace(std::forward<K>(key), V{});
  }
};

}  // namespace libstructs

#endif
