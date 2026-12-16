# `<xstd/misc/attributes/always_inline.hpp>`

## `XSTD_ALWAYS_INLINE`

```cpp
#define XSTD_ALWAYS_INLINE see below
```

A portable spelling of the attribute name that asks the compiler to inline a function at every call. It expands to
`msvc::forceinline` wherever the compiler has that spelling, as MSVC does, and to `gnu::always_inline` elsewhere,
clang-cl included. It is written inside the brackets, as `[[XSTD_ALWAYS_INLINE]]`.

### Notes

An attribute that an implementation does not recognize is ignored, but MSVC reports each unrecognized one as C5030,
and GCC and Clang report an unrecognized `msvc::` attribute under `-Wattributes` and `-Wunknown-attributes`. The macro
writes only the spelling the compiler at hand recognizes, so a build with warnings as errors accepts it on each.

It suits a small function whose callers pass it constants that make its body fold away, such as the helper a fold
expression over an `index_sequence` calls. Inlined, each constant reaches the body; called out of line, the body sees
an ordinary parameter.

### Example

```cpp
--8<-- "examples/attributes/always_inline.cpp"
```

Output:

```text
--8<-- "examples/attributes/always_inline.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`XSTD_NO_UNIQUE_ADDRESS`](no_unique_address.md) | the other attribute the vendors spell differently |
| [`always_inline`](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html#index-always_005finline-function-attribute) | the GCC and Clang attribute it spells |
| [`[[msvc::forceinline]]`](https://learn.microsoft.com/en-us/cpp/cpp/attributes) | the MSVC attribute it spells |
