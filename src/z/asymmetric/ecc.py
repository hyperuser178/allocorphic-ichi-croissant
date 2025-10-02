#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Project Author(s)
# <!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
r""" Simple Implementation of Galois Fields

1. `GFpm_int`: Base Class of an arbitrary Galois Field $GF(p^m);$
2. `GF2m_int`: Binary Galois Field $GF(2^m);$
3. `GFp1_int`: Prime Galois Field $GF(p);$
"""
#
class GFpm_int(object):
    SPREFIX_TERMCOLOR = {
        #
        "DEBUG": 5,
        "ERROR": 1,
        "INFO": 4,
        "WARN": 3,
        #
        }
    @staticmethod
    def sprefix(s:str, prefix:str="INFO", c:int=None) -> str:
        """ Utility Forming String(s) with a Colored Prefix
        """
        if not isinstance(c, int):
            c = GFpm_int.SPREFIX_TERMCOLOR.get(c, 0)
        return f"\033[1;3{c % 8}m[{prefix}]\033[0m {s}"
    #
    def __init__(self, x:int=0, p:int=2, m:int=1, irr=None):
        """
        A Base Class of integer(s) on a Galois Field,
        specified by `p` & `m`.

        Parameters
        ----------
        x: int
            A Number
        p: int
            A Prime Number
        m: int
            A Positive Number
        irr: int
            An Irreducible Polynomial
        """
        assert isinstance(irr, (None, int))
        self._p = max(int(p), 2)
        self._m = max(int(m), 1)
        self._x = int(x)
        self._irr = irr
        return
    #
    @property
    def x(self) -> int:
        return self._x
    @property
    def p(self) -> int:
        return self._p
    @property
    def m(self) -> int:
        return self._m
    @property
    def irr(self) -> int:
        return self._irr
    #
    def copy(self):
        return self.__class__(self.x, self.p, self.m, self.irr)
#
def GF2m_int_x_mul(v: int, u: int, m: int, irr: int) -> int:
    """
    Pure-int Multiplication on `GF2m_int` without Object Allocation

    Parameters
    ----------
    v: int
        One of 2 Multiplicands, already masked to `m` bits
    u: int
        One of 2 Multiplicands, already masked to `m` bits
    m: int
        Field's Degree (cached)
    irr: int
        Irreducible Poly
    """
    x_res, bit_and_gf2m = 0, 1 << m
    # Classical "Russian Peasant" on GF2m
    while u:
        if u & 1:
            x_res ^= v
        u >>= 1
        v <<= 1
        # Naive truncation of MOD 2^m,
        #   in order that x^m == 0
        if v & bit_and_gf2m:
            v ^= irr
    return x_res
#
def GF2m_int_x_inv(x:int, m:int, irr:int) -> int:
    """
    Pure-int inversion on `GF2m_int` without Object Allocation

    Parameters
    ----------
    x: int
        Integer to be inversed, already masked to `m` bits
    m: int
        Field's Degree
    irr: int
        Irreducible Poly
    """
    if not x:
        raise ZeroDivisionError(GFpm_int.sprefix(
            "Division by Zero on GF2m!",
            "ERROR"))
    x_res = 1
    for bit in bin((1 << m) - 2)[2:]: # Exponent: 2^m - 2
        x_res = GF2m_int_x_mul(x_res, x_res, m, irr)
        if bit == "1":
            x_res = GF2m_int_x_mul(x_res, x, m, irr)
    return x_res
#
def GF2m_int_x_pow(x: int, n: int, m: int, irr: int) -> int:
    #raise NotImplementedError
    """
    Pure-int Exponentiation on `GF2m_int` without Object Allocation

    Parameters
    ----------
    x: int
        Base, already masked to `m` bits
    n: int
        Exponent (signed)
    m: int
        Field's Degree
    irr: int
        Irreducible Poly
    """
    n = int(n)
    if n == 0:
        return 1
    if n < 0:
        # x**(-n) = (x**(-1))**n
        x = GF2m_int_x_inv(x, m, irr)
        n = -n
    #
    x_res = 1
    while n:
        if n & 1:
            x_res = GF2m_int_x_mul(x_res, x, m, irr)
        x = GF2m_int_x_mul(x, x, m, irr)
        n >>= 1
    return x_res
