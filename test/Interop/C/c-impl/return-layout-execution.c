// C calls `@c @implementation`s that return structs directly, whose fields are
// not where a non-packed struct of their scalars would put them, and reads
// every field. Swift calls such a function, one implemented in C and a closure
// with the C convention.

// RUN: %empty-directory(%t)
// RUN: %target-interop-build-clang \
// RUN:   -c %s \
// RUN:   -I %S/Inputs \
// RUN:   -o %t/return-layout-execution-main.o
// RUN: %target-build-swift \
// RUN:   -module-name ReturnLayoutExecutionMain \
// RUN:   -parse-as-library \
// RUN:   -I %S/Inputs \
// RUN:   -Xlinker %t/return-layout-execution-main.o \
// RUN:   %S/Inputs/return-layout-execution.swift \
// RUN:   -o %t/return-layout-execution
// RUN: %target-codesign %t/return-layout-execution
// RUN: %target-run %t/return-layout-execution | %FileCheck %s

// REQUIRES: executable_test

#include <stdio.h>

#include "return-layout.h"

// Leaves a byte pattern where the callee's frame will be, so that a field the
// callee doesn't write reads as that pattern.
__attribute__((noinline)) static void fill(unsigned char v) {
  volatile unsigned char buf[256];
  for (int i = 0; i < 256; ++i)
    buf[i] = v;
}

struct Aligned cAligned(int b) {
  struct Aligned s = {1, b};
  return s;
}

int main(void) {
  fill(0);
  struct Bits bits = makeBits(7);
  printf("Bits: %u %u %d\n", bits.a, bits.b, bits.c);
  // CHECK: Bits: 1 2 7
  fill(0xff);
  bits = makeBits(0);
  printf("Bits: %u %u %d\n", bits.a, bits.b, bits.c);
  // CHECK-NEXT: Bits: 1 2 0

  fill(0);
  struct WithUnion withUnion = makeWithUnion(true);
  printf("WithUnion: %d %d %d %d\n", withUnion.u.x[0], withUnion.u.x[1],
         withUnion.u.x[2], withUnion.e);
  // CHECK-NEXT: WithUnion: 1 2 3 1
  fill(0xff);
  withUnion = makeWithUnion(false);
  printf("WithUnion: %d %d %d %d\n", withUnion.u.x[0], withUnion.u.x[1],
         withUnion.u.x[2], withUnion.e);
  // CHECK-NEXT: WithUnion: 1 2 3 0

  fill(0);
  struct Packed packed = makePacked(7);
  printf("Packed: %d %d\n", packed.a, packed.b);
  // CHECK-NEXT: Packed: 1 7
  fill(0xff);
  packed = makePacked(0);
  printf("Packed: %d %d\n", packed.a, packed.b);
  // CHECK-NEXT: Packed: 1 0

  fill(0);
  struct Aligned aligned = makeAligned(7);
  printf("Aligned: %d %d\n", aligned.a, aligned.b);
  // CHECK-NEXT: Aligned: 1 7
  fill(0xff);
  aligned = makeAligned(0);
  printf("Aligned: %d %d\n", aligned.a, aligned.b);
  // CHECK-NEXT: Aligned: 1 0

  fill(0);
  printf("Swift calls Swift: %d\n", readSwiftAligned(7));
  // CHECK-NEXT: Swift calls Swift: 7
  printf("Swift calls C: %d\n", readCAligned(7));
  // CHECK-NEXT: Swift calls C: 7
  printf("Swift calls a closure: %d\n", readClosureAligned(7));
  // CHECK-NEXT: Swift calls a closure: 7

  return 0;
}
