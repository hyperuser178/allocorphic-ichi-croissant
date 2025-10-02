#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Project Author(s)
# <!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
def eulerian(bound:int, verbose=False) -> list[int]:
    lst_prime = []
    non_prime = [ True, True ] + [
        False for _ in range(bound - 1)
        ]
    for k in range(2, bound + 1):
        if not non_prime[k]:
            lst_prime.append(k)
        for prime in lst_prime:
            prime_times = k * prime
            if prime_times > bound:
                break
            non_prime[prime_times] = True
            if verbose:
                for l in range(bound + 1):
                  if l > k**2:
                    print(f"\033[0;36m{l}\033[0m", end=" ")
                  elif non_prime[l]:
                    print(f"\033[1;31m{l}\033[0m", end=" ")
                  else:
                    print(f"\033[1;34m{l}\033[0m", end=" ")
                print()
            if not k % prime:
                break
    return lst_prime
if __name__ == "__main__":
    eulerian(76, verbose=True)