import CReturnLayout

@c @implementation
public func makeBits(_ c: CInt) -> Bits {
  var s = Bits()
  s.a = 1
  s.b = 2
  s.c = CChar(c)
  return s
}

@c @implementation
public func makeWithUnion(_ e: Bool) -> WithUnion {
  var u = Ints()
  u.x = (1, 2, 3)
  return WithUnion(u: u, e: e)
}

@c @implementation
public func makePacked(_ b: CInt) -> Packed {
  return Packed(a: 1, b: b)
}

@c @implementation
public func makeAligned(_ b: CInt) -> Aligned {
  return Aligned(a: 1, b: b)
}

@c @implementation
public func readSwiftAligned(_ b: CInt) -> CInt {
  return makeAligned(b).b
}

@c @implementation
public func readCAligned(_ b: CInt) -> CInt {
  return cAligned(b).b
}

@inline(never)
func call(_ make: @convention(c) (CInt) -> Aligned, _ b: CInt) -> Aligned {
  return make(b)
}

@c @implementation
public func readClosureAligned(_ b: CInt) -> CInt {
  return call({ Aligned(a: 1, b: $0) }, b).b
}
