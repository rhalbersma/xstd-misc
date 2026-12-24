# `<xstd/misc/functional/hash2_zobrist.hpp>`

## `xstd::hash2_zobrist`

```cpp
template<size_t NumWords>
    requires (NumWords > 0)
class hash2_zobrist;
```

[Zobrist hashing](https://www.chessprogramming.org/Zobrist_Hashing) as a hash algorithm: the xor of a fixed random key for
every bit set in a message of at most `NumWords` 64-bit words. The hash of two messages' xor is the xor of their hashes, so
the hash of a change updates the hash of what it changed.

### Member types

| Type | Definition |
| :--- | :--------- |
| `result_type` | `uint64_t` |

### Member functions

```cpp
hash2_zobrist() = default;                                        // (1)
explicit constexpr hash2_zobrist(uint64_t seed);                  // (2)
constexpr hash2_zobrist(const unsigned char* seed, size_t n);     // (3)
hash2_zobrist(const void* seed, size_t n);                        // (4)

constexpr void update(const unsigned char* data, size_t n);
void update(const void* data, size_t n);
constexpr uint64_t result();
```

As Boost.Hash2's
[requirements](https://www.boost.org/doc/libs/latest/libs/hash2/doc/html/hash2.html#hashing_bytes_hash_algorithm_requirements)
specify them. A seed is the value the xor starts from; one of 0 or of no bytes gives the default-constructed state.

### Preconditions

- The message is at most `8 * NumWords` bytes long.

### Notes

- For `z(m)` the first result over a message `m` of a fixed length, unseeded, and `zs(m)` that from any seed,
  `zs(a ^ b) == zs(a) ^ z(b)`: hash the change unseeded.
- The value is the same on every target for the same message, and does not depend on `NumWords`.
- A message's trailing zeros do not count. Use it for keys of one length, or whose `hash_append` appends their size.
- [`hash_algorithm_is_avalanching`](../type_traits/hash_algorithm_is_avalanching.md) is `false` for it, so
  Boost.Unordered's open-addressing containers mix its value once more.
- It does not resist an adversary who chooses the keys, seeded or not.

### Example

```cpp
--8<-- "examples/functional/hash2_zobrist.cpp"
```

Output:

```text
--8<-- "examples/functional/hash2_zobrist.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`digest`](digest.md) | runs it on a key and keeps all 64 bits |
| [`hash2_combine`](hash2_combine.md) | an algorithm for small keys hashed whole |
| [`hash_algorithm`](../concepts/hash_algorithm.md) | what it models |
