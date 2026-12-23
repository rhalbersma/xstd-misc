# `<xstd/misc/functional/hash2_combine.hpp>`

## `xstd::hash2_combine`

```cpp
class hash2_combine;
```

[`boost::hash_combine`](https://www.boost.org/doc/libs/latest/libs/container_hash/doc/html/hash.html#ref_hash_combine) as
a hash algorithm. It combines a message's 64-bit words, each read with its first byte lowest, and then a last word of the
bytes left over and their number.

### Member types

| Type | Definition |
| :--- | :--------- |
| `result_type` | `size_t` |

### Member functions

```cpp
hash2_combine() = default;                           // (1)
explicit hash2_combine(uint64_t seed);               // (2)
hash2_combine(const void* seed, size_t n);           // (3)

void update(const void* data, size_t n);
size_t result();
```

As Boost.Hash2's
[requirements](https://www.boost.org/doc/libs/latest/libs/hash2/doc/html/hash2.html#hashing_bytes_hash_algorithm_requirements)
specify them. A seed of 0 or of no bytes gives the default-constructed state.

### Notes

- The value differs between a target with a 64-bit `size_t` and one with a 32-bit `size_t`, as `boost::hash_combine`'s
  does, and may change with the version of Boost. Use it for a table in memory, and [`digest`](digest.md)
  under another algorithm for a value to store. The class therefore has no width in its name.
- It is not usable in a constant expression, `boost::hash_combine` not being `constexpr`.
- [`hash_algorithm_is_avalanching`](../type_traits/hash_algorithm_is_avalanching.md) is `false` for it, so
  Boost.Unordered's open-addressing containers mix its value once more.
- It does not resist an adversary who chooses the keys, seeded or not.

### Example

```cpp
--8<-- "examples/functional/hash2_combine.cpp"
```

Output:

```text
--8<-- "examples/functional/hash2_combine.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`hash`](hash.md) | runs it on a key |
| [`hash_algorithm`](../concepts/hash_algorithm.md) | what it models |
