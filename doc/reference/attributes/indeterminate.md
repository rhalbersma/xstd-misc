# `<xstd/misc/attributes/indeterminate.hpp>`

## `XSTD_INDETERMINATE`

```cpp
#define XSTD_INDETERMINATE see below
```

A portable spelling of the attribute name that leaves a variable's storage as it is found. It expands to
`indeterminate` where the compiler has that attribute, and to nothing elsewhere. It is written inside the brackets, as
`[[XSTD_INDETERMINATE]]`, which is then an attribute list without attributes.

### Notes

Since C++26, an automatic variable declared without an initializer has an erroneous value rather than an indeterminate
one. GCC writes that value over the whole object before any constructor runs, so a container that holds its elements in
place is written over in full wherever one is declared, however few elements it goes on to hold. A variable declared
with `[[indeterminate]]` is not.

Reading what was never written is then undefined behavior, as it was before C++26, rather than erroneous behavior. It
suits a large object whose class keeps track of what it has written.

A function that returns a local variable by name needs the attribute on that variable, and its caller needs it on the
variable the result is stored in.

An attribute that an implementation does not recognize is ignored, but each compiler can report it. GCC 16 honours
`indeterminate`, but `__has_cpp_attribute` does not report it before GCC 17, so the macro asks for the version as well.

### Example

```cpp
--8<-- "examples/attributes/indeterminate.cpp"
```

Output:

```text
--8<-- "examples/attributes/indeterminate.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`XSTD_NO_UNIQUE_ADDRESS`](no_unique_address.md) | the other standard attribute that needs a macro |
| [`[[indeterminate]]`](https://en.cppreference.com/w/cpp/language/attributes/indeterminate) | the standard attribute it spells |
