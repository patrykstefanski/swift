#ifndef TEST_INTEROP_C_C_IMPL_RETURN_LAYOUT_H
#define TEST_INTEROP_C_C_IMPL_RETURN_LAYOUT_H

#include <stdbool.h>

// Structs returned directly whose fields are not where a non-packed struct of
// their scalars would put them, because of opaque storage of an odd size (a
// run of bitfields, a union), a packed field or an overaligned field.

struct Bits {
  unsigned a : 20;
  unsigned b : 4;
  char c;
};

union Ints {
  int x[3];
  float f;
};

struct WithUnion {
  union Ints u;
  bool e;
};

struct __attribute__((packed)) Packed {
  char a;
  int b;
};

struct Aligned {
  int a;
  _Alignas(8) int b;
};

struct Bits makeBits(int c);
struct WithUnion makeWithUnion(bool e);
struct Packed makePacked(int b);
struct Aligned makeAligned(int b);

// Implemented in C.
struct Aligned cAligned(int b);

// Return `b` of the result of the function that is implemented in Swift, of the
// one that is implemented in C, and of a closure with the C convention.
int readSwiftAligned(int b);
int readCAligned(int b);
int readClosureAligned(int b);

#endif
