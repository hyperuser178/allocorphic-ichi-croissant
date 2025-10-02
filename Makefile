# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Project Author(s)
CC = g++
CFLAGS ?= -lstdc++
default: clean ./build/test-ichi.out
./build/test-ichi.out: ./test/ichi.cpp
	$(CC) ./test/ichi.cpp -o ./build/test-ichi.out
	./build/test-ichi.out
clean:
	rm ./build/* -rf