#
class GF2m_int(GFpm_int):
    IRR_POLYNOMIAL = {
        1:  0x00_0000_0003, # 0b00_0000_0000_0000_0011 (x + 1)
        2:  0x00_0000_0007, # 0b00_0000_0000_0000_0111 (x^2 + x + 1)
        3:  0x00_0000_000b, # 0b00_0000_0000_0000_1011 (x^3 + x + 1)
        4:  0x00_0000_0013, # 0b00_0000_0000_0001_0011 (x^4 + x + 1)
        5:  0x00_0000_0025, # 0b00_0000_0000_0010_0101
        6:  0x00_0000_0067, # 0b00_0000_0000_0110_0111
        7:  0x00_0000_0089, # 0b00_0000_0000_1000_1001
        8:  0x00_0000_011d, # 0b00_0000_0001_0001_1101
        9:  0x00_0000_0211, # 0b00_0000_0010_0001_0001
        10: 0x00_0000_0409, # 0b00_0000_0100_0000_1001
        16: 0x00_0001_002d, # 0b01_0000_0000_0010_1101
        }
    #
    def __init__(self, x:int=0, m:int=8, irr:int=None):
        if irr is None:
            irr = GF2m_int.IRR_POLYNOMIAL.get(m, None)
        super().__init__(
            x & ((1 << m) - 1), # (x % 2**m)
            2, m, irr)
        return
    #
    def same_GF2m(self, other) -> bool:
        assert isinstance(other, GF2m_int)
        return other.m == self.m and other.irr == self.irr
    #
    def copy(self):
        return self.__class__(self.x, self.m, self.irr)
    #
    def __eq__(self, other) -> bool:
        assert self.same_GF2m(other)
        return self.x == other.x
    #
    def __iadd__(self, other):
        assert self.same_GF2m(other)
        self._x ^= other.x
        return self
    __isub__ = __iadd__
    #
    def __add__(self, other):
        assert self.same_GF2m(other)
        return self.__class__(self.x ^ other.x, self.m, self.irr)
    __sub__ = __add__
    #
    def __neg__(self):
        return self.copy()
    #
    def __imul__(self, other):
        assert self.same_GF2m(other)
        self._x = GF2m_int_x_mul(self.x, other.x, self.m, self.irr)
        return self
    #
    def __mul__(self, other):
        assert self.same_GF2m(other)
        return self.__class__(
            GF2m_int_x_mul(self.x, other.x, self.m, self.irr),
            self.m, self.irr)
    #
    @property
    def inv(self):
        return GF2m_int_x_inv(self.x, self.m, self.irr)
    #
    def __ipow__(self, n:int):
        self._x = GF2m_int_x_pow(self.x, n, self.m, self.irr)
        return self
    #
    def __pow__(self, n:int):
        return self.__class__(
            GF2m_int_x_pow(self.x, n, self.m, self.irr),
            self.m, self.irr)
    #
    def __itruediv__(self, other):
        self *= other.inv
        return self
    #
    def __truediv__(self, other):
        return self * other.inv
    #
    def __hash__(self) -> int:
        return hash((self.x, 2, self.m, 0, 1))
    #
    def __int__(self) -> int:
        return self.x
    #
    def __str__(self) -> str:
        return "GF2m(0x%s=0b%s | irr=0x%s=0b%s)" % (
            f"{self.x:0{(self.m+3)//4}x}",
            f"{self.x:0{self.m}b}",
            f"{self.irr:0{(self.m+7)//4}x}",
            f"{self.irr:0{self.m+1}b}")
    #
    def __repr__(self) -> str:
        return str(self)
#
class GFp1_int(GFpm_int):
    def __init__(self, x:int=0, p:int=2):
        super().__init__(x % p, p, 1, None)
        return
    #
    def same_GFp1(self, other) -> bool:
        assert isinstance(other, GFp1_int)
        return other.p == self.p
    #
    def copy(self):
        return self.__class__(self.x, self.p)
    #
    def __eq__(self, other) -> bool:
        assert self.same_GFp1(other)
        return self.x == other.x
    #
    def __iadd__(self, other):
        assert self.same_GFp1(other)
        self._x += other.x
        self._x %= self.p
        return self
    #
    def __add__(self, other):
        assert self.same_GFp1(other)
        return self.__class__(self.x + other.x, self.p)
    #
    def __isub__(self, other):
        assert self.same_GFp1(other)
        self._x -= other.x
        self._x %= self.p
        return self
    #
    def __sub__(self, other):
        assert self.same_GFp1(other)
        return self.__class__(self.x - other.x, self.p)
    #
    def __neg__(self):
        return self.__class__(self.p - self.x, self.p)
    #
    def __imul__(self, other):
        assert self.same_GFp1(other)
        self._x *= other.x
        self._x %= self.p
        return self
    #
    def __mul__(self, other):
        assert self.same_GFp1(other)
        return self.__class__(self.x * other.x, self.p)
    #
    @property
    def inv(self):
        if not self.x:
            raise ZeroDivisionError(GFpm_int.sprefix(
                "Division by Zero on GFp1!",
                "ERROR"))
        return self.__class__(pow(self.x, -1, self.p), self.p)
    #
    def __ipow__(self, n:int):
        n = int(n)
        x_res = pow(self.x, -1, self.p) if n < 0 else self.x
        self._x = pow(x_res, abs(n), self.p)
        return self
    #
    def __pow__(self, n:int):
        n = int(n)
        x_res = pow(self.x, -1, self.p) if n < 0 else self.x
        return self.__class__(pow(x_res, abs(n), self.p), self.p)
    #
    def __itruediv__(self, other):
        self *= other.inv
        return self
    #
    def __truediv__(self, other):
        return self * other.inv
    #
    def __hash__(self) -> int:
        return hash((self.x, self.p, 1, 1, 0))
    #
    def __int__(self) -> int:
        return (self.x - self.p) if self.x > self.p >> 1 else self.x
    #
    def __str__(self) -> str:
        if self.x > self.p >> 1:
            return f"GFp1({self.x - self.p} | p={self.p})"
        elif self.x:
            return f"GFp1(+{self.x} | p={self.p})"
        else:
            return f"GFp1(0 | p={self.p})"
    #
    def __repr__(self) -> str:
        return str(self)
#
if __name__ == "__main__":
    a39 = GF2m_int(39, irr=0x11d)
    b39 = GF2m_int(39, irr=0x11b)
    c39 = GF2m_int(39)