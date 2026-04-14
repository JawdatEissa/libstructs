#ifndef LIBSTRUCTS_LRU_CACHE_HPP
#define LIBSTRUCTS_LRU_CACHE_HPP

#include <cstddef>
#include <optional>
#include <utility>

#include "hashmap.hpp"

namespace libstructs {

/**
 * LRU cache: HashMap for key -> list node pointer, doubly linked list for order.
 * O(1) get and put with capacity eviction.
 */
template <typename K, typename V, typename Hash = std::hash<K>,
          typename KeyEqual = std::equal_to<K>>
class LRUCache {
  struct Node {
    K key;
    V val;
    Node* prev{nullptr};
    Node* next{nullptr};
  };

  std::size_t cap_{0};
  std::size_t size_{0};
  Node head_{};  // sentinel; next = LRU front (MRU at head_.prev side — use head as dummy)
  HashMap<K, Node*, Hash, KeyEqual> index_;

  void detach(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
  }

  void attach_front(Node* n) {
    n->next = head_.next;
    n->prev = &head_;
    head_.next->prev = n;
    head_.next = n;
  }

  void evict_lru() {
    Node* tail = head_.prev;
    if (tail == &head_) {
      return;
    }
    detach(tail);
    static_cast<void>(index_.remove(tail->key));
    delete tail;
    --size_;
  }

 public:
  explicit LRUCache(std::size_t capacity) : cap_(capacity) {
    head_.next = &head_;
    head_.prev = &head_;
  }

  LRUCache(const LRUCache&) = delete;
  LRUCache& operator=(const LRUCache&) = delete;
  LRUCache(LRUCache&&) = delete;
  LRUCache& operator=(LRUCache&&) = delete;

  ~LRUCache() { clear(); }

  void clear() {
    Node* n = head_.next;
    while (n != &head_) {
      Node* nx = n->next;
      delete n;
      n = nx;
    }
    head_.next = &head_;
    head_.prev = &head_;
    index_.clear();
    size_ = 0;
  }

  std::optional<V> get(const K& key) {
    auto p = index_.get(key);
    if (!p) {
      return std::nullopt;
    }
    Node* n = *p;
    detach(n);
    attach_front(n);
    return n->val;
  }

  void put(const K& key, const V& val) {
    if (cap_ == 0) {
      return;
    }
    if (auto p = index_.get(key)) {
      Node* n = *p;
      n->val = val;
      detach(n);
      attach_front(n);
      return;
    }
    if (size_ >= cap_) {
      evict_lru();
    }
    auto* n = new Node{key, val, nullptr, nullptr};
    attach_front(n);
    index_.insert(key, n);
    ++size_;
  }
};

}  // namespace libstructs

#endif
