CXX := clang++ # C++ compiler that turns C++ source code into executable program; clang is for C
DAY ?= day00
INPUT ?= $(DAY)/example.txt
PROGRAM := build/$(DAY)
TEST_PROGRAM := build/$(DAY)-tests
SHARED := $(DAY)/src/solution.cpp $(DAY)/src/solution.hpp compile_flags.txt Makefile

.PHONY: run build test part1 part2

run: $(PROGRAM) # target: dependencies
	@$(PROGRAM) < "$(INPUT)" # command to run

build: $(PROGRAM)

$(PROGRAM): $(SHARED) $(DAY)/src/main.cpp
	@mkdir -p build # @ suppresses output on std
	$(CXX) @compile_flags.txt -g -O0 $< $(DAY)/src/main.cpp -o $@
# -g Include debugging information
# -O0 Disable compiler optimisations for easier debugging
# $< means First dependency, expanded as day00/src/solution.cpp
# -o Specify the output filename
# $@ current target name

test part1 part2: $(TEST_PROGRAM) # 3 targets
	@$(TEST_PROGRAM) $@

$(TEST_PROGRAM): $(SHARED) $(DAY)/tests/test_solution.cpp
	@mkdir -p build
	$(CXX) @compile_flags.txt -g -O0 -UNDEBUG $< $(DAY)/tests/test_solution.cpp -o $@
