CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
SRC = src/modAlphaCipher.cpp src/TableCipher.cpp tests/main.cpp tests/test_modAlphaCipher.cpp tests/test_TableCipher.cpp
HEADERS = $(wildcard src/*.h tests/*.h)
UNITTEST_LIBS ?= -lUnitTest++
.PHONY: all test test-unittest clean
all: test_runner
test_runner: $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc $(SRC) -o $@
test: test_runner
	./test_runner
test_runner_unittest: $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) -DUSE_UNITTESTPP -Isrc $(SRC) $(UNITTEST_LIBS) -o $@
test-unittest: test_runner_unittest
	./test_runner_unittest
clean:
	$(RM) test_runner test_runner_unittest
