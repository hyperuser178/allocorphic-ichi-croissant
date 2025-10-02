#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Project Author(s)
# <!--10-|------20-|------30-|------40-|------50-|------60-|------70-|-75->
def xgcd(a:int, b:int) -> tuple[int]:
    s_0, s_1 = 1, 0
    t_0, t_1 = 0, 1
    r_0, r_1 = a, b
    if b == 0:
        return 1, 0, a
    else:
        while(r_1 != 0):
            q = r_0 // r_1
            r_0, r_1 = r_1, r_0 - q * r_1
            s_0, s_1 = s_1, s_0 - q * s_1
            t_0, t_1 = t_1, t_0 - q * t_1
    return s_0, t_0, r_0