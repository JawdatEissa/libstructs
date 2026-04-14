# Design decisions

## HashMap

Open addressing with **Robin Hood** hashing reduces worst-case probe distance compared to naive linear probing. **Backward-shift deletion** avoids tombstones piling up; rehash triggers at **0.75** load factor with power-of-two bucket counts for fast masking.

## Trie / IPTrie

`StringTrie` uses a 256-way fanout per byte. `IPTrie` walks **32 bits MSB-first** so it mirrors hardware longest-prefix walks. `std::unique_ptr` owns children to keep destructors simple.

## LRU cache

Doubly linked list with a sentinel head plus **`HashMap<K, Node*>`** from this project gives O(1) get/put. Eviction removes the tail (LRU) and deletes the node after erasing the map entry.

## Ring buffers

The threaded `RingBuffer` uses aligned storage and explicit construction/destruction. `SPSCRingBuffer` uses one reserved slot so **full** and **empty** are distinguishable with only `head` and `tail` atomics.

## AVL tree

Single-pass rotations after insert/delete; two-child erase uses **`extract_min`** on the right subtree so the successor node is removed without leaks.

## Heap

Array-backed binary heap; **`decrease_key`** only sifts up (caller must supply a smaller key for the default `std::less` min-heap). **`heapify`** runs bottom-up in O(n).

## Bloom filter

Bit size and hash count derived from the standard \(m = -n\ln p / (\ln 2)^2\) and \(k = (m/n)\ln 2\) approximations. **Double hashing** generates multiple indices from two mixes of `std::hash`.
