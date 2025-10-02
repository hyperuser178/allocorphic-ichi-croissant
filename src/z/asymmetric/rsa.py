#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Project Author(s)
# <!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
r"""Generation of Public & Private Keys of RSA

1. Randomly select two distinct large prime numbers $p$ & $q$,
    then compute $N = p \times q$
2. Using Euler's totient function,
    determine $\varphi(N) = \varphi(p) \varphi(q) = (p-1)(q-1)$
3. Select an integer $e$ less than $\varphi(N)$
    such that $e$ & $\varphi(N)$ are coprime.
    Find the modular multiplicative inverse of $e$ modulo $\varphi(N)$,
    denoted as $d$, satisfying $ed \equiv 1 \pmod{\varphi(N)}$
4. Destroy the records of $p$ & $q$

At this point, $(N,e)$ is the public key, & $(N,d)$ is the private key.

$\varphi:$ Euler's totient function

In number theory, Euler's totient function counts the positive integers
up to a given integer $n$ that are relatively prime to $n.$

When $n$ is prime, it's obviously that $\varphi(n) = n - 1.$
"""
import tqdm
#
class RSA_gen(object):
    LOG_ERROR = "\033[1;31m[ERROR]\033[0m"
    def __init__(
            self,
            max_prime:int = 23333333, # may require 200M
            e_default:int = 65537,
            ):
        self.e_default = e_default
        self.max_prime = max_prime
        self.lst_prime = []
        self.non_prime = [ True , True ] + [
            False for _ in range(max_prime - 1)
            ]
        self.max_checked = 1
    def prime_update(self, bound:int=None) -> None:
        """ Updating the Progress of Prime-check
        """
        if bound is None:
            bound = self.max_prime
        if bound <= self.max_checked:
            return
        if bound > self.max_prime:
            self.non_prime += [
                False for _ in range(bound - self.max_prime)
                ]
        for k in tqdm.trange(self.max_checked + 1, bound + 1):
            if not self.non_prime[k]:
                self.lst_prime.append(k)
            for prime in self.lst_prime:
                prime_times = k * prime
                if prime_times > bound:
                    break
                self.non_prime[prime_times] = True
                if not k % prime:
                    break
        if self.max_checked < bound:
            self.max_checked = bound
    def rsa_d(
            self,
            q:int = 20170831,
            p:int = 20190811,
            e:int = 65537,
            ) -> int:
        """ Generating a Private Key based on Primes & a Public Key
        """
        # Assuming that both q & p are Prime Numbers...
        self.prime_update(q)
        self.prime_update(p)
        assert not (self.non_prime[q] or self.non_prime[p]), " ".join([
            RSA_gen.LOG_ERROR,
            "Both q & p must be Prime."
            ])
        totient = (q - 1) * (p - 1)
        """ For q=20170831 & p=20190811, Acceptable e:
        * 139
        * 811: Ichika
        * 119: Shi'an
        * 401: Teto
        * 613: Anri
        * ...
        """
        assert totient % e, " ".join([
            RSA_gen.LOG_ERROR,
            "e must be relative prime to (q - 1)(p - 1),",
            "which is the Euler\'s Totient of q x p."
            ])
        """ eXtended Greatest Common Divisor (XGCD)
        """
        s_0, s_1 = 1, 0
        t_0, t_1 = 0, 1
        r_0, r_1 = e, totient
        while(r_1 != 0):
            q = r_0 // r_1
            r_0, r_1 = r_1, r_0 - q * r_1
            s_0, s_1 = s_1, s_0 - q * s_1
            t_0, t_1 = t_1, t_0 - q * t_1
        return s_0 % totient
#
if __name__ == "__main__":
    rg = RSA_gen()
    q = 20170831
    p = 20190811
    T = (q - 1) * (p - 1)
    rg.prime_update(23333333)
    #
    e = 65537
    d = rg.rsa_d(q=q, p=p, e=e)
    print(
        "\033[1;34m[INFO]\033[0m",
        "E=0x%05x (%07d)" % (e, e),
        "D=0x%013x (%015d)" % (d, d)
        )
    print(
        "\033[1;34m[INFO]\033[0m",
        "Key Verification:", e * d % T
        )
    #
    e = 139
    d = rg.rsa_d(q=q, p=p, e=e)
    print(
        "\033[1;34m[INFO]\033[0m",
        f"E=0x{e:05x} ({e:07})",
        f"D=0x{d:013x} ({d:015})"
        )
    print(
        "\033[1;34m[INFO]\033[0m",
        "Key Verification:", e * d % T
        )
    #
    e = 811
    d = rg.rsa_d(q=q, p=p, e=e)
    print(
        "\033[1;34m[INFO]\033[0m",
        "E=0x%05x (%07d)" % (e, e),
        f"D=0x{d:013x} ({d:015})"
        )
    print(
        "\033[1;34m[INFO]\033[0m",
        "Key Verification:", e * d % T
        )
    #