#ifndef TEST_INTEROP_CXX_CXX_IMPL_RETURN_LAYOUT_H
#define TEST_INTEROP_CXX_CXX_IMPL_RETURN_LAYOUT_H

#include <optional>

struct Three {
  int a;
  int b;
  int c;
};

// The payload is in a base subobject, which Swift stores as 12 opaque bytes,
// and the engaged flag is at offset 12.
using OptionalThree = std::optional<Three>;

// Returns nullopt for a negative `a`.
OptionalThree makeOptionalThree(int a);

struct Empty {};

// `x` is at offset 4, after the empty base and the empty field.
struct AfterEmpty : Empty {
  Empty e;
  int x;
};

AfterEmpty makeAfterEmpty(int x);

struct alignas(8) TwoInts {
  int x;
  int y;
};

// x86-64 returns only the last eight bytes, since the first eight hold nothing
// but the empty field.
struct AfterEmptyEightBytes {
  Empty e;
  TwoInts v;
};

AfterEmptyEightBytes makeAfterEmptyEightBytes(int x, int y);

// Implemented in C++.
AfterEmpty cxxAfterEmpty(int x);
AfterEmptyEightBytes cxxAfterEmptyEightBytes(int x, int y);

// Return fields of the result of the function above that is implemented in
// Swift, and of the one that is implemented in C++.
int readSwiftAfterEmpty(int x);
int readCxxAfterEmpty(int x);
int readSwiftAfterEmptyEightBytes(int x, int y);
int readCxxAfterEmptyEightBytes(int x, int y);

#endif
