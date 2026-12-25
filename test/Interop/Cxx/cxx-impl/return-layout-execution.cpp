// C++ calls `@cxx @implementation`s that return types directly whose fields
// are not where a non-packed struct of their scalars would put them, and reads
// every field. Swift calls the same functions and ones implemented in C++.

// RUN: %empty-directory(%t)
// RUN: %target-interop-build-clangxx -std=c++17 \
// RUN:   -c %s \
// RUN:   -I %S/Inputs \
// RUN:   -o %t/return-layout-execution-main.o
// RUN: %target-interop-build-swift \
// RUN:   -enable-experimental-feature CxxImplementation \
// RUN:   -module-name ReturnLayoutExecutionMain \
// RUN:   -parse-as-library \
// RUN:   -I %S/Inputs \
// RUN:   -Xlinker %t/return-layout-execution-main.o \
// RUN:   %S/Inputs/return-layout-execution.swift \
// RUN:   -o %t/return-layout-execution
// RUN: %target-codesign %t/return-layout-execution
// RUN: %target-run %t/return-layout-execution | %FileCheck %s

// REQUIRES: executable_test
// REQUIRES: swift_feature_CxxImplementation

#include <stdio.h>

#include "return-layout.h"

// Leaves a byte pattern where the callee's frame will be, so that a field the
// callee doesn't write reads as that pattern.
__attribute__((noinline)) static void fill(unsigned char v) {
  volatile unsigned char buf[256];
  for (auto &b : buf)
    b = v;
}

AfterEmpty cxxAfterEmpty(int x) {
  AfterEmpty s;
  s.x = x;
  return s;
}

AfterEmptyEightBytes cxxAfterEmptyEightBytes(int x, int y) {
  return {{}, {x, y}};
}

int main() {
  fill(0);
  OptionalThree engaged = makeOptionalThree(7);
  printf("engaged: %d\n", engaged.has_value());
  // CHECK: engaged: 1
  if (engaged)
    printf("value: %d %d %d\n", engaged->a, engaged->b, engaged->c);
  // CHECK-NEXT: value: 7 1 2
  fill(0xff);
  printf("nullopt: %d\n", makeOptionalThree(-1).has_value());
  // CHECK-NEXT: nullopt: 0

  fill(0);
  printf("AfterEmpty: %d\n", makeAfterEmpty(7).x);
  // CHECK-NEXT: AfterEmpty: 7
  fill(0xff);
  printf("AfterEmpty: %d\n", makeAfterEmpty(0).x);
  // CHECK-NEXT: AfterEmpty: 0

  fill(0);
  AfterEmptyEightBytes eightBytes = makeAfterEmptyEightBytes(7, 8);
  printf("AfterEmptyEightBytes: %d %d\n", eightBytes.v.x, eightBytes.v.y);
  // CHECK-NEXT: AfterEmptyEightBytes: 7 8

  fill(0);
  printf("Swift calls Swift: %d\n", readSwiftAfterEmpty(7));
  // CHECK-NEXT: Swift calls Swift: 7
  printf("Swift calls C++: %d\n", readCxxAfterEmpty(7));
  // CHECK-NEXT: Swift calls C++: 7
  printf("Swift calls Swift: %d\n", readSwiftAfterEmptyEightBytes(7, 8));
  // CHECK-NEXT: Swift calls Swift: 78
  printf("Swift calls C++: %d\n", readCxxAfterEmptyEightBytes(7, 8));
  // CHECK-NEXT: Swift calls C++: 78

  return 0;
}
