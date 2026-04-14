#ifndef LIBSTRUCTS_BST_HPP
#define LIBSTRUCTS_BST_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace libstructs {

/** AVL tree: ordered keys, self-balancing via rotations. */
template <typename K, typename V, typename Compare = std::less<K>>
class AVLTree {
  struct Node {
    K key;
    V val;
    int height{1};
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
  };

  std::unique_ptr<Node> root_;
  Compare cmp_;

  static int height(const Node* n) { return n ? n->height : 0; }

  static int balance_factor(const Node* n) {
    return n ? height(n->left.get()) - height(n->right.get()) : 0;
  }

  static void update_height(Node* n) {
    if (!n) {
      return;
    }
    n->height = 1 + std::max(height(n->left.get()), height(n->right.get()));
  }

  static std::unique_ptr<Node> rotate_right(std::unique_ptr<Node> y) {
    std::unique_ptr<Node> x = std::move(y->left);
    y->left = std::move(x->right);
    x->right = std::move(y);
    update_height(x->right.get());
    update_height(x.get());
    return x;
  }

  static std::unique_ptr<Node> rotate_left(std::unique_ptr<Node> x) {
    std::unique_ptr<Node> y = std::move(x->right);
    x->right = std::move(y->left);
    y->left = std::move(x);
    update_height(y->left.get());
    update_height(y.get());
    return y;
  }

  static std::unique_ptr<Node> balance(std::unique_ptr<Node> n) {
    if (!n) {
      return n;
    }
    update_height(n.get());
    int bf = balance_factor(n.get());
    if (bf > 1 && balance_factor(n->left.get()) >= 0) {
      return rotate_right(std::move(n));
    }
    if (bf > 1 && balance_factor(n->left.get()) < 0) {
      n->left = rotate_left(std::move(n->left));
      return rotate_right(std::move(n));
    }
    if (bf < -1 && balance_factor(n->right.get()) <= 0) {
      return rotate_left(std::move(n));
    }
    if (bf < -1 && balance_factor(n->right.get()) > 0) {
      n->right = rotate_right(std::move(n->right));
      return rotate_left(std::move(n));
    }
    return n;
  }

  std::unique_ptr<Node> insert_node(std::unique_ptr<Node> n, const K& key, const V& val, bool* inserted) {
    if (!n) {
      *inserted = true;
      auto u = std::make_unique<Node>();
      u->key = key;
      u->val = val;
      return u;
    }
    if (cmp_(key, n->key)) {
      n->left = insert_node(std::move(n->left), key, val, inserted);
    } else if (cmp_(n->key, key)) {
      n->right = insert_node(std::move(n->right), key, val, inserted);
    } else {
      n->val = val;
      *inserted = false;
      return n;
    }
    return balance(std::move(n));
  }

  static std::pair<std::unique_ptr<Node>, std::unique_ptr<Node>> extract_min(std::unique_ptr<Node> n) {
    if (!n->left) {
      std::unique_ptr<Node> right = std::move(n->right);
      return {std::move(right), std::move(n)};
    }
    auto pr = extract_min(std::move(n->left));
    n->left = std::move(pr.first);
    return {balance(std::move(n)), std::move(pr.second)};
  }

  std::unique_ptr<Node> erase_node(std::unique_ptr<Node> n, const K& key, bool* removed) {
    if (!n) {
      return n;
    }
    if (cmp_(key, n->key)) {
      n->left = erase_node(std::move(n->left), key, removed);
    } else if (cmp_(n->key, key)) {
      n->right = erase_node(std::move(n->right), key, removed);
    } else {
      *removed = true;
      if (!n->left) {
        return std::move(n->right);
      }
      if (!n->right) {
        return std::move(n->left);
      }
      auto pr = extract_min(std::move(n->right));
      std::unique_ptr<Node> succ = std::move(pr.second);
      n->key = std::move(succ->key);
      n->val = std::move(succ->val);
      succ.reset();
      n->right = std::move(pr.first);
    }
    return balance(std::move(n));
  }

  const Node* find_node(const K& key) const {
    const Node* n = root_.get();
    while (n) {
      if (cmp_(key, n->key)) {
        n = n->left.get();
      } else if (cmp_(n->key, key)) {
        n = n->right.get();
      } else {
        return n;
      }
    }
    return nullptr;
  }

  void in_order_collect(const Node* n, std::vector<std::pair<K, V>>* out) const {
    if (!n) {
      return;
    }
    in_order_collect(n->left.get(), out);
    out->emplace_back(n->key, n->val);
    in_order_collect(n->right.get(), out);
  }

 public:
  AVLTree() = default;
  explicit AVLTree(Compare c) : cmp_(std::move(c)) {}

  void insert(const K& key, const V& val) {
    bool ins = false;
    root_ = insert_node(std::move(root_), key, val, &ins);
    static_cast<void>(ins);
  }

  bool remove(const K& key) {
    bool rem = false;
    root_ = erase_node(std::move(root_), key, &rem);
    return rem;
  }

  const V* find(const K& key) const {
    const Node* n = find_node(key);
    return n ? &n->val : nullptr;
  }

  std::vector<std::pair<K, V>> in_order_traversal() const {
    std::vector<std::pair<K, V>> out;
    in_order_collect(root_.get(), &out);
    return out;
  }
};

}  // namespace libstructs

#endif
