import CxxStdlib
import ReturnLayout

// OptionalThree makeOptionalThree(int a);
@cxx @implementation
public func makeOptionalThree(_ a: CInt) -> OptionalThree {
  if a < 0 { return OptionalThree() }
  return OptionalThree(Three(a: a, b: 1, c: 2))
}

// AfterEmpty makeAfterEmpty(int x);
@cxx @implementation
public func makeAfterEmpty(_ x: CInt) -> AfterEmpty {
  var s = AfterEmpty()
  s.x = x
  return s
}

// AfterEmptyEightBytes makeAfterEmptyEightBytes(int x, int y);
@cxx @implementation
public func makeAfterEmptyEightBytes(_ x: CInt, _ y: CInt) -> AfterEmptyEightBytes {
  var s = AfterEmptyEightBytes()
  s.v.x = x
  s.v.y = y
  return s
}

// int readSwiftAfterEmpty(int x);
@cxx @implementation
public func readSwiftAfterEmpty(_ x: CInt) -> CInt {
  return makeAfterEmpty(x).x
}

// int readCxxAfterEmpty(int x);
@cxx @implementation
public func readCxxAfterEmpty(_ x: CInt) -> CInt {
  return cxxAfterEmpty(x).x
}

// int readSwiftAfterEmptyEightBytes(int x, int y);
@cxx @implementation
public func readSwiftAfterEmptyEightBytes(_ x: CInt, _ y: CInt) -> CInt {
  let s = makeAfterEmptyEightBytes(x, y)
  return s.v.x * 10 + s.v.y
}

// int readCxxAfterEmptyEightBytes(int x, int y);
@cxx @implementation
public func readCxxAfterEmptyEightBytes(_ x: CInt, _ y: CInt) -> CInt {
  let s = cxxAfterEmptyEightBytes(x, y)
  return s.v.x * 10 + s.v.y
}
