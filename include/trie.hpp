#ifndef LIBSTRUCTS_TRIE_HPP
#define LIBSTRUCTS_TRIE_HPP

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace libstructs {

/** Prefix trie for string keys; raw owning pointers with explicit destructor. */
class StringTrie {
  struct Node {
    std::unique_ptr<Node> child[256];
    bool terminal{false};
  };

  std::unique_ptr<Node> root_{std::make_unique<Node>()};

  static void collect_prefix(const Node* n, std::string& prefix, std::vector<std::string>* out) {
    if (!n) {
      return;
    }
    if (n->terminal) {
      out->push_back(prefix);
    }
    for (int i = 0; i < 256; ++i) {
      if (n->child[i]) {
        prefix.push_back(static_cast<char>(i));
        collect_prefix(n->child[i].get(), prefix, out);
        prefix.pop_back();
      }
    }
  }

  static bool remove_helper(Node* n, const std::string& s, std::size_t i, bool* empty_out) {
    if (!n) {
      return false;
    }
    if (i == s.size()) {
      if (!n->terminal) {
        return false;
      }
      n->terminal = false;
      *empty_out = true;
      for (int c = 0; c < 256; ++c) {
        if (n->child[c]) {
          *empty_out = false;
          break;
        }
      }
      return true;
    }
    unsigned char uc = static_cast<unsigned char>(s[i]);
    if (!n->child[uc]) {
      return false;
    }
    bool child_empty = false;
    bool ok = remove_helper(n->child[uc].get(), s, i + 1, &child_empty);
    if (ok && child_empty) {
      n->child[uc].reset();
    }
    *empty_out = !n->terminal;
    for (int c = 0; c < 256; ++c) {
      if (n->child[c]) {
        *empty_out = false;
        break;
      }
    }
    return ok;
  }

 public:
  StringTrie() = default;
  StringTrie(const StringTrie&) = delete;
  StringTrie& operator=(const StringTrie&) = delete;
  StringTrie(StringTrie&&) noexcept = default;
  StringTrie& operator=(StringTrie&&) noexcept = default;
  ~StringTrie() = default;

  void insert(const std::string& s) {
    Node* n = root_.get();
    for (unsigned char c : s) {
      if (!n->child[c]) {
        n->child[c] = std::make_unique<Node>();
      }
      n = n->child[c].get();
    }
    n->terminal = true;
  }

  bool search(const std::string& s) const {
    const Node* n = root_.get();
    for (unsigned char c : s) {
      if (!n->child[c]) {
        return false;
      }
      n = n->child[c].get();
    }
    return n->terminal;
  }

  std::vector<std::string> starts_with(const std::string& prefix) const {
    std::vector<std::string> out;
    const Node* n = root_.get();
    for (unsigned char c : prefix) {
      if (!n->child[c]) {
        return out;
      }
      n = n->child[c].get();
    }
    std::string p = prefix;
    collect_prefix(n, p, &out);
    return out;
  }

  bool remove(const std::string& s) {
    bool empty = false;
    return remove_helper(root_.get(), s, 0, &empty);
  }
};

/**
 * Binary trie for IPv4 longest-prefix match (MSB first).
 * next_hop empty string means no route at this node.
 */
class IPTrie {
  struct Node {
    std::unique_ptr<Node> zero;
    std::unique_ptr<Node> one;
    std::string next_hop;
    bool has_route{false};
  };

  std::unique_ptr<Node> root_{std::make_unique<Node>()};

 public:
  IPTrie() = default;
  IPTrie(const IPTrie&) = delete;
  IPTrie& operator=(const IPTrie&) = delete;
  IPTrie(IPTrie&&) noexcept = default;
  IPTrie& operator=(IPTrie&&) noexcept = default;
  ~IPTrie() = default;

  void add_route(std::uint32_t ip, int prefix_len, std::string next_hop) {
    if (prefix_len < 0 || prefix_len > 32) {
      return;
    }
    Node* n = root_.get();
    for (int b = 0; b < prefix_len; ++b) {
      int bit = (static_cast<std::uint32_t>(ip) >> (31 - b)) & 1;
      if (bit == 0) {
        if (!n->zero) {
          n->zero = std::make_unique<Node>();
        }
        n = n->zero.get();
      } else {
        if (!n->one) {
          n->one = std::make_unique<Node>();
        }
        n = n->one.get();
      }
    }
    n->next_hop = std::move(next_hop);
    n->has_route = true;
  }

  std::string lookup(std::uint32_t ip) const {
    const Node* n = root_.get();
    std::string best;
    if (n->has_route) {
      best = n->next_hop;
    }
    for (int b = 0; b < 32 && n; ++b) {
      int bit = (ip >> (31 - b)) & 1;
      n = (bit == 0) ? n->zero.get() : n->one.get();
      if (!n) {
        break;
      }
      if (n->has_route) {
        best = n->next_hop;
      }
    }
    return best;
  }
};

}  // namespace libstructs

#endif